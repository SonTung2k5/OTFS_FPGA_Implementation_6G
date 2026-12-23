"""Visual diagram: Stage 1 (TX, FPGA) otfs_tx -> fft_arbiter -> fft_row_core on real row 0 of frame 1.
Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.tx_ifft_stage1
"""
from pathlib import Path
import struct
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Rectangle, Circle
from host.protocol import Op, decode
from model.fixed import fft_row_fixed
from model.prbs import prbs_bits

SEED, M, N = 0x12345678, 16, 8
F18 = 1 << 18

# 1. Real data: row 0 of frame 1 (seed 0x12345678)
bits = prbs_bits(SEED, 2 * M * N)
qpsk_int = lambda b: -(1 << 17) if b else (1 << 17)
row0 = np.array([(qpsk_int(int(bits[2 * i])), qpsk_int(int(bits[2 * i + 1]))) for i in range(N)], dtype=np.int64)
out, clips = fft_row_fixed(row0, True)
assert clips == 0

# Cross-check against saved Questa simulation bytes of frame 1 (samples 2 + 18*n)
tx_bytes = b""
for line in Path("runs/20261212-193805_questa/uart.hex").read_text().splitlines():
    if line:
        req, rsp = (decode(bytes.fromhex(h)) for h in line.split())
        if req.opcode == Op.READ_TX and req.frame_id == 1:
            tx_bytes += rsp.payload[5:]
v = struct.unpack("<288h", tx_bytes)
rnd16 = lambda x: (x >> 4) + ((x & 15 > 8) or (x & 15 == 8 and (x >> 4) & 1))
for n in range(N):
    assert (v[2 * (2 + 18 * n)], v[2 * (2 + 18 * n) + 1]) == (rnd16(int(out[n][0])), rnd16(int(out[n][1])))

in_f = row0 / F18
out_f = out / F18

# 2. Figure layout: top canvas for visual schematic + butterfly, bottom row for real-data plots & spec card
fig = plt.figure(figsize=(16, 10.2), facecolor="#ffffff")
ax = fig.add_axes([0.01, 0.34, 0.98, 0.65])
ax.set_xlim(0, 16)
ax.set_ylim(0, 6.8)
ax.axis("off")

def rbox(a, x, y, w, h, fc, ec="#334155", lw=1.4, rad=0.12, zorder=2):
    p = FancyBboxPatch((x, y), w, h, boxstyle=f"round,pad=0.02,rounding_size={rad}", fc=fc, ec=ec, lw=lw, zorder=zorder)
    a.add_patch(p)
    return p

def arr(a, x0, y0, x1, y1, color="#1e293b", lw=1.6, rad=0.0, zorder=5):
    a.annotate("", (x1, y1), (x0, y0),
               arrowprops=dict(arrowstyle="-|>", lw=lw, color=color, connectionstyle=f"arc3,rad={rad}"), zorder=zorder)

# Title bar
rbox(ax, 0.15, 6.08, 15.7, 0.62, fc="#e8f1fc", ec="#3b6ea5", lw=1.5, rad=0.12, zorder=1)
ax.text(0.35, 6.46, "Mục 1: otfs_tx → fft_arbiter → fft_row_core   (IFFT 8 điểm theo từng hàng)",
        fontsize=14.5, weight="bold", va="center", color="#0f172a")
# Badges on right of header
rbox(ax, 11.45, 6.20, 1.55, 0.38, fc="#1d4ed8", ec="#1e40af", lw=1.0, rad=0.08, zorder=3)
ax.text(12.225, 6.39, "FPGA (DE2-115)", ha="center", va="center", fontsize=8.8, weight="bold", color="#fff", zorder=4)
rbox(ax, 13.15, 6.20, 1.35, 0.38, fc="#15803d", ec="#166534", lw=1.0, rad=0.08, zorder=3)
ax.text(13.825, 6.39, "TX (inv = 1)", ha="center", va="center", fontsize=8.8, weight="bold", color="#fff", zorder=4)
rbox(ax, 14.65, 6.20, 1.05, 0.38, fc="#b45309", ec="#92400e", lw=1.0, rad=0.08, zorder=3)
ax.text(15.175, 6.39, "Q6.18", ha="center", va="center", fontsize=8.8, weight="bold", color="#fff", zorder=4)

