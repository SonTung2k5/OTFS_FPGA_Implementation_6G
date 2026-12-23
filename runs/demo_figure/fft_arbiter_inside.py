"""Figure: the inside of fft_arbiter (rtl/common/fft_arbiter.v) with words of row 0 of frame 1. Run: python3 -m runs.demo_figure.fft_arbiter_inside"""
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Polygon
from model.fixed import fft_row_fixed
from model.prbs import prbs_bits

SEED, N = 0x12345678, 8  # small configuration, seed of frame 1
bits = prbs_bits(SEED, 2 * 16 * N)
sgn = lambda v: v - (1 << 24) if v >> 23 else v
w24 = lambda b: 0xFE0000 if b else 0x020000
row0 = np.array([(sgn(w24(int(bits[2 * i]))), sgn(w24(int(bits[2 * i + 1])))) for i in range(N)])
out, clips = fft_row_fixed(row0, True)
assert clips == 0
word = lambda iq: f"0x{(int(iq[1]) & 0xFFFFFF) << 24 | (int(iq[0]) & 0xFFFFFF):012X}"  # {Q[47:24], I[23:0]}
assert word(row0[0]) == "0x020000020000" and word(row0[1]) == "0xFE0000020000"

fig, ax = plt.subplots(figsize=(15, 10.8))
ax.set_xlim(0, 15); ax.set_ylim(-.6, 10.9); ax.axis("off")
ax.add_patch(FancyBboxPatch((.15, -.5), 14.7, 11.3, boxstyle="round,pad=0.02,rounding_size=.2", fc="#fbfbfb", ec="#777", lw=2, zorder=0))
ax.text(.4, 10.7, "fft_arbiter:  bộ chọn (mux) cho 2 bên dùng chung một FFT, không có thanh ghi, không tính toán", fontsize=14.5, weight="bold", va="top")
ax.text(.4, 10.28, "sel = rx_busy:  sel = 0 khi đang phát hoặc nghỉ (chọn c0 = otfs_tx),  sel = 1 khi bộ thu đang chạy (chọn c1 = otfs_rx).   Chỉ đổi sel khi FFT đang rảnh.",
        fontsize=10, va="top", color="#333")

def arr(x0, y0, x1, y1, c="#222", lw=1.6):
    ax.annotate("", (x1, y1), (x0, y0), arrowprops=dict(arrowstyle="-|>", lw=lw, color=c))

# A. forward path
ax.text(.4, 9.85, "A. Chiều đi: chỉ tín hiệu của bên được chọn vào FFT (5 tín hiệu qua 5 mux 2:1)", fontsize=12, weight="bold", va="center")
for y, name, c in [(8.55, "c0 = otfs_tx  (phát)", "#cfe8ff"), (7.15, "c1 = otfs_rx  (thu)", "#e7f4e8")]:
    ax.add_patch(FancyBboxPatch((.5, y), 3.2, .8, boxstyle="round,pad=0.02,rounding_size=.1", fc=c, ec="#333", lw=1.2))
    ax.text(2.1, y + .4, name, ha="center", va="center", fontsize=11, weight="bold")
arr(3.75, 8.95, 6.0, 8.95); arr(3.75, 7.55, 6.0, 7.55)
ax.text(4.85, 9.0, "c0_inverse, c0_m_valid,\nc0_m_data[47:0],\nc0_m_sof, c0_m_eof", ha="center", va="bottom", fontsize=8.8)
ax.text(4.85, 7.6, "c1_inverse, c1_m_valid,\nc1_m_data[47:0],\nc1_m_sof, c1_m_eof", ha="center", va="bottom", fontsize=8.8)
ax.add_patch(Polygon([(6.0, 9.25), (7.4, 8.75), (7.4, 7.75), (6.0, 7.25)], fc="#fdf3d0", ec="#333", lw=1.4, zorder=3))
ax.text(6.7, 8.25, "MUX\n2:1", ha="center", va="center", fontsize=11, weight="bold", zorder=4)
ax.add_patch(FancyBboxPatch((5.7, 6.3), 2.0, .55, boxstyle="round,pad=0.02,rounding_size=.1", fc="#fff", ec="#333", lw=1.2))
ax.text(6.7, 6.58, "sel = rx_busy", ha="center", va="center", fontsize=10.5, weight="bold")
arr(6.7, 6.9, 6.7, 7.9, c="#a33")
ax.text(6.85, 7.42, "0 → c0\n1 → c1", fontsize=8.5, color="#a33", va="center")
arr(7.45, 8.25, 10.0, 8.25)
ax.text(8.75, 8.35, "f_inverse, f_s_valid,\nf_s_data[47:0],\nf_s_sof, f_s_eof", ha="center", va="bottom", fontsize=8.8)
ax.text(10.1, 8.25, "ra ngoài hộp: vào fft_row_core", fontsize=10, va="center", color="#333")
ax.text(10.1, 7.45, "Bên không được chọn không đến được FFT:\nc1_m_ready = 0 và c1_s_valid = 0 khi sel = 0\n(và ngược lại khi sel = 1).", fontsize=9.2, va="center", color="#555")

