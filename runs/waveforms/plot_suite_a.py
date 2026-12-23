#!/usr/bin/env python3
"""Run Suite A (OTFS R0/R1/R2) SNR sweep on Large (128x32) and plot a clean IEEE-style 3-panel BER figure."""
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
TMP_DIR = WAVE_DIR / "_suitea_tmp"
TMP_DIR.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(REPO))
sys.path.insert(0, str(WAVE_DIR))

from model.channel import apply_channel
from model.fixed import fixed_training, fixed_tx, quantize_taps
from run_suite_verilator import PROFILES, write_iq_hex, write_taps_hex

CHANNELS = [
    ("3tap_400Hz",  "(a) 400 Hz (Car, 3.5 GHz)",   [(0, 0.0, 13926 / 16384), (1, 200.0, (4915 - 1638j) / 16384), (2, -400.0, (2949 + 1966j) / 16384)]),
    ("3tap_1000Hz", "(b) 1,000 Hz (HSR, 3.5 GHz)", [(0, 0.0, 13926 / 16384), (1, 500.0, (4915 - 1638j) / 16384), (2, -1000.0, (2949 + 1966j) / 16384)]),
    ("3tap_8000Hz", "(c) 8,000 Hz (HSR, 28 GHz)",  [(0, 0.0, 13926 / 16384), (1, 4000.0, (4915 - 1638j) / 16384), (2, -8000.0, (2949 + 1966j) / 16384)]),
]
SNRS = [0, 4, 8, 10, 12, 14, 18, 22, 26]
MODES = [0, 1, 2]
N_FRAMES = 25  # 204,800 bits/point on Large
BASE_SEED = 0x12345678
WORKERS = 16


