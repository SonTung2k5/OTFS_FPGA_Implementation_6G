"""Visual diagram: From prbs32 output bits -> qpsk_mapper -> grid_ram (T_FILL, TX, FPGA) on real Frame 1 data.
Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.tx_bits_to_grid
"""
from pathlib import Path
import struct
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Rectangle, Polygon
from host.protocol import Op, decode
from model.fixed import fixed_tx
from model.prbs import prbs_bits

SEED, M, N = 0x12345678, 16, 8
MN = M * N

# 1. Real Frame 1 bits & QPSK grid
bits = prbs_bits(SEED, 2 * MN)  # bits[2*idx] = bI, bits[2*idx+1] = bQ
bI = bits[0::2].astype(int)
bQ = bits[1::2].astype(int)

# Cross-check against saved Questa simulation TX burst of frame 1
class _Prof:
    M, N, MN, LCP, LDATA = 16, 8, 128, 2, 8 * (16 + 2)
tx_ref = fixed_tx(SEED, _Prof)["tx_iq16"].reshape(-1)
tx_bytes = b""
for line in Path("runs/20261212-193805_questa/uart.hex").read_text().splitlines():
    if line:
        req, rsp = (decode(bytes.fromhex(h)) for h in line.split())
        if req.opcode == Op.READ_TX and req.frame_id == 1:
            tx_bytes += rsp.payload[5:]
tx_sim = np.array(struct.unpack("<288h", tx_bytes), dtype=np.int16)
assert np.array_equal(tx_ref, tx_sim)

# Color palette by {bQ, bI}
QUAD_STYLE = {
    (0, 0): ("#dbeafe", "#2563eb", "00", "+0.5,+0.5"),  # I=+0.5, Q=+0.5
    (0, 1): ("#dcfce7", "#15803d", "01", "-0.5,+0.5"),  # I=-0.5, Q=+0.5
    (1, 0): ("#ffedd5", "#c2410c", "10", "+0.5,-0.5"),  # I=+0.5, Q=-0.5
    (1, 1): ("#fee2e2", "#dc2626", "11", "-0.5,-0.5"),  # I=-0.5, Q=-0.5
}

# 2. Canvas setup
fig = plt.figure(figsize=(16, 10.2), facecolor="#ffffff")
ax = fig.add_axes([0.01, 0.34, 0.98, 0.65])
ax.set_xlim(0, 16)
ax.set_ylim(0, 6.8)
ax.axis("off")

def rbox(a, x, y, w, h, fc, ec="#334155", lw=1.4, rad=0.10, zorder=2):
    p = FancyBboxPatch((x, y), w, h, boxstyle=f"round,pad=0.02,rounding_size={rad}", fc=fc, ec=ec, lw=lw, zorder=zorder)
    a.add_patch(p)
    return p

def arr(a, x0, y0, x1, y1, color="#1e293b", lw=1.6, rad=0.0, zorder=5):
    a.annotate("", (x1, y1), (x0, y0),
               arrowprops=dict(arrowstyle="-|>", lw=lw, color=color, connectionstyle=f"arc3,rad={rad}"), zorder=zorder)

# Header bar
rbox(ax, 0.15, 6.08, 15.7, 0.62, fc="#e8f1fc", ec="#3b6ea5", lw=1.5, rad=0.12, zorder=1)
ax.text(0.35, 6.46, "Từ bit PRBS32 → qpsk_mapper → grid_ram   (Pha T_FILL: nạp 128 ký hiệu QPSK)",
        fontsize=14.3, weight="bold", va="center", color="#0f172a")
ax.text(0.35, 6.21, "Mỗi chu kỳ: 2 bit {bQ, bI} → 1 ký hiệu QPSK 48 bit {Q, I} (Q6.18) → ghi lần lượt 128 ô grid_ram theo hàng",
        fontsize=9.1, va="center", color="#334155")

