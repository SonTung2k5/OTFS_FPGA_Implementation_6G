#!/usr/bin/env python3
"""Generate 3 clean IEEE-style academic figures for Suite A:
1. suite_a_r2_taps.png   — (a) R2 Frame Acceptance % vs SNR, (b) R1 RX Latency vs Active Taps
2. suite_a_resources.png — DE2-115 FPGA Resource Utilization (Small vs Large, Quartus 24.1)
3. suite_a_timing.png    — Per-Frame Processing Time at 50 MHz (Small vs Large, log scale)
"""
import csv
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

SUITE_DIR = Path("/home/legion/OTFS_FPGA_Implementation_6G/runs/waveforms/suite")

plt.rcParams.update({
    "font.family": "serif",
    "font.serif": ["DejaVu Serif", "Liberation Serif", "Times New Roman"],
    "axes.linewidth": 0.9,
    "xtick.direction": "in",
    "ytick.direction": "in",
})

# ==============================================================================
# 1. R2 Lock-in (Frame Acceptance %) + Multipath Latency vs Active Taps
# ==============================================================================
curves = list(csv.DictReader((SUITE_DIR / "suite_a_curves.csv").open()))
res_rows = list(csv.DictReader((SUITE_DIR / "results.csv").open()))
res_lu = {(r["config"], r["channel"], r["mode"], r["snr_db"]): r for r in res_rows if r["core"] == "otfs"}

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12.2, 3.9), dpi=300)

ch_styles = [
    ("3tap_400Hz",  "400 Hz (Car, 3.5 GHz)",   "#1D4ED8", "-",  "o"),
    ("3tap_1000Hz", "1,000 Hz (HSR, 3.5 GHz)", "#0F766E", "--", "s"),
    ("3tap_8000Hz", "8,000 Hz (HSR, 28 GHz)",  "#B91C1C", ":",  "^"),
]
for ch_key, lbl, col, ls, mk in ch_styles:
    sub = [r for r in curves if r["channel"] == ch_key and r["mode"] == "R2"]
    xs = [int(r["snr_db"]) for r in sub]
    ys = [(int(r["frames"]) - int(r["rejected"])) / int(r["frames"]) * 100.0 for r in sub]
    ax1.plot(xs, ys, color=col, linestyle=ls, marker=mk, markersize=5.5, linewidth=1.8, label=lbl)

ax1.set_title("(a) R2 Frame Acceptance Rate vs. SNR (Large 128×32)", fontsize=10.5, fontweight="bold", pad=8)
ax1.set_xlabel("SNR (dB)", fontsize=10)
ax1.set_ylabel("Accepted Frames (%)", fontsize=10)
ax1.set_xlim(-0.5, 26.5)
ax1.set_xticks([0, 4, 8, 12, 16, 20, 24])
ax1.set_ylim(-5, 108)
ax1.set_yticks([0, 25, 50, 75, 100])
ax1.grid(True, color="#CBD5E1", linestyle="-", linewidth=0.55)
ax1.spines["top"].set_visible(False)
ax1.spines["right"].set_visible(False)
ax1.legend(loc="lower right", frameon=True, framealpha=0.95, edgecolor="#CBD5E1", fontsize=8.8)

# Panel (b): R1 RX Latency vs Active Taps (1, 2, 3 taps)
tap_chs = [("1tap_ideal", "1 tap\n(Ideal)"), ("2tap_static", "2 taps\n(Static)"), ("3tap_1000Hz", "3 taps\n(Doppler)")]
sm_ms = [float(res_lu[("small", c, "R1", "inf")]["avg_rx_cyc"]) / 50_000.0 for c, _ in tap_chs]
lg_ms = [float(res_lu[("large", c, "R1", "inf")]["avg_rx_cyc"]) / 50_000.0 for c, _ in tap_chs]

x = np.arange(len(tap_chs))
w = 0.34
b1 = ax2.bar(x - w / 2, sm_ms, width=w, color="#1D4ED8", edgecolor="#1E3A8A", lw=0.8, label="Small (16×8)")
b2 = ax2.bar(x + w / 2, lg_ms, width=w, color="#B91C1C", edgecolor="#7F1D1D", lw=0.8, label="Large (128×32)")

ax2.set_yscale("log")
ax2.set_ylim(0.03, 18)
ax2.set_xticks(x)
ax2.set_xticklabels([lbl for _, lbl in tap_chs], fontsize=9.5)
ax2.set_ylabel("R1 RX Latency at 50 MHz (ms, log scale)", fontsize=10)
ax2.set_title("(b) Equalizer Latency vs. Active Multipath Taps", fontsize=10.5, fontweight="bold", pad=8)
ax2.grid(True, axis="y", which="major", color="#CBD5E1", linestyle="-", linewidth=0.55)
ax2.grid(True, axis="y", which="minor", color="#E2E8F0", linestyle=":", linewidth=0.45)
ax2.spines["top"].set_visible(False)
ax2.spines["right"].set_visible(False)
ax2.legend(loc="upper left", frameon=True, framealpha=0.95, edgecolor="#CBD5E1", fontsize=8.8)

