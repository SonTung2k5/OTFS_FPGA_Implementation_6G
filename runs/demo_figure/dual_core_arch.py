"""Architecture diagram: otfs_core stays INTACT; separate ofdm_core branches out beside it.
Both share the exact same host/UART/frame_ctrl interface via a waveform selector MUX.
Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.dual_core_arch
"""
from pathlib import Path
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Rectangle, Polygon

fig, ax = plt.subplots(figsize=(17.5, 9.4), facecolor="#ffffff")
ax.set_xlim(0, 17.5)
ax.set_ylim(-0.08, 9.4)
ax.axis("off")

C_DP   = ("#D5E8D4", "#82B366")   # green: processing block
C_SUB  = ("#DAE8FC", "#6C8EBF")   # blue: block with sub-blocks
C_RAM  = ("#FFF2CC", "#D6B656")   # yellow: RAM or register
C_COMB = ("#FFFFFF", "#777777")   # white: internal logic / MUX
C_PORT = ("#E1D5E7", "#9673A6")   # purple: external / host
C_NEW  = "#C0392B"                # red accent for OFDM-specific blocks

def rbox(x, y, w, h, fc, ec, lw=1.3, rad=0.08, ls="-", zorder=2):
    p = FancyBboxPatch((x, y), w, h, boxstyle=f"round,pad=0.015,rounding_size={rad}",
                       fc=fc, ec=ec, lw=lw, ls=ls, zorder=zorder)
    ax.add_patch(p)
    return p

def block(x, y, w, h, title, sub, style, new=False, fs=8.0, sfs=6.6):
    fc, ec = style
    rbox(x, y, w, h, fc, C_NEW if new else ec, lw=1.9 if new else 1.15, rad=0.07, zorder=3)
    ax.text(x + w / 2, y + h * 0.62, title, ha="center", va="center",
            fontsize=fs, weight="bold", color="#111111", zorder=4)
    ax.text(x + w / 2, y + h * 0.28, sub, ha="center", va="center",
            fontsize=sfs, color="#333333", zorder=4)

def arr(x0, y0, x1, y1, color="#222222", lw=1.2, zorder=5):
    ax.annotate("", (x1, y1), (x0, y0),
                arrowprops=dict(arrowstyle="-|>", lw=lw, color=color, shrinkA=0, shrinkB=0), zorder=zorder)

# Title
ax.text(8.75, 9.05, "Dual-Core Architecture: otfs_core (INTACT)  +  Separate Branched ofdm_core",
        ha="center", va="center", fontsize=13.5, weight="bold", color="#0F172A")
ax.text(8.75, 8.68, "Zero edits inside otfs_core — frame_ctrl selects which core runs via 1-bit waveform_sel (0 = OTFS, 1 = OFDM)",
        ha="center", va="center", fontsize=9.2, color="#475569")

# ================= LEFT: HOST + SHARED BOARD FRONT-END =================
rbox(0.25, 3.05, 1.85, 3.30, fc=C_PORT[0], ec=C_PORT[1], lw=1.4, rad=0.10)
ax.text(1.175, 5.95, "PC (Host)", ha="center", va="center", fontsize=9.8, weight="bold", color="#111")
ax.text(1.175, 4.65, "Channel Model\n(multipath,\nDoppler, AWGN)\n\nSame seed,\nsame RX I/Q\nfor both cores",
        ha="center", va="center", fontsize=7.6, color="#333", linespacing=1.4)

rbox(2.55, 3.05, 1.95, 3.30, fc="#F1F5F9", ec="#475569", lw=1.4, rad=0.10)
ax.text(3.525, 5.95, "Board Front-End", ha="center", va="center", fontsize=9.3, weight="bold", color="#0F172A")
block(2.72, 5.00, 1.61, 0.65, "uart_rx / tx", "115,200 baud", C_DP, fs=7.6, sfs=6.4)
block(2.72, 4.18, 1.61, 0.65, "packet_endpoint", "COBS + CRC32", C_SUB, fs=7.3, sfs=6.4)
block(2.72, 3.32, 1.61, 0.70, "frame_ctrl", "commands + FSM", C_SUB, fs=7.6, sfs=6.4)

arr(2.11, 5.15, 2.54, 5.15, color="#334155", lw=1.6)
arr(2.54, 4.25, 2.11, 4.25, color="#334155", lw=1.6)

# Input Splitter (branch point)
ax.add_patch(Polygon([(4.95, 5.25), (5.55, 4.95), (5.55, 4.45), (4.95, 4.15)],
                     closed=True, fc="#FEF9C3", ec="#B45309", lw=1.5, zorder=3))