rbox(ax, 11.20, 6.20, 1.55, 0.38, fc="#1d4ed8", ec="#1e40af", lw=1.0, rad=0.08, zorder=3)
ax.text(11.975, 6.39, "FPGA (DE2-115)", ha="center", va="center", fontsize=8.8, weight="bold", color="#fff", zorder=4)
rbox(ax, 12.90, 6.20, 1.30, 0.38, fc="#15803d", ec="#166534", lw=1.0, rad=0.08, zorder=3)
ax.text(13.55, 6.39, "TX (T_FILL)", ha="center", va="center", fontsize=8.8, weight="bold", color="#fff", zorder=4)
rbox(ax, 14.35, 6.20, 1.35, 0.38, fc="#b45309", ec="#92400e", lw=1.0, rad=0.08, zorder=3)
ax.text(15.025, 6.39, "2b → 48b", ha="center", va="center", fontsize=8.8, weight="bold", color="#fff", zorder=4)

# ---------------- LEFT: prbs32 bitpair stream + ref_bit_ram ----------------
px, py, pw, ph = 0.25, 2.35, 2.65, 3.45
rbox(ax, px, py, pw, ph, fc="#ecfdf5", ec="#15803d", lw=1.6, rad=0.12)
ax.text(px + pw / 2, py + ph - 0.25, "Đầu ra prbs32", ha="center", va="center", fontsize=10.8, weight="bold", color="#14532d")
ax.text(px + pw / 2, py + ph - 0.49, "rtl/tx/prbs32.v", ha="center", va="center", fontsize=7.6, family="monospace", color="#166534")
ax.text(px + pw / 2, py + ph - 0.74, "8 cặp bit đầu (Hàng 0):", ha="center", va="center", fontsize=8.0, color="#334155")

# Draw 8 colored bitpair pills (idx = 0..7)
for k in range(8):
    col_p = k % 2
    row_p = k // 2
    bx = px + 0.16 + col_p * 1.20
    by = py + ph - 1.32 - row_p * 0.56
    fc_q, ec_q, code_q, _ = QUAD_STYLE[(bQ[k], bI[k])]
    rbox(ax, bx, by, 1.12, 0.44, fc=fc_q, ec=ec_q, lw=1.1, rad=0.07, zorder=3)
    ax.text(bx + 0.56, by + 0.22, f"#{k}: {code_q}", ha="center", va="center",
            fontsize=8.2, family="monospace", weight="bold", color=ec_q, zorder=4)

ax.text(px + pw / 2, py + 0.20, "m_data[1:0] = {bQ, bI}", ha="center", va="center", fontsize=7.9, family="monospace", color="#14532d")

# ref_bit_ram below prbs32
rx, ry, rw, rh = 0.25, 0.55, 2.65, 1.15
rbox(ax, rx, ry, rw, rh, fc="#fffbeb", ec="#d97706", lw=1.5, rad=0.12)
ax.text(rx + rw / 2, ry + rh - 0.26, "ref_bit_ram (128×2b)", ha="center", va="center", fontsize=9.8, weight="bold", color="#92400e")
ax.text(rx + rw / 2, ry + rh - 0.50, "otfs_core.v:117", ha="center", va="center", fontsize=7.5, family="monospace", color="#78350f")
ax.text(rx + rw / 2, ry + 0.26, "Lưu bản sao 128 cặp bit\ncho ber_counter đối chiếu ở RX", ha="center", va="center", fontsize=7.7, color="#78350f")

arr(ax, px + pw / 2, py - 0.02, rx + rw / 2, ry + rh + 0.02, color="#b45309", lw=1.7)
ax.text(px + pw / 2 + 0.10, (py + ry + rh) / 2, "prbs_data[1:0]\nprbs_index[6:0]", ha="left", va="center", fontsize=7.1, family="monospace", color="#b45309")

# ---------------- CENTER: Hardware schematic of qpsk_mapper ----------------
mx, my, mw, mh = 3.65, 0.55, 5.45, 5.25
rbox(ax, mx, my, mw, mh, fc="#eff6ff", ec="#2563eb", lw=1.8, rad=0.14, zorder=1)
ax.text(mx + 0.22, my + mh - 0.26, "qpsk_mapper  —  rtl/tx/qpsk_mapper.v", ha="left", va="center", fontsize=11.0, weight="bold", color="#1e3a8a")
ax.text(mx + mw - 0.22, my + mh - 0.26, "trễ 1 chu kỳ (D-FF)", ha="right", va="center", fontsize=8.4, color="#1d4ed8")

