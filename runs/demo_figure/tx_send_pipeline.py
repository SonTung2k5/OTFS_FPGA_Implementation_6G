"""Visual diagram: TX output path: training_gen (optional) + cp_insert -> iq_quant -> tx_ram.
Uses REAL Frame 1 data verified against runs/20261212-193805_questa/uart.hex.
Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.tx_send_pipeline
"""
from pathlib import Path
import struct
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Rectangle
from host.protocol import Op, decode
from model.fixed import fixed_tx

SEED, M, N, LCP = 0x12345678, 16, 8, 2

class _Prof:
    M, N, MN, LCP, LDATA = M, N, M * N, LCP, N * (M + LCP)

res = fixed_tx(SEED, _Prof)
grid_dt = res["grid_dt"]    # (16, 8, 2) int64 Q6.18
tx_iq16 = res["tx_iq16"]    # (144, 2) int16 Q2.14

# Cross-check all 144 complex samples (288 int16) against saved Questa bytes of Frame 1
tx_bytes = b""
for line in Path("runs/20261212-193805_questa/uart.hex").read_text().splitlines():
    if line:
        req, rsp = (decode(bytes.fromhex(h)) for h in line.split())
        if req.opcode == Op.READ_TX and req.frame_id == 1:
            tx_bytes += rsp.payload[5:]
tx_sim = np.array(struct.unpack("<288h", tx_bytes), dtype=np.int16).reshape(-1, 2)
assert np.array_equal(tx_iq16, tx_sim)

# Verify Column 0 CP copy: j=0,1 == j=16,17
col0_16 = tx_iq16[:18]
assert np.array_equal(col0_16[0:2], col0_16[16:18])

# Pick sample j=2 (row 0, col 0) for rounding callout
r0c0_i24, r0c0_q24 = int(grid_dt[0, 0, 0]), int(grid_dt[0, 0, 1])
r0c0_i16, r0c0_q16 = int(col0_16[2, 0]), int(col0_16[2, 1])

# Figure setup
fig = plt.figure(figsize=(16.5, 9.8), facecolor="#ffffff")
ax = fig.add_axes([0.01, 0.34, 0.98, 0.65])
ax.set_xlim(0, 16.5)
ax.set_ylim(0, 6.6)
ax.axis("off")

def rbox(a, x, y, w, h, fc, ec="#334155", lw=1.4, rad=0.11, zorder=2, ls="-"):
    p = FancyBboxPatch((x, y), w, h, boxstyle=f"round,pad=0.02,rounding_size={rad}",
                       fc=fc, ec=ec, lw=lw, ls=ls, zorder=zorder)
    a.add_patch(p)
    return p

def arr(a, x0, y0, x1, y1, color="#1e293b", lw=1.7, rad=0.0, zorder=5):
    a.annotate("", (x1, y1), (x0, y0),
               arrowprops=dict(arrowstyle="-|>", lw=lw, color=color, connectionstyle=f"arc3,rad={rad}"), zorder=zorder)

# Header bar
rbox(ax, 0.15, 5.88, 16.2, 0.62, fc="#e8f1fc", ec="#3b6ea5", lw=1.5, rad=0.12, zorder=1)
ax.text(0.35, 6.26, "Đầu ra TX: (training_gen) → cp_insert → iq_quant → tx_ram",
        fontsize=14.5, weight="bold", va="center", color="#0f172a")
ax.text(0.35, 6.00, "Chạy sau khi IFFT xong (T_TRAIN / T_SEND): ghép tiền tố vòng (CP), lượng tử hóa 24→16 bit và lưu vào tx_ram",
        fontsize=9.1, va="center", color="#334155")

rbox(ax, 11.45, 6.00, 1.55, 0.38, fc="#1d4ed8", ec="#1e40af", lw=1.0, rad=0.08, zorder=3)
ax.text(12.225, 6.19, "FPGA (DE2-115)", ha="center", va="center", fontsize=8.8, weight="bold", color="#fff", zorder=4)
rbox(ax, 13.15, 6.00, 1.55, 0.38, fc="#15803d", ec="#166534", lw=1.0, rad=0.08, zorder=3)
ax.text(13.925, 6.19, "TX (T_SEND)", ha="center", va="center", fontsize=8.8, weight="bold", color="#fff", zorder=4)
rbox(ax, 14.85, 6.00, 1.30, 0.38, fc="#b45309", ec="#92400e", lw=1.0, rad=0.08, zorder=3)
ax.text(15.50, 6.19, "48b → 32b", ha="center", va="center", fontsize=8.8, weight="bold", color="#fff", zorder=4)

