"""Visual diagram: How fft_row_core reuses ONE mem[0..7] array in place (Frame 1 Row 0).
Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.fft_inplace_mem
"""
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Rectangle
from model.fixed import _QCOS, rs
from model.prbs import prbs_bits

SEED, N = 0x12345678, 8
F18 = 1 << 18

# Real Frame 1 Row 0 data
bits = prbs_bits(SEED, 2 * 16 * N)
q = lambda b: -(1 << 17) if b else (1 << 17)
row0 = [(q(int(bits[2 * i])), q(int(bits[2 * i + 1]))) for i in range(N)]

def fmt(p):
    return f"{p[0]/F18:+.2f}{p[1]/F18:+.2f}j"

# Trace mem[0..7] snapshots
mem_init = [None] * N
for n, (r, i) in enumerate(row0):
    br = int(f"{n:03b}"[::-1], 2)
    mem_init[br] = (rs(r * 46341, 16)[0], rs(i * 46341, 16)[0])

snaps = [list(mem_init)]
mem = list(mem_init)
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
    snaps.append(list(mem))

# Figure setup
fig, ax = plt.subplots(figsize=(15.5, 7.6), facecolor="#ffffff")
ax.set_xlim(0, 15.5)
ax.set_ylim(0, 7.6)
ax.axis("off")

def rbox(x, y, w, h, fc, ec="#334155", lw=1.4, rad=0.10, zorder=2):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle=f"round,pad=0.02,rounding_size={rad}",
                                fc=fc, ec=ec, lw=lw, zorder=zorder))

def arr(x0, y0, x1, y1, color="#1e293b", lw=1.6, rad=0.0, zorder=5):
    ax.annotate("", (x1, y1), (x0, y0),
                arrowprops=dict(arrowstyle="-|>", lw=lw, color=color, connectionstyle=f"arc3,rad={rad}"), zorder=zorder)

# Header
rbox(0.2, 6.72, 15.1, 0.72, fc="#e8f1fc", ec="#3b6ea5", lw=1.5, rad=0.12, zorder=1)
ax.text(0.45, 7.16, "Cách fft_row_core dùng lại ĐÚNG 1 mảng bộ nhớ mem[0..7] (ghi đè tại chỗ)",
        fontsize=14.2, weight="bold", va="center", color="#0f172a")
ax.text(0.45, 6.86, "Không có RAM thứ 2 — mỗi cánh bướm đọc 2 ô (ia, ib), tính (a+t, a−t) rồi ghi đè ngược lại đúng 2 ô đó",
        fontsize=9.3, va="center", color="#334155")
rbox(12.2, 6.88, 2.85, 0.40, fc="#15803d", ec="#166534", lw=1.0, rad=0.08, zorder=3)
ax.text(13.625, 7.08, "Frame 1 · Hàng 0 (IFFT)", ha="center", va="center", fontsize=8.8, weight="bold", color="#fff", zorder=4)

# 4 columns showing the SAME mem[0..7] over time
col_x = [0.55, 4.35, 8.15, 11.95]
col_w = 2.75
slot_h = 0.50
y_top = 5.45

titles = [
    ("Bắt đầu (sau bitrev + ×1/√2)", "#fffbeb", "#d97706"),
    ("Sau Stage 0  (cặp cách 1, ÷2)", "#dcfce7", "#15803d"),
    ("Sau Stage 1  (cặp cách 2)", "#e0f2fe", "#0369a1"),
    ("Sau Stage 2  (= OUT cuối cùng)", "#fef3c7", "#b45309"),
]

# Which pair to highlight as example in each transition (ia, ib)
hi_pairs = [
    (0, 1, "#15803d", "đọc (0,1)\nghi đè (0,1)"),
    (0, 2, "#0369a1", "đọc (0,2)\nghi đè (0,2)"),
    (0, 4, "#b45309", "đọc (0,4)\nghi đè (0,4)"),
]

