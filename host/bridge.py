"""One PC, one serial link, one outstanding OTFS frame. See PLAN §6."""
import argparse
from contextlib import ExitStack
from dataclasses import dataclass
from datetime import datetime
import json
from pathlib import Path
import struct
import subprocess
from time import monotonic, perf_counter, sleep
from typing import NamedTuple

import numpy as np

from model.channel import apply_channel
from .protocol import Op
from .report import FrameResult, ber, write_run
from .serial_link import SerialLink


class Profile(NamedTuple):
    M: int
    N: int
    LCP: int
    FS: int = 2_000_000


PROFILES = {"p0": Profile(16, 8, 2), "p2": Profile(128, 32, 16)}
CASES = Path(__file__).resolve().parents[1] / "configs" / "channel_cases.json"
HELLO = struct.Struct("<BBHHHI")
STATUS = struct.Struct("<B4I")
RESULT = struct.Struct("<7IBBH")
TAP = struct.Struct("<HHihh")
ERRORS = ("OK", "BAD_STATE", "BAD_ARG", "BAD_FRAME_ID", "BAD_OFFSET", "BUSY", "INTERNAL")


@dataclass
class ChannelCase:
    taps: list
    snr_db: float | None
    noise_seed: int = 41
    offset: int = 0
    mode: int = 0
    train: bool = False
    max_iters: int = 8


def chunks(total_bytes, max_len=512):
    if total_bytes < 0 or total_bytes % 4 or not 4 <= max_len <= 512 or max_len % 4:
        raise ValueError("I/Q chunks must be aligned to 4 bytes and at most 512 bytes")
    return [(off, min(max_len, total_bytes - off)) for off in range(0, total_bytes, max_len)]


def command(link, op, fid=0, payload=b"", size=0):
    status, data = link.transact(op, fid, payload)
    if status:
        raise RuntimeError(f"{op.name} frame {fid}: {ERRORS[status]}")
    if size is not None and len(data) != size:
        raise ValueError(f"{op.name}: expected {size} bytes, got {len(data)}")
    return data


def hello(link, prof):
    profile, caps, m, n, cp, fs = HELLO.unpack(command(link, Op.HELLO, size=HELLO.size))
    actual = Profile(m, n, cp, fs)
    if actual != (prof.M, prof.N, prof.LCP, prof.FS) or PROFILES.get(f"p{profile}") != actual:
        raise ValueError(f"HELLO mismatch: P{profile} {m}x{n} CP={cp} Fs={fs}")
    return caps


def get_status(link):
    return STATUS.unpack(command(link, Op.GET_STATUS, size=STATUS.size))


def wait_state(link, fid, busy, ready):
    deadline = monotonic() + 30
    while monotonic() < deadline:
        state, active, nbytes, written, errors = get_status(link)
        if active != fid or state not in (busy, ready):
            raise ValueError(f"Unexpected state={state}, active_frame_id={active}, expected ID={fid}")
        if state == ready:
            return nbytes, written, errors
        sleep(0.01)
    raise TimeoutError(f"Frame {fid} did not reach state {ready}")


def encode_taps(taps, fs):
    wire = bytearray([len(taps)])
    for delay, hz, gain in taps:
        wire.extend(TAP.pack(delay, 0, round(hz / fs * 2**32),
                             round(gain.real * 16384), round(gain.imag * 16384)))
    return bytes(wire)


def read_taps(link, fid, count):
    if count > 4:
        raise ValueError("Too many taps")
    raw = command(link, Op.READ_TAPS, fid, size=1 + count * TAP.size)
    if raw[0] != count:
        raise ValueError("READ_TAPS count mismatch")
    taps = []
    for delay, reserved, phase, i, q in TAP.iter_unpack(raw[1:]):
        if reserved:
            raise ValueError("Nonzero reserved tap field")
        taps.append((delay, phase, i, q))
    return taps


def read_tx(link, fid, nbytes):
    tx = bytearray()
    for off, size in chunks(nbytes):
        data = command(link, Op.READ_TX, fid, struct.pack("<IH", off, size), size + 4)
        if struct.unpack_from("<I", data)[0] != off:
            raise ValueError("READ_TX offset mismatch")
        tx.extend(data[4:])
    return bytes(tx)


