"""Figure: prbs32 -> qpsk_mapper -> grid_ram with I/O, number formats, source files and real frame-1 data. Run: python3 -m runs.demo_figure.three_blocks"""
from pathlib import Path
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch
from host.protocol import Op, decode
from model.prbs import prbs_bits

SEED, M, N = 0x12345678, 16, 8  # frame 1 of the saved Questa run, small configuration
for line in Path("runs/20261212-193805_questa/uart.hex").read_text().split("\n"):
    a = decode(bytes.fromhex(line.split()[0])) if line else None
    if a and a.opcode == Op.START_TX:
        break
assert a.frame_id == 1 and a.payload == SEED.to_bytes(4, "little") + b"\0"  # packet bytes 78 56 34 12 | 00
bits = prbs_bits(SEED, 2 * M * N)
w24 = lambda b: 0xFE0000 if b else 0x020000  # qpsk_mapper.v
sym = [(int(bits[2 * i]), int(bits[2 * i + 1])) for i in range(M * N)]  # (bI, bQ), first bit of the pair is I

fig, ax = plt.subplots(figsize=(15, 11.2))
Y0, Y1 = .3, 11.3
ax.set_xlim(0, 15); ax.set_ylim(Y0, Y1); ax.axis("off")
GREEN, BLUE, YEL = "#e7f4e8", "#e3eefb", "#fdf3d0"

def box(x, y, w, h, fc, lines, fs=9.3, ec="#333"):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0.02,rounding_size=.12", fc=fc, ec=ec, lw=1.4))
    for k, (t, kw) in enumerate(lines):
        ax.text(x + .15, y + h - .2 - .295 * k, t, va="top", fontsize=kw.get("fs", fs), weight=kw.get("w", "normal"), color=kw.get("c", "black"))

def arrow(x0, y0, x1, y1):
    ax.annotate("", (x1, y1), (x0, y0), arrowprops=dict(arrowstyle="-|>", lw=1.8, color="#222"))

B, C = {"w": "bold"}, {"c": "#555"}
ax.text(0, 11.2, "Ba khối đầu của otfs_core: prbs32 → qpsk_mapper → grid_ram (frame 1, cấu hình nhỏ 16 × 8)", fontsize=15, weight="bold", va="top")

# row 1: where the seed comes from
box(.3, 9.35, 4.4, 1.15, BLUE, [("PC  (chương trình Python)", {"w": "bold", "fs": 10.5}), ("host/bridge.py:277  seed = args.seed + index", {}),
                                ("host/bridge.py:148  gửi START_TX: pack('<IB', seed, train)", {"fs": 8})])
box(5.3, 9.35, 4.4, 1.15, "#f6f6f6", [("Gói START_TX trên dây RS-232", {"w": "bold", "fs": 10.5}), ("dữ liệu 5 byte:   78 56 34 12 | 00", {}),
                                      ("seed 32 bit (byte thấp trước) + training 1 byte", C)])
box(10.3, 9.35, 4.4, 1.15, GREEN, [("FPGA: frame_ctrl", {"w": "bold", "fs": 10.5}), ("rtl/board/frame_ctrl.v:142  tx_seed = pb[31:0]", {"fs": 8.6}),
                                   ("rtl/board/frame_ctrl.v:141  tx_start (1 chu kỳ)", {"fs": 8.6})])
arrow(4.7, 9.9, 5.3, 9.9); arrow(9.7, 9.9, 10.3, 9.9)
ax.plot([12.5, 12.5, 2.5], [9.35, 8.85, 8.85], color="#222", lw=1.8)
ax.annotate("", (2.5, 8.55), (2.5, 8.85), arrowprops=dict(arrowstyle="-|>", lw=1.8, color="#222"))
ax.text(7.5, 8.95, "vào otfs_core qua cổng tx_seed[31:0] và tx_start  (rtl/common/otfs_core.v:18, 109)", ha="center", fontsize=9.3, style="italic")

# row 2: the three blocks
bx = [.3, 5.3, 10.3]
box(bx[0], 5.35, 4.4, 3.1, GREEN, [("① prbs32    [chạy trong FPGA]", {"w": "bold", "fs": 10.5}), ("rtl/tx/prbs32.v · gọi ở otfs_core.v:109", {"c": "#1a4f9c", "fs": 8.8}),
    ("VÀO:  start (1 bit), seed[31:0] (u32), m_ready", {}), ("RA:   m_data[1:0] = {bQ, bI}, m_index[6:0]", {}), ("         m_valid, m_sof, m_eof", {}),
    ("Trong: thanh ghi s 32 bit không dấu;", {}), ("mỗi bước dịch phải 1 bit, XOR 0x80200003", {}), ("Cùng cặp bit cũng ghi vào ref_bit_ram (đếm lỗi)", {}),
    ("Cùng việc, trên PC: model/prbs.py:7 (chỉ so sánh)", {"c": "#555", "fs": 8.4})])