# Arrow from prbs32 into qpsk_mapper
arr(ax, px + pw + 0.02, 4.10, mx - 0.02, 4.10, color="#2563eb", lw=2.0)
ax.text((px + pw + mx) / 2, 4.42, "s_data[1:0]\ns_index[6:0]", ha="center", va="center", fontsize=7.0, family="monospace", color="#1d4ed8")

# Helper to draw a 2:1 MUX trapezoid + D-FF
def draw_mux_dff(x_mux, y_mid, sel_lbl, out_lbl, color_wire):
    # Constants feeding MUX
    ax.text(x_mux - 0.15, y_mid + 0.30, "0: 24'h020000 (+0.5)", ha="right", va="center", fontsize=7.2, family="monospace", color="#15803d")
    ax.text(x_mux - 0.15, y_mid - 0.30, "1: 24'hFE0000 (-0.5)", ha="right", va="center", fontsize=7.2, family="monospace", color="#dc2626")
    ax.plot([x_mux - 0.12, x_mux], [y_mid + 0.30, y_mid + 0.30], color="#15803d", lw=1.2, zorder=3)
    ax.plot([x_mux - 0.12, x_mux], [y_mid - 0.30, y_mid - 0.30], color="#dc2626", lw=1.2, zorder=3)
    # MUX trapezoid
    pts = [(x_mux, y_mid + 0.48), (x_mux + 0.62, y_mid + 0.28),
           (x_mux + 0.62, y_mid - 0.28), (x_mux, y_mid - 0.48)]
    ax.add_patch(Polygon(pts, closed=True, fc="#ffffff", ec=color_wire, lw=1.4, zorder=3))
    ax.text(x_mux + 0.31, y_mid, "MUX\n2:1", ha="center", va="center", fontsize=7.4, weight="bold", color=color_wire, zorder=4)
    # Select line from bottom
    arr(ax, x_mux + 0.31, y_mid - 0.80, x_mux + 0.31, y_mid - 0.39, color=color_wire, lw=1.3)
    ax.text(x_mux + 0.31, y_mid - 0.90, sel_lbl, ha="center", va="top", fontsize=7.3, family="monospace", weight="bold", color=color_wire)
    # Wire MUX -> D-FF
    x_ff = x_mux + 1.05
    arr(ax, x_mux + 0.63, y_mid, x_ff - 0.02, y_mid, color=color_wire, lw=1.4)
    # D-FF box
    rbox(ax, x_ff, y_mid - 0.36, 0.72, 0.72, fc="#dbeafe", ec=color_wire, lw=1.4, rad=0.06, zorder=3)
    ax.text(x_ff + 0.36, y_mid + 0.08, "D-FF", ha="center", va="center", fontsize=8.0, weight="bold", color="#1e3a8a", zorder=4)
    ax.text(x_ff + 0.36, y_mid - 0.18, "24b", ha="center", va="center", fontsize=7.1, family="monospace", color="#334155", zorder=4)
    # Clock triangle
    ax.plot([x_ff + 0.24, x_ff + 0.36, x_ff + 0.48], [y_mid - 0.36, y_mid - 0.24, y_mid - 0.36], color="#334155", lw=1.0, zorder=4)
    # Out wire
    ax.plot([x_ff + 0.74, mx + mw - 0.12], [y_mid, y_mid], color=color_wire, lw=1.5, zorder=3)
    ax.text(x_ff + 0.82, y_mid + 0.18, out_lbl, ha="left", va="center", fontsize=7.2, family="monospace", weight="bold", color=color_wire)

# Top lane: bQ -> Q[23:0]
draw_mux_dff(mx + 1.85, 4.78, "s_data[1] (bQ)", "m_data[47:24] (Q)", "#7c3aed")
# Middle lane: bI -> I[23:0]
draw_mux_dff(mx + 1.85, 3.00, "s_data[0] (bI)", "m_data[23:0] (I)", "#1d4ed8")