for bars in (b1, b2):
    for bar in bars:
        v = bar.get_height()
        lbl = f"{v*1000:.0f} µs" if v < 1.0 else f"{v:.2f} ms"
        ax2.text(bar.get_x() + bar.get_width() / 2, v * 1.15, lbl, ha="center", va="bottom", fontsize=8.6, fontweight="bold")

plt.tight_layout()
fig.savefig(SUITE_DIR / "suite_a_r2_taps.png", dpi=300)
plt.close(fig)

# ==============================================================================
# 2. DE2-115 FPGA Resource Utilization (Quartus 24.1, 50 MHz) — for Slide 47 upgrade
# ==============================================================================
fig, ax = plt.subplots(figsize=(6.4, 4.1), dpi=300)
cats = ["Logic Elements\n(114,480)", "Memory Bits\n(3.98 Mbit)", "9×9 Multipliers\n(532)"]
sm_pct = [12.2, 8.4, 23.3]
lg_pct = [16.4, 39.7, 23.3]
x = np.arange(len(cats))
w = 0.34

b1 = ax.bar(x - w / 2, sm_pct, width=w, color="#1D4ED8", edgecolor="#1E3A8A", lw=0.8, label="Small (16×8) — Fmax 53.6 MHz")
b2 = ax.bar(x + w / 2, lg_pct, width=w, color="#B91C1C", edgecolor="#7F1D1D", lw=0.8, label="Large (128×32) — Fmax 50.7 MHz")

ax.set_ylim(0, 52)
ax.set_xticks(x)
ax.set_xticklabels(cats, fontsize=9.5)
ax.set_ylabel("DE2-115 Utilization (%)", fontsize=10)
ax.set_title("FPGA Resource Scaling (32× Grid Size)", fontsize=10.8, fontweight="bold", pad=10)
ax.grid(True, axis="y", color="#CBD5E1", linestyle="-", linewidth=0.55)
ax.spines["top"].set_visible(False)
ax.spines["right"].set_visible(False)
ax.legend(loc="upper left", frameon=True, framealpha=0.95, edgecolor="#CBD5E1", fontsize=8.8)

for bars in (b1, b2):
    for bar in bars:
        v = bar.get_height()
        ax.text(bar.get_x() + bar.get_width() / 2, v + 1.0, f"{v:.1f}%", ha="center", va="bottom", fontsize=9.0, fontweight="bold")

plt.tight_layout()
fig.savefig(SUITE_DIR / "suite_a_resources.png", dpi=300)
plt.close(fig)

# ==============================================================================
# 3. Per-Frame Processing Time at 50 MHz (Small vs Large) — for Slide 48 upgrade
# ==============================================================================
fig, ax = plt.subplots(figsize=(6.4, 4.1), dpi=300)
ops = ["TX\n(no train)", "TX\n(+train)", "RX\nR0", "RX\nR1", "RX\nR2"]
sm_t = [0.0353, 0.117, 0.0372, 0.268, 0.301]
lg_t = [1.37, 1.45, 1.43, 8.25, 8.29]
x = np.arange(len(ops))
w = 0.35

b1 = ax.bar(x - w / 2, sm_t, width=w, color="#1D4ED8", edgecolor="#1E3A8A", lw=0.8, label="Small (16×8)")
b2 = ax.bar(x + w / 2, lg_t, width=w, color="#B91C1C", edgecolor="#7F1D1D", lw=0.8, label="Large (128×32)")

ax.set_yscale("log")
ax.set_ylim(0.02, 22)
ax.set_xticks(x)
ax.set_xticklabels(ops, fontsize=9.2)
ax.set_ylabel("Processing Time at 50 MHz (ms, log scale)", fontsize=10)
ax.set_title("Per-Frame FPGA Latency by Operation", fontsize=10.8, fontweight="bold", pad=10)
ax.grid(True, axis="y", which="major", color="#CBD5E1", linestyle="-", linewidth=0.55)
ax.grid(True, axis="y", which="minor", color="#E2E8F0", linestyle=":", linewidth=0.45)
ax.spines["top"].set_visible(False)
ax.spines["right"].set_visible(False)
ax.legend(loc="upper left", frameon=True, framealpha=0.95, edgecolor="#CBD5E1", fontsize=8.8)

for bars in (b1, b2):
    for bar in bars:
        v = bar.get_height()
        lbl = f"{v*1000:.0f} µs" if v < 1.0 else f"{v:.2f} ms"
        ax.text(bar.get_x() + bar.get_width() / 2, v * 1.15, lbl, ha="center", va="bottom", fontsize=7.8, fontweight="bold")

plt.tight_layout()
fig.savefig(SUITE_DIR / "suite_a_timing.png", dpi=300)
plt.close(fig)

print("Generated all 3 IEEE charts cleanly.")