ax.text(0.35, 6.21, "Ký hiệu QPSK (miền Trễ–Doppler)  →  Mẫu miền thời gian  (ghi đè tại chỗ trên grid_ram)",
        fontsize=9.2, va="center", color="#334155")

# ---------------- LEFT: 16x8 grid_ram visual matrix ----------------
gx, gy, gw, gh = 0.25, 0.95, 2.35, 4.35
rbox(ax, gx, gy, gw, gh, fc="#fffbeb", ec="#d97706", lw=1.6, rad=0.12, zorder=1)
ax.text(gx + gw / 2, gy + gh - 0.25, "grid_ram (16×8)", ha="center", va="center", fontsize=10.5, weight="bold", color="#92400e")
ax.text(gx + gw / 2, gy + gh - 0.50, "otfs_core.v:211", ha="center", va="center", fontsize=7.8, family="monospace", color="#78350f")

# Draw actual 16x8 grid cells inside
cell_w = 0.23
cell_h = 0.205
grid_x0 = gx + (gw - 8 * cell_w) / 2
grid_y_top = gy + gh - 0.78
for r in range(M):
    y_c = grid_y_top - (r + 1) * cell_h
    for c in range(N):
        x_c = grid_x0 + c * cell_w
        fc = "#fbbf24" if r == 0 else ("#fef3c7" if r % 2 == 0 else "#ffffff")
        ec = "#b45309" if r == 0 else "#cbd5e1"
        lw = 1.1 if r == 0 else 0.5
        ax.add_patch(Rectangle((x_c, y_c), cell_w, cell_h, fc=fc, ec=ec, lw=lw, zorder=3))
ax.text(grid_x0 + 4 * cell_w, grid_y_top + 0.11, "col = 0 .. 7 (N = 8)", ha="center", va="center", fontsize=7.6, color="#475569")
ax.text(grid_x0 - 0.08, grid_y_top - 0.5 * cell_h, "r0", ha="right", va="center", fontsize=7.5, weight="bold", color="#b45309")
ax.text(grid_x0 - 0.08, grid_y_top - 15.5 * cell_h, "r15", ha="right", va="center", fontsize=7.2, color="#64748b")
ax.text(gx + gw / 2, gy + 0.18, "1 từ = 48 bit {Q, I}", ha="center", va="center", fontsize=8.0, family="monospace", color="#78350f")

# ---------------- MIDDLE-LEFT: otfs_tx + fft_arbiter ----------------
# otfs_tx compact block
tx_x, tx_y, tx_w, tx_h = 3.25, 3.65, 1.95, 1.65
rbox(ax, tx_x, tx_y, tx_w, tx_h, fc="#dbeafe", ec="#2563eb", lw=1.6)
ax.text(tx_x + tx_w / 2, tx_y + tx_h - 0.28, "otfs_tx", ha="center", va="center", fontsize=11, weight="bold", color="#1e3a8a")
ax.text(tx_x + tx_w / 2, tx_y + tx_h - 0.52, "rtl/tx/otfs_tx.v", ha="center", va="center", fontsize=7.5, family="monospace", color="#1e40af")
# Tiny mini-FSM pills inside otfs_tx
for idx, st in enumerate(["ADDR", "SEND", "RECV"]):
    px = tx_x + 0.10 + idx * 0.60
    rbox(ax, px, tx_y + 0.52, 0.54, 0.34, fc="#ffffff", ec="#3b82f6", lw=0.9, rad=0.06, zorder=3)
    ax.text(px + 0.27, tx_y + 0.69, st, ha="center", va="center", fontsize=6.8, weight="bold", family="monospace", color="#1d4ed8", zorder=4)
