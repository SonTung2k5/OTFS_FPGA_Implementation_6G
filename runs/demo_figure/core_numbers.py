"""Figure: where the +-0.5 QPSK constant and the time-sample values sit on the otfs_core diagram. Run: python3 -m runs.demo_figure.core_numbers
Base image otfs_core_base.png = Figure 3.4 of the report (2000 x 898 px); the pixel positions below are read off that image."""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Ellipse

RED, BLUE, PURPLE = "#d62728", "#1f5fbf", "#7a2fa0"
img = plt.imread("runs/demo_figure/otfs_core_base.png")
fig, ax = plt.subplots(figsize=(19, 12.2))
ax.imshow(img, extent=(0, 2000, 898, 0))
ax.set_xlim(0, 2000); ax.set_ylim(1060, -400); ax.axis("off")
ax.add_patch(plt.Rectangle((0, 872), 2000, 40, fc="white", ec="none", zorder=2))  # hides the cut-off caption of the base image

def hl(x0, y0, x1, y1, c, lw=3, fill=.12):
    ax.add_patch(FancyBboxPatch((x0, y0), x1 - x0, y1 - y0, boxstyle="round,pad=0,rounding_size=8", fc=c, ec=c, lw=lw, alpha=1, zorder=3, fill=False))
    ax.add_patch(FancyBboxPatch((x0, y0), x1 - x0, y1 - y0, boxstyle="round,pad=0,rounding_size=8", fc=c, ec="none", alpha=fill, zorder=2))

def note(x, y, w, h, c, title, lines):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0,rounding_size=10", fc="white", ec=c, lw=2.5, zorder=4))
    ax.text(x + 16, y + 16, title, color=c, fontsize=13, weight="bold", va="top", zorder=5)
    for k, s in enumerate(lines):
        ax.text(x + 16, y + 66 + 34 * k, s, fontsize=10.5, va="top", zorder=5)

def pointer(x0, y0, x1, y1, c):
    ax.annotate("", (x1, y1), (x0, y0), arrowprops=dict(arrowstyle="-|>", lw=2.2, color=c), zorder=6)

# (1) the +-0.5 constant: mapper output and the grid memory it is written to
hl(667, 120, 745, 172, RED)
hl(741, 114, 925, 508, RED, 2.5, .05)
note(20, -385, 940, 330, RED, "①  Hằng số ±0.5  (giá trị QPSK, 1 ký hiệu = I + jQ)",
     ["bit 0 → +0.5 = 0x020000,   bit 1 → −0.5 = 0xFE0000   (24 bit, Q6.18)",
      "{bQ,bI} = 00 → +0.5 +0.5j,   01 → −0.5 +0.5j,",
      "10 → +0.5 −0.5j,   11 → −0.5 −0.5j",
      "Nằm ở: đầu ra qpsk_mapper (mũi tên 'QPSK sym') và trong grid memory,",
      "ngay trước khi otfs_tx biến đổi từng hàng"])
pointer(480, -52, 700, 118, RED)

# the transform in the middle
ax.add_patch(Ellipse((1147, 356), 215, 112, fc="none", ec=PURPLE, lw=3, zorder=3))
ax.text(1147, 255, "IFFT mỗi hàng\n①  →  ②", color=PURPLE, fontsize=11.5, weight="bold", ha="center", zorder=5,
        bbox=dict(fc="white", ec=PURPLE, boxstyle="round,pad=0.25"))

# (2) the time samples: grid -> cp_insert -> iq_quant
hl(927, 120, 1052, 172, BLUE)
hl(1244, 125, 1302, 172, BLUE)
hl(1490, 125, 1553, 172, BLUE)
note(1000, -385, 980, 330, BLUE, "②  Số phức của mẫu thời gian  (frame 1, 4 mẫu đầu)",
     ["−0.3536 −0.3536j,   0.0000 −0.7071j,   +0.3536 +0.3536j,   0.0000 +0.0000j",
      "= số nguyên 16 bit / 16384:  (−5793, −5793), (0, −11585), (5793, 5793), (0, 0)",
      "Sinh ra từ ① qua IFFT của otfs_tx: giá trị ±0.5 trộn lại thành 0.3536, 0.7071, 0, ...",
      "Nằm ở: 'time samples' (ra khỏi grid), cp_insert ('+ CP': 2 mẫu đầu là tiền tố),",
      "iq_quant làm tròn còn 16 bit ('16-bit I/Q') rồi ghi vào transmit memory"])
pointer(1280, -52, 1272, 123, BLUE)
pointer(1100, -52, 990, 118, BLUE)
pointer(1700, -52, 1522, 123, BLUE)

# explanation under the diagram
ax.text(40, 925, "Cùng một frame: ① là giá trị đặt lên lưới (theo bit), ② là giá trị sau IFFT. Chỉ ① là hằng số cố định; ② phụ thuộc cả hàng nên trông ngẫu nhiên.",
        fontsize=12, va="top")
ax.text(40, 972, "Nguồn: bit từ model/prbs.py (seed 0x12345678); mẫu ② lấy từ log gói mô phỏng Questa (frame 1). Vị trí đọc từ sơ đồ otfs_core của báo cáo.", fontsize=10, va="top", color="#444")
fig.savefig("runs/demo_figure/core_numbers.png", dpi=110, bbox_inches="tight")
print("ok")