# Bottom lane: s_index[6:0] -> D-FF -> m_index[6:0]
y_idx = 1.18
ax.text(mx + 1.70, y_idx, "s_index[6:0]", ha="right", va="center", fontsize=7.6, family="monospace", color="#475569")
arr(ax, mx + 1.75, y_idx, mx + 2.88, y_idx, color="#475569", lw=1.4)
rbox(ax, mx + 2.90, y_idx - 0.30, 0.72, 0.60, fc="#f1f5f9", ec="#475569", lw=1.3, rad=0.06, zorder=3)
ax.text(mx + 3.26, y_idx + 0.06, "D-FF", ha="center", va="center", fontsize=7.8, weight="bold", color="#334155", zorder=4)
ax.text(mx + 3.26, y_idx - 0.16, "7b", ha="center", va="center", fontsize=7.0, family="monospace", color="#475569", zorder=4)
ax.plot([mx + 3.64, mx + mw - 0.12], [y_idx, y_idx], color="#475569", lw=1.5, zorder=3)
ax.text(mx + 3.72, y_idx + 0.18, "m_index[6:0]", ha="left", va="center", fontsize=7.2, family="monospace", weight="bold", color="#334155")

# ---------------- RIGHT (HERO): Full 16x8 grid_ram colored by REAL Frame 1 QPSK ----------------
gx, gy, gw, gh = 9.85, 0.55, 5.95, 5.25
rbox(ax, gx, gy, gw, gh, fc="#fffbeb", ec="#d97706", lw=1.8, rad=0.14, zorder=1)
ax.text(gx + 0.22, gy + gh - 0.26, "grid_ram (16×8 = 128 từ × 48 bit)", ha="left", va="center", fontsize=10.8, weight="bold", color="#92400e")
ax.text(gx + gw - 0.22, gy + gh - 0.26, "otfs_core.v:211", ha="right", va="center", fontsize=7.8, family="monospace", color="#78350f")

# Arrows qpsk_mapper -> grid_ram
arr(ax, mx + mw + 0.02, 3.89, gx - 0.02, 3.89, color="#1d4ed8", lw=2.0)
ax.text((mx + mw + gx) / 2, 4.22, "a_wdata\n{Q,I} 48b", ha="center", va="center", fontsize=6.9, family="monospace", color="#1d4ed8")
arr(ax, mx + mw + 0.02, 1.18, gx - 0.02, 1.18, color="#475569", lw=1.7)
ax.text((mx + mw + gx) / 2, 1.50, "a_addr\n0..127", ha="center", va="center", fontsize=6.9, family="monospace", color="#334155")

# Draw 16x8 matrix with actual Frame 1 {bQ, bI} colors & labels
cw = 0.62
ch = 0.255
x_g0 = gx + 0.62
y_gtop = gy + gh - 0.72

for c in range(N):
    ax.text(x_g0 + (c + 0.5) * cw, y_gtop + 0.14, f"c{c}", ha="center", va="center", fontsize=7.5, weight="bold", color="#78350f")

for r in range(M):
    yc = y_gtop - (r + 1) * ch
    if r in (0, 1, 7, 15):
        ax.text(x_g0 - 0.08, yc + ch / 2, f"r{r}", ha="right", va="center", fontsize=7.4, weight="bold" if r == 0 else "normal",
                color="#b45309" if r == 0 else "#64748b")
    for c in range(N):
        idx = r * N + c
        fc_q, ec_q, code_q, _ = QUAD_STYLE[(bQ[idx], bI[idx])]
        xc = x_g0 + c * cw
        ax.add_patch(Rectangle((xc, yc), cw, ch, fc=fc_q, ec=ec_q, lw=0.65, zorder=3))
        ax.text(xc + cw / 2, yc + ch / 2, code_q, ha="center", va="center",
                fontsize=6.5, family="monospace", weight="bold", color=ec_q, zorder=4)