# ---------------- BLOCK 1: grid_ram (16x8, column 0 highlighted) ----------------
gx, gy, gw, gh = 0.25, 2.35, 2.55, 3.20
rbox(ax, gx, gy, gw, gh, fc="#fffbeb", ec="#d97706", lw=1.6)
ax.text(gx + gw / 2, gy + gh - 0.24, "grid_ram (sau IFFT)", ha="center", va="center", fontsize=10.2, weight="bold", color="#92400e")
ax.text(gx + gw / 2, gy + gh - 0.46, "otfs_core.v:211", ha="center", va="center", fontsize=7.6, family="monospace", color="#78350f")

cw, ch = 0.22, 0.135
x0g = gx + (gw - 8 * cw) / 2 + 0.12
yg_top = gy + gh - 0.72
for r in range(M):
    yc = yg_top - (r + 1) * ch
    for c in range(N):
        xc = x0g + c * cw
        if c == 0 and r >= M - LCP:
            fc_c, ec_c, lw_c = "#fb923c", "#c2410c", 1.1  # CP rows (r14, r15)
        elif c == 0:
            fc_c, ec_c, lw_c = "#60a5fa", "#1d4ed8", 0.9  # data rows (r0..r13)
        else:
            fc_c, ec_c, lw_c = "#fef3c7", "#cbd5e1", 0.4
        ax.add_patch(Rectangle((xc, yc), cw, ch, fc=fc_c, ec=ec_c, lw=lw_c, zorder=3))
ax.text(x0g + 0.5 * cw, yg_top + 0.10, "c0", ha="center", va="center", fontsize=7.2, weight="bold", color="#1d4ed8")
ax.text(x0g - 0.06, yg_top - 0.5 * ch, "r0", ha="right", va="center", fontsize=6.8, color="#475569")
ax.text(x0g - 0.06, yg_top - 14.5 * ch, "r14", ha="right", va="center", fontsize=6.5, weight="bold", color="#c2410c")
ax.text(x0g - 0.06, yg_top - 15.5 * ch, "r15", ha="right", va="center", fontsize=6.5, weight="bold", color="#c2410c")
ax.text(gx + gw / 2, gy + 0.19, "Đọc theo CỘT (n = 0..7)\n1 từ = 48b Q6.18", ha="center", va="center", fontsize=7.5, color="#78350f")

# ---------------- BLOCK 2: cp_insert ----------------
cx, cy, cw_b, ch_b = 3.55, 2.35, 3.35, 3.20
rbox(ax, cx, cy, cw_b, ch_b, fc="#eff6ff", ec="#2563eb", lw=1.6)
ax.text(cx + cw_b / 2, cy + ch_b - 0.24, "cp_insert (thêm tiền tố vòng)", ha="center", va="center", fontsize=10.2, weight="bold", color="#1e3a8a")
ax.text(cx + cw_b / 2, cy + ch_b - 0.46, "rtl/tx/cp_insert.v", ha="center", va="center", fontsize=7.6, family="monospace", color="#1d4ed8")

# Visual bar showing CP copy [r14, r15] prepended to [r0 .. r15]
bx0 = cx + 0.26
by_bar = cy + 1.48
rbox(ax, bx0, by_bar, 0.78, 0.58, fc="#fed7aa", ec="#c2410c", lw=1.3, rad=0.06, zorder=3)
ax.text(bx0 + 0.39, by_bar + 0.29, "CP\nr14,r15", ha="center", va="center", fontsize=7.4, weight="bold", color="#9a3412", zorder=4)
rbox(ax, bx0 + 0.80, by_bar, 2.02, 0.58, fc="#bfdbfe", ec="#1d4ed8", lw=1.3, rad=0.06, zorder=3)
ax.text(bx0 + 1.81, by_bar + 0.29, "Dữ liệu cột n\nr0, r1, … , r14, r15", ha="center", va="center", fontsize=7.4, weight="bold", color="#1e3a8a", zorder=4)
# Highlight copy arc from end of data to front CP (above the boxes, never crossing text)
ax.annotate("", xy=(bx0 + 0.39, by_bar + 0.60), xytext=(bx0 + 2.48, by_bar + 0.60),
            arrowprops=dict(arrowstyle="-|>", color="#c2410c", lw=1.4, connectionstyle="arc3,rad=0.22"), zorder=5)