ax.text(tx_x + tx_w / 2, tx_y + 0.22, "đọc/ghi từng hàng\n16 hàng × 8 từ", ha="center", va="center", fontsize=7.8, color="#1e3a8a")

# fft_arbiter compact MUX trapezoid/box
arb_x, arb_y, arb_w, arb_h = 3.25, 1.40, 1.95, 1.40
rbox(ax, arb_x, arb_y, arb_w, arb_h, fc="#f8fafc", ec="#475569", lw=1.5)
ax.text(arb_x + arb_w / 2, arb_y + arb_h - 0.26, "fft_arbiter", ha="center", va="center", fontsize=10.5, weight="bold", color="#0f172a")
ax.text(arb_x + arb_w / 2, arb_y + arb_h - 0.49, "fft_arbiter.v", ha="center", va="center", fontsize=7.5, family="monospace", color="#475569")
ax.text(arb_x + arb_w / 2, arb_y + 0.42, "MUX 2→1 (0 trễ)\nsel = rx_busy = 0\nchọn c0 (TX)", ha="center", va="center", fontsize=7.8, color="#334155")

# Arrows: grid_ram row 0 -> otfs_tx -> fft_arbiter -> fft_row_core
row0_y = grid_y_top - 0.5 * cell_h
arr(ax, gx + gw + 0.02, row0_y, tx_x - 0.02, row0_y, color="#2563eb", lw=2.0)
ax.text((gx + gw + tx_x) / 2, row0_y + 0.24, "g_rdata\n48b", ha="center", va="center", fontsize=7.3, family="monospace", color="#1d4ed8")

arr(ax, tx_x + tx_w / 2, tx_y - 0.02, arb_x + arb_w / 2, arb_y + arb_h + 0.02, color="#2563eb", lw=1.8)
ax.text(tx_x + tx_w / 2 + 0.08, (tx_y + arb_y + arb_h) / 2, "m_data[47:0]\ninverse=1", ha="left", va="center", fontsize=7.3, family="monospace", color="#1d4ed8")

# ---------------- RIGHT (HERO): 8-point Radix-2 DIT Butterfly Diagram (fft_row_core) ----------------
fx, fy, fw, fh = 5.75, 0.85, 10.05, 4.95
rbox(ax, fx, fy, fw, fh, fc="#f0fdf4", ec="#15803d", lw=1.8, rad=0.14, zorder=1)
ax.text(fx + 0.22, fy + fh - 0.24, "fft_row_core (N = 8, IFFT)  —  rtl/common/fft_row_core.v",
        ha="left", va="center", fontsize=11.0, weight="bold", color="#14532d")
ax.text(fx + fw - 0.22, fy + fh - 0.24, "FSM: LOAD → RD → MUL → ADD → OUT  (76 chu kỳ/hàng)",
        ha="right", va="center", fontsize=8.4, color="#166534")

# Arrow from fft_arbiter into fft_row_core
arr(ax, arb_x + arb_w + 0.02, arb_y + arb_h * 0.62, fx - 0.02, arb_y + arb_h * 0.62, color="#2563eb", lw=2.0)
ax.text((arb_x + arb_w + fx) / 2, arb_y + arb_h * 0.62 + 0.20, "f_s_data", ha="center", va="center", fontsize=6.7, family="monospace", color="#1d4ed8")

# Rail y-coordinates for n = 0..7 (top to bottom)
ys = np.linspace(fy + fh - 0.92, fy + 0.45, N)