ax.text(5.25, 4.70, "Branch\nMUX", ha="center", va="center", fontsize=7.1, weight="bold", color="#92400E", zorder=4)
arr(4.51, 4.70, 4.94, 4.70, color="#111111", lw=1.6)
ax.text(5.25, 3.82, "waveform_sel\n0 = OTFS\n1 = OFDM", ha="center", va="top",
        fontsize=6.9, weight="bold", color="#92400E",
        bbox=dict(fc="#FEFCE8", ec="#FACC15", lw=0.8, pad=1.8))
arr(5.25, 3.85, 5.25, 4.28, color="#B45309", lw=1.3)

# ================= TOP BRANCH: otfs_core (INTACT) =================
rbox(6.15, 4.88, 9.15, 3.45, fc="#F0FDF4", ec="#15803D", lw=2.0, rad=0.10, ls="--", zorder=1)
ax.text(6.38, 8.08, "otfs_core  (INTACT — unchanged existing module)",
        fontsize=10.2, weight="bold", va="center", color="#14532D")
rbox(13.35, 7.92, 1.75, 0.30, fc="#15803D", ec="#166534", lw=0.9, rad=0.06, zorder=3)
ax.text(14.225, 8.07, "UNCHANGED", ha="center", va="center", fontsize=6.9, weight="bold", color="#FFF", zorder=4)

# TX row inside otfs_core
block(6.40, 6.85, 1.35, 0.72, "prbs32", "random bits", C_DP)
block(8.02, 6.85, 1.45, 0.72, "qpsk_mapper", "QPSK map", C_DP)
block(9.75, 6.85, 1.45, 0.72, "otfs_tx", "row IFFT (N-pt)", C_SUB)
block(11.50, 6.85, 1.45, 0.72, "cp_insert", "adds CP", C_DP)
block(13.22, 6.85, 1.80, 0.72, "iq_quant → tx_ram", "16-bit I/Q", C_RAM)
arr(7.76, 7.21, 8.01, 7.21)
arr(9.48, 7.21, 9.74, 7.21)
arr(11.21, 7.21, 11.49, 7.21)
arr(12.96, 7.21, 13.21, 7.21)

# RX row inside otfs_core (note: cg_solver BEFORE otfs_rx)
block(6.40, 5.20, 1.35, 0.72, "rx_ram + cp_rm", "strip CP", C_RAM)
block(8.02, 5.20, 1.45, 0.72, "frame_sync + est", "find paths (R2)", C_SUB)
block(9.75, 5.20, 1.45, 0.72, "cg_solver", "time-dom eq", C_SUB)
block(11.50, 5.20, 1.45, 0.72, "otfs_rx", "row FFT (N-pt)", C_SUB)
block(13.22, 5.20, 1.80, 0.72, "demap → ber_cnt", "bit errors", C_DP)
arr(7.76, 5.56, 8.01, 5.56)
arr(9.48, 5.56, 9.74, 5.56)
arr(11.21, 5.56, 11.49, 5.56)
arr(12.96, 5.56, 13.21, 5.56)

# Shared fft_row_core pill between TX/RX
block(10.12, 6.08, 2.35, 0.56, "fft_arbiter → fft_row_core", "shared N-pt (8 / 32)  +  grid_ram", C_COMB, fs=7.0, sfs=6.1)
arr(10.47, 6.84, 10.47, 6.65, color="#475569", lw=1.0)
arr(12.22, 5.93, 12.22, 6.07, color="#475569", lw=1.0)

# ================= BOTTOM BRANCH: ofdm_core (NEW SEPARATE MODULE) =================
rbox(6.15, 0.98, 9.15, 3.45, fc="#FEF2F2", ec=C_NEW, lw=2.0, rad=0.10, ls="--", zorder=1)
ax.text(6.38, 4.18, "ofdm_core  (NEW separate module — branched beside otfs_core)",
        fontsize=10.2, weight="bold", va="center", color="#78281F")
rbox(13.15, 4.02, 1.95, 0.30, fc=C_NEW, ec="#922B21", lw=0.9, rad=0.06, zorder=3)
ax.text(14.125, 4.17, "SEPARATE MODULE", ha="center", va="center", fontsize=6.7, weight="bold", color="#FFF", zorder=4)

# TX row inside ofdm_core
block(6.40, 2.95, 1.35, 0.72, "prbs32", "random bits", C_DP)
block(8.02, 2.95, 1.45, 0.72, "qpsk_mapper", "QPSK map", C_DP)
block(9.75, 2.95, 1.45, 0.72, "ofdm_tx", "col IFFT (M-pt)", C_SUB, new=True)
block(11.50, 2.95, 1.45, 0.72, "cp_insert", "adds CP", C_DP)
block(13.22, 2.95, 1.80, 0.72, "iq_quant → tx_ram", "16-bit I/Q", C_RAM)
arr(7.76, 3.31, 8.01, 3.31)
arr(9.48, 3.31, 9.74, 3.31)
arr(11.21, 3.31, 11.49, 3.31)
arr(12.96, 3.31, 13.21, 3.31)

