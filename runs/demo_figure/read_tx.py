"""Figure: step 2 (Read TX) of the same saved frame as start_tx.png. Run: python3 -m runs.demo_figure.read_tx"""
from pathlib import Path
import struct
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch
from host.bridge import STATUS
from host.protocol import Op, decode

FRAME = 1
pk = {Op.GET_STATUS: [], Op.READ_TX: []}
for line in Path("runs/20261212-193805_questa/uart.hex").read_text().split("\n"):
    if line:
        a, b = (decode(bytes.fromhex(h)) for h in line.split())
        if a.opcode in pk and (a.frame_id == FRAME or a.opcode == Op.GET_STATUS) and b.payload[0] == 0:
            pk[Op(a.opcode)].append((a, b))
(sa, sb), = pk[Op.GET_STATUS][:1]
state, fid, ready, got, linkerr = STATUS.unpack(sb.payload[1:])
reqs = [(struct.unpack("<IH", a.payload), b.payload[1:]) for a, b in pk[Op.READ_TX]]
tx = b""
for (off, size), data in reqs:
    assert struct.unpack_from("<I", data)[0] == off and len(data) == 4 + size and off == len(tx)
    tx += data[4:]
assert (state, fid, ready, got, linkerr) == (2, FRAME, 576, 0, 0) and len(tx) == ready == 144 * 4

fig, ax = plt.subplots(figsize=(15, 10.6))
ax.set_xlim(0, 15); ax.set_ylim(0, 10.6); ax.axis("off")

def box(x, y, w, h, fc, text, fs=11, bold=False):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0.02,rounding_size=.12", fc=fc, ec="#333", lw=1.2))
    ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", fontsize=fs, weight="bold" if bold else "normal")

def arrow(x0, y0, x1, y1, text="", dy=.16, fs=10.5):
    ax.annotate("", (x1, y1), (x0, y0), arrowprops=dict(arrowstyle="-|>", lw=1.7, color="#222"))
    if text:
        ax.text((x0 + x1) / 2, (y0 + y1) / 2 + dy, text, ha="center", fontsize=fs)

def table(x, y, cells, widths, head, fs=10.5):
    t = ax.table(cellText=cells, colLabels=head, colWidths=widths, cellLoc="center", bbox=[x / 15, y / 10.6, sum(widths) / 15, .42 * (len(cells) + 1) / 10.6])
    t.auto_set_font_size(False); t.set_fontsize(fs)

hx = lambda b: b.hex(" ").upper()
ax.text(0, 10.45, "Step 2.  FPGA → PC: Read of the transmitted samples (lệnh 04 READ_TX)", fontsize=15, weight="bold", va="top")

# A. continuation of step 1
ax.text(0, 9.7, "A. Nối từ bước 1: FPGA sinh mẫu xong thì báo sẵn sàng, PC hỏi trạng thái trước khi đọc", fontsize=12, weight="bold", va="center")
for x, fc, t in [(0, "#f0f0f0", "IDLE\n(nhận START_TX ở bước 1)"), (4.1, "#fdf3d0", "MAKE_TX\notfs_core sinh 144 mẫu\nghi vào TX RAM"), (8.2, "#e7f4e8", "TX_READY (trạng thái 2)\n576 byte sẵn sàng để đọc")]:
    box(x, 8.45, 3.4, .95, fc, t, 10.5)
arrow(3.45, 8.92, 4.05, 8.92); arrow(7.55, 8.92, 8.15, 8.92)
box(12.1, 8.45, 2.9, .95, "#e8f1fb", "PC hỏi: GET_STATUS\n(lệnh 03, không kèm dữ liệu)", 10.5)
arrow(12.05, 8.92, 11.65, 8.92)
ax.text(0, 8.05, f"FPGA trả lời trạng thái 00 (OK) + 17 byte: {hx(sb.payload[1:])}", fontsize=10.5, va="center")
table(0, 5.2, [[hx(sb.payload[1:2]), str(state), "TX_READY: được phép đọc"], [hx(sb.payload[2:6]), str(fid), "frame ID đang xử lý"],
                [hx(sb.payload[6:10]), f"{ready} (0x{ready:X})", f"{ready // 4} mẫu × 4 byte = 576 byte sẵn sàng"],
                [hx(sb.payload[10:14]), str(got), "chưa nhận mẫu nào từ PC"], [hx(sb.payload[14:]), str(linkerr), "chưa có lỗi đường truyền"]],
      [1.9, 1.7, 4.2], ["Byte", "Giá trị", "Ý nghĩa"])

# B. two reads
ax.text(0, 4.7, "B. PC đọc 576 byte bằng 2 lệnh READ_TX, vì mỗi gói chứa tối đa 512 byte mẫu", fontsize=12, weight="bold", va="center")
rows = []
for k, ((off, size), data) in enumerate(reqs, 1):
    rq = struct.pack("<IH", off, size)
    rows.append([f"Lần {k}", f"PC → FPGA: {hx(rq)}", f"offset {off}, độ dài {size} byte", f"FPGA → PC: 00 | {hx(data[:4])} | {size} byte mẫu",
                 f"{len(data) + 1} byte: 1 + 4 + {size}"])
table(0, 3.15, rows, [.7, 3.2, 2.9, 4.6, 2.5], ["", "Yêu cầu (6 byte)", "Ý nghĩa", "Trả lời", "Kích thước"], 9.8)
ax.text(0, 2.75, f"PC nối 2 phần: {reqs[0][0][1]} + {reqs[1][0][1]} = {len(tx)} byte = {len(tx) // 4} mẫu (I, Q). Đây là dữ liệu của hình 1 ở bước 'Convert'.", fontsize=10.5, va="center")

# C. sample layout
ax.text(0, 2.2, "C. Mỗi mẫu 4 byte, little-endian: I (2 byte) rồi Q (2 byte), số nguyên có dấu Q2.14", fontsize=12, weight="bold", va="center")
cw = .6
for n in range(3):
    s = tx[4 * n:4 * n + 4]
    i, q = struct.unpack("<hh", s)
    x0 = 0 + n * 5.0
    for j, (v, c) in enumerate(zip(s, ["#fde9c8", "#fde9c8", "#cfe8ff", "#cfe8ff"])):
        ax.add_patch(plt.Rectangle((x0 + cw * j, 1.0), cw, .55, fc=c, ec="#333", lw=1.1))
        ax.text(x0 + cw * (j + .5), 1.275, f"{v:02X}", ha="center", va="center", fontsize=11, family="monospace")
    ax.text(x0 + cw, 1.7, f"Mẫu {n}", ha="center", fontsize=10, weight="bold")
    ax.text(x0, .8, f"I = 0x{i & 0xFFFF:04X} = {i}\n  = {i / 16384:+.4f}", fontsize=9.5, va="top")
    ax.text(x0 + 2.3, .8, f"Q = 0x{q & 0xFFFF:04X} = {q}\n  = {q / 16384:+.4f}", fontsize=9.5, va="top")
ax.text(15, 2.2, "→ bước 3: PC đổi ra số phức rồi áp kênh", fontsize=10.5, ha="right", va="center", weight="bold")
fig.text(.02, .008, "Nguồn: log gói của frame 1, mô phỏng RTL trên Questa (12/12/2026), kênh lý tưởng. Chưa phải đo trên board.", fontsize=9.5)
fig.savefig("runs/demo_figure/read_tx.png", dpi=130, bbox_inches="tight")
print("ok", reqs[0][0], reqs[1][0], hx(tx[:12]))
