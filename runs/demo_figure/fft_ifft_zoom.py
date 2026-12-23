"""Zoomed-in visual diagram of the 8-point unitary IFFT inside fft_row_core (Frame 1 Row 0).
Shows EVERY intermediate value and EVERY position change (bitrev + butterfly stages).
Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.fft_ifft_zoom
"""
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Rectangle, Circle
from model.fixed import _QCOS, rs
from model.prbs import prbs_bits

SEED, N = 0x12345678, 8
F18 = 1 << 18

# Real Frame 1 Row 0 QPSK data
bits = prbs_bits(SEED, 2 * 16 * N)
q = lambda b: -(1 << 17) if b else (1 << 17)
row0 = [(q(int(bits[2 * i])), q(int(bits[2 * i + 1]))) for i in range(N)]

def fmt(p, dec=2):
    return f"{p[0]/F18:+.{dec}f}{p[1]/F18:+.{dec}f}j"

# Trace every stage
mem_br = [None] * N
mem_sc = [None] * N
for n, (r, i) in enumerate(row0):
    br = int(f"{n:03b}"[::-1], 2)
    mem_br[br] = (r, i)
    mem_sc[br] = (rs(r * 46341, 16)[0], rs(i * 46341, 16)[0])

stages = [list(mem_sc)]
mem = list(mem_sc)
for stage in range(3):
    half = 1 << stage
    sh = int(stage < 1)
    for base in range(0, N, 2 * half):
        for pos in range(half):
            a, b = base + pos, base + pos + half
            ar, ai = mem[a]; br, bi = mem[b]
            k = pos << (4 - stage)
            wr = _QCOS[k] if k <= 8 else -_QCOS[16 - k]
            wi = _QCOS[abs(8 - k)]
            tr, _ = rs(br * wr - bi * wi, 16)
            ti, _ = rs(br * wi + bi * wr, 16)
            mem[a] = (rs(ar + tr, sh)[0], rs(ai + ti, sh)[0])
            mem[b] = (rs(ar - tr, sh)[0], rs(ai - ti, sh)[0])
    stages.append(list(mem))

# Wide, spacious canvas so every value badge sits cleanly without overlapping wires
fig, ax = plt.subplots(figsize=(18, 9.2), facecolor="#ffffff")
ax.set_xlim(0, 18)
ax.set_ylim(0, 9.2)
ax.axis("off")

def rbox(x, y, w, h, fc, ec="#334155", lw=1.2, rad=0.08, zorder=2):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle=f"round,pad=0.01,rounding_size={rad}",
                                fc=fc, ec=ec, lw=lw, zorder=zorder))

# Title bar
rbox(0.2, 8.32, 17.6, 0.72, fc="#e8f1fc", ec="#3b6ea5", lw=1.5, rad=0.12, zorder=1)
ax.text(0.45, 8.76, "ZOOM: Thuật toán IFFT 8 điểm bên trong fft_row_core — đủ giá trị & vị trí từng bước",
        fontsize=14.5, weight="bold", va="center", color="#0f172a")
ax.text(0.45, 8.46, "Mỗi ô nhớ ghi giá trị thực (Q6.18) ngay sau bước đó · Đường chéo cho thấy các cặp hoán đổi và cộng/trừ",
        fontsize=9.2, va="center", color="#334155")
rbox(14.55, 8.48, 3.05, 0.40, fc="#15803d", ec="#166534", lw=1.0, rad=0.08, zorder=3)
ax.text(16.075, 8.68, "Frame 1 · Hàng 0 (TX)", ha="center", va="center", fontsize=9.0, weight="bold", color="#fff", zorder=4)

# Y positions for rows 0..7
ys = np.linspace(7.25, 1.35, N)

# X coordinates of value columns (left-to-right)
x_in   = 1.10   # x[n] input
x_br   = 3.45   # after bitrev (index + raw)
x_sc   = 5.65   # after x 1/sqrt(2)
x_s0   = 8.55   # after Stage 0 (/2)
x_s1   = 12.10  # after Stage 1
x_s2   = 16.05  # after Stage 2 (OUT)

