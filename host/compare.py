"""Compare R0/R1/R2 on identical quantized samples. See guide 11."""
import argparse
import csv
from hashlib import sha256
import json
from pathlib import Path

from .bridge import (CASES, PROFILES, ChannelCase, encode_taps, get_status, hello,
                     revision, run_frame, show_frame, TAP)
from .report import ber, write_run
from .serial_link import SerialLink


def check_taps(result, taps, fs):
    """Use the same clean-channel tolerances as tb_otfs_core."""
    wire = encode_taps(taps, fs)
    expected = [(d, p, i, q) for d, _, p, i, q in TAP.iter_unpack(wire[1:])]
    if result.mode == 1:
        return result.taps == expected
    if result.mode == 2:
        return len(result.taps) == len(expected) and all(
            abs(actual - ref) <= limit
            for got, want in zip(result.taps, expected)
            for actual, ref, limit in zip(got, want, (0, 2000, 60, 60)))
    return not result.taps


def compare_modes(link, out, source, *, profile="p0", bitstream=None):
    prof = PROFILES[profile]
    caps = hello(link, prof)
    state, active, _, _, initial_errors = get_status(link)
    if state or active or caps & 7 != 7:
        raise RuntimeError("Comparison requires an idle TRAIN_EN=1, CAPS=7 build")
    fixtures = json.loads(CASES.read_text(encoding="utf-8"))
    cases = [("static_two_tap", 0, (0, 1))]
    doppler = "doppler_three_tap" if profile == "p0" else "doppler_four_tap_p2"
    cases.extend((doppler, offset, (0, 1, 2)) for offset in (0, 8, 16))
    fid = 0
    failed = []
    with (out / "comparison.csv").open("x", newline="", encoding="utf-8") as stream:
        writer = csv.writer(stream)
        writer.writerow(["case", "offset", "mode", "frame_id", "bits_checked", "bit_errors",
                         "ber", "flags", "sync_offset", "cg_iters", "tx_cycles", "rx_cycles",
                         "taps_ok", "rx_sha256", "passed"])
        for name, offset, modes in cases:
            fixture = fixtures[name]
            taps = [(d, hz, complex(i, q)) for d, hz, i, q in fixture["taps"]]
            train = fixture.get("train", False)
            reference = None
            for mode in modes:
                fid += 1
                directory = out / f"{name}_s{offset}_r{mode}"
                case = ChannelCase(taps, None, mode=mode, offset=offset, train=train)
                r = run_frame(link, prof, case, 0x12345678, fid, dump_dir=directory)
                show_frame(r)
                config = dict(source=source, profile=profile, case=name, offset=offset,
                              mode=mode, train=train, caps=caps, iters=case.max_iters,
                              taps=fixture["taps"], snr_db=None, code=revision(), bitstream=bitstream)
                write_run(directory, [r], config)
                rx = (directory / f"{fid}_rx.iq").read_bytes()
                if reference is None:
                    reference = rx
                taps_ok = check_taps(r, taps, prof.FS)
                # R0 is the unequalized baseline on multipath. Its BER can be nonzero.
                passed = (rx == reference and taps_ok and r.sync_offset == offset and
                          not r.flags and r.link_errors == initial_errors and
                          (mode == 0 or r.bit_errors == 0))
                writer.writerow([name, offset, mode, fid, r.bits_checked, r.bit_errors,
                                 ber(r.bit_errors, r.bits_checked), r.flags, r.sync_offset,
                                 r.cg_iters, r.tx_cycles, r.rx_cycles, taps_ok,
                                 sha256(rx).hexdigest(), passed])
                stream.flush()
                if not passed:
                    failed.append(fid)
    if failed:
        raise RuntimeError(f"Check comparison.csv for failed frames {failed}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--serial", required=True)
    parser.add_argument("--profile", choices=PROFILES, default="p0")
    parser.add_argument("--bitstream", required=True)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=False)
    with (args.out / "uart.hex").open("w", encoding="ascii") as trace, \
            SerialLink(args.serial, trace=trace) as link:
        compare_modes(link, args.out, f"UART {args.serial} 115200", profile=args.profile,
                      bitstream=args.bitstream)


if __name__ == "__main__":
    main()
