"""Architecture diagram: separated ofdm_core branched from otfs_core (matching Fig 3.4 style).
Highlights reused blocks vs. the 4 OFDM-specific blocks (ofdm_tx, ofdm_rx, fft_col_core, eq_1tap).
Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.ofdm_core_arch
"""
from pathlib import Path
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Rectangle

fig, ax = plt.subplots(figsize=(17.5, 8.8), facecolor="#ffffff")
ax.set_xlim(0, 17.5)
ax.set_ylim(0, 8.8)
ax.axis("off")

# Match Fig 3.4 palette
C_DP   = ("#D5E8D4", "#82B366")   # green: processing block (reused)
C_SUB  = ("#DAE8FC", "#6C8EBF")   # blue: block with sub-blocks / changed
C_RAM  = ("#FFF2CC", "#D6B656")   # yellow: RAM or register
C_COMB = ("#FFFFFF", "#777777")   # white: internal logic
C_PORT = ("#E1D5E7", "#9673A6")   # purple: external signal
C_NEW_EC = "#C0392B"              # red border accent for changed/new OFDM blocks

def rbox(x, y, w, h, fc, ec, lw=1.3, rad=0.08, ls="-", zorder=2):
    p = FancyBboxPatch((x, y), w, h, boxstyle=f"round,pad=0.015,rounding_size={rad}",
                       fc=fc, ec=ec, lw=lw, ls=ls, zorder=zorder)
    ax.add_patch(p)
    return p

def block(x, y, w, h, title, sub, style, new=False, badge=None):
    fc, ec = style
    lw = 2.0 if new else 1.25
    edge = C_NEW_EC if new else ec
    rbox(x, y, w, h, fc, edge, lw=lw, rad=0.08, zorder=2)
    ax.text(x + w / 2, y + h * 0.61, title, ha="center", va="center",
            fontsize=8.8, weight="bold", color="#111111", zorder=3)
    ax.text(x + w / 2, y + h * 0.30, sub, ha="center", va="center",
            fontsize=7.3, color="#333333", zorder=3)
    if badge:
        bw, bh = 0.72, 0.22
        rbox(x + w - bw - 0.05, y + h - bh + 0.08, bw, bh, "#C0392B", "#922B21", lw=0.8, rad=0.05, zorder=5)
        ax.text(x + w - bw / 2 - 0.05, y + h - bh / 2 + 0.08, badge, ha="center", va="center",
                fontsize=6.2, weight="bold", color="#FFFFFF", zorder=6)

def port(x, y, w, h, text):
    ax.add_patch(Rectangle((x, y), w, h, fc=C_PORT[0], ec=C_PORT[1], lw=1.2, zorder=2))
    ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", fontsize=8.4, color="#111111", zorder=3)

def arr(x0, y0, x1, y1, color="#222222", lw=1.15, lbl=None, lx=None, ly=None):
    ax.annotate("", (x1, y1), (x0, y0),
                arrowprops=dict(arrowstyle="-|>", lw=lw, color=color, shrinkA=0, shrinkB=0), zorder=4)
    if lbl:
        ax.text(lx, ly, lbl, ha="center", va="center", fontsize=6.7, color="#111111",
                bbox=dict(fc="#FFFFFF", ec="none", pad=0.8), zorder=5)

def poly(pts, color="#222222", lw=1.15, arrow=True):
    xs, ys = zip(*pts)
    if arrow:
        ax.plot(xs[:-1], ys[:-1], color=color, lw=lw, zorder=3)
        arr(xs[-2], ys[-2], xs[-1], ys[-1], color=color, lw=lw)
    else:
        ax.plot(xs, ys, color=color, lw=lw, zorder=3)

# Outer dashed container (ofdm_core)
rbox(1.55, 0.48, 14.35, 7.62, fc="#FAFAFA", ec="#444444", lw=1.3, rad=0.05, ls="--", zorder=0)
ax.text(1.75, 7.90, "ofdm_core  (branched from otfs_core — reuses same frame_ram, UART, PRBS, QPSK, CP, sync & estimator)",
        fontsize=10.5, weight="bold", va="center", color="#111111")

# ================= EXTERNAL PORTS =================
# Left
port(0.18, 6.82, 1.12, 0.44, "seed")
port(0.18, 4.92, 1.12, 0.44, "RX I/Q")
port(0.18, 2.75, 1.12, 0.44, "true paths")
# Right
port(16.18, 6.82, 1.12, 0.44, "TX I/Q")
port(16.18, 2.95, 1.12, 0.44, "cyc, clip")
port(16.18, 2.15, 1.12, 0.44, "bit errors")

