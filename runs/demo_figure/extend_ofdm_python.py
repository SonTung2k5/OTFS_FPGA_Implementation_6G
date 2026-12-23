"""Extend the ORIGINAL Figure 3.4 image pixel-for-pixel (untouched on top)
with a separate Python-only OFDM baseline branch underneath it.
Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.extend_ofdm_python
"""
from pathlib import Path
import numpy as np
from PIL import Image
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Rectangle

ORIG_PATH = Path("/home/legion/.gemini/antigravity/brain/80af605b-8f07-47ad-8198-d335c1a1884f/.user_uploaded/media_1797860974997_0eceafe1.jpg")
orig = Image.open(ORIG_PATH).convert("RGB")
ow, oh = orig.size

# Canvas: upscale 2x in inches so text renders crisp and never overflows boxes
ext_h = int(oh * 0.64)
total_h = oh + ext_h

dpi = 140
scale = 2.0
fig = plt.figure(figsize=(scale * ow / dpi, scale * total_h / dpi), dpi=dpi, facecolor="#ffffff")

# Top axes: ORIGINAL image placed completely untouched
ax_top = fig.add_axes([0.0, ext_h / total_h, 1.0, oh / total_h])
ax_top.imshow(np.asarray(orig))
ax_top.axis("off")

# Bottom axes: Extension panel (normalized coordinates 0..16 x 0..4.8)
ax = fig.add_axes([0.0, 0.0, 1.0, ext_h / total_h])
ax.set_xlim(0, 16.0)
ax.set_ylim(0, 4.8)
ax.axis("off")

# Match Fig 3.4 palette
C_DP   = ("#D5E8D4", "#82B366")
C_SUB  = ("#DAE8FC", "#6C8EBF")
C_RAM  = ("#FFF2CC", "#D6B656")
C_PORT = ("#E1D5E7", "#9673A6")
C_RED  = "#B91C1C"

def rbox(x, y, w, h, fc, ec, lw=1.25, rad=0.07, ls="-", zorder=2):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle=f"round,pad=0.012,rounding_size={rad}",
                                fc=fc, ec=ec, lw=lw, ls=ls, zorder=zorder))

def blk(x, y, w, h, title, sub, style, accent=False):
    fc, ec = style
    rbox(x, y, w, h, fc, C_RED if accent else ec, lw=1.8 if accent else 1.2, rad=0.07, zorder=3)
    ax.text(x + w / 2, y + h * 0.62, title, ha="center", va="center", fontsize=8.4, weight="bold", color="#111111", zorder=4)
    ax.text(x + w / 2, y + h * 0.28, sub, ha="center", va="center", fontsize=7.0, color="#333333", zorder=4)

def arr(x0, y0, x1, y1, color="#222222", lw=1.25, ls="-", zorder=5):
    ax.annotate("", (x1, y1), (x0, y0),
                arrowprops=dict(arrowstyle="-|>", lw=lw, color=color, ls=ls, shrinkA=0, shrinkB=0), zorder=zorder)

# Thin separator & branch arrows coming down from the original figure
ax.plot([0.35, 15.65], [4.55, 4.55], color="#CBD5E1", lw=1.0, ls=":", zorder=1)
ax.text(8.0, 4.66, "Extension (no change to Figure 3.4 above)  —  same inputs routed to a separate Python-only OFDM baseline",
        ha="center", va="center", fontsize=8.4, weight="bold", color="#475569")

# Branch arrows from top (aligned roughly with left external ports & right outputs)
for bx, lbl, col in [(0.75, "same seed,\nsame taps", "#7E22CE"), (15.10, "OTFS\nbit errors", "#475569")]:
    arr(bx, 4.52, bx, 3.85, color=col, lw=1.4, ls="--")
    ax.text(bx, 4.20, lbl, ha="center", va="center", fontsize=6.6, weight="bold", color=col,
            bbox=dict(fc="#FFFFFF", ec="none", pad=0.8), zorder=6)

# Outer dashed container for Python OFDM module
rbox(1.42, 0.42, 12.75, 3.68, fc="#FDF8F8", ec=C_RED, lw=1.6, rad=0.06, ls="--", zorder=1)
ax.text(1.62, 3.88, "ofdm_baseline  (Python only — separate software module, NOT on FPGA)",
        fontsize=9.6, weight="bold", va="center", color="#7F1D1D")
rbox(12.22, 3.72, 1.72, 0.30, fc=C_RED, ec="#7F1D1D", lw=0.8, rad=0.05, zorder=3)
ax.text(13.08, 3.87, "PYTHON ONLY", ha="center", va="center", fontsize=6.7, weight="bold", color="#FFFFFF", zorder=4)

