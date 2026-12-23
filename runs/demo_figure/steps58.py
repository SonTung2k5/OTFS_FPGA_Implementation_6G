"""Figure: steps 5-8 of one saved frame, decoded from the real packets. Run: python3 -m runs.demo_figure.steps58"""
from pathlib import Path
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from host.bridge import RESULT, TAP
from host.protocol import Op, decode

FRAME, FS = 7, 2e6  # frame 7 = doppler_three_tap, offset 8, mode R1
pk = {}
for line in Path("runs/20261214_questa/detector/uart.hex").read_text().split("\n"):
    if line:
        a, b = (decode(bytes.fromhex(h)) for h in line.split())
        if a.frame_id == FRAME and a.opcode in (Op.SET_CSI, Op.START_RX, Op.READ_RESULT, Op.READ_TAPS, Op.RELEASE):
            assert b.opcode == (a.opcode | 128) and b.payload[0] == 0
            pk[Op(a.opcode)] = a.payload, b.payload[1:]

hx = lambda b: b.hex(" ").upper()
csi = pk[Op.SET_CSI][0]
paths = list(TAP.iter_unpack(csi[1:]))
start = pk[Op.START_RX][0]
mode, iters, lam = start[0], start[1], int.from_bytes(start[2:], "little")
res = pk[Op.READ_RESULT][1]
bits, errors, tx, rx, ct, cr, flags, cg, count, sync = RESULT.unpack(res)
# check: the paths the FPGA reports are the ones the PC sent
assert csi[0] == count == 3 and pk[Op.READ_TAPS][1] == csi
assert (mode, sync, bits) == (1, 8, 256)

fig = plt.figure(figsize=(15, 17))
gs = fig.add_gridspec(4, 1, height_ratios=[1.25, 1, 1.9, .75], hspace=.25)

def panel(row, title, lines, cols, cells, widths):
    ax = fig.add_subplot(gs[row])
    ax.axis("off")
    ax.text(0, 1, title, weight="bold", fontsize=13, va="top", transform=ax.transAxes)
    h = ax.get_position().height * fig.get_figheight()  # panel height in inches
    for k, s in enumerate(lines):
        ax.text(0, 1 - (.42 + .27 * k) / h, s, fontsize=11, va="top", transform=ax.transAxes)
    top = 1 - (.5 + .27 * len(lines)) / h
    tall = .32 * (len(cells) + 1) / h
    t = ax.table(cellText=cells, colLabels=cols, colWidths=widths, cellLoc="center", bbox=[0, top - tall, sum(widths), tall])
    t.auto_set_font_size(False)
    t.set_fontsize(10.5)

panel(0, f"Step 5.  PC → FPGA: Channel information (lệnh 08 SET_CSI, {len(csi)} byte)",
      [f"Số đường : {hx(csi[:1])}"] + [f"Đường {n + 1}  : {hx(csi[1 + 12 * n:13 + 12 * n])}" for n in range(3)]
      + ["FPGA → PC: trạng thái 00 (OK)"],
      ["Đường", "Trễ (mẫu)", "Bước pha (số nguyên)", "Đổi ra Doppler (Hz)", "Gain I, Q (số nguyên)", "Gain = số / 16384"],
      [[str(n + 1), str(d), str(p), f"{p * FS / 2**32:+.1f}", f"{i}, {q}", f"{i / 16384:+.4f} {q / 16384:+.4f}j"]
       for n, (d, _, p, i, q) in enumerate(paths)], [.07, .1, .18, .18, .19, .2])

panel(1, f"Step 6.  PC → FPGA: Start of reception (lệnh 09 START_RX, {len(start)} byte)",
      [f"Byte     : {hx(start)}", "FPGA → PC: trạng thái 00 (OK). FPGA bắt đầu giải điều chế"],
      ["Trường", "Byte", "Giá trị", "Ý nghĩa"],
      [["Chế độ thu", hx(start[:1]), str(mode), "R1: bù bằng kênh PC gửi ở step 5"],
       ["Số vòng CG tối đa", hx(start[1:2]), str(iters), "Bộ tách sóng lặp tối đa 8 vòng"],
       ["Trọng số nhiễu λ", hx(start[2:]), f"{lam} (= {lam}/65536)", "Nhỏ nhất, vì kênh không có nhiễu"]],
      [.17, .15, .16, .4])

panel(2, f"Step 7.  FPGA → PC: Result (trả lời lệnh 0A READ_RESULT, {len(res)} byte)",
      [f"Byte: {hx(res[:16])}", f"      {hx(res[16:])}", "PC đọc thêm bảng đường truyền (lệnh 0D READ_TAPS): trùng với bảng ở step 5"],
      ["Trường", "Byte", "Giá trị", "Ý nghĩa"],
      [[name, hx(res[a:b]), str(v), note] for name, a, b, v, note in [
          ("Số bit kiểm tra", 0, 4, bits, "16 × 8 ô × 2 bit"),
          ("Số bit sai", 4, 8, errors, "BER = 0 trong frame này"),
          ("Chu kỳ phát", 8, 12, tx, f"{tx * 20 / 1000:.2f} µs ở 50 MHz"),
          ("Chu kỳ thu", 12, 16, rx, f"{rx * 20 / 1000:.2f} µs ở 50 MHz"),
          ("Giá trị bị cắt (phát)", 16, 20, ct, ""),
          ("Giá trị bị cắt (thu)", 20, 24, cr, ""),
          ("Cờ lỗi", 24, 28, flags, "0 = không lỗi"),
          ("Số vòng CG đã chạy", 28, 29, cg, ""),
          ("Số đường", 29, 30, count, ""),
          ("Offset frame", 30, 32, sync, "mẫu")]], [.19, .15, .1, .34])

panel(3, "Step 8.  PC → FPGA: Release of the frame (lệnh 0B RELEASE, không kèm dữ liệu)",
      ["FPGA → PC: trạng thái 00 (OK). Bộ đệm được giải phóng cho frame tiếp theo"],
      ["Lệnh", "Frame", "Trả lời"], [["0B", str(FRAME), "00 (OK)"]], [.1, .1, .15])

fig.text(.125, .07, "Nguồn: log gói của frame 7, mô phỏng RTL trên Questa (14/12/2026): kênh 3 đường Doppler, có training, offset 8, "
         "không nhiễu, chế độ R1. Chưa phải đo trên board.", fontsize=10)
fig.savefig("runs/demo_figure/steps58.png", dpi=150, bbox_inches="tight")
