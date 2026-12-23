#!/usr/bin/env python3
"""Verilator RTL BER-vs-SNR waterfall sweep: OTFS R1 vs OFDM R1 on real-world Doppler channels.
SNRs = [0, 4, 8, 10, 12, 14] dB (QPSK waterfall region — avoids BER=0 artifacts).
Outputs runs/waveforms/suite/waterfall_ber.csv and otfs_vs_ofdm_waterfall.png.
"""
from concurrent.futures import ThreadPoolExecutor, as_completed
import csv
from pathlib import Path
import subprocess
import sys
import threading
import time
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

REPO = Path("/home/legion/OTFS_FPGA_Implementation_6G")
WAVE_DIR = REPO / "runs/waveforms"
VBUILD = WAVE_DIR / "_vbuild"
SUITE_DIR = WAVE_DIR / "suite"
TMP_DIR = WAVE_DIR / "_waterfall_tmp"
SUITE_DIR.mkdir(parents=True, exist_ok=True)
TMP_DIR.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(REPO))
sys.path.insert(0, str(WAVE_DIR))

from model.channel import apply_channel
from model.fixed import fixed_tx, quantize_taps
from run_suite_verilator import PROFILES, write_iq_hex, read_iq_hex, write_taps_hex

CHANNELS_DOPPLER = [
    ("3tap_400Hz",  "400 Hz (Car 3.5G)",  [(0, 0.0, 13926 / 16384), (1, 200.0, (4915 - 1638j) / 16384), (2, -400.0, (2949 + 1966j) / 16384)]),
    ("3tap_1000Hz", "1000 Hz (HSR 3.5G)", [(0, 0.0, 13926 / 16384), (1, 500.0, (4915 - 1638j) / 16384), (2, -1000.0, (2949 + 1966j) / 16384)]),
    ("3tap_8000Hz", "8000 Hz (HSR 28G)",  [(0, 0.0, 13926 / 16384), (1, 4000.0, (4915 - 1638j) / 16384), (2, -8000.0, (2949 + 1966j) / 16384)]),
]
CH_4TAP = (
    "4tap_1200Hz", "4-tap 1200 Hz", [
        (0, 0.0, 12288 / 16384),
        (2, 400.0, (5734 - 1638j) / 16384),
        (5, -750.0, (3277 + 2048j) / 16384),
        (9, 1200.0, (2048 - 1229j) / 16384),
    ],
)

SNRS = [0, 4, 8, 10, 12, 14]
BASE_SEED = 0x12345678
WORKERS = 16


def frames_for(cfg, snr):
    if cfg == "small":
        return 400 if snr >= 12 else 100
    return 50 if snr >= 12 else 25


