"""Figure: prbs32 -> qpsk_mapper -> grid_ram, with number formats and real values. Run: python3 -m runs.demo_figure.bits_to_qpsk"""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch
from model.prbs import prbs_bits

SEED, M, N, F18 = 0x12345678, 16, 8, 1 << 18  # small configuration, seed of frame 1
bits = prbs_bits(SEED, 2 * 16)
axis = lambda b: 0xFE0000 if b else 0x020000  # qpsk_mapper.v: bit 1 -> -0.5, bit 0 -> +0.5 (24-bit two's complement, 18 fractional bits)
val = lambda v: (v - (1 << 24) if v >> 23 else v) / F18
assert val(0x020000) == .5 and val(0xFE0000) == -.5
syms = [(i, int(bits[2 * i]), int(bits[2 * i + 1])) for i in range(16)]  # (index, bI, bQ): first bit of the pair is I

fig, ax = plt.subplots(figsize=(15, 10.6))
ax.set_xlim(0, 15); ax.set_ylim(.3, 10.6); ax.axis("off")

def box(x, y, w, h, fc, text, fs=11):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0.02,rounding_size=.1", fc=fc, ec="#333", lw=1.2))
    ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", fontsize=fs, weight="bold")

def arrow(x0, y0, x1, y1):
    ax.annotate("", (x1, y1), (x0, y0), arrowprops=dict(arrowstyle="-|>", lw=1.6, color="#222"))

def table(x, y, h, cells, widths, head, fs=9.8):
    t = ax.table(cellText=cells, colLabels=head, colWidths=[w / 15 for w in widths], cellLoc="center", bbox=[x / 15, (y - .3) / 10.3, sum(widths) / 15, h / 10.3])
    t.auto_set_font_size(False); t.set_fontsize(fs)

ax.text(0, 10.5, "Từ bit giả ngẫu nhiên đến giá trị QPSK: prbs32 → qpsk_mapper → grid_ram", fontsize=15, weight="bold", va="top")

# A. blocks and signals
box(0, 8.55, 2.8, 1.05, "#fdf3d0", "prbs32")
box(5.4, 8.55, 2.8, 1.05, "#e7f4e8", "qpsk_mapper")
box(11.6, 8.55, 3.4, 1.05, "#e8f1fb", "grid_ram\n128 × 48 bit")
arrow(2.85, 9.07, 5.35, 9.07); arrow(8.25, 9.07, 11.55, 9.07)
ax.text(4.1, 9.2, "m_data[1:0] = {bQ, bI}\nm_index (7 bit), m_valid", ha="center", va="bottom", fontsize=9.3)
ax.text(4.1, 8.95, "s_ready (mapper luôn sẵn sàng)", ha="center", va="top", fontsize=8.5, color="#555")
ax.text(9.9, 9.2, "m_data[47:0] = {Q[23:0], I[23:0]}\n2 × 24 bit Q6.18\nm_index, m_valid", ha="center", va="bottom", fontsize=9.3)
ax.text(9.9, 8.95, "ghi grid_ram[m_index] khi m_valid = 1", ha="center", va="top", fontsize=8.5, color="#555")
box(0, 7.0, 2.8, .8, "#f0f0f0", "ref_bit_ram\n128 × 2 bit", 10)
arrow(1.4, 8.5, 1.4, 7.85)
ax.text(1.6, 8.17, "ghi cùng {bQ, bI} tại m_index, để bộ đếm lỗi so sau", fontsize=9, va="center")
ax.text(5.4, 7.85, "Mapper chỉ có 1 thanh ghi: ký hiệu ra chậm hơn 1 chu kỳ clock so với cặp bit vào; giá trị không đổi.", fontsize=9.5, va="center", color="#333")
ax.text(5.4, 7.45, "Khi ký hiệu cuối (m_index = 127) được ghi, T_FILL kết thúc và otfs_core chuyển sang T_XFORM.", fontsize=9.5, va="center", color="#333")