# Left external input ports (reused conceptually from Fig 3.4)
for py, txt in [(2.90, "seed"), (1.42, "RX I/Q"), (0.72, "true paths")]:
    ax.add_patch(Rectangle((0.20, py), 0.96, 0.38, fc=C_PORT[0], ec=C_PORT[1], lw=1.1, zorder=2))
    ax.text(0.68, py + 0.19, txt, ha="center", va="center", fontsize=7.6, color="#111111", zorder=3)
arr(1.16, 3.09, 1.68, 3.09)
arr(1.16, 1.61, 1.68, 1.61)
ax.plot([1.16, 6.20], [0.91, 0.91], color="#333333", lw=1.15, zorder=3)
arr(6.20, 0.91, 6.20, 1.18, color="#333333", lw=1.15)
ax.text(3.70, 0.91, "H[m,n] = Σ g_p · e^(-j2π m d_p / M)", ha="center", va="center", fontsize=6.8,
        color="#7F1D1D", bbox=dict(fc="#FDF8F8", ec="none", pad=1.0), zorder=4)

# TX Row inside ofdm_baseline (top)
ax.text(1.68, 3.57, "TX (Python)", fontsize=7.5, weight="bold", color="#475569")
blk(1.68, 2.66, 1.85, 0.80, "bits + QPSK", "same PRBS32 seed\n±0.5 ± 0.5j", C_DP)
blk(4.02, 2.66, 2.00, 0.80, "OFDM IFFT", "along columns\n(M subcarriers)", C_SUB, accent=True)
blk(6.50, 2.66, 1.80, 0.80, "add CP", "same LCP\nper column", C_DP)
blk(8.78, 2.66, 2.45, 0.80, "channel + AWGN", "model/channel.py\n(same taps & noise)", C_RAM)
blk(11.72, 2.66, 2.15, 0.80, "OFDM TX / RX I/Q", "same fs = 2 MHz\n& frame energy", C_RAM)

arr(3.54, 3.06, 4.01, 3.06)
arr(6.03, 3.06, 6.49, 3.06)
arr(8.31, 3.06, 8.77, 3.06)
arr(11.24, 3.06, 11.71, 3.06)

# Vertical connector from channel TX/RX down to RX row
ax.plot([12.79, 12.79, 1.54, 1.54], [2.65, 2.26, 2.26, 1.61], color="#64748B", lw=1.1, ls="--", zorder=2)
arr(1.54, 1.61, 1.67, 1.61, color="#64748B", lw=1.1, ls="--")

# RX Row inside ofdm_baseline (bottom)
ax.text(1.68, 2.08, "RX (Python)", fontsize=7.5, weight="bold", color="#475569")
blk(1.68, 1.20, 1.85, 0.80, "remove CP", "strip LCP\nsamples", C_DP)
blk(4.02, 1.20, 1.48, 0.80, "OFDM FFT", "along columns\n(M-point)", C_SUB, accent=True)
blk(5.96, 1.20, 2.38, 0.80, "1-tap MMSE eq", "Y·H* / (|H|² + λ)\n(freq domain)", C_SUB, accent=True)
blk(8.80, 1.20, 1.95, 0.80, "QPSK demap", "sign(I), sign(Q)\nbit decision", C_DP)
blk(11.22, 1.20, 2.65, 0.80, "BER counter", "compare vs. TX bits\n(same seed)", C_DP)

arr(3.54, 1.60, 4.01, 1.60)
arr(5.51, 1.60, 5.95, 1.60)
arr(8.35, 1.60, 8.79, 1.60)
arr(10.76, 1.60, 11.21, 1.60)

# Right comparison box (OTFS vs OFDM)
rbox(14.42, 1.20, 1.38, 2.62, fc="#EFF6FF", ec="#2563EB", lw=1.5, rad=0.07, zorder=3)
ax.text(15.11, 3.45, "Compare", ha="center", va="center", fontsize=8.8, weight="bold", color="#1E3A8A", zorder=4)
ax.text(15.11, 2.40, "OTFS\nvs.\nOFDM\n\n• BER vs.\n  Doppler\n• BER vs.\n  SNR\n• Error\n  floor",
        ha="center", va="center", fontsize=7.0, color="#1E293B", linespacing=1.32, zorder=4)
arr(13.88, 1.60, 14.41, 1.60, color="#2563EB", lw=1.6)

# Caption matching Fig 3.4 style
ax.text(8.0, 0.16, "Extended diagram: original otfs_core (Figure 3.4) untouched above; separate Python-only ofdm_baseline branched below for fair comparison.",
        ha="center", va="center", fontsize=7.8, color="#334155")

out_path = Path("runs/demo_figure/otfs_plus_python_ofdm.png")
fig.savefig(out_path, dpi=dpi, facecolor="#ffffff")
print("Saved", out_path, "size:", ow, "x", total_h)