# Highlight Row 0 border
ax.add_patch(Rectangle((x_g0, y_gtop - ch), N * cw, ch, fc="none", ec="#0f172a", lw=1.8, zorder=5))
ax.text(gx + gw / 2, gy + 0.22, "Ghi theo hàng: addr = row×8 + col (0→7 hàng 0, …, 127 → fill_done)",
        ha="center", va="center", fontsize=8.0, weight="bold", color="#92400e")

# ---------------- BOTTOM ROW: Timing Waveform + QPSK Map + Spec Card ----------------
# 1. Bottom-left: 1-cycle pipeline timing diagram (real Frame 1 symbols 0..3)
ax_t = fig.add_axes([0.04, 0.045, 0.42, 0.26])
ax_t.set_xlim(0, 6.2)
ax_t.set_ylim(0, 5.4)
ax_t.axis("off")
rbox(ax_t, 0.02, 0.05, 6.14, 5.25, fc="#f8fafc", ec="#94a3b8", lw=1.2, rad=0.14, zorder=1)
ax_t.text(0.20, 4.92, "Giản đồ thời gian pipeline (1 chu kỳ trễ, 4 ký hiệu đầu Frame 1)",
          fontsize=9.3, weight="bold", color="#0f172a")

# Cycle grid lines
t0 = 1.45
dt = 0.90
for k in range(6):
    xk = t0 + k * dt
    ax_t.plot([xk, xk], [0.35, 4.55], color="#cbd5e1", ls="--", lw=0.8, zorder=1)
    if k < 5:
        ax_t.text(xk + dt / 2, 4.48, f"T{k}", ha="center", va="center", fontsize=7.6, weight="bold", color="#475569")

# Signal rows
rows_t = [
    (3.75, "prbs_data\n{bQ,bI}", "#15803d"),
    (2.85, "prbs_index", "#15803d"),
    (1.85, "map_data\n{Q,I} hex", "#1d4ed8"),
    (0.85, "grid_ram\na_addr (we)", "#b45309"),
]
for y_r, lbl, col_r in rows_t:
    ax_t.text(0.16, y_r, lbl, ha="left", va="center", fontsize=7.6, family="monospace", weight="bold", color=col_r)

hex_sym = lambda b: "FE" if b else "02"
for k in range(4):
    # PRBS valid in cycle k
    xk = t0 + k * dt
    fc_q, ec_q, code_q, _ = QUAD_STYLE[(bQ[k], bI[k])]
    rbox(ax_t, xk + 0.05, 3.48, dt - 0.10, 0.54, fc=fc_q, ec=ec_q, lw=1.0, rad=0.06, zorder=3)
    ax_t.text(xk + dt / 2, 3.75, f"{code_q}", ha="center", va="center", fontsize=8.0, family="monospace", weight="bold", color=ec_q, zorder=4)
    rbox(ax_t, xk + 0.05, 2.60, dt - 0.10, 0.48, fc="#ffffff", ec="#94a3b8", lw=0.9, rad=0.06, zorder=3)
    ax_t.text(xk + dt / 2, 2.84, f"{k}", ha="center", va="center", fontsize=8.0, family="monospace", color="#334155", zorder=4)

    # Mapper output + grid_ram write in cycle k+1
    xk1 = t0 + (k + 1) * dt
    rbox(ax_t, xk1 + 0.05, 1.56, dt - 0.10, 0.58, fc=fc_q, ec=ec_q, lw=1.0, rad=0.06, zorder=3)
    ax_t.text(xk1 + dt / 2, 1.85, f"{hex_sym(bQ[k])}..,{hex_sym(bI[k])}..", ha="center", va="center",
              fontsize=6.9, family="monospace", weight="bold", color=ec_q, zorder=4)
    rbox(ax_t, xk1 + 0.05, 0.58, dt - 0.10, 0.52, fc="#fef3c7", ec="#d97706", lw=1.0, rad=0.06, zorder=3)
    ax_t.text(xk1 + dt / 2, 0.84, f"addr={k}", ha="center", va="center", fontsize=7.6, family="monospace", weight="bold", color="#92400e", zorder=4)