box(bx[1], 5.35, 4.4, 3.1, GREEN, [("② qpsk_mapper    [chạy trong FPGA]", {"w": "bold", "fs": 10.5}), ("rtl/tx/qpsk_mapper.v · gọi ở otfs_core.v:113", {"c": "#1a4f9c", "fs": 8.8}),
    ("VÀO:  s_valid, s_data[1:0], s_index[6:0]", {}), ("RA:   m_data[47:0] = {Q[47:24], I[23:0]}", {}), ("         m_valid, m_index[6:0]", {}),
    ("Mỗi trục: 24 bit bù hai, Q6.18", {}), ("bit 0 → 0x020000 (+0.5), 1 → 0xFE0000 (−0.5)", {}), ("Trễ 1 chu kỳ clock", {}),
    ("Cùng việc, trên PC: model/iq.py:7 (chỉ so sánh)", {"c": "#555", "fs": 8.4})])
box(bx[2], 5.35, 4.4, 3.1, YEL, [("③ grid_ram    [RAM trong FPGA]", {"w": "bold", "fs": 10.5}), ("rtl/common/frame_ram.v · gọi ở otfs_core.v:211", {"c": "#1a4f9c", "fs": 8.8}),
    ("VÀO (cổng A): a_we = map_valid,", {}), ("          a_addr = map_index, a_wdata = map_data", {}),
    ("128 từ × 48 bit = 6144 bit (lớn: 4096 từ)", {}), ("Địa chỉ i → hàng m = i // 8, cột n = i % 8", {}),
    ("Chỉ ghi ở trạng thái T_FILL; sau đó otfs_tx dùng", {}), ("Cùng việc, trên PC: model/otfs.py:9 (chỉ so sánh)", {"c": "#555", "fs": 8.4})])
arrow(4.7, 6.9, 5.3, 6.9); arrow(9.7, 6.9, 10.3, 6.9)
ax.text(2.5, 5.12, "① → ②:  m_data[1:0] (2 bit) + m_index (7 bit)", ha="center", fontsize=9, va="center")
ax.text(7.5, 5.12, "② → ③:  m_data[47:0] (2 × 24 bit Q6.18) + m_index", ha="center", fontsize=9, va="center")

# row 3: real data
ax.text(0, 4.72, "Dữ liệu thật: 8 ký hiệu đầu (mỗi ký hiệu dùng 2 bit liên tiếp: bit đầu cho I, bit sau cho Q)", fontsize=12, weight="bold", va="center")
cells = []
for i in range(8):
    bi, bq = sym[i]
    i24, q24 = w24(bi), w24(bq)
    cells.append([str(i), f"{bq}{bi}  (bQ={bq}, bI={bi})", f"{i}", f"0x{q24 << 24 | i24:012X}", f"{'−' if bi else '+'}0.5  {'−' if bq else '+'}0.5j", f"{i}  =  0x{i:02X}", f"({i // N}, {i % N})"])
widths = [.5, 2.2, 1.3, 2.4, 1.8, 2.2, 1.4]
t = ax.table(cellText=cells, colLabels=["i", "① m_data {bQ,bI}", "① m_index", "② m_data[47:0] = {Q,I}", "giá trị thật", "③ a_addr (ghi)", "ô (m, n)"],
             colWidths=[w / 15 for w in widths], cellLoc="center", bbox=[0, (1.55 - Y0) / (Y1 - Y0), sum(widths) / 15, 2.9 / (Y1 - Y0)])
t.auto_set_font_size(False); t.set_fontsize(9.3)
ax.text(0, 1.3, "Thứ tự thời gian: ① phát ký hiệu i ở chu kỳ t; ② đổi sang 48 bit và phát ở chu kỳ t + 1; ③ ghi vào ô i cùng chu kỳ t + 1.\n"
        "Mỗi chu kỳ một ký hiệu, nên 128 ký hiệu chiếm hơn 128 chu kỳ một chút (suy ra từ mã, chưa đo).", fontsize=8.8, va="top", linespacing=1.5)
ax.text(0, .75, "Nguồn: gói START_TX lấy từ log mô phỏng Questa (frame 1); bit tính bằng model/prbs.py và từ 48 bit theo quy tắc trong qpsk_mapper.v (chưa mô phỏng lại RTL).\n"
        "Dòng và tên file tính trên cây mã hiện tại.", fontsize=8.6, va="top", color="#444", linespacing=1.5)
fig.savefig("runs/demo_figure/three_blocks.png", dpi=130, bbox_inches="tight")
print("ok", [r[3] for r in cells])