def write_rx(link, fid, rx, timing):
    command(link, Op.BEGIN_RX, fid, struct.pack("<IH", len(rx) // 4, timing))
    for off, size in chunks(len(rx)):
        payload = struct.pack("<I", off) + rx[off:off + size]
        ack = command(link, Op.WRITE_RX, fid, payload, 4)
        if struct.unpack("<I", ack)[0] != off + size:
            raise ValueError("WRITE_RX next_offset mismatch")
    command(link, Op.COMMIT_RX, fid)


def run_frame(link, prof, case, seed, frame_id, *, dump_dir=None):
    start = perf_counter()
    if not 1 <= frame_id <= 0xFFFFFFFF or not 1 <= seed <= 0xFFFFFFFF:
        raise ValueError("Frame ID and seed must be nonzero u32")
    if case.mode not in (0, 1, 2) or not 0 <= case.offset <= 16 or not 1 <= case.max_iters <= 16:
        raise ValueError("Invalid mode, offset or iteration count")
    if not 1 <= len(case.taps) <= 4 or any(not 0 <= t[0] <= prof.LCP for t in case.taps):
        raise ValueError("Invalid tap count or delay")
    train = case.train or case.mode == 2
    required = (1 if train else 0) | (0, 4, 6)[case.mode]
    caps = hello(link, prof)
    if caps & required != required:
        raise ValueError(f"Unsupported training/R{case.mode}, caps={caps:#x}")

    burst = prof.N * (prof.M + prof.LCP) + 4096 * train
    csi = encode_taps(case.taps, prof.FS) if case.mode == 1 else None
    # A rejected START_TX must not release somebody else's active frame.
    # A lost reply leaves ownership unknown. Check before aborting, never retry.
    try:
        command(link, Op.START_TX, frame_id, struct.pack("<IB", seed, train))
    except (TimeoutError, ValueError):
        if get_status(link)[1] == frame_id:
            command(link, Op.ABORT)
        raise
    try:
        nbytes, _, _ = wait_state(link, frame_id, 1, 2)
        if nbytes != 4 * burst:
            raise ValueError("TX byte count does not match profile")
        t0 = perf_counter()
        tx = read_tx(link, frame_id, nbytes)
        t1 = perf_counter()
        iq = np.frombuffer(tx, dtype="<i2").reshape(-1, 2)
        x = (iq[:, 0] + 1j * iq[:, 1]) / 16384
        rx_iq, variance, clips = apply_channel(
            x, case.taps, case.snr_db, case.noise_seed, case.offset, prof)
        if rx_iq.shape != (burst + 32, 2) or rx_iq.dtype != np.int16:
            raise ValueError("Channel must return int16[LBURST+32,2]")
        rx = rx_iq.astype("<i2", copy=False).tobytes()
        t2 = perf_counter()
        write_rx(link, frame_id, rx, 0xFFFF if case.mode == 2 else case.offset)
        t3 = perf_counter()
        if csi is not None:
            command(link, Op.SET_CSI, frame_id, csi)
        lam = max(1, round(variance * 2 * 65536)) if case.mode else 0
        iters = case.max_iters if case.mode else 0
        command(link, Op.START_RX, frame_id, struct.pack("<BBI", case.mode, iters, lam))
        _, written, link_errors = wait_state(link, frame_id, 5, 7)
        if written != len(rx):
            raise ValueError("Incomplete RX buffer")
        raw = command(link, Op.READ_RESULT, frame_id, size=RESULT.size)
        bits, errors, tx_cycles, rx_cycles, ct, cr, flags, cg, count, sync = RESULT.unpack(raw)
        if errors > bits or bits != (0 if flags & 7 else 2 * prof.M * prof.N):
            raise ValueError("Invalid READ_RESULT counters")
        taps = read_taps(link, frame_id, count) if case.mode else []
        command(link, Op.RELEASE, frame_id)
    except (OSError, ValueError, RuntimeError, struct.error) as exc:
        try:
            command(link, Op.ABORT)
        except (OSError, ValueError, RuntimeError) as recovery:
            raise RuntimeError(f"{exc}. ABORT failed: {recovery}") from exc
        raise

    elapsed = perf_counter() - start
    if dump_dir is not None:
        base = Path(dump_dir)
        base.mkdir(parents=True, exist_ok=True)
        (base / f"{frame_id}_tx.iq").write_bytes(tx)
        (base / f"{frame_id}_rx.iq").write_bytes(rx)
    return FrameResult(
        frame_id, bits, errors, flags, tx_cycles, rx_cycles,
        t_uart_tx_s=t1 - t0, t_uart_rx_s=t3 - t2, t_channel_s=t2 - t1, t_total_s=elapsed,
        clip_tx=ct, clip_rx=cr, clip_channel=int(clips), noise_variance=float(variance),
        seed=seed, noise_seed=case.noise_seed, mode=case.mode, cg_iters=cg,
        lambda_q16=lam, sync_offset=sync, taps=taps, link_errors=link_errors,
        tx_iq=iq[:4].tolist(), rx_iq=rx_iq[case.offset:case.offset + 4].tolist())


def show_frame(r):
    print(f"ID {r.frame_id} DONE R{r.mode} flags=0x{r.flags:x} "
          f"BER={ber(r.bit_errors, r.bits_checked)} ({r.bit_errors}/{r.bits_checked})")
    print(f"  TX I/Q {r.tx_iq} -> RX I/Q {r.rx_iq} (int16)")
    print(f"  FPGA TX/RX {r.tx_cycles}/{r.rx_cycles} cycles | "
          f"UART FPGA→PC {r.t_uart_tx_s:.4f}s | PC channel {r.t_channel_s:.6f}s | "
          f"UART PC→FPGA {r.t_uart_rx_s:.4f}s | total {r.t_total_s:.4f}s")
    if r.mode:
        print(f"  sync={r.sync_offset} CG={r.cg_iters} READ_TAPS={r.taps}")


def revision():
    try:
        return subprocess.check_output(
            ["git", "describe", "--always", "--dirty"], text=True,
            stderr=subprocess.DEVNULL).strip()
    except (OSError, subprocess.CalledProcessError):
        return "unknown"


def main(argv=None):
    fixtures = json.loads(CASES.read_text(encoding="utf-8"))
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--serial", required=True)
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--profile", choices=PROFILES, default="p0")
    parser.add_argument("--case", choices=fixtures, default="identity")
    parser.add_argument("--frames", type=int, default=1)
    parser.add_argument("--first-id", type=int, default=1)
    parser.add_argument("--seed", type=lambda x: int(x, 0), default=0x12345678)
    parser.add_argument("--noise-seed", type=int, default=41)
    parser.add_argument("--offset", type=int, choices=range(17), default=0)
    parser.add_argument("--mode", type=int, choices=(0, 1, 2), default=0)
    parser.add_argument("--iters", type=int, choices=range(1, 17), default=8)
    parser.add_argument("--train", action="store_true")
    parser.add_argument("--snr-db", type=float)
    parser.add_argument("--bitstream", default="unknown", help="loaded .sof version")
    parser.add_argument("--out", help="new run directory")
    parser.add_argument("--probe", action="store_true", help="G0 HELLO and GET_STATUS only")
    args = parser.parse_args(argv)
    if args.frames < 1 or args.noise_seed < 0 or any(
            v < 1 or v + args.frames - 1 > 0xFFFFFFFF for v in (args.first_id, args.seed)):
        parser.error("invalid frame count, ID or seed")
    prof = PROFILES[args.profile]
    fixture = fixtures[args.case]
    taps = [(d, hz, complex(i, q)) for d, hz, i, q in fixture["taps"]]
    if max(t[0] for t in taps) > prof.LCP:
        parser.error("channel delay exceeds profile CP")
    train = args.train or fixture.get("train", False) or args.mode == 2
    snr = args.snr_db if args.snr_db is not None else fixture["snr_db"]
    print(f"PC → USB-Blaster/JTAG → DE2-115 (.sof {args.bitstream})")
    print(f"DE2-115 PRBS/TX → {args.serial} → PC {args.case} → "
          f"{args.serial} → DE2-115 RX/BER")
    with ExitStack() as stack:
        link = stack.enter_context(SerialLink(args.serial, args.baud, 2))
        caps = hello(link, prof)
        state, active, _, _, link_errors = get_status(link)
        print(f"HELLO {args.profile} {prof.M}x{prof.N} CP={prof.LCP} Fs={prof.FS} "
              f"caps={caps:#x} state={state} active={active} link_errors={link_errors}")
        if state or active:
            raise RuntimeError("Board not idle. Check the active frame before starting.")
        if args.probe:
            return 0
        path = Path(args.out or datetime.now().strftime("runs/%Y%m%d-%H%M%S-%f"))
        path.mkdir(parents=True, exist_ok=False)
        link.trace = stack.enter_context((path / "uart.hex").open("w", encoding="ascii"))
        config = dict(vars(args), code=revision(), caps=caps, taps=fixture["taps"],
                      train=train, snr_db=snr, initial_link_errors=link_errors)
        results = []
        for index in range(args.frames):
            fid = args.first_id + index
            seed = args.seed + index
            case = ChannelCase(taps, snr, args.noise_seed + index, args.offset,
                               args.mode, train, args.iters)
            try:
                result = run_frame(link, prof, case, seed, fid, dump_dir=path)
            except (OSError, ValueError, RuntimeError, struct.error) as exc:
                results.append(FrameResult(fid, 0, 0, seed=seed, noise_seed=case.noise_seed,
                                           mode=case.mode, transport_error=str(exc)))
                write_run(path, results, config)
                raise
            results.append(result)
            show_frame(result)
        summary = write_run(path, results, config)
        print(f"BER={summary['ber']} ({summary['bit_errors']}/{summary['bits_checked']}) | {path}")
        failed = any(r.flags & 7 or r.sync_offset != args.offset for r in results)
        if args.case == "identity" and snr is None:
            failed |= summary["bit_errors"] != 0 or results[-1].link_errors != link_errors
        return int(failed)


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (OSError, ValueError, RuntimeError, struct.error) as error:
        raise SystemExit(str(error)) from error
