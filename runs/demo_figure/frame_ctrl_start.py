"""Figure: what frame_ctrl does with a START_TX packet (rtl/board/frame_ctrl.v). Run: python3 -m runs.demo_figure.frame_ctrl_start"""
from pathlib import Path
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch
from host.protocol import Op, decode

for line in Path("runs/20261212-193805_questa/uart.hex").read_text().split("\n"):  # frame 1, same packet as start_tx.png
    a = decode(bytes.fromhex(line.split()[0])) if line else None
    if a and a.opcode == Op.START_TX:
        break
seed, train = int.from_bytes(a.payload[:4], "little"), a.payload[4]
assert (a.frame_id, len(a.payload), seed, train) == (1, 5, 0x12345678, 0)

fig, ax = plt.subplots(figsize=(15, 10.8))
ax.set_xlim(0, 15); ax.set_ylim(.3, 10.7); ax.axis("off")

def box(x, y, w, h, fc, text, fs=11):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0.02,rounding_size=.1", fc=fc, ec="#333", lw=1.2))
    ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", fontsize=fs, weight="bold")

def lines(x, y, rows, fs=10.5, step=.3):
    for k, r in enumerate(rows):
        ax.text(x, y - step * k, r, fontsize=fs, va="top")

ax.text(0, 10.6, "frame_ctrl: từ gói START_TX đến lệnh bắt đầu sinh mẫu (rtl/board/frame_ctrl.v)", fontsize=15, weight="bold", va="top")
rows = [("P_IDLE", "#f0f0f0", 8.85, 9.85), ("P_LOAD", "#fdf3d0", 7.15, 8.45), ("P_EVAL", "#e8f1fb", 4.45, 6.75),
        ("P_ACCEPT", "#e7f4e8", 2.55, 4.05), ("P_RESPOND", "#f6e6e6", 1.15, 2.15)]
for name, fc, y0, y1 in rows:
    box(0, y0, 2.6, y1 - y0, fc, name)
for k in range(4):  # arrows between phase boxes
    ax.annotate("", (1.3, rows[k + 1][3] + .01), (1.3, rows[k][2] - .01), arrowprops=dict(arrowstyle="-|>", lw=1.5, color="#222"))

# IDLE
lines(2.9, 9.75, ["Chờ: packet_endpoint đã kiểm tra xong gói (CRC, độ dài, phiên bản) và đường trả lời đang rảnh (req_valid = 1, rsp_busy = 0).",
                  "Đầu vào của gói này: opcode 02 (START_TX), seq 1, frame ID 1, độ dài dữ liệu 5 byte."], 10.3)

# LOAD
lines(2.9, 8.35, ["Đọc 6 byte đầu của dữ liệu từ bộ đệm gói vào thanh ghi pb (48 bit, byte đầu ở pb[7:0]). START_TX chỉ có 5 byte hợp lệ:"], 10.3)
cw, x0, y0 = .5, 3.0, 7.3
parts = [("78", "#cfe8ff"), ("56", "#cfe8ff"), ("34", "#cfe8ff"), ("12", "#cfe8ff"), ("00", "#fde9c8"), ("--", "#eee")]
for k, (v, c) in enumerate(parts):
    ax.add_patch(plt.Rectangle((x0 + cw * k, y0), cw, .42, fc=c, ec="#333", lw=1))
    ax.text(x0 + cw * (k + .5), y0 + .21, v, ha="center", va="center", fontsize=11, family="monospace")
ax.text(x0, y0 - .08, "seed = pb[31:0] = 0x12345678", fontsize=9.5, ha="left", va="top")
ax.text(x0 + 4.5 * cw, y0 + .55, "pb[32] training = 0", fontsize=9.5, ha="left", va="bottom", color="#a55")
ax.text(x0 + 6.1 * cw, y0 + .21, "byte thứ 6 không thuộc gói: bỏ qua; byte 5: training (bit 0), bit 1-7 phải bằng 0", fontsize=9.5, va="center")

# EVAL
ax.text(2.9, 6.74, "Kiểm tra theo thứ tự 1 → 6, gặp lỗi đầu tiên là dừng, không ghi gì:", fontsize=10.5, va="top")
cells = [["1", "Frame ID khác 0", "1", "đạt", "3  BAD_FRAME_ID"],
         ["2", "Đang ở trạng thái IDLE", "IDLE", "đạt", "1  BAD_STATE (5 BUSY nếu core đang chạy)"],
         ["3", "Độ dài dữ liệu = 5", "5", "đạt", "2  BAD_ARG"],
         ["4", "Seed khác 0", "0x12345678", "đạt", "2  BAD_ARG"],
         ["5", "Bit dự trữ pb[39:33] = 0", "0", "đạt", "2  BAD_ARG"],
         ["6", "Training chỉ khi bản build có training", "training = 0", "đạt", "2  BAD_ARG"]]
widths = [.4, 3.4, 1.7, .8, 4.5]
t = ax.table(cellText=cells, colLabels=["", "Kiểm tra", "Giá trị ở frame 1", "Kết quả", "Nếu sai, trả mã lỗi"], colWidths=[w / 15 for w in widths],
             cellLoc="center", bbox=[2.9 / 15, (4.5 - .3) / 10.4, sum(widths) / 15, 1.8 / 10.4])
t.auto_set_font_size(False); t.set_fontsize(9.5)

# ACCEPT
lines(2.9, 3.95, ["Một chu kỳ clock. Nếu mọi kiểm tra đạt (st = OK):",
                  "   tx_start = 1 trong 1 chu kỳ: prbs32 nạp s ← tx_seed = pb[31:0] = 0x12345678   (tx_seed luôn nối với pb, nhưng prbs32 chỉ lấy khi có tx_start)",
                  "   active_frame_id ← 1,   train ← pb[32] = 0   (tx_train)",
                  "   fsm_state: IDLE → MAKE_TX   (otfs_core bắt đầu sinh 144 mẫu)",
                  "Nếu có kiểm tra sai: không có tx_start, không ghi thanh ghi nào, chỉ trả mã lỗi."], 10.3)

# RESPOND
lines(2.9, 2.05, ["Gói trả lời: lệnh 82 (02 + 0x80), seq 1, frame ID 1, độ dài 1, dữ liệu 00 (OK).",
                  "Sau đó, khi otfs_core báo tx_done: fsm_state MAKE_TX → TX_READY (trạng thái 2); đó là lúc PC đọc được mẫu ở bước 2."], 10.3)
fig.text(.02, .008, "Nguồn: giá trị của frame 1 trong log gói của mô phỏng Questa (12/12/2026); luồng điều khiển đọc từ frame_ctrl.v (chưa mô phỏng lại).", fontsize=9.5)
fig.savefig("runs/demo_figure/frame_ctrl_start.png", dpi=130, bbox_inches="tight")
print("ok")