ax.text(bx0 + 1.43, by_bar + 1.00, "copy 2 hàng cuối lên đầu", ha="center", va="center", fontsize=7.3, weight="bold", color="#c2410c")

ax.text(cx + cw_b / 2, cy + 0.98, "j = 0..17  (18 mẫu / cột)", ha="center", va="center", fontsize=8.0, color="#1e3a8a", weight="bold")
ax.text(cx + cw_b / 2, cy + 0.58, "row = (j − LCP) mod M\n8 cột × 18 = 144 mẫu", ha="center", va="center", fontsize=7.8, color="#334155")
ax.text(cx + cw_b / 2, cy + 0.16, "FSM: IDLE → ADDR → SEND → DONE", ha="center", va="center", fontsize=7.0, family="monospace", color="#475569")

# Arrow grid_ram -> cp_insert
arr(ax, gx + gw + 0.02, 3.95, cx - 0.02, 3.95, color="#2563eb", lw=2.0)
ax.text((gx + gw + cx) / 2, 4.26, "g_rdata\n48b", ha="center", va="center", fontsize=7.0, family="monospace", color="#1d4ed8")

# ---------------- BLOCK 3: iq_quant (bit-slice diagram) ----------------
qx, qy, qw, qh = 7.75, 2.35, 3.65, 3.20
rbox(ax, qx, qy, qw, qh, fc="#ecfdf5", ec="#15803d", lw=1.6)
ax.text(qx + qw / 2, qy + qh - 0.24, "iq_quant (24b → 16b)", ha="center", va="center", fontsize=10.2, weight="bold", color="#14532d")
ax.text(qx + qw / 2, qy + qh - 0.46, "rtl/common/iq_quant.v", ha="center", va="center", fontsize=7.6, family="monospace", color="#166534")

# Visual 24-bit word slicing
sx0 = qx + 0.28
sy_top = qy + 1.98
# Kept [23:4]
rbox(ax, sx0, sy_top, 2.22, 0.52, fc="#bbf7d0", ec="#15803d", lw=1.3, rad=0.05, zorder=3)
ax.text(sx0 + 1.11, sy_top + 0.26, "x[23:4]  (20 bit giữ)", ha="center", va="center", fontsize=7.8, family="monospace", weight="bold", color="#14532d", zorder=4)
# Dropped [3:0]
rbox(ax, sx0 + 2.24, sy_top, 0.85, 0.52, fc="#fee2e2", ec="#dc2626", lw=1.2, rad=0.05, zorder=3)
ax.text(sx0 + 2.665, sy_top + 0.26, "x[3:0]\nbỏ", ha="center", va="center", fontsize=7.0, weight="bold", color="#991b1b", zorder=4)

# Down arrow to rounding/saturate step
arr(ax, qx + qw / 2, sy_top - 0.03, qx + qw / 2, sy_top - 0.42, color="#15803d", lw=1.6)
rbox(ax, sx0, sy_top - 0.94, 3.09, 0.50, fc="#ffffff", ec="#15803d", lw=1.2, rad=0.06, zorder=3)
ax.text(qx + qw / 2, sy_top - 0.69, "round half-to-even + bão hòa ±32767", ha="center", va="center", fontsize=7.8, weight="bold", color="#14532d", zorder=4)

# Output 16-bit box
arr(ax, qx + qw / 2, sy_top - 0.96, qx + qw / 2, sy_top - 1.32, color="#15803d", lw=1.6)
rbox(ax, sx0 + 0.35, sy_top - 1.78, 2.39, 0.44, fc="#fde68a", ec="#b45309", lw=1.3, rad=0.06, zorder=3)
ax.text(qx + qw / 2, sy_top - 1.56, "{Q[15:0], I[15:0]}  Q2.14", ha="center", va="center", fontsize=7.8, family="monospace", weight="bold", color="#92400e", zorder=4)

# Arrow cp_insert -> iq_quant
arr(ax, cx + cw_b + 0.02, 3.95, qx - 0.02, 3.95, color="#15803d", lw=2.0)
ax.text((cx + cw_b + qx) / 2, 4.26, "cp_data\n48b", ha="center", va="center", fontsize=7.0, family="monospace", color="#15803d")