# Column x-positions inside fft_row_core
x_in     = fx + 1.22   # input x[n]
x_br     = fx + 2.42   # after bit-reversal
x_sc     = fx + 3.25   # x 1/sqrt(2) scaling nodes
x_s0_l   = fx + 4.10   # stage 0 left
x_s0_r   = fx + 5.18   # stage 0 right (shift=1, /2)
x_s1_l   = fx + 5.88   # stage 1 left
x_s1_r   = fx + 6.96   # stage 1 right
x_s2_l   = fx + 7.66   # stage 2 left
x_s2_r   = fx + 8.74   # stage 2 right -> OUT

# Column headers
col_hdrs = [
    (x_in - 0.52, "Vào x[n]\n(QPSK)"),
    ((x_in + x_br) / 2, "LOAD\nbitrev"),
    (x_sc, "Scaling\n×1/√2"),
    ((x_s0_l + x_s0_r) / 2, "Stage 0\n(÷2)"),
    ((x_s1_l + x_s1_r) / 2, "Stage 1\n(shift=0)"),
    ((x_s2_l + x_s2_r) / 2, "Stage 2\n(shift=0)"),
    (x_s2_r + 0.62, "Ra OUT\n(thời gian)"),
]
for cx, lbl in col_hdrs:
    ax.text(cx, fy + fh - 0.56, lbl, ha="center", va="center", fontsize=8.0, weight="bold", color="#14532d")

# Vertical subtle stage bands
for x_l, x_r, fc_b in [(x_s0_l - 0.12, x_s0_r + 0.12, "#dcfce7"),
                       (x_s1_l - 0.12, x_s1_r + 0.12, "#e0f2fe"),
                       (x_s2_l - 0.12, x_s2_r + 0.12, "#fef9c3")]:
    ax.add_patch(Rectangle((x_l, ys[-1] - 0.18), x_r - x_l, ys[0] - ys[-1] + 0.36, fc=fc_b, ec="none", alpha=0.55, zorder=1))

# Input labels (real Frame 1 row 0 QPSK values) & horizontal stubs
for n in range(N):
    ax.text(x_in - 0.10, ys[n], f"x[{n}] {in_f[n,0]:+.1f}{in_f[n,1]:+.1f}j",
            ha="right", va="center", fontsize=7.0, family="monospace", color="#1e3a8a")
    ax.plot(x_in, ys[n], "o", ms=3.5, color="#2563eb", zorder=5)

# Bit-reversal permutation wires: input n -> mem[bitrev(n)]
for n in range(N):
    br = int(f"{n:03b}"[::-1], 2)
    c_line = "#94a3b8" if n == br else "#3b82f6"
    lw_line = 1.1 if n == br else 1.25
    ax.plot([x_in, x_br], [ys[n], ys[br]], color=c_line, lw=lw_line, alpha=0.85, zorder=3)

# Scaling nodes (x 1/sqrt(2) = 46341 in F16)
for n in range(N):
    ax.plot([x_br, x_s0_l], [ys[n], ys[n]], color="#475569", lw=1.1, zorder=2)
    ax.add_patch(Circle((x_sc, ys[n]), 0.11, fc="#fef08a", ec="#b45309", lw=1.0, zorder=4))
    ax.text(x_sc, ys[n], "×", ha="center", va="center", fontsize=7.5, weight="bold", color="#92400e", zorder=5)

# Helper to draw radix-2 DIT butterfly stage
def draw_stage(xl, xr, half, col_top, col_bot, twiddles=None):
    for base in range(0, N, 2 * half):
        for pos in range(half):
            a, b = base + pos, base + pos + half
            ya, yb = ys[a], ys[b]
            # Straight top and bottom
            ax.plot([xl, xr], [ya, ya], color=col_top, lw=1.15, zorder=3)
            ax.plot([xl, xr], [yb, yb], color=col_bot, lw=1.15, zorder=3)
            # Crossings
            ax.plot([xl, xr], [ya, yb], color=col_top, lw=1.05, alpha=0.85, zorder=3)
            ax.plot([xl, xr], [yb, ya], color=col_bot, lw=1.05, alpha=0.85, zorder=3)
            # Nodes
            ax.plot([xl, xr], [ya, ya], "o", ms=3.0, color="#0f172a", zorder=5)
            ax.plot([xl, xr], [yb, yb], "o", ms=3.0, color="#0f172a", zorder=5)
            # Twiddle label on bottom input leg if non-trivial
            if twiddles and pos in twiddles:
                ax.text(xl + 0.14, yb - 0.11, twiddles[pos], fontsize=6.5, family="monospace", color="#b91c1c", weight="bold", zorder=6)

