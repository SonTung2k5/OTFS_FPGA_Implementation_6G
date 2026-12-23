"""Figure: the inside of otfs_tx (rtl/tx/otfs_tx.v) with the real row 0 of frame 1. Run: python3 -m runs.demo_figure.otfs_tx_inside"""
from pathlib import Path
import struct
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch
from host.protocol import Op, decode
from model.fixed import fft_row_fixed
from model.prbs import prbs_bits

SEED, M, N = 0x12345678, 16, 8  # small configuration, seed of frame 1
bits = prbs_bits(SEED, 2 * M * N)
word = lambda b: 0xFE0000 if b else 0x020000
sgn = lambda v: v - (1 << 24) if v >> 23 else v
row0 = np.array([(sgn(word(int(bits[2 * i]))), sgn(word(int(bits[2 * i + 1])))) for i in range(N)])  # grid row 0 = symbols 0..7
out, clips = fft_row_fixed(row0, True)  # bit-exact model of fft_row_core, inverse
assert clips == 0

# cross-check with the real frame: grid row 0 / column n becomes sample 2 + 18 n of the transmitted burst (2 prefix samples, 16 per block)
tx = b""
for line in Path("runs/20261212-193805_questa/uart.hex").read_text().split("\n"):
    if line:
        a, b = (decode(bytes.fromhex(h)) for h in line.split())
        if a.opcode == Op.READ_TX and a.frame_id == 1:
            tx += b.payload[5:]
v = struct.unpack("<288h", tx)
rnd = lambda x: (x >> 4) + ((x & 15 > 8) or (x & 15 == 8 and (x >> 4) & 1))  # round half to even, 24 -> 16 bit (iq_quant)
for n in range(N):
    assert (v[2 * (2 + 18 * n)], v[2 * (2 + 18 * n) + 1]) == (rnd(int(out[n][0])), rnd(int(out[n][1])))

fig, ax = plt.subplots(figsize=(15, 12))
ax.set_xlim(0, 15); ax.set_ylim(.2, 11.8); ax.axis("off")
F18 = 1 << 18
fr = lambda x: f"{x / F18:+.4f}"

def box(x, y, w, h, fc, text, fs=10.5, bold=True, ec="#333"):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0.02,rounding_size=.1", fc=fc, ec=ec, lw=1.3))
    ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", fontsize=fs, weight="bold" if bold else "normal")

ax.add_patch(FancyBboxPatch((.15, .3), 14.7, 11.35, boxstyle="round,pad=0.02,rounding_size=.2", fc="#f4f8fe", ec="#6c8ebf", lw=2, zorder=0))
ax.text(.4, 11.5, "otfs_tx:  IFFT của từng hàng grid_ram, ghi kết quả lại đúng chỗ cũ", fontsize=15, weight="bold", va="top")
ax.text(.4, 11.1, "Cổng vào: start, g_rdata[47:0] (đọc grid_ram), m_ready, s_valid, s_data[47:0] (kết quả IFFT).\n"
        "Cổng ra: g_we, g_addr[6:0], g_wdata[47:0], inverse, m_valid, m_data[47:0], m_sof, m_eof, s_ready, busy, done.", fontsize=9.3, va="top", color="#333", linespacing=1.5)

# A. state machine
ax.text(.4, 10.5, "A. Bộ điều khiển: 5 trạng thái", fontsize=12, weight="bold", va="center")
xs = [.6, 3.5, 6.4, 9.3, 12.2]
names = ["IDLE", "ADDR", "SEND", "RECV", "DONE"]
cols = ["#f0f0f0", "#fdf3d0", "#cfe8ff", "#e7f4e8", "#f6e6e6"]
for x, nm, c in zip(xs, names, cols):
    box(x, 8.5, 2.2, .75, c, nm, 12)
def arr(x0, y0, x1, y1, rad=0, text=None, tx=None, ty=None, c="#222"):
    ax.annotate("", (x1, y1), (x0, y0), arrowprops=dict(arrowstyle="-|>", lw=1.5, color=c, connectionstyle=f"arc3,rad={rad}"))
    if text:
        ax.text(tx, ty, text, ha="center", va="center", fontsize=9, color=c, zorder=6, bbox=dict(fc="#f4f8fe", ec="none", pad=1.5))
for k in range(4):
    arr(xs[k] + 2.2, 8.875, xs[k + 1], 8.875)
ax.text((xs[0] + 2.2 + xs[1]) / 2, 9.1, "start", ha="center", fontsize=9)
ax.text((xs[1] + 2.2 + xs[2]) / 2, 9.1, "luôn", ha="center", fontsize=9)
ax.text((xs[2] + 2.2 + xs[3]) / 2, 9.1, "col = 7", ha="center", fontsize=9)
ax.text((xs[3] + 2.2 + xs[4]) / 2, 9.1, "hàng 15 xong", ha="center", fontsize=9)
arr(xs[2] + .9, 9.28, xs[1] + 1.3, 9.28, rad=.5, text="col < 7: từ kế tiếp", tx=6.05, ty=9.9, c="#1f5fbf")
arr(xs[3] + .9, 9.28, xs[1] + .6, 9.28, rad=.3, text="col = 7 và hàng < 15: hàng kế tiếp (row + 1)", tx=7.2, ty=10.22, c="#7a2fa0")
notes = ["chờ start,\nđặt row = 0, col = 0", "đặt địa chỉ g_addr;\nchờ RAM đọc 1 chu kỳ", "m_valid = 1: đưa từ g_rdata\nsang FFT; khi m_ready: col + 1",
         "s_ready = 1: nhận s_data,\nghi grid_ram; mỗi s_valid: col + 1", "done = 1\n(xong cả 16 hàng)"]
