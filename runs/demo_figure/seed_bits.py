"""Figure: how the seed becomes bits in prbs32 (and then QPSK values). Run: python3 -m runs.demo_figure.seed_bits"""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch
from model.prbs import prbs_bits

SEED, POLY = 0x12345678, 0x80200003  # seed of frame 1 (bridge.py default), step() constant in rtl/tx/prbs32.v
step = lambda s: (s >> 1) ^ (POLY if s & 1 else 0)
states, s = [], SEED
for _ in range(9):
    states.append(s); s = step(s)
bits = [x & 1 for x in states]
assert bits[:8] == list(prbs_bits(SEED, 8))  # RTL rule == Python model

fig, ax = plt.subplots(figsize=(15, 10.4))
ax.set_xlim(0, 15); ax.set_ylim(.3, 10.3); ax.axis("off")

def box(x, y, w, h, fc, text, fs=10.5):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0.02,rounding_size=.1", fc=fc, ec="#333", lw=1.2))
    ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", fontsize=fs)

def arrow(x0, y0, x1, y1):
    ax.annotate("", (x1, y1), (x0, y0), arrowprops=dict(arrowstyle="-|>", lw=1.6, color="#222"))

ax.text(0, 10.2, "Seed → bit giả ngẫu nhiên → giá trị QPSK (prbs32 và qpsk_mapper)", fontsize=15, weight="bold", va="top")

# A. chain with number formats
chain = [("#e8f1fb", "PC\nseed = 0x12345678", "số nguyên 32 bit không dấu\nvào gói: 78 56 34 12\n(byte thấp trước)"),
         ("#f0f0f0", "frame_ctrl\ntx_seed", "32 bit, lấy từ\ndữ liệu gói"),
         ("#fdf3d0", "prbs32\nthanh ghi dịch s", "32 bit, mỗi bước\ndịch 1 bit"),
         ("#fdf3d0", "cặp bit {bQ, bI}", "2 bit mỗi ký hiệu\n(1 bit mỗi trục)"),
         ("#e7f4e8", "qpsk_mapper\nI, Q", "mỗi trục 24 bit Q6.18\nbit 0 → +0.5, bit 1 → −0.5")]
bw, gap = 2.6, .5
for k, (fc, t, f) in enumerate(chain):
    x = k * (bw + gap)
    box(x, 8.35, bw, 1.1, fc, t, 10.5)
    ax.text(x + bw / 2, 8.2, f, ha="center", va="top", fontsize=9)
    if k:
        arrow(x - gap + .03, 8.9, x - .03, 8.9)

# B. one step of the register
ax.text(0, 6.95, "Một bước của thanh ghi s (seed nạp vào s khi bắt đầu frame):", fontsize=12, weight="bold", va="center")
cw, x0, y0 = .42, .9, 5.75
for i in range(32):
    b = (SEED >> (31 - i)) & 1
    pos = 31 - i
    tap = pos in (31, 21, 1, 0)
    ax.add_patch(plt.Rectangle((x0 + cw * i, y0), cw, .5, fc="#ffd9a8" if tap else "#cfe8ff", ec="#333", lw=.9))
    ax.text(x0 + cw * (i + .5), y0 + .25, str(b), ha="center", va="center", fontsize=10, family="monospace")
    if pos in (31, 21, 1, 0) or pos % 8 == 0:
        ax.text(x0 + cw * (i + .5), y0 + .62, str(pos), ha="center", fontsize=8.5, color="#a55" if tap else "#555")
ax.text(x0, y0 - .2, "s = 0x12345678 (nhị phân; ô cam = bit 31, 21, 1, 0, nơi có hệ số 1 trong 0x80200003)", fontsize=9.5, va="top")
ex = x0 + cw * 32
arrow(ex - cw / 2, y0 + .25, ex + .9, y0 + .25)
ax.text(ex + .95, y0 + .25, "bit ra = s[0]", fontsize=10.5, va="center", weight="bold")
ax.text(x0, 4.95, "s ← (s >> 1) XOR (s[0] ? 0x80200003 : 0)", fontsize=11.5, va="center", family="monospace")
ax.text(x0, 4.65, "Dịch phải 1 bit; nếu bit vừa ra là 1 thì trộn thêm hằng số (phản hồi).", fontsize=10.5, va="center")

# C. real first steps
ax.text(0, 4.3, "Tám bước đầu với seed này (mỗi ký hiệu QPSK dùng 2 bước liên tiếp: bit đầu là I, bit sau là Q):", fontsize=12, weight="bold", va="center")
rows = []
for k in range(8):
    rule = "s >> 1" if bits[k] == 0 else "(s >> 1) XOR 0x80200003"
    sym = ""
    if k % 2 == 1:
        bi, bq = bits[k - 1], bits[k]
        f = lambda v: "+0.5 (0x020000)" if v == 0 else "−0.5 (0xFE0000)"
        sym = f"{k // 2}: bI={bi}, bQ={bq} → I = {f(bi)}, Q = {f(bq)}"
    rows.append([str(k), f"0x{states[k]:08X}", str(bits[k]), rule, f"0x{states[k + 1]:08X}", sym])
widths = [.6, 1.9, 1.0, 3.2, 1.9, 5.4]
t = ax.table(cellText=rows, colLabels=["Bước", "s trước", "Bit ra", "Phép tính", "s sau", "Ký hiệu QPSK (sau mỗi 2 bit)"], colWidths=[w / 15 for w in widths],
             cellLoc="center", bbox=[0, .06, sum(widths) / 15, .31 * 9 / 10])
t.auto_set_font_size(False); t.set_fontsize(9.8)
ax.text(0, .55, "Một frame nhỏ (16×8) dùng 128 ký hiệu = 256 bit; frame lớn (128×32) dùng 4096 ký hiệu = 8192 bit. Cùng seed thì luôn ra cùng chuỗi bit "
        "(RTL và mô hình Python dùng cùng phép tính).", fontsize=9.8, va="center")
fig.savefig("runs/demo_figure/seed_bits.png", dpi=130, bbox_inches="tight")
print("ok", [hex(v) for v in states[:4]], bits)