# Stage 0 (half=1, W=1, shift=1)
draw_stage(x_s0_l, x_s0_r, 1, "#15803d", "#16a34a")
for n in range(N):
    ax.plot([x_s0_r, x_s1_l], [ys[n], ys[n]], color="#475569", lw=1.0, zorder=2)

# Stage 1 (half=2, pos=1 has W = +j for IFFT)
draw_stage(x_s1_l, x_s1_r, 2, "#0369a1", "#0284c7", twiddles={1: "+j"})
for n in range(N):
    ax.plot([x_s1_r, x_s2_l], [ys[n], ys[n]], color="#475569", lw=1.0, zorder=2)

# Stage 2 (half=4, pos=1..3 have W1, W2, W3)
draw_stage(x_s2_l, x_s2_r, 4, "#b45309", "#d97706", twiddles={1: "W1", 2: "+j", 3: "W3"})

# Output labels (real Frame 1 row 0 time-domain values)
for n in range(N):
    ax.plot([x_s2_r, x_s2_r + 0.14], [ys[n], ys[n]], color="#15803d", lw=1.3, zorder=3)
    ax.plot(x_s2_r, ys[n], "o", ms=3.5, color="#15803d", zorder=5)
    ax.text(x_s2_r + 0.18, ys[n], f"{out_f[n,0]:+.2f}{out_f[n,1]:+.2f}j",
            ha="left", va="center", fontsize=7.0, family="monospace", weight="bold", color="#14532d")

# Return feedback arrow: fft_row_core OUT -> back to grid_ram row 0 (in-place overwrite)
ret_y = 0.42
ax.plot([fx + fw - 0.55, fx + fw - 0.55], [fy, ret_y], color="#15803d", lw=2.0, zorder=4)
ax.plot([fx + fw - 0.55, gx + gw / 2], [ret_y, ret_y], color="#15803d", lw=2.0, zorder=4)
arr(ax, gx + gw / 2, ret_y, gx + gw / 2, gy - 0.02, color="#15803d", lw=2.0)
ax.text(8.2, ret_y + 0.14, "f_m_data[47:0] → fft_arbiter → otfs_tx (g_we=1) → ghi đè lại đúng Hàng 0 của grid_ram",
        ha="center", va="center", fontsize=8.4, weight="bold", color="#15803d",
        bbox=dict(fc="#ffffff", ec="#86efac", lw=0.9, pad=2.2))

# ---------------- BOTTOM ROW: 2 Real-Data Plots + 1 Compact Spec Card ----------------
# Plot 1: QPSK Input Constellation (Delay-Doppler domain)
ax1 = fig.add_axes([0.055, 0.065, 0.22, 0.23])
ax1.axhline(0, color="#cbd5e1", lw=1.0, zorder=1)
ax1.axvline(0, color="#cbd5e1", lw=1.0, zorder=1)
ax1.scatter(in_f[:, 0], in_f[:, 1], s=75, color="#2563eb", edgecolors="#1e3a8a", lw=1.2, zorder=3)
# Label which indices sit at each quadrant
quads = {}
for n in range(N):
    key = (round(in_f[n, 0], 1), round(in_f[n, 1], 1))
    quads.setdefault(key, []).append(str(n))
for (qx, qy), idxs in quads.items():
    dy = 0.16 if qy > 0 else -0.20
    ax1.text(qx, qy + dy, f"n={','.join(idxs)}", ha="center", va="center", fontsize=7.6, color="#1e3a8a", weight="bold")
