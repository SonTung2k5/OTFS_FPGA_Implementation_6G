"""Figure: all 128 QPSK symbols of frame 1 written into the 16 x 8 grid_ram, coloured by point. Run: python3 -m runs.demo_figure.grid_fill"""
from collections import Counter
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from model.prbs import prbs_bits

SEED, M, N = 0x12345678, 16, 8  # small configuration, seed of frame 1
bits = prbs_bits(SEED, 2 * M * N)
sym = [(int(bits[2 * i]), int(bits[2 * i + 1])) for i in range(M * N)]  # (bI, bQ); first bit of each pair is I
cnt = Counter(sym)
assert len(bits) == 256 and sum(cnt.values()) == 128
COL = {(0, 0): "#cfe8ff", (1, 0): "#fde0b8", (0, 1): "#d3efd3", (1, 1): "#f6cfcf"}
sgn = lambda b: "−" if b else "+"

fig, ax = plt.subplots(figsize=(15, 10.2))
ax.set_xlim(0, 15); ax.set_ylim(0, 10.2); ax.axis("off")
ax.text(0, 10.1, "128 ký hiệu QPSK của frame 1 được ghi vào grid_ram (lưới 16 × 8)", fontsize=15, weight="bold", va="top")

# the grid: symbol i -> row m = i // 8 (delay), column n = i % 8 (Doppler)
cw, ch, gx, gy = .8, .5, 1.1, .75
for i, (bi, bq) in enumerate(sym):
    m, n = divmod(i, N)
    x, y = gx + cw * n, gy + ch * (M - 1 - m)
    ax.add_patch(plt.Rectangle((x, y), cw, ch, fc=COL[(bi, bq)], ec="#777", lw=.6))
    ax.text(x + cw / 2, y + ch * .68, f"{i}", ha="center", va="center", fontsize=8.5, weight="bold")
    ax.text(x + cw / 2, y + ch * .28, f"{sgn(bi)} {sgn(bq)}", ha="center", va="center", fontsize=8.5)
for n in range(N):
    ax.text(gx + cw * (n + .5), gy + ch * M + .12, f"n={n}", ha="center", fontsize=8.5)
for m in range(M):
    ax.text(gx - .1, gy + ch * (M - 1 - m + .5), f"m={m}", ha="right", va="center", fontsize=8.5)
ax.text(gx + cw * N / 2, gy + ch * M + .45, "cột n = i % 8  (Doppler)", ha="center", fontsize=10.5)
ax.text(.2, gy + ch * M / 2, "hàng m = i // 8\n(trễ)", ha="center", va="center", fontsize=10.5, rotation=90)
ax.text(gx, gy - .12, "Mỗi ô: số thứ tự ký hiệu i, và dấu của (I, Q); mỗi giá trị có độ lớn 0.5.", fontsize=9.5, va="top")
ax.text(gx, gy - .45, "qpsk_mapper ghi lần lượt i = 0, 1, ..., 127: hết hàng 0 thì sang hàng 1.", fontsize=9.5, va="top")

# constellation with counts
cx, cy, r = 11.4, 7.3, 1.3
ax.annotate("", (cx + 2.3, cy), (cx - 2.3, cy), arrowprops=dict(arrowstyle="-|>", lw=1.2, color="#444"))
ax.annotate("", (cx, cy + 2.0), (cx, cy - 2.0), arrowprops=dict(arrowstyle="-|>", lw=1.2, color="#444"))
ax.text(cx + 2.35, cy - .05, "I", fontsize=11, va="top"); ax.text(cx + .08, cy + 2.0, "Q", fontsize=11)
for (bi, bq), c in COL.items():
    px, py = cx + (-r if bi else r), cy + (-r if bq else r)
    ax.add_patch(plt.Circle((px, py), .5, fc=c, ec="#333", lw=1.4))
    ax.text(px, py + .1, str(cnt[(bi, bq)]), ha="center", va="center", fontsize=13, weight="bold")
    ax.text(px, py - .22, f"{(bi, bq)[0] and '−' or '+'}0.5 {'−' if bq else '+'}0.5j", ha="center", va="center", fontsize=7.5)
ax.text(cx, 9.55, "Số ký hiệu rơi vào mỗi điểm", fontsize=12, weight="bold", ha="center")

rows = [["+0.5 +0.5j", "00", "(bI=0, bQ=0)"], ["−0.5 +0.5j", "01", "(bI=1, bQ=0)"], ["+0.5 −0.5j", "10", "(bI=0, bQ=1)"], ["−0.5 −0.5j", "11", "(bI=1, bQ=1)"]]
keys = [(0, 0), (1, 0), (0, 1), (1, 1)]
cells = [[r_[0], r_[1], str(cnt[k]), f"{cnt[k] / 128 * 100:.0f} %"] for r_, k in zip(rows, keys)]
t = ax.table(cellText=cells, colLabels=["Điểm", "{bQ,bI}", "Số ký hiệu", "Tỉ lệ"], colWidths=[.1, .065, .08, .06], cellLoc="center",
             bbox=[8.9 / 15, 3.2 / 10.2, 4.2 / 15 * 1.0, 1.7 / 10.2])
t.auto_set_font_size(False); t.set_fontsize(9.5)
for (r_, c_), cell in t.get_celld().items():
    if r_ and c_ == 0:
        cell.set_facecolor(COL[keys[r_ - 1]])
ax.text(8.9, 2.85, f"Tổng: {cnt[(0,0)]} + {cnt[(1,0)]} + {cnt[(0,1)]} + {cnt[(1,1)]} = 128 ký hiệu = 256 bit.", fontsize=10.5, va="top")
ax.text(8.9, 2.45, "Bốn số gần bằng nhau (1/4 của 128 = 32) là bình thường với bit giả\nngẫu nhiên. Đây chỉ là thống kê; phần cứng không đếm gì ở bước này.", fontsize=10, va="top")
ax.text(8.9, 1.55, "Số bit 1 ở trục I là 65 và ở trục Q là 68 (trên 128 bit mỗi trục).", fontsize=10, va="top")
fig.text(.02, .008, "Nguồn: 256 bit của seed 0x12345678 tính bằng model/prbs.py (cùng phép tính với prbs32.v); cách ghi vào lưới theo SPEC 8.5 (chưa mô phỏng lại RTL).", fontsize=9.3)
fig.savefig("runs/demo_figure/grid_fill.png", dpi=130, bbox_inches="tight")
print("ok", sorted(cnt.items()), int(bits[0::2].sum()), int(bits[1::2].sum()))