# Column headers
hdrs = [
    (x_in, "1. Vào x[n]\n(QPSK)", "#eff6ff", "#2563eb"),
    (x_br, "2. Sau bitrev\n(đổi chỗ 1↔4, 3↔6)", "#eef2ff", "#4f46e5"),
    (x_sc, "3. Sau ×1/√2\n(Scaling 46341)", "#fef9c3", "#b45309"),
    (x_s0, "4. Sau Stage 0\n(cách 1, ÷2)", "#dcfce7", "#15803d"),
    (x_s1, "5. Sau Stage 1\n(cách 2, shift=0)", "#e0f2fe", "#0369a1"),
    (x_s2, "6. Sau Stage 2\n(= OUT cuối cùng)", "#fef3c7", "#b45309"),
]
for cx, txt, fc_h, ec_h in hdrs:
    rbox(cx - 0.92, 7.68, 1.84, 0.50, fc=fc_h, ec=ec_h, lw=1.2, rad=0.07, zorder=2)
    ax.text(cx, 7.93, txt, ha="center", va="center", fontsize=8.0, weight="bold", color="#0f172a", zorder=3)

# Subtle background stage bands for the crossing zones
bands = [
    (x_in + 0.78, x_br - 0.78, "#eef2ff"),
    (x_sc + 0.78, x_s0 - 0.78, "#dcfce7"),
    (x_s0 + 0.78, x_s1 - 0.78, "#e0f2fe"),
    (x_s1 + 0.78, x_s2 - 0.78, "#fef9c3"),
]
for xl, xr, fc_b in bands:
    ax.add_patch(Rectangle((xl, ys[-1] - 0.30), xr - xl, ys[0] - ys[-1] + 0.60,
                           fc=fc_b, ec="none", alpha=0.45, zorder=0))

# Row index labels on far left
for n in range(N):
    ax.text(0.24, ys[n], f"[{n}]", ha="center", va="center", fontsize=8.5, family="monospace", weight="bold", color="#475569")

# Helper: value badge
def badge(x, y, text, fc="#ffffff", ec="#475569", lw=1.0, bold=False, w=1.52, h=0.38, fs=7.6):
    rbox(x - w / 2, y - h / 2, w, h, fc=fc, ec=ec, lw=lw, rad=0.06, zorder=4)
    ax.text(x, y, text, ha="center", va="center", fontsize=fs, family="monospace",
            weight="bold" if bold else "normal", color="#0f172a", zorder=5)

# 1. Input x[n] badges
for n in range(N):
    badge(x_in, ys[n], fmt(row0[n], 1), fc="#eff6ff", ec="#2563eb", lw=1.1, w=1.42, fs=7.8)

# Bit-reversal crossing wires (x_in -> x_br)
for n in range(N):
    br = int(f"{n:03b}"[::-1], 2)
    swapped = (n != br)
    c = "#dc2626" if swapped else "#94a3b8"
    lw = 1.9 if swapped else 1.1
    ls = "-" if swapped else "--"
    ax.plot([x_in + 0.72, x_br - 0.77], [ys[n], ys[br]], color=c, lw=lw, ls=ls, zorder=2)

# 2. After bitrev badges (show source x[src] and raw value)
for idx in range(N):
    src = int(f"{idx:03b}"[::-1], 2)
    swapped = (src != idx)
    fc_b = "#fee2e2" if swapped else "#f8fafc"
    ec_b = "#dc2626" if swapped else "#94a3b8"
    badge(x_br, ys[idx], f"x[{src}] {fmt(mem_br[idx], 1)}", fc=fc_b, ec=ec_b, lw=1.15 if swapped else 0.9, w=1.60, fs=7.0)

# Scaling x 1/sqrt(2) arrows + small circle (x_br -> x_sc)
xm_sc = (x_br + 0.81 + x_sc - 0.77) / 2
for n in range(N):
    ax.plot([x_br + 0.81, x_sc - 0.77], [ys[n], ys[n]], color="#b45309", lw=1.2, zorder=2)
    ax.add_patch(Circle((xm_sc, ys[n]), 0.14, fc="#fef08a", ec="#b45309", lw=1.0, zorder=4))
    ax.text(xm_sc, ys[n], "×", ha="center", va="center", fontsize=8.0, weight="bold", color="#92400e", zorder=5)

