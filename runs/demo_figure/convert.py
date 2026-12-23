"""Figure: received I/Q bytes of one saved frame -> complex values. Run: python3 -m runs.demo_figure.convert"""
import struct
from pathlib import Path
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
from host.protocol import Op, decode
from model.iq import iq_to_complex, unpack_iq

run = Path("runs/20261212-193805_questa")
# TX I/Q bytes the PC read from the FPGA for frame 1, taken from the UART trace
tx = bytearray()
for line in (run / "uart.hex").read_text().split("\n"):
    if line:
        reply = decode(bytes.fromhex(line.split()[1]))
        if reply.opcode == (Op.READ_TX | 128) and reply.frame_id == 1:
            tx += reply.payload[5:]
raw = bytes(tx)
# check: the saved RX window is the same data plus zero padding (identity channel)
saved = (run / "identity/1_rx.iq").read_bytes()
assert saved[:len(raw)] == raw and not any(saved[len(raw):]), "trace and .iq file differ"

q = unpack_iq(raw)
x = iq_to_complex(q)
fig = plt.figure(figsize=(15, 11))
g = fig.add_gridspec(3, 2, height_ratios=[1, 1.05, 1.4], width_ratios=[1.5, 1], hspace=.45, wspace=.2)

ax = fig.add_subplot(g[0, :])
ax.set_title(f"1. Dữ liệu ngẫu nhiên PC nhận từ FPGA: {len(raw)} byte = {len(q)} mẫu (I, Q) 16 bit", loc="left", weight="bold")
ax.plot(q[:, 0], lw=1, label="I")
ax.plot(q[:, 1], lw=1, label="Q")
ax.axvspan(-.5, 3.5, color="orange", alpha=.3, label="4 mẫu ở bảng dưới")
ax.set(xlabel="Chỉ số mẫu", ylabel="Số nguyên 16 bit", xlim=(-1, len(q)))
ax.legend(ncol=3, loc="upper right", fontsize=9)

ax = fig.add_subplot(g[1, :])
ax.axis("off")
ax.set_title("2. Đổi sang số phức:  4 byte → ghép byte thấp trước (little-endian, có dấu) → chia 16384 → I + jQ", loc="left", weight="bold")
rows = []
for n in range(4):
    b = raw[4 * n:4 * n + 4]
    i, k = struct.unpack("<hh", b)
    assert (i, k) == tuple(q[n])
    hexi = lambda p: f"{p[1]:02X}{p[0]:02X}"
    rows.append([str(n), b.hex(" ").upper(), f"0x{hexi(b[:2])}  0x{hexi(b[2:])}", f"{i}, {k}",
                 f"{i}/16384, {k}/16384", f"{x[n].real:+.4f} {x[n].imag:+.4f}j"])
t = ax.table(cellText=rows, colLabels=["Mẫu", "4 byte nhận được", "Ghép byte (I, Q)", "Số nguyên (I, Q)", "Chia 16384", "Số phức"],
             colWidths=[.06, .18, .18, .15, .24, .19], loc="center", cellLoc="center")
t.auto_set_font_size(False)
t.set_fontsize(10.5)
t.scale(1, 1.7)

ax = fig.add_subplot(g[2, 0])
ax.plot(x.real, label="Phần thực", lw=1)
ax.plot(x.imag, label="Phần ảo", lw=1)
ax.set_title(f"3. Kết quả: {len(x)} giá trị phức", loc="left", weight="bold")
ax.set(xlabel="Chỉ số mẫu", ylabel="Giá trị")
ax.legend(loc="upper right", fontsize=9)

ax = fig.add_subplot(g[2, 1])
ax.scatter(x.real, x.imag, s=18, alpha=.6)
for n in range(4):
    ax.annotate(str(n), (x[n].real, x[n].imag), xytext=(5, 5), textcoords="offset points", weight="bold", color="darkorange")
ax.set(xlabel="Phần thực", ylabel="Phần ảo", aspect="equal")
ax.set_title("Trên mặt phẳng phức", loc="left", weight="bold")
ax.grid(alpha=.3)

fig.text(.125, .045, "Nguồn: frame 1, cấu hình 16×8, kênh identity, mô phỏng RTL trên Questa (12/12/2026), seed 0x12345678. Chưa phải đo trên board.", fontsize=10)
fig.savefig("runs/demo_figure/convert.png", dpi=150, bbox_inches="tight")