# ---------------- BLOCK 4: tx_ram (showing optional training + data) ----------------
tx, ty, tw, th = 12.25, 1.30, 4.00, 4.25
rbox(ax, tx, ty, tw, th, fc="#fffbeb", ec="#d97706", lw=1.8)
ax.text(tx + tw / 2, ty + th - 0.25, "tx_ram (bộ nhớ phát TX)", ha="center", va="center", fontsize=10.5, weight="bold", color="#92400e")
ax.text(tx + tw / 2, ty + th - 0.49, "otfs_core.v:239  (1 từ = 32b {Q16,I16})", ha="center", va="center", fontsize=7.2, family="monospace", color="#78350f")

# Optional training region at front of tx_ram
rbox(ax, tx + 0.26, ty + 2.25, 3.48, 1.22, fc="#f3e8ff", ec="#7c3aed", lw=1.3, ls="--", rad=0.08, zorder=3)
ax.text(tx + tw / 2, ty + 3.16, "Tùy chọn: 4,096 mẫu training", ha="center", va="center", fontsize=8.3, weight="bold", color="#6d28d9", zorder=4)
ax.text(tx + tw / 2, ty + 2.86, "(chỉ ghi khi tx_train = 1 · Frame 1: tắt)", ha="center", va="center", fontsize=7.2, color="#6d28d9", zorder=4)
ax.text(tx + tw / 2, ty + 2.52, "addr = 0 .. 4095  (trước dữ liệu)", ha="center", va="center", fontsize=7.2, family="monospace", color="#5b21b6", zorder=4)

# Data region (144 samples = 8 blocks x 18)
rbox(ax, tx + 0.26, ty + 0.72, 3.48, 1.34, fc="#dbeafe", ec="#2563eb", lw=1.4, rad=0.08, zorder=3)
ax.text(tx + tw / 2, ty + 1.77, "144 mẫu dữ liệu (8 cột × 18)", ha="center", va="center", fontsize=8.4, weight="bold", color="#1e3a8a", zorder=4)
# Mini 8 block strips inside
for k in range(N):
    kx = tx + 0.36 + k * 0.41
    ax.add_patch(Rectangle((kx, ty + 1.15), 0.08, 0.38, fc="#fb923c", ec="#c2410c", lw=0.6, zorder=4))
    ax.add_patch(Rectangle((kx + 0.08, ty + 1.15), 0.29, 0.38, fc="#60a5fa", ec="#1d4ed8", lw=0.6, zorder=4))
ax.text(tx + tw / 2, ty + 0.92, "c0   c1   c2   c3   c4   c5   c6   c7", ha="center", va="center", fontsize=7.0, family="monospace", color="#1e3a8a", zorder=4)

ax.text(tx + tw / 2, ty + 0.32, "Đọc bởi PC (READ_TX) sau khi tx_done = 1", ha="center", va="center", fontsize=7.7, weight="bold", color="#92400e")

# Arrow iq_quant -> tx_ram data region
arr(ax, qx + qw + 0.02, 3.00, tx + 0.24, 2.65, color="#b45309", lw=2.0)
ax.text((qx + qw + tx) / 2, 3.12, "q_data\n32b", ha="center", va="center", fontsize=7.0, family="monospace", color="#b45309")

# ---------------- BLOCK 0 (BOTTOM-LEFT): training_gen (optional) ----------------
trx, try_, trw, trh = 3.55, 0.42, 7.85, 1.45
rbox(ax, trx, try_, trw, trh, fc="#faf5ff", ec="#7c3aed", lw=1.5, ls="--")
ax.text(trx + 0.22, try_ + trh - 0.26, "training_gen  (tùy chọn — T_TRAIN)", ha="left", va="center", fontsize=9.8, weight="bold", color="#6d28d9")
ax.text(trx + trw - 0.22, try_ + trh - 0.26, "rtl/tx/training_gen.v", ha="right", va="center", fontsize=7.5, family="monospace", color="#6d28d9")

# Draw mini pulse train (16 pulses at t = 0, 256, ..., 3840)
px0 = trx + 0.30
px1 = trx + 4.35
py_base = try_ + 0.36
ax.plot([px0, px1], [py_base, py_base], color="#475569", lw=1.1, zorder=3)
for p in range(16):
    xp = px0 + p * (px1 - px0) / 15.5
    ax.plot([xp, xp], [py_base, py_base + 0.56], color="#7c3aed", lw=1.8, zorder=4)
    ax.plot(xp, py_base + 0.56, "o", ms=2.8, color="#7c3aed", zorder=5)
ax.text((px0 + px1) / 2, py_base - 0.16, "t = 0, 256, 512, …, 3840   (16 xung)", ha="center", va="center", fontsize=7.2, color="#5b21b6")