# 3. After Scaling badges
for n in range(N):
    badge(x_sc, ys[n], fmt(stages[0][n], 2), fc="#fefce8", ec="#ca8a04", lw=1.0, w=1.52, fs=7.5)

# Helper to draw butterfly wires between two badge columns
def draw_bfly_zone(xl, xr, half, col_a, col_b, twiddles=None):
    for base in range(0, N, 2 * half):
        for pos in range(half):
            a, b = base + pos, base + pos + half
            ya, yb = ys[a], ys[b]
            ax.plot([xl, xr], [ya, ya], color=col_a, lw=1.35, zorder=2)
            ax.plot([xl, xr], [yb, yb], color=col_b, lw=1.35, zorder=2)
            ax.plot([xl, xr], [ya, yb], color=col_a, lw=1.05, alpha=0.80, zorder=2)
            ax.plot([xl, xr], [yb, ya], color=col_b, lw=1.05, alpha=0.80, zorder=2)
            # Twiddle badge right on the lower input leg before crossing
            if twiddles and pos in twiddles:
                tw_txt = twiddles[pos]
                ax.text(xl + 0.24, yb - 0.19, f"×{tw_txt}", ha="center", va="center",
                        fontsize=6.8, weight="bold", color="#b91c1c",
                        bbox=dict(fc="#fff1f2", ec="#fca5a5", lw=0.7, pad=1.2), zorder=6)

# Stage 0 zone & badges
draw_bfly_zone(x_sc + 0.77, x_s0 - 0.77, 1, "#15803d", "#16a34a")
for n in range(N):
    badge(x_s0, ys[n], fmt(stages[1][n], 2), fc="#f0fdf4", ec="#15803d", lw=1.05, w=1.52, fs=7.5)

# Stage 1 zone & badges
draw_bfly_zone(x_s0 + 0.77, x_s1 - 0.77, 2, "#0369a1", "#0284c7", twiddles={1: "+j"})
for n in range(N):
    badge(x_s1, ys[n], fmt(stages[2][n], 2), fc="#f0f9ff", ec="#0369a1", lw=1.05, w=1.52, fs=7.5)

# Stage 2 zone & badges
draw_bfly_zone(x_s1 + 0.77, x_s2 - 0.77, 4, "#b45309", "#d97706", twiddles={1: "W1", 2: "+j", 3: "W3"})
for n in range(N):
    badge(x_s2, ys[n], fmt(stages[3][n], 2), fc="#fde68a", ec="#b45309", lw=1.35, bold=True, w=1.56, fs=7.6)
    ax.text(x_s2 + 0.90, ys[n], f"y[{n}]", ha="left", va="center", fontsize=8.0, family="monospace", weight="bold", color="#92400e")

# Bottom legend bar
rbox(0.2, 0.25, 17.6, 0.72, fc="#f8fafc", ec="#94a3b8", lw=1.2, rad=0.10, zorder=1)
ax.text(0.45, 0.68, "Công thức cánh bướm:", fontsize=8.9, weight="bold", color="#0f172a")
ax.text(2.75, 0.68, "t = b × W   →   trên: a' = a + t   ·   dưới: b' = a − t   (riêng Stage 0 chia 2 cả a' và b')",
        fontsize=8.7, color="#1e293b")
ax.text(0.45, 0.40, "Hệ số xoay W (IFFT):", fontsize=8.9, weight="bold", color="#b91c1c")
ax.text(2.75, 0.40, "W1 = +0.7071 + 0.7071j   ·   W3 = −0.7071 + 0.7071j   ·   không có W = nhân 1   ·   1/√8 = (1/√2) × (1/2)",
        fontsize=8.5, color="#334155")
ax.text(17.55, 0.40, "Questa + model/fixed.py (không phải bo mạch)", ha="right", va="center", fontsize=7.8, color="#64748b")

out_path = Path("runs/demo_figure/fft_ifft_zoom.png")
fig.savefig(out_path, dpi=145, bbox_inches="tight")
print("Saved", out_path)