# ================= TOP ROW (TX) =================
block(1.90, 6.62, 1.75, 0.84, "prbs32", "random bits", C_DP)
block(4.15, 6.62, 1.80, 0.84, "qpsk_mapper", "QPSK mapping", C_DP)
block(8.45, 6.62, 1.70, 0.84, "cp_insert", "adds prefix", C_DP)
block(10.80, 6.62, 1.70, 0.84, "iq_quant", "to 16 bits", C_DP)
block(13.25, 6.62, 2.10, 0.84, "frame_ram", "transmit memory", C_RAM)
block(10.80, 5.42, 1.70, 0.78, "training_gen", "training signal", C_DP)

# ================= CENTRAL SHARED GRID MEMORY =================
block(6.40, 3.05, 1.65, 4.41, "frame_ram", "grid memory\nM×N × 48 bit\n(freq-time grid)", C_RAM)

# ================= MIDDLE / RIGHT (OFDM TRANSFORM — CHANGED) =================
block(8.85, 4.60, 1.80, 0.84, "ofdm_tx", "IFFT of columns\n(M subcarriers)", C_SUB, new=True, badge="CHANGED")
block(8.85, 3.45, 1.80, 0.84, "ofdm_rx", "FFT of columns\n(M subcarriers)", C_SUB, new=True, badge="CHANGED")
block(11.30, 3.45, 1.50, 1.99, "fft_arbiter", "shares the\nFFT core", C_COMB)
block(13.45, 3.55, 2.05, 1.79, "fft_col_core", "M-point FFT / IFFT\n(16 Small, 128 Large)", C_DP, new=True, badge="CHANGED")

# ================= LEFT (RX INPUT, SYNC, ESTIMATION) =================
block(1.90, 4.72, 1.75, 0.84, "frame_ram", "receive memory", C_RAM)
block(4.15, 4.72, 1.75, 0.84, "cp_remove", "removes prefix", C_DP)
block(1.90, 3.45, 1.75, 0.78, "frame_sync", "frame start", C_DP)
block(4.15, 3.45, 1.75, 0.78, "channel_estimator", "finds the paths", C_SUB)
block(4.15, 2.40, 1.75, 0.78, "frame_ram", "path memory\n(delay, Dopp, gain)", C_RAM)

# ================= BOTTOM (1-TAP EQUALIZER -> DEMAP -> BER) =================
block(6.40, 1.65, 2.15, 0.96, "eq_1tap (ZF/MMSE)", "1-tap freq equalizer\nY·H* / (|H|² + λ)", C_SUB, new=True, badge="NEW")
block(9.10, 1.72, 1.80, 0.84, "qpsk_demapper", "symbol decision", C_DP)
block(11.45, 1.72, 1.75, 0.84, "ber_counter", "error count", C_DP)
block(11.45, 0.55, 1.75, 0.70, "frame_ram", "transmitted bits\n(reference)", C_RAM)
block(13.80, 2.75, 1.70, 0.70, "perf_counters", "cycles, clipping", C_DP)

# ================= CONNECTIONS (ARROWS) =================
# Top TX
arr(1.30, 7.04, 1.90, 7.04)
arr(3.65, 7.04, 4.15, 7.04, lbl="bit\npairs", lx=3.90, ly=7.04)
arr(5.95, 7.04, 6.40, 7.04, lbl="QPSK\nsym", lx=6.17, ly=7.04)
arr(8.05, 7.04, 8.45, 7.04, lbl="time", lx=8.25, ly=7.04)
arr(10.15, 7.04, 10.80, 7.04, lbl="+ CP", lx=10.47, ly=7.04)
arr(12.50, 7.04, 13.25, 7.04, lbl="16-bit\nI/Q", lx=12.87, ly=7.04)
arr(15.35, 7.04, 16.18, 7.04)
# training_gen -> tx_ram
poly([(12.50, 5.81), (14.30, 5.81), (14.30, 6.62)])
ax.text(13.40, 5.95, "pulses", ha="center", va="center", fontsize=6.7,
        bbox=dict(fc="#FAFAFA", ec="none", pad=0.6), zorder=5)

# RX input
arr(1.30, 5.14, 1.90, 5.14)
arr(3.65, 5.14, 4.15, 5.14, lbl="RX\nI/Q", lx=3.90, ly=5.14)
arr(5.90, 5.14, 6.40, 5.14, lbl="no\nCP", lx=6.15, ly=5.14)

# sync + estimator
arr(2.77, 4.72, 2.77, 4.23, lbl="pulses", lx=2.77, ly=4.48)
arr(3.65, 3.84, 4.15, 3.84, lbl="offset", lx=3.90, ly=3.84)
poly([(3.30, 4.72), (3.30, 4.46), (5.02, 4.46), (5.02, 4.23)])
ax.text(4.20, 4.46, "pulses", ha="center", va="center", fontsize=6.7,
        bbox=dict(fc="#FAFAFA", ec="none", pad=0.6), zorder=5)