ax1.set_xlim(-0.88, 0.88); ax1.set_ylim(-0.88, 0.88)
ax1.set_xticks([-0.5, 0, 0.5]); ax1.set_yticks([-0.5, 0, 0.5])
ax1.set_xlabel("I (Q6.18)", fontsize=8.5); ax1.set_ylabel("Q (Q6.18)", fontsize=8.5)
ax1.set_title("Đầu vào Hàng 0: 8 ký hiệu QPSK (±0.5)", fontsize=9.5, weight="bold", color="#1e3a8a")
ax1.grid(True, ls=":", alpha=0.5)
ax1.tick_params(labelsize=8)

# Plot 2: Output Time-Domain Waveform (I and Q bars)
ax2 = fig.add_axes([0.335, 0.065, 0.34, 0.23])
x_idx = np.arange(N)
w_bar = 0.36
ax2.axhline(0, color="#64748b", lw=0.9)
ax2.bar(x_idx - w_bar / 2, out_f[:, 0], width=w_bar, color="#2563eb", edgecolor="#1e3a8a", lw=0.8, label="I (thực)")
ax2.bar(x_idx + w_bar / 2, out_f[:, 1], width=w_bar, color="#f59e0b", edgecolor="#b45309", lw=0.8, label="Q (ảo)")
ax2.set_xticks(x_idx); ax2.set_xticklabels([f"n={i}" for i in range(N)], fontsize=8)
ax2.set_ylim(-1.05, 1.28)
ax2.set_ylabel("Biên độ (Q6.18)", fontsize=8.5)
ax2.set_title("Đầu ra Hàng 0 sau IFFT: 8 mẫu miền thời gian (Frame 1)", fontsize=9.5, weight="bold", color="#14532d")
ax2.legend(loc="upper right", fontsize=8, frameon=True)
ax2.grid(True, axis="y", ls=":", alpha=0.5)
ax2.tick_params(labelsize=8)

# Right card: Compact Code / Format / Verification Reference
ax3 = fig.add_axes([0.705, 0.045, 0.28, 0.26])
ax3.set_xlim(0, 10); ax3.set_ylim(0, 10); ax3.axis("off")
rbox(ax3, 0.05, 0.1, 9.9, 9.8, fc="#f8fafc", ec="#94a3b8", lw=1.2, rad=0.35, zorder=1)
ax3.text(0.45, 9.25, "Thông số mạch & Mã nguồn", fontsize=10.0, weight="bold", color="#0f172a")
specs = [
    ("Vị trí / Chiều:", "FPGA (DE2-115) · Truyền (TX)"),
    ("Cổng vào:", "g_rdata[47:0], start, inv=1"),
    ("Cổng ra:", "g_wdata[47:0], g_we, sat_pulse"),
    ("Định dạng từ:", "48b = {Q[23:0], I[23:0]} Q6.18"),
    ("Twiddle W:", "18b F16 (1/√2 = 46341)"),
    ("Chuẩn hóa:", "×1/√2 (scale) × 1/2 (st0) = 1/√8"),
    ("RTL:", "otfs_tx.v · fft_arbiter.v\nfft_row_core.v · otfs_core.v"),
    ("Dữ liệu:", "Frame 1 (Questa + fixed.py,\nkhớp 8/8 mẫu TX, 0 clip)"),
]
y_pos = 8.40
for k, val in specs:
    ax3.text(0.45, y_pos, k, fontsize=7.9, weight="bold", va="top", color="#334155")
    ax3.text(3.35, y_pos, val, fontsize=7.8, va="top", color="#0f172a")
    y_pos -= 0.93 if "\n" not in val else 1.38

out_path = Path("runs/demo_figure/tx_ifft_stage1.png")
fig.savefig(out_path, dpi=145, bbox_inches="tight")
print("Saved", out_path, "clips=", clips)