def main():
    t0 = time.time()
    bins = {
        ("otfs", "small"): VBUILD / "votfs_small",
        ("otfs", "large"): VBUILD / "votfs_large",
        ("ofdm", "small"): VBUILD / "vofdm_small",
        ("ofdm", "large"): VBUILD / "vofdm_large",
    }

    max_small = max(frames_for("small", s) for s in SNRS)
    max_large = max(frames_for("large", s) for s in SNRS)
    print(f"Pre-computing TX bursts: Small={max_small} seeds, Large={max_large} seeds...", flush=True)

    otfs_tx, ofdm_tx = {}, {}

    def prep(cfg, k):
        prof = PROFILES[cfg]
        seed = BASE_SEED + k
        o_iq = fixed_tx(seed, prof)["tx_iq16"]
        tx_hex = TMP_DIR / f"ofdm_tx_{cfg}_{k}.hex"
        subprocess.run([str(bins[("ofdm", cfg)]), "+phase=0", f"+seed={seed:08x}", f"+txout={tx_hex}"],
                       capture_output=True, text=True, check=True)
        f_iq = read_iq_hex(tx_hex)
        tx_hex.unlink(missing_ok=True)
        return cfg, k, o_iq, f_iq

    with ThreadPoolExecutor(max_workers=WORKERS) as ex:
        futs = [ex.submit(prep, "small", k) for k in range(max_small)]
        futs += [ex.submit(prep, "large", k) for k in range(max_large)]
        for f in as_completed(futs):
            cfg, k, o_iq, f_iq = f.result()
            otfs_tx[(cfg, k)] = o_iq
            ofdm_tx[(cfg, k)] = f_iq
    print(f"TX cache ready in {time.time() - t0:.1f}s", flush=True)

    tap_files = {}
    points = []
    for cfg in ("small", "large"):
        prof = PROFILES[cfg]
        chs = CHANNELS_DOPPLER if cfg == "small" else CHANNELS_DOPPLER + [CH_4TAP]
        for ch_name, ch_label, taps in chs:
            tq = quantize_taps(taps, prof)
            tf = TMP_DIR / f"taps_{cfg}_{ch_name}.hex"
            write_taps_hex(tf, tq)
            tap_files[(cfg, ch_name)] = (tf, tq)
            for snr in SNRS:
                for core in ("otfs", "ofdm"):
                    points.append((cfg, ch_name, ch_label, taps, snr, core, frames_for(cfg, snr)))

    print(f"Running {len(points)} waterfall points across {WORKERS} threads...", flush=True)

    def run_pt(idx, pt):
        cfg, ch_name, ch_label, taps, snr, core, n_fr = pt
        prof = PROFILES[cfg]
        tf, tq = tap_files[(cfg, ch_name)]
        tid = threading.get_ident()
        rx_hex = TMP_DIR / f"rx_{idx}_{tid}.hex"
        sim_bin = bins[(core, cfg)]

        tot_bits = tot_err = 0
        for k in range(n_fr):
            seed = BASE_SEED + k
            noise_seed = 20000 + snr * 100 + k
            tx_iq = otfs_tx[(cfg, k)] if core == "otfs" else ofdm_tx[(cfg, k)]
            burst_c = (tx_iq[:, 0] + 1j * tx_iq[:, 1]) / 16384.0
            rx_iq, _, _ = apply_channel(burst_c, taps, snr, noise_seed, 0, prof)
            write_iq_hex(rx_hex, rx_iq)
            if core == "otfs":
                cmd = [str(sim_bin), f"+rx={rx_hex}", "+mode=1", "+train=0",
                       f"+count={len(tq)}", f"+taps={tf}", "+offset=0", "+max_iters=8", f"+seed={seed:08x}"]
                r = subprocess.run(cmd, capture_output=True, text=True, check=True)
                res_ln = [l for l in r.stdout.splitlines() if l.startswith("RES ")][0]
                kv = dict(tok.split("=") for tok in res_ln.split()[1:])
                tot_bits += int(kv["checked"])
                tot_err += int(kv["errors"])
            else:
                cmd = [str(sim_bin), "+phase=1", f"+seed={seed:08x}", f"+rx={rx_hex}",
                       "+mode=1", f"+count={len(tq)}", "+offset=0", f"+taps={tf}"]
                r = subprocess.run(cmd, capture_output=True, text=True, check=True)
                res_ln = [l for l in r.stdout.splitlines() if l.startswith("RX_DONE ")][0]
                kv = dict(tok.split("=") for tok in res_ln.split()[1:])
                tot_bits += int(kv["checked"])
                tot_err += int(kv["errors"])
        rx_hex.unlink(missing_ok=True)
        return {
            "config": cfg,
            "channel": ch_name,
            "label": ch_label,
            "snr_db": snr,
            "core": core,
            "frames": n_fr,
            "bits_checked": tot_bits,
            "bit_errors": tot_err,
            "ber": tot_err / tot_bits,
        }

    results = []
    done = 0
    with ThreadPoolExecutor(max_workers=WORKERS) as ex:
        futs = {ex.submit(run_pt, i, pt): pt for i, pt in enumerate(points)}
        for f in as_completed(futs):
            results.append(f.result())
            done += 1
            if done % 14 == 0 or done == len(points):
                print(f"  Progress: {done}/{len(points)} ({time.time() - t0:.1f}s)", flush=True)

    # Sort deterministically
    ch_order = {c[0]: i for i, c in enumerate(CHANNELS_DOPPLER + [CH_4TAP])}
    results.sort(key=lambda r: (0 if r["config"] == "small" else 1, ch_order[r["channel"]], r["snr_db"], r["core"]))

    csv_path = SUITE_DIR / "waterfall_ber.csv"
    with csv_path.open("w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=["config", "channel", "snr_db", "core", "frames", "bits_checked", "bit_errors", "ber"])
        w.writeheader()
        for r in results:
            w.writerow({k: r[k] for k in w.fieldnames})

    # Clean tmp dir
    for p in TMP_DIR.glob("*"):
        p.unlink(missing_ok=True)
    TMP_DIR.rmdir()

    # Plot 2-panel IEEE-style semilogy BER vs SNR waterfall
    fig, axes = plt.subplots(1, 2, figsize=(13.5, 5.4), sharey=True)
    colors = {
        "3tap_400Hz": "#1f77b4",
        "3tap_1000Hz": "#2ca02c",
        "3tap_8000Hz": "#d62728",
        "4tap_1200Hz": "#9467bd",
    }
    markers = {"otfs": "o", "ofdm": "s"}

    for ax, cfg, title in [
        (axes[0], "small", "Small (16×8, CP=2) — 25.6k–102.4k bits/pt"),
        (axes[1], "large", "Large (128×32, CP=16) — 204.8k–409.6k bits/pt"),
    ]:
        chs = CHANNELS_DOPPLER if cfg == "small" else CHANNELS_DOPPLER + [CH_4TAP]
        for ch_name, ch_label, _ in chs:
            for core, ls, lw in [("ofdm", "--", 1.8), ("otfs", "-", 2.2)]:
                sub = [r for r in results if r["config"] == cfg and r["channel"] == ch_name and r["core"] == core and r["bit_errors"] > 0]
                if not sub:
                    continue
                xs = [r["snr_db"] for r in sub]
                ys = [r["ber"] for r in sub]
                ax.semilogy(
                    xs, ys,
                    linestyle=ls, linewidth=lw,
                    marker=markers[core], markersize=6,
                    color=colors[ch_name],
                    label=f"{core.upper()} R1 — {ch_label}",
                )
        ax.set_title(title, fontsize=11.5, fontweight="bold")
        ax.set_xlabel("SNR (dB)", fontsize=10.5)
        ax.set_xticks(SNRS)
        ax.set_xlim(-0.4, 14.4)
        ax.set_ylim(6e-6, 0.4)
        ax.grid(True, which="major", linestyle="-", alpha=0.45)
        ax.grid(True, which="minor", linestyle=":", alpha=0.3)
        ax.legend(fontsize=8.3, loc="lower left", frameon=True, framealpha=0.92)

    axes[0].set_ylabel("Bit Error Rate (BER, log scale)", fontsize=10.5)
    fig.suptitle("Verilator RTL BER vs. SNR Waterfall: OTFS R1 vs. OFDM R1", fontsize=12.5, fontweight="bold")
    plt.tight_layout()
    plot_path = SUITE_DIR / "otfs_vs_ofdm_waterfall.png"
    fig.savefig(plot_path, dpi=180)
    plt.close(fig)

    # Print full table
    zeros = [r for r in results if r["bit_errors"] == 0]
    print(f"\nDONE in {time.time() - t0:.1f}s! Zero-error points: {len(zeros)}/{len(results)}")
    for r in results:
        if r["snr_db"] in (8, 10, 12, 14):
            print(f"  {r['config']:5s} {r['channel']:11s} {r['snr_db']:2d}dB {r['core'].upper():4s} | err={r['bit_errors']:5d}/{r['bits_checked']:6d} | BER={r['ber']:.3e}")


if __name__ == "__main__":
    main()