arr(5.02, 3.45, 5.02, 3.18)
arr(1.30, 2.97, 4.15, 2.97)
# path memory -> eq_1tap
poly([(5.90, 2.79), (6.15, 2.79), (6.15, 2.13), (6.40, 2.13)])
ax.text(6.14, 2.52, "H(f)", ha="center", va="center", fontsize=6.6, color="#922B21",
        bbox=dict(fc="#FAFAFA", ec="none", pad=0.5), zorder=5)

# grid_ram <-> ofdm_tx / ofdm_rx <-> fft_arbiter <-> fft_col_core
arr(8.05, 5.15, 8.85, 5.15, lbl="freq cols", lx=8.45, ly=5.15)
arr(8.85, 4.80, 8.05, 4.80, lbl="time cols", lx=8.45, ly=4.80)
arr(8.05, 4.02, 8.85, 4.02, lbl="time cols", lx=8.45, ly=4.02)
arr(8.85, 3.68, 8.05, 3.68, lbl="freq cols", lx=8.45, ly=3.68)

arr(10.65, 5.15, 11.30, 5.15)
arr(11.30, 4.80, 10.65, 4.80)
arr(10.65, 4.02, 11.30, 4.02)
arr(11.30, 3.68, 10.65, 3.68)

arr(12.80, 4.68, 13.45, 4.68, lbl="1 col", lx=13.12, ly=4.68)
arr(13.45, 4.15, 12.80, 4.15, lbl="FFT\nout", lx=13.12, ly=4.15)

# AFTER ofdm_rx: grid_ram -> eq_1tap -> qpsk_demapper -> ber_counter
arr(7.45, 3.05, 7.45, 2.61, lbl="RX freq\nY[m,n]", lx=7.45, ly=2.84)
arr(8.55, 2.13, 9.10, 2.13, lbl="eq\nsym", lx=8.82, ly=2.13)
arr(10.90, 2.13, 11.45, 2.13, lbl="RX\nbits", lx=11.17, ly=2.13)
arr(13.20, 2.13, 16.18, 2.37)

# ref bits from prbs32 -> bottom frame_ram -> ber_counter
poly([(1.90, 6.80), (1.68, 6.80), (1.68, 0.90), (11.45, 0.90)])
ax.text(6.60, 0.90, "TX bits (reference)", ha="center", va="center", fontsize=6.9,
        bbox=dict(fc="#FFFFFF", ec="none", pad=1.0), zorder=5)
arr(12.32, 1.25, 12.32, 1.72)

# perf_counters
arr(14.65, 3.55, 14.65, 3.45)
arr(15.50, 3.17, 16.18, 3.17)

# Key note comparing OTFS vs OFDM
rbox(1.90, 1.50, 4.20, 0.62, fc="#FDF2F2", ec=C_NEW_EC, lw=1.0, rad=0.07, zorder=2)
ax.text(4.00, 1.81, "Execution order vs. OTFS:\nOTFS: cg_solver → otfs_rx (row FFT)\nOFDM: ofdm_rx (col FFT) → eq_1tap",
        ha="center", va="center", fontsize=6.8, color="#78281F", linespacing=1.35, zorder=3)

# Legend row at bottom (matches Fig 3.4)
leg_items = [
    (C_DP, "Processing block (reused)", False),
    (C_SUB, "Block with sub-blocks", False),
    (C_RAM, "RAM or register (reused)", False),
    (C_COMB, "Internal logic (reused)", False),
    (C_PORT, "External signal", False),
    ((C_SUB[0], C_NEW_EC), "Changed / New for OFDM", True),
]
lx0 = 2.05
for (fc_l, ec_l), text_l, is_new in leg_items:
    rbox(lx0, 0.14, 1.98, 0.30, fc_l, ec_l, lw=1.9 if is_new else 1.1, rad=0.04, zorder=2)
    ax.text(lx0 + 0.99, 0.29, text_l, ha="center", va="center", fontsize=7.0,
            weight="bold" if is_new else "normal", color="#111111", zorder=3)
    lx0 += 2.26

ax.text(8.75, 8.48, "Separated ofdm_core Architecture — Branched from otfs_core (Fig. 3.4) for Fair OTFS vs. OFDM Comparison",
        ha="center", va="center", fontsize=12.8, weight="bold", color="#0F172A")

out_path = Path("runs/demo_figure/ofdm_core_arch.png")
fig.savefig(out_path, dpi=150, bbox_inches="tight")
print("Saved", out_path)