def main():
    t0 = time.time()
    prof = PROFILES["large"]
    sim_bin = VBUILD / "votfs_large"
    train_iq = fixed_training(prof)
    tx_cache = {k: fixed_tx(BASE_SEED + k, prof)["tx_iq16"] for k in range(N_FRAMES)}

    tap_files = {}
    for ch_name, _, taps in CHANNELS:
        tq = quantize_taps(taps, prof)
        tf = TMP_DIR / f"taps_{ch_name}.hex"
        write_taps_hex(tf, tq)
        tap_files[ch_name] = (tf, tq)

    points = [(ch_name, ch_title, taps, snr, mode)
              for ch_name, ch_title, taps in CHANNELS
              for snr in SNRS for mode in MODES]

    def run_pt(idx, pt):
        ch_name, ch_title, taps, snr, mode = pt
        tf, tq = tap_files[ch_name]
        tid = threading.get_ident()
        rx_hex = TMP_DIR / f"rx_{idx}_{tid}.hex"
        train = 1 if mode == 2 else 0
        tot_bits = tot_err = rej = 0
        for k in range(N_FRAMES):
            seed = BASE_SEED + k
            noise_seed = 30000 + snr * 100 + k
            tx_iq = tx_cache[k]
            burst = np.concatenate((train_iq, tx_iq), axis=0) if train else tx_iq
            burst_c = (burst[:, 0] + 1j * burst[:, 1]) / 16384.0
            rx_iq, _, _ = apply_channel(burst_c, taps, snr, noise_seed, 0, prof)
            write_iq_hex(rx_hex, rx_iq)
            cmd = [str(sim_bin), f"+rx={rx_hex}", f"+mode={mode}", f"+train={train}",
                   f"+count={len(tq)}", "+offset=0", "+max_iters=8", f"+seed={seed:08x}"]
            if mode == 1:
                cmd.append(f"+taps={tf}")
            r = subprocess.run(cmd, capture_output=True, text=True, check=True)
            res_ln = [l for l in r.stdout.splitlines() if l.startswith("RES ")][0]
            kv = dict(tok.split("=") for tok in res_ln.split()[1:])
            if int(kv["flags"]) & 7:
                rej += 1
            else:
                tot_bits += int(kv["checked"])
                tot_err += int(kv["errors"])
        rx_hex.unlink(missing_ok=True)
        return {
            "channel": ch_name, "snr_db": snr, "mode": f"R{mode}",
            "frames": N_FRAMES, "rejected": rej,
            "bits_checked": tot_bits, "bit_errors": tot_err,
            "ber": (tot_err / tot_bits) if tot_bits > 0 else None,
        }

    results = []
    with ThreadPoolExecutor(max_workers=WORKERS) as ex:
        for f in as_completed([ex.submit(run_pt, i, pt) for i, pt in enumerate(points)]):
            results.append(f.result())

    for p in TMP_DIR.glob("*"):
        p.unlink(missing_ok=True)
    TMP_DIR.rmdir()

    ch_ord = {c[0]: i for i, c in enumerate(CHANNELS)}
    results.sort(key=lambda r: (ch_ord[r["channel"]], r["mode"], r["snr_db"]))

    csv_path = SUITE_DIR / "suite_a_curves.csv"
    with csv_path.open("w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=["channel", "snr_db", "mode", "frames", "rejected", "bits_checked", "bit_errors", "ber"])
        w.writeheader()
        for r in results:
            w.writerow({k: ("" if r[k] is None else r[k]) for k in w.fieldnames})

    # === Clean IEEE Transactions 3-panel semilogy figure ===
    plt.rcParams.update({
        "font.family": "serif",
        "font.serif": ["DejaVu Serif", "Liberation Serif", "Times New Roman"],
        "axes.linewidth": 0.9,
        "xtick.direction": "in",
        "ytick.direction": "in",
    })

    fig, axes = plt.subplots(1, 3, figsize=(12.6, 3.9), sharey=True, dpi=300)
    styles = {
        "R0": dict(color="#475569", linestyle=":",  marker="^", markersize=5.5, linewidth=1.6, label="R0 (Bypass)"),
        "R1": dict(color="#1D4ED8", linestyle="-",  marker="o", markersize=5.5, linewidth=1.9, label="R1 (Known CSI + CG)"),
        "R2": dict(color="#B91C1C", linestyle="--", marker="s", markersize=5.2, linewidth=1.7, label="R2 (Blind Est. + CG)"),
    }

    for ax, (ch_name, ch_title, _) in zip(axes, CHANNELS):
        for mode in ("R0", "R1", "R2"):
            sub = [r for r in results if r["channel"] == ch_name and r["mode"] == mode and r["ber"] is not None and r["bit_errors"] > 0]
            if not sub:
                continue
            ax.semilogy([r["snr_db"] for r in sub], [r["ber"] for r in sub], **styles[mode])
        ax.set_title(ch_title, fontsize=10.5, fontweight="bold", pad=8)
        ax.set_xlabel("SNR (dB)", fontsize=10)
        ax.set_xlim(-0.5, 26.5)
        ax.set_xticks([0, 4, 8, 12, 16, 20, 24])
        ax.set_ylim(3e-6, 0.5)
        ax.grid(True, which="major", color="#CBD5E1", linestyle="-", linewidth=0.6)
        ax.grid(True, which="minor", color="#E2E8F0", linestyle=":", linewidth=0.45)
        ax.spines["top"].set_visible(False)
        ax.spines["right"].set_visible(False)

    axes[0].set_ylabel("Bit Error Rate (BER)", fontsize=10.5)
    handles, labels = axes[0].get_legend_handles_labels()
    fig.legend(handles, labels, loc="upper center", ncol=3, frameon=False, fontsize=9.8, bbox_to_anchor=(0.5, 0.99))
    plt.tight_layout(rect=[0, 0, 1, 0.90])

    out_png = SUITE_DIR / "suite_a_academic.png"
    fig.savefig(out_png, dpi=300)
    plt.close(fig)
    print(f"DONE in {time.time() - t0:.1f}s -> {out_png}")


if __name__ == "__main__":
    main()