# RX row inside ofdm_core (note: ofdm_rx BEFORE eq_1tap!)
block(6.40, 1.30, 1.35, 0.72, "rx_ram + cp_rm", "strip CP", C_RAM)
block(8.02, 1.30, 1.45, 0.72, "frame_sync + est", "find paths (R2)", C_SUB)
block(9.75, 1.30, 1.45, 0.72, "ofdm_rx", "col FFT (M-pt)", C_SUB, new=True)
block(11.50, 1.30, 1.45, 0.72, "eq_1tap", "Y·H*/(|H|²+λ)", C_SUB, new=True)
block(13.22, 1.30, 1.80, 0.72, "demap → ber_cnt", "bit errors", C_DP)
arr(7.76, 1.66, 8.01, 1.66)
arr(9.48, 1.66, 9.74, 1.66)
arr(11.21, 1.66, 11.49, 1.66)
arr(12.96, 1.66, 13.21, 1.66)

# Shared fft_col_core pill between TX/RX
block(10.05, 2.18, 2.50, 0.56, "fft_arbiter → fft_col_core", "shared M-pt (16 / 128*)  +  grid_ram", C_COMB, new=True, fs=6.9, sfs=6.0)
arr(10.47, 2.94, 10.47, 2.75, color=C_NEW, lw=1.0)
arr(10.47, 2.03, 10.47, 2.17, color=C_NEW, lw=1.0)

# Branch wires from MUX -> both cores
ax.plot([5.56, 5.82, 5.82], [4.84, 4.84, 6.60], color="#15803D", lw=1.9, zorder=4)
arr(5.82, 6.60, 6.14, 6.60, color="#15803D", lw=1.9)
ax.plot([5.56, 5.82, 5.82], [4.56, 4.56, 2.70], color=C_NEW, lw=1.9, zorder=4)
arr(5.82, 2.70, 6.14, 2.70, color=C_NEW, lw=1.9)

# ================= RIGHT: OUTPUT MUX =================
ax.add_patch(Polygon([(15.80, 5.25), (16.40, 4.95), (16.40, 4.45), (15.80, 4.15)],
                     closed=True, fc="#FEF9C3", ec="#B45309", lw=1.5, zorder=3))
ax.text(16.10, 4.70, "Out\nMUX", ha="center", va="center", fontsize=7.1, weight="bold", color="#92400E", zorder=4)

ax.plot([15.31, 15.56, 15.56], [6.60, 6.60, 4.84], color="#15803D", lw=1.9, zorder=4)
arr(15.56, 4.84, 15.79, 4.84, color="#15803D", lw=1.9)
ax.plot([15.31, 15.56, 15.56], [2.70, 2.70, 4.56], color=C_NEW, lw=1.9, zorder=4)
arr(15.56, 4.56, 15.79, 4.56, color=C_NEW, lw=1.9)

# Outputs box
rbox(16.58, 4.05, 0.78, 1.30, fc=C_PORT[0], ec=C_PORT[1], lw=1.3, rad=0.07)
ax.text(16.97, 4.70, "TX I/Q\nBER\ncyc\nclip", ha="center", va="center", fontsize=7.4, weight="bold", color="#111")
arr(16.41, 4.70, 16.57, 4.70, color="#111111", lw=1.5)

# Footer legend + note
leg_items = [
    (C_DP, "Processing block"),
    (C_SUB, "Block with sub-blocks"),
    (C_RAM, "RAM / register"),
    (C_COMB, "Shared FFT / MUX"),
    (C_PORT, "Host / External I/O"),
    ((C_SUB[0], C_NEW), "New / OFDM-specific"),
]
lx0 = 0.65
for (fc_l, ec_l), text_l in leg_items:
    rbox(lx0, 0.25, 1.90, 0.30, fc_l, ec_l, lw=1.8 if ec_l == C_NEW else 1.1, rad=0.04)
    ax.text(lx0 + 0.95, 0.40, text_l, ha="center", va="center", fontsize=7.2, color="#111")
    lx0 += 2.15

ax.text(8.75, 0.04, "*Note: fft_row_core.v twiddle ROM is 32-pt; Large OFDM (M=128) needs a 128-pt table.",
        ha="center", va="center", fontsize=7.6, color="#64748B", style="italic")

out_path = Path("runs/demo_figure/dual_core_arch.png")
fig.savefig(out_path, dpi=150, bbox_inches="tight")
print("Saved", out_path)