for x, t in zip(xs, notes):
    ax.text(x + 1.1, 8.38, t, ha="center", va="top", fontsize=9)

# B. counters and address
ax.text(.4, 7.75, "B. Hai bộ đếm tạo địa chỉ", fontsize=12, weight="bold", va="center")
box(.6, 6.7, 2.3, .8, "#fff", "row  (4 bit)\n0 … 15", 10)
box(3.3, 6.7, 2.3, .8, "#fff", "col  (3 bit)\n0 … 7", 10)
box(6.2, 6.7, 3.6, .8, "#fdf3d0", "g_addr[6:0] = { row, col }\n= row × 8 + col", 10)
arr(2.95, 7.1, 3.25, 7.1); arr(5.65, 7.1, 6.15, 7.1)
ax.text(10.2, 7.1, "Ví dụ: row 0, col 3 → g_addr = 3;\nrow 1, col 0 → g_addr = 8.\nKết quả được ghi lại đúng g_addr đó,\nnên hàng bị ghi đè tại chỗ.", fontsize=9.5, va="center")

# C. wires
ax.text(.4, 6.0, "C. Các tín hiệu chỉ là dây nối từ trạng thái và bộ đếm (không có thanh ghi dữ liệu)", fontsize=12, weight="bold", va="center")
rules = [("m_valid", "= (trạng thái là SEND)"), ("m_data[47:0]", "= g_rdata   (nối thẳng từ grid_ram sang FFT, giữ ổn định vì địa chỉ không đổi trong SEND)"),
         ("m_sof, m_eof", "= m_valid và col = 0, và m_valid và col = 7   (đánh dấu từ đầu và từ cuối của hàng)"),
         ("inverse", "= 1   (IFFT; otfs_rx dùng cùng khối này với giá trị 0)"),
         ("s_ready", "= (trạng thái là RECV)"), ("g_we", "= (trạng thái là RECV) và s_valid"), ("g_wdata[47:0]", "= s_data")]
for k, (a, b) in enumerate(rules):
    ax.text(.6, 5.62 - .24 * k, a, fontsize=9.8, va="center", family="monospace", weight="bold")
    ax.text(2.55, 5.62 - .24 * k, b, fontsize=9.8, va="center")

# D. real row 0
ax.text(.4, 3.85, "D. Hàng 0 của frame 1 chạy qua otfs_tx (8 từ vào, 8 từ ra, mỗi từ {Q, I} gồm 2 số 24 bit Q6.18)", fontsize=12, weight="bold", va="center")
cells = []
for n in range(N):
    i, q = int(row0[n][0]), int(row0[n][1])
    o_i, o_q = int(out[n][0]), int(out[n][1])
    cells.append([str(n), str(n), f"{i:+d}", f"{q:+d}", f"{fr(i)} {fr(q)}j", f"{o_i:+d}", f"{o_q:+d}", f"{fr(o_i)} {fr(o_q)}j"])
widths = [.5, .8, 1.15, 1.15, 2.4, 1.15, 1.15, 2.4]
t = ax.table(cellText=cells, colLabels=["col", "g_addr", "g_rdata: I", "Q", "giá trị thật (gửi đi)", "s_data: I", "Q", "giá trị thật (nhận về)"],
             colWidths=[w / 15 for w in widths], cellLoc="center", bbox=[.45 / 15, (.9 - .2) / 11.6, sum(widths) / 15, 2.4 / 11.6])
t.auto_set_font_size(False); t.set_fontsize(9.3); t.set_zorder(3)
ax.text(.45, 3.55, "Gửi 8 từ cần ít nhất 16 chu kỳ (mỗi từ: ADDR rồi SEND); sau đó RECV nhận 8 từ khi FFT trả về. Thời gian FFT nằm ngoài hộp này.",
        fontsize=9.3, va="center")
ax.text(.45, .5, "Nguồn: hàng 0 = ký hiệu 0..7 của seed 0x12345678; kết quả IFFT tính bằng model/fixed.py (mô hình số nguyên của fft_row_core), đã kiểm khớp\n"
        "8 mẫu thật của frame 1 (mẫu 2 + 18n) sau khi làm tròn còn 16 bit. Luồng điều khiển đọc từ otfs_tx.v (chưa mô phỏng lại RTL).",
        fontsize=8.8, va="center", color="#444", linespacing=1.5)
fig.savefig("runs/demo_figure/otfs_tx_inside.png", dpi=130, bbox_inches="tight")
print("ok", out.tolist())
