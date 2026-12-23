"""Figure: step 1 (Start TX) of one saved frame, decoded from the real packet. Run: python3 -m runs.demo_figure.start_tx"""
from pathlib import Path
from zlib import crc32
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch
from host.protocol import HEADER, Op, cobs_decode, decode

FRAME = 1  # frame 1 of the Questa identity run (same run as convert.png)
for line in Path("runs/20261212-193805_questa/uart.hex").read_text().split("\n"):
    if line:
        wa, wb = (bytes.fromhex(h) for h in line.split())
        a, b = decode(wa), decode(wb)
        if a.frame_id == FRAME and a.opcode == Op.START_TX:
            break
raw = cobs_decode(wa[:-1])
head, data, crc = raw[:12], raw[12:-4], raw[-4:]
ver, op, seq, fid, ln, _ = HEADER.unpack(head)
seed, train = int.from_bytes(data[:4], "little"), data[4]
assert crc32(raw[:-4]).to_bytes(4, "little") == crc and (ver, op, ln) == (1, 2, 5) and b.payload == b"\0"

fig, ax = plt.subplots(figsize=(15, 8.6))
ax.set_xlim(0, 15); ax.set_ylim(.3, 9.5); ax.axis("off")

def box(x, y, w, h, fc, text, fs=11, bold=False):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0.02,rounding_size=.12", fc=fc, ec="#333", lw=1.2))
    ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", fontsize=fs, weight="bold" if bold else "normal")

def arrow(x0, y0, x1, y1, text="", dy=.18):
    ax.annotate("", (x1, y1), (x0, y0), arrowprops=dict(arrowstyle="-|>", lw=1.8, color="#222"))
    if text:
        ax.text((x0 + x1) / 2, (y0 + y1) / 2 + dy, text, ha="center", fontsize=10.5)

ax.text(0, 9.4, "Step 1.  PC → FPGA: Start of transmission (lệnh 02 START_TX)", fontsize=15, weight="bold", va="top")

# devices
box(0, 7.0, 4.6, 2.0, "#e8f1fb", "PC (chương trình Python)\n\nTạo lệnh cho frame mới:\n"
    f"frame ID = {fid}   seed = 0x{seed:08X}\ntraining = {train} (tắt)", 11.5)
box(10.4, 7.0, 4.6, 2.0, "#e7f4e8", "FPGA DE2-115\n\nNhận lệnh qua UART,\nkiểm tra gói, rồi bắt đầu\nsinh mẫu phát cho frame này", 11.5)
arrow(4.7, 8.3, 10.3, 8.3, f"gói {len(wa)} byte trên dây RS-232, 115200 baud", .2)
arrow(10.3, 7.6, 4.7, 7.6, "trả lời: lệnh 82, trạng thái 00 (OK)", -.42)

# packet layout, before COBS
HDR, DAT, CRCC = "#fde9c8", "#cfe8ff", "#e5e5e5"
fields = [("Version", head[0:1], HDR, "= 1"), ("Lệnh", head[1:2], HDR, "START\nTX"), ("Seq", head[2:4], HDR, f"{seq}"),
          ("Frame ID", head[4:8], HDR, f"{fid}"), ("Độ dài", head[8:10], HDR, f"{ln} byte"), ("Dự trữ", head[10:12], HDR, "= 0"),
          ("Seed", data[:4], DAT, f"0x{seed:08X}\n(byte thấp trước)"), ("Training", data[4:], DAT, "0 = tắt"),
          ("CRC32", crc, CRCC, "kiểm tra lỗi")]
ax.text(0, 6.45, f"Nội dung gói trước khi mã hóa COBS: {len(raw)} byte = header 12 + dữ liệu 5 + CRC 4", fontsize=12, weight="bold", va="center")
cw, x, y = .62, .3, 4.6
for name, bs, c, note in fields:
    w = cw * len(bs)
    ax.add_patch(plt.Rectangle((x, y), w, .6, fc=c, ec="#333", lw=1.2))
    for i, v in enumerate(bs):
        ax.text(x + cw * (i + .5), y + .3, f"{v:02X}", ha="center", va="center", fontsize=11, family="monospace")
        if i:
            ax.plot([x + cw * i] * 2, [y, y + .6], color="#777", lw=.6)
    ax.text(x + w / 2, y + .8, name, ha="center", fontsize=10, weight="bold")
    ax.text(x + w / 2, y - .1, note, ha="center", va="top", fontsize=8.8)
    x += w
for lab, c, x0, x1 in [("header", HDR, .3, .3 + 12 * cw), ("dữ liệu", DAT, .3 + 12 * cw, .3 + 17 * cw), ("CRC", CRCC, .3 + 17 * cw, .3 + 21 * cw)]:
    ax.plot([x0, x1], [y + 1.2, y + 1.2], color="#333", lw=1.4)
    ax.text((x0 + x1) / 2, y + 1.3, lab, ha="center", fontsize=10, style="italic")

# wire bytes
ax.text(0, 3.1, f"Byte thực sự gửi trên dây ({len(wa)} byte): COBS bỏ mọi byte 00 trong gói, byte 00 cuối là dấu kết thúc", fontsize=12, weight="bold", va="center")
wx = .3
for i, v in enumerate(wa):
    ax.add_patch(plt.Rectangle((wx + .62 * i, 2.25), .62, .6, fc="#f6d6d6" if v == 0 else "white", ec="#333", lw=1))
    ax.text(wx + .62 * (i + .5), 2.55, f"{v:02X}", ha="center", va="center", fontsize=10.5, family="monospace")

# FPGA side
ax.text(0, 1.2, "Trong FPGA:  uart_rx → byte_fifo → packet_endpoint (kiểm tra CRC, độ dài, phiên bản) → frame_ctrl (lưu frame ID, IDLE → MAKE_TX)"
        "\n→ otfs_core:  seed nạp vào prbs32 (sinh bit ngẫu nhiên);  training = 0 nên training_gen không ghi 4096 mẫu đầu frame",
        fontsize=10.5, va="center")
fig.text(.02, .015, "Nguồn: log gói của frame 1, mô phỏng RTL trên Questa (12/12/2026), kênh lý tưởng. Chưa phải đo trên board.", fontsize=9.5)
fig.savefig("runs/demo_figure/start_tx.png", dpi=130, bbox_inches="tight")
print("ok", wa.hex(" "), "|", raw.hex(" "))