ax.text(trx + 4.65, try_ + 0.62, "Xung: I = +0.5 (0x2000), Q = 0\nCòn lại: 0x0000_0000\nTổng: 4,096 mẫu iq16 (32b)",
        ha="left", va="center", fontsize=7.7, color="#4c1d95", linespacing=1.4)

# Arrow training_gen -> front of tx_ram
arr(ax, trx + trw + 0.02, try_ + 0.90, tx + 0.24, ty + 2.86, color="#7c3aed", lw=1.7)
ax.text(11.82, 2.38, "tr_data\n(tr_valid)", ha="center", va="center", fontsize=6.6, family="monospace", color="#7c3aed")

# ---------------- BOTTOM ROW: Real Frame 1 Column 0 Waveform + Rounding Card ----------------
ax_w = fig.add_axes([0.055, 0.06, 0.56, 0.235])
jj = np.arange(18)
ax_w.axvspan(-0.45, 1.45, color="#fed7aa", alpha=0.55, label="CP (j = 0, 1 = bản sao r14, r15)")
ax_w.axvspan(15.55, 17.45, color="#fde68a", alpha=0.55, label="2 hàng cuối (r14, r15)")
ax_w.plot(jj, col0_16[:, 0], "-o", ms=4.5, lw=1.6, color="#2563eb", label="I (Q2.14, int16)")
ax_w.plot(jj, col0_16[:, 1], "-s", ms=4.0, lw=1.4, color="#d97706", label="Q (Q2.14, int16)")
ax_w.set_xticks(jj)
ax_w.set_xticklabels([f"{k}" for k in jj], fontsize=7.5)
ax_w.set_xlabel("Chỉ số mẫu j trong Cột 0 của tx_ram (0..17)", fontsize=8.5)
ax_w.set_ylabel("Biên độ int16 (Q2.14)", fontsize=8.5)
ax_w.set_title("Dữ liệu thật Frame 1 — Cột 0 trong tx_ram: j = 0,1 giống hệt j = 16,17", fontsize=9.8, weight="bold", color="#0f172a")
ax_w.grid(True, ls=":", alpha=0.5)
ax_w.legend(loc="upper right", fontsize=7.4, ncol=2, frameon=True)
ax_w.tick_params(labelsize=7.6)

# Bottom-right card: Real rounding example (j=2, r0c0)
ax_c = fig.add_axes([0.65, 0.045, 0.335, 0.26])
ax_c.set_xlim(0, 10); ax_c.set_ylim(0, 10); ax_c.axis("off")
rbox(ax_c, 0.05, 0.1, 9.9, 9.8, fc="#f8fafc", ec="#94a3b8", lw=1.2, rad=0.35, zorder=1)
ax_c.text(0.45, 9.15, "Ví dụ thật: mẫu j = 2 (hàng 0, cột 0 — Frame 1)", fontsize=9.4, weight="bold", color="#0f172a")
lines = [
    ("Sau IFFT (Q6.18):", f"I = {r0c0_i24:+d}   Q = {r0c0_q24:+d}"),
    ("Chia 16 (bỏ 4 bit):", f"I/16 = {r0c0_i24/16:+.4f}   Q/16 = {r0c0_q24/16:+.4f}"),
    ("Làm tròn half-even:", f"I = {r0c0_i16:+d}   Q = {r0c0_q16:+d}  (int16)"),
    ("Trong tx_ram (hex):", f"0x{r0c0_q16 & 0xFFFF:04X}_{r0c0_i16 & 0xFFFF:04X}  ({{Q, I}})"),
    ("Kiểm chứng:", "Khớp 144/144 mẫu (288 int16) Questa"),
    ("RTL:", "training_gen.v · cp_insert.v\niq_quant.v · otfs_core.v:228–241"),
]
yp = 8.05
for k, v in lines:
    ax_c.text(0.45, yp, k, fontsize=7.8, weight="bold", va="top", color="#334155")
    ax_c.text(3.95, yp, v, fontsize=7.7, va="top", color="#0f172a")
    yp -= 1.18 if "\n" not in v else 1.55

out_path = Path("runs/demo_figure/tx_send_pipeline.png")
fig.savefig(out_path, dpi=145, bbox_inches="tight")
print("Saved", out_path, "r0c0:", (r0c0_i24, r0c0_q24), "->", (r0c0_i16, r0c0_q16))