# Idle bubbles
ax_t.text(t0 + 0.45, 1.85, "trễ 1 ck", ha="center", va="center", fontsize=7.1, color="#94a3b8", style="italic")
ax_t.text(t0 + 0.45, 0.84, "we=0", ha="center", va="center", fontsize=7.1, family="monospace", color="#94a3b8")

# 2. Bottom-middle: QPSK Constellation Legend (4 colored quadrants)
ax_q = fig.add_axes([0.505, 0.065, 0.18, 0.225])
ax_q.axhline(0, color="#cbd5e1", lw=1.0, zorder=1)
ax_q.axvline(0, color="#cbd5e1", lw=1.0, zorder=1)
for (bq, bi), (fc_q, ec_q, code_q, _) in QUAD_STYLE.items():
    x_v = -0.5 if bi else 0.5
    y_v = -0.5 if bq else 0.5
    cnt = int(np.sum((bQ == bq) & (bI == bi)))
    ax_q.scatter([x_v], [y_v], s=110, color=ec_q, edgecolors="#0f172a", lw=1.0, zorder=3)
    dy = 0.21 if y_v > 0 else -0.23
    ax_q.text(x_v, y_v + dy, f"{code_q} ({cnt})", ha="center", va="center", fontsize=7.6, weight="bold", color=ec_q)
ax_q.set_xlim(-0.92, 0.92); ax_q.set_ylim(-0.95, 0.95)
ax_q.set_xticks([-0.5, 0, 0.5]); ax_q.set_yticks([-0.5, 0, 0.5])
ax_q.set_xlabel("I (bI)", fontsize=8.2); ax_q.set_ylabel("Q (bQ)", fontsize=8.2)
ax_q.set_title("Ánh xạ {bQ,bI} (đếm / 128 ô)", fontsize=9.0, weight="bold", color="#0f172a")
ax_q.grid(True, ls=":", alpha=0.5)
ax_q.tick_params(labelsize=7.6)

# 3. Bottom-right: Compact Spec Card
ax_s = fig.add_axes([0.715, 0.045, 0.275, 0.26])
ax_s.set_xlim(0, 10); ax_s.set_ylim(0, 10); ax_s.axis("off")
rbox(ax_s, 0.05, 0.1, 9.9, 9.8, fc="#f8fafc", ec="#94a3b8", lw=1.2, rad=0.35, zorder=1)
ax_s.text(0.45, 9.25, "Thông số mạch & Mã nguồn", fontsize=10.0, weight="bold", color="#0f172a")
specs = [
    ("Vị trí / Chiều:", "FPGA (DE2-115) · Truyền (TX)"),
    ("Vào mapper:", "s_data[1:0]={bQ,bI}, s_index[6:0]"),
    ("Ra mapper:", "m_data[47:0]={Q,I}, m_index[6:0]"),
    ("Mã hóa Q6.18:", "0 → 0x020000 (+0.5)\n1 → 0xFE0000 (-0.5)"),
    ("Thời gian:", "128 từ + 1 ck trễ = 129 chu kỳ"),
    ("RTL:", "prbs32.v · qpsk_mapper.v\notfs_core.v (:109, :113, :211)"),
    ("Dữ liệu:", "Frame 1 (seed 0x12345678,\nkhớp 288 mẫu TX Questa)"),
]
y_pos = 8.40
for k, val in specs:
    ax_s.text(0.45, y_pos, k, fontsize=7.9, weight="bold", va="top", color="#334155")
    ax_s.text(3.45, y_pos, val, fontsize=7.7, va="top", color="#0f172a")
    y_pos -= 0.96 if "\n" not in val else 1.40

out_path = Path("runs/demo_figure/tx_bits_to_grid.png")
fig.savefig(out_path, dpi=145, bbox_inches="tight")
print("Saved", out_path, "counts=", {(bq, bi): int(np.sum((bQ == bq) & (bI == bi))) for bq in (0, 1) for bi in (0, 1)})