# B. return path
ax.text(.4, 6.1, "B. Chiều về: kết quả của FFT đến cả hai bên, nhưng chỉ bên được chọn nhận tín hiệu hợp lệ", fontsize=12, weight="bold", va="center")
rows = [["c0_m_ready", "(NOT sel) AND f_s_ready", "FFT sẵn sàng nhận: chỉ báo cho otfs_tx khi sel = 0"],
        ["c1_m_ready", "sel AND f_s_ready", "chỉ báo cho otfs_rx khi sel = 1"],
        ["c0_s_valid", "(NOT sel) AND f_m_valid", "kết quả hợp lệ chỉ đến otfs_tx khi sel = 0"],
        ["c1_s_valid", "sel AND f_m_valid", "chỉ đến otfs_rx khi sel = 1"],
        ["c0_s_data, c1_s_data", "= f_m_data", "cả hai cùng nhìn thấy dữ liệu; bên nào s_valid = 1 mới lấy"],
        ["f_m_ready", "sel ? c1_s_ready : c0_s_ready", "bên được chọn quyết định có nhận kết quả hay chưa"]]
widths = [2.3, 3.1, 7.3]
t = ax.table(cellText=rows, colLabels=["Tín hiệu ra", "Công thức", "Ý nghĩa"], colWidths=[w / 15 for w in widths], cellLoc="left",
             bbox=[.45 / 15, (3.0 + .6) / 11.5, sum(widths) / 15, 2.5 / 11.5])
t.auto_set_font_size(False); t.set_fontsize(9.5); t.set_zorder(3)
for (r, c), cell in t.get_celld().items():
    cell.PAD = .03

# C. real words
ax.text(.4, 2.78, "C. Từ thật của hàng 0, frame 1, lúc phát (sel = 0, c0 được chọn, f_inverse = 1); mỗi từ {Q[47:24], I[23:0]}, 24 bit Q6.18", fontsize=11.5, weight="bold", va="center")
cells = [["gửi từ 0 (m_sof = 1)", "0", "1", word(row0[0]), "—", "0", "0"],
         ["gửi từ 1", "0", "1", word(row0[1]), "—", "0", "0"],
         ["gửi từ 7 (m_eof = 1)", "0", "1", word(row0[7]), "—", "0", "0"],
         ["nhận kết quả 0", "0", "—", "—", word(out[0]), "1", "0"],
         ["nhận kết quả 1", "0", "—", "—", word(out[1]), "1", "0"]]
widths = [2.6, .6, 1.2, 2.5, 2.5, 1.5, 1.5]
t2 = ax.table(cellText=cells, colLabels=["", "sel", "f_inverse", "f_s_data (vào FFT)", "f_m_data (ra FFT)", "c0_s_valid", "c1_s_valid"],
              colWidths=[w / 15 for w in widths], cellLoc="center", bbox=[.45 / 15, (1.0 + .6) / 11.5, sum(widths) / 15, 1.5 / 11.5])
t2.auto_set_font_size(False); t2.set_fontsize(9.2); t2.set_zorder(3)
ax.text(.45, .6, "Khi bộ thu chạy: sel = 1, c1 (otfs_rx) được chọn và f_inverse = c1_inverse = 0 (FFT thuận); mọi công thức ở B đổi chiều tương ứng.", fontsize=9.5, va="center", color="#555")
ax.text(.45, 0.0, "Nguồn: hàng 0 = ký hiệu 0..7 của seed 0x12345678; kết quả IFFT tính bằng model/fixed.py (đã khớp 8 mẫu thật của frame 1).\n"
        "Mux và cổng đọc từ fft_arbiter.v, sel = rx_busy từ otfs_core.v (chưa mô phỏng lại RTL).", fontsize=8.5, va="center", color="#444", linespacing=1.5)
fig.savefig("runs/demo_figure/fft_arbiter_inside.png", dpi=130, bbox_inches="tight")
print("ok", word(row0[0]), word(out[0]), word(out[1]))