# B. mapping rule
ax.text(0, 6.65, "Quy tắc của qpsk_mapper: mỗi bit chọn dấu của một trục (bit 0 → +0.5, bit 1 → −0.5)", fontsize=12, weight="bold", va="center")
rows = []
for bq in (0, 1):
    for bi in (0, 1):
        i24, q24 = axis(bi), axis(bq)
        rows.append([f"{bq}{bi}", str(bi), str(bq), f"0x{i24:06X}  ({val(i24) * F18:+.0f})", f"0x{q24:06X}  ({val(q24) * F18:+.0f})",
                     f"{val(i24):+.1f} {val(q24):+.1f}j", f"{val(i24) * 16384:+.0f}, {val(q24) * 16384:+.0f}"])
table(0, 4.9, 1.55, rows, [1.4, .6, .6, 2.9, 2.9, 1.9, 2.2], ["{bQ,bI}", "bI", "bQ", "I (24 bit, Q6.18)", "Q (24 bit, Q6.18)", "giá trị thật", "tương đương Q2.14"])
ax.text(0, 4.75, "Q6.18: 18 bit sau dấu phẩy, nên 0.5 = 0.5 × 2^18 = 131072 = 0x020000, và −0.5 = 0x1000000 − 0x020000 = 0xFE0000 (bù hai 24 bit).", fontsize=9.3, va="center")

# C. real symbols and grid
ax.text(0, 4.35, "Tám ký hiệu đầu với seed 0x12345678", fontsize=12, weight="bold", va="center")
cells = []
for i, bi, bq in syms[:8]:
    i24, q24 = axis(bi), axis(bq)
    cells.append([str(i), f"{bi}  {bq}", f"{val(i24):+.1f}", f"{val(q24):+.1f}", f"0x{(q24 << 24 | i24):012X}", f"({i // N}, {i % N})"])
table(0, 1.35, 2.85, cells, [.5, 1.1, .9, .9, 2.5, 1.3], ["i", "bI  bQ", "I", "Q", "48 bit ghi vào grid_ram", "(m, n)"], 9.5)
ax.text(7.6, 4.35, "Vị trí trên lưới 16 × 8", fontsize=12, weight="bold", va="center")
ax.text(7.6, 3.95, "ký hiệu i → hàng m = i // 8 (trễ),\ncột n = i % 8 (Doppler)", fontsize=10, va="top")
col = {(0, 0): "#cfe8ff", (1, 0): "#fde9c8", (0, 1): "#d6f0d6", (1, 1): "#f6d6d6"}  # keyed by (bI, bQ)
cs, gx, gy = .2, 12.2, .9
for m in range(M):
    for n in range(N):
        i = m * N + n
        c = col[(syms[i][1], syms[i][2])] if i < 16 else "#f2f2f2"
        ax.add_patch(plt.Rectangle((gx + cs * n, gy + cs * (M - 1 - m)), cs, cs, fc=c, ec="#777", lw=.5))
        if i < 16:
            ax.text(gx + cs * (n + .5), gy + cs * (M - 1 - m + .5), str(i), ha="center", va="center", fontsize=7)
ax.text(gx - .1, gy + cs * (M - .5), "m = 0", ha="right", va="center", fontsize=8); ax.text(gx - .1, gy + cs * (M - 1.5), "m = 1", ha="right", va="center", fontsize=8)
ax.text(gx + cs * 4, gy - .1, "n = 0 … 7", ha="center", va="top", fontsize=8.5)
ax.text(7.6, 3.3, "Màu ô theo (bI, bQ): 00 xanh dương,\n10 cam, 01 xanh lá, 11 hồng.\nÔ xám: 112 ký hiệu còn lại, không vẽ.", fontsize=9.5, va="top")
fig.text(.02, .008, "Nguồn: bit tính bằng model/prbs.py (cùng phép tính với prbs32.v); quy tắc ánh xạ đọc từ qpsk_mapper.v, otfs_core.v và SPEC 8.5 (chưa mô phỏng lại RTL).", fontsize=9.3)
fig.savefig("runs/demo_figure/bits_to_qpsk.png", dpi=130, bbox_inches="tight")
print("ok", bits[:16], [f"{(axis(b) ):06X}" for b in bits[:4]])
