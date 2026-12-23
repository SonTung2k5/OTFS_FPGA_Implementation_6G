#!/usr/bin/env python3
"""Detailed Doppler sweep (0..8000 Hz at 14 dB, Large 128x32, 50 frames = 409,600 bits/pt)
comparing OTFS R1 vs OFDM R1 in Verilator. Reuses 400/1000/8000 Hz from waterfall_ber.csv.
"""
from concurrent.futures import ThreadPoolExecutor, as_completed
import csv
from pathlib import Path
import subprocess
import sys
import threading
import time
import numpy as np

REPO = Path("/home/legion/OTFS_FPGA_Implementation_6G")
WAVE_DIR = REPO / "runs/waveforms"
VBUILD = WAVE_DIR / "_vbuild"
SUITE_DIR = WAVE_DIR / "suite"
TMP_DIR = WAVE_DIR / "_dopp_tmp"
TMP_DIR.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(REPO))
sys.path.insert(0, str(WAVE_DIR))

from model.channel import apply_channel
from model.fixed import fixed_tx, quantize_taps
from run_suite_verilator import PROFILES, write_iq_hex, read_iq_hex, write_taps_hex

DOPPLERS = [0, 200, 400, 700, 1000, 1500, 2000, 3000, 4000, 6000, 8000]
SNR_DB = 14
N_FRAMES = 50  # 409,600 bits/point on Large
BASE_SEED = 0x12345678
WORKERS = 16


def taps_for_fd(fd):
    return [
        (0, 0.0, 13926 / 16384),
        (1, fd / 2.0, (4915 - 1638j) / 16384),
        (2, -float(fd), (2949 + 1966j) / 16384),
    ]


def main():
    t0 = time.time()
    prof = PROFILES["large"]
    bins = {"otfs": VBUILD / "votfs_large", "ofdm": VBUILD / "vofdm_large"}

    # Reuse existing 400, 1000, 8000 Hz from waterfall_ber.csv
    wf = list(csv.DictReader((SUITE_DIR / "waterfall_ber.csv").open()))
    reused = {}
    for ch, fd in [("3tap_400Hz", 400), ("3tap_1000Hz", 1000), ("3tap_8000Hz", 8000)]:
        for r in wf:
            if r["config"] == "large" and r["channel"] == ch and int(r["snr_db"]) == SNR_DB:
                reused[(fd, r["core"])] = {
                    "fd_hz": fd, "core": r["core"], "snr_db": SNR_DB,
                    "frames": int(r["frames"]), "bits_checked": int(r["bits_checked"]),
                    "bit_errors": int(r["bit_errors"]), "ber": float(r["ber"]),
                }

    todo = [(fd, core) for fd in DOPPLERS for core in ("otfs", "ofdm") if (fd, core) not in reused]
    print(f"Reused {len(reused)} points; running {len(todo)} new Doppler points (Large, {SNR_DB} dB, {N_FRAMES} frames)...", flush=True)

    # Pre-cache TX bursts for 50 seeds
    otfs_tx, ofdm_tx = {}, {}

    def prep(k):
        seed = BASE_SEED + k
        o_iq = fixed_tx(seed, prof)["tx_iq16"]
        tx_hex = TMP_DIR / f"ofdm_tx_{k}.hex"
        subprocess.run([str(bins["ofdm"]), "+phase=0", f"+seed={seed:08x}", f"+txout={tx_hex}"],
                       capture_output=True, text=True, check=True)
        f_iq = read_iq_hex(tx_hex)
        tx_hex.unlink(missing_ok=True)
        return k, o_iq, f_iq

    with ThreadPoolExecutor(max_workers=WORKERS) as ex:
        for f in as_completed([ex.submit(prep, k) for k in range(N_FRAMES)]):
            k, o_iq, f_iq = f.result()
            otfs_tx[k], ofdm_tx[k] = o_iq, f_iq

    tap_files = {}
    for fd in DOPPLERS:
        taps = taps_for_fd(fd)
        tq = quantize_taps(taps, prof)
        tf = TMP_DIR / f"taps_{fd}.hex"
        write_taps_hex(tf, tq)
        tap_files[fd] = (tf, tq, taps)

    def run_pt(idx, fd, core):
        tf, tq, taps = tap_files[fd]
        tid = threading.get_ident()
        rx_hex = TMP_DIR / f"rx_{idx}_{tid}.hex"
        tot_bits = tot_err = 0
        for k in range(N_FRAMES):
            seed = BASE_SEED + k
            noise_seed = 20000 + SNR_DB * 100 + k
            tx_iq = otfs_tx[k] if core == "otfs" else ofdm_tx[k]
            burst_c = (tx_iq[:, 0] + 1j * tx_iq[:, 1]) / 16384.0
            rx_iq, _, _ = apply_channel(burst_c, taps, SNR_DB, noise_seed, 0, prof)
            write_iq_hex(rx_hex, rx_iq)
            if core == "otfs":
                cmd = [str(bins["otfs"]), f"+rx={rx_hex}", "+mode=1", "+train=0",
                       f"+count={len(tq)}", f"+taps={tf}", "+offset=0", "+max_iters=8", f"+seed={seed:08x}"]
                prefix = "RES "
            else:
                cmd = [str(bins["ofdm"]), "+phase=1", f"+seed={seed:08x}", f"+rx={rx_hex}",
                       "+mode=1", f"+count={len(tq)}", "+offset=0", f"+taps={tf}"]
                prefix = "RX_DONE "
            r = subprocess.run(cmd, capture_output=True, text=True, check=True)
            ln = [l for l in r.stdout.splitlines() if l.startswith(prefix)][0]
            kv = dict(tok.split("=") for tok in ln.split()[1:])
            tot_bits += int(kv["checked"])
            tot_err += int(kv["errors"])
        rx_hex.unlink(missing_ok=True)
        return {
            "fd_hz": fd, "core": core, "snr_db": SNR_DB,
            "frames": N_FRAMES, "bits_checked": tot_bits,
            "bit_errors": tot_err, "ber": tot_err / tot_bits,
        }

    results = list(reused.values())
    with ThreadPoolExecutor(max_workers=WORKERS) as ex:
        for f in as_completed([ex.submit(run_pt, i, fd, core) for i, (fd, core) in enumerate(todo)]):
            results.append(f.result())

    for p in TMP_DIR.glob("*"):
        p.unlink(missing_ok=True)
    TMP_DIR.rmdir()

    results.sort(key=lambda r: (r["fd_hz"], r["core"]))
    out_csv = SUITE_DIR / "doppler_sweep_14db.csv"
    with out_csv.open("w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=["fd_hz", "core", "snr_db", "frames", "bits_checked", "bit_errors", "ber"])
        w.writeheader()
        w.writerows(results)

    print(f"DONE in {time.time() - t0:.1f}s -> {out_csv}")
    for fd in DOPPLERS:
        o = next(r for r in results if r["fd_hz"] == fd and r["core"] == "otfs")
        f = next(r for r in results if r["fd_hz"] == fd and r["core"] == "ofdm")
        print(f"  fd={fd:4d} Hz | OFDM={f['ber']*100:6.4f}% ({f['bit_errors']:4d}) | OTFS={o['ber']*100:6.4f}% ({o['bit_errors']:2d}) | ratio={f['ber']/max(o['ber'],1e-9):5.1f}x")


if __name__ == "__main__":
    main()