for ci, (cx, (ttl, fc_hdr, ec_hdr)) in enumerate(zip(col_x, titles)):
    # Column header pill
    rbox(cx, y_top + 0.18, col_w, 0.52, fc=fc_hdr, ec=ec_hdr, lw=1.4, rad=0.08, zorder=2)
    ax.text(cx + col_w / 2, y_top + 0.44, ttl, ha="center", va="center", fontsize=8.8, weight="bold", color="#0f172a")

    # Subtitle showing same physical memory address
    ax.text(cx + col_w / 2, y_top - 0.05, "mem[0..7] (cùng 1 mảng)", ha="center", va="center",
            fontsize=7.6, color="#64748b", style="italic")

    # Draw 8 memory slots
    for idx in range(N):
        sy = y_top - 0.25 - (idx + 1) * slot_h
        # Highlight pair used in transition ci (or written in ci-1)
        is_src = (ci < 3) and (idx in (hi_pairs[ci][0], hi_pairs[ci][1]))
        is_dst = (ci > 0) and (idx in (hi_pairs[ci - 1][0], hi_pairs[ci - 1][1]))
        if is_dst:
            fc_s, ec_s, lw_s = "#fde68a", hi_pairs[ci - 1][2], 2.0
        elif is_src:
            fc_s, ec_s, lw_s = "#ffffff", hi_pairs[ci][2], 1.8
        else:
            fc_s, ec_s, lw_s = "#f8fafc", "#cbd5e1", 0.9

        ax.add_patch(Rectangle((cx + 0.52, sy), col_w - 0.56, slot_h - 0.06, fc=fc_s, ec=ec_s, lw=lw_s, zorder=3))
        # Address tag on left
        ax.add_patch(Rectangle((cx + 0.04, sy), 0.48, slot_h - 0.06, fc="#e2e8f0", ec="#94a3b8", lw=0.8, zorder=3))
        ax.text(cx + 0.28, sy + (slot_h - 0.06) / 2, f"[{idx}]", ha="center", va="center",
                fontsize=8.2, family="monospace", weight="bold", color="#334155", zorder=4)
        ax.text(cx + 0.52 + (col_w - 0.56) / 2, sy + (slot_h - 0.06) / 2, fmt(snaps[ci][idx]),
                ha="center", va="center", fontsize=8.4, family="monospace",
                weight="bold" if (is_dst or ci == 3) else "normal", color="#0f172a", zorder=4)

# Draw pairing brackets / arrows between consecutive columns for the highlighted pair
for ci, (ia, ib, color, lbl) in enumerate(hi_pairs):
    x_l = col_x[ci] + col_w
    x_r = col_x[ci + 1]
    ya = y_top - 0.25 - (ia + 0.5) * slot_h - 0.03
    yb = y_top - 0.25 - (ib + 0.5) * slot_h - 0.03
    xm = (x_l + x_r) / 2

    # Join lines from src ia, ib -> center butterfly bubble -> dst ia, ib
    ax.plot([x_l + 0.03, xm - 0.14], [ya, (ya + yb) / 2], color=color, lw=1.7, zorder=4)
    ax.plot([x_l + 0.03, xm - 0.14], [yb, (ya + yb) / 2], color=color, lw=1.7, zorder=4)
    arr(xm + 0.14, (ya + yb) / 2, x_r - 0.01, ya, color=color, lw=1.7)
    arr(xm + 0.14, (ya + yb) / 2, x_r - 0.01, yb, color=color, lw=1.7)

    # Small butterfly icon box
    rbox(xm - 0.28, (ya + yb) / 2 - 0.20, 0.56, 0.40, fc="#ffffff", ec=color, lw=1.6, rad=0.08, zorder=6)
    ax.text(xm, (ya + yb) / 2, "±", ha="center", va="center", fontsize=12, weight="bold", color=color, zorder=7)

    # Short label above
    ax.text(xm, max(ya, yb) + 0.30, lbl, ha="center", va="bottom", fontsize=7.6, weight="bold", color=color)

# Bottom visual key: 1 concrete overwrite strip
rbox(0.55, 0.28, 14.15, 0.88, fc="#f1f5f9", ec="#94a3b8", lw=1.2, rad=0.10, zorder=1)
ax.text(0.80, 0.86, "Quy tắc an toàn:", fontsize=9.8, weight="bold", color="#0f172a")
ax.text(2.55, 0.86, "Trong mỗi Stage, 4 cặp cánh bướm KHÔNG chạm chung ô nhớ nào:", fontsize=9.2, color="#334155")
ax.text(0.80, 0.50,
        "• Stage 0: (0,1) (2,3) (4,5) (6,7)     • Stage 1: (0,2) (1,3) (4,6) (5,7)     • Stage 2: (0,4) (1,5) (2,6) (3,7)     →   Ghi đè xong 1 cặp không làm hỏng cặp khác!",
        fontsize=8.9, weight="bold", color="#1e3a5f")

# Footer note
ax.text(14.70, 0.09, "RTL: rtl/common/fft_row_core.v (mem[ia], mem[ib], dòng 149–150)  ·  Dữ liệu: mô phỏng Questa + model/fixed.py (không phải bo mạch)",
        ha="right", va="center", fontsize=7.6, color="#64748b")

out_path = Path("runs/demo_figure/fft_inplace_mem.png")
fig.savefig(out_path, dpi=145, bbox_inches="tight")
print("Saved", out_path)
