# Draws study_system.png for docs/STUDY_GUIDE.md: python3 docs/diagrams/study_system.py
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch

fig, ax = plt.subplots(figsize=(12, 9.4))
ax.set_xlim(0, 120)
ax.set_ylim(0, 94)
ax.axis("off")
W, H = 16, 7
BLUE, GREEN, YELLOW, PINK, GREY = "#dae8fc", "#d5e8d4", "#fff2cc", "#f8cecc", "#e8e8e8"


def box(x, y, text, color, w=W, h=H):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0,rounding_size=1", fc=color, ec="#444"))
    ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", fontsize=10.5)


def arrow(*points, both=False):
    for a, b in zip(points[:-2], points[1:-1]):
        ax.plot([a[0], b[0]], [a[1], b[1]], color="#222", lw=1.3)
    ax.annotate("", points[-1], points[-2],
                arrowprops=dict(arrowstyle="<|-|>" if both else "-|>", color="#222", lw=1.3, shrinkA=0, shrinkB=0))


def group(y, h, title, title_y=None):
    ax.add_patch(FancyBboxPatch((1, y), 118, h, boxstyle="square,pad=0", fc="none", ec="#888", ls="--"))
    ax.text(2.5, title_y or y + h - 2.5, title, fontsize=11.5, weight="bold", va="center")


def chain(y, items, color):
    for i, text in enumerate(items):
        x = 3 + 23.5 * i
        box(x, y, text, color)
        if i:
            arrow((x - 7.5, y + H / 2), (x, y + H / 2))


box(34, 85, "PC: host/bridge.py + mô hình kênh\n(trễ, Doppler, nhiễu, offset)", GREY, w=52, h=8)

group(59, 21, "DE2-115: đường UART và điều khiển", title_y=60)
box(14, 68, "uart_rx", GREEN)
box(37, 68, "byte_fifo (RX)", YELLOW)
box(60, 61, "packet_endpoint", BLUE, h=14)
box(83, 61, "frame_ctrl", BLUE, h=14)
box(14, 61, "uart_tx", GREEN, h=6)
box(37, 61, "byte_fifo (TX)", YELLOW, h=6)
arrow((30, 71.5), (37, 71.5))
arrow((53, 71.5), (60, 71.5))
arrow((60, 64), (53, 64))
arrow((37, 64), (30, 64))
arrow((76, 68), (83, 68), both=True)
arrow((34, 89), (22, 89), (22, 75))
ax.text(23, 82.5, "UART 115200 8N1\nlệnh, I/Q thu", fontsize=9.5)
arrow((14, 64), (7, 64), (7, 91), (34, 91))
ax.text(8, 83.5, "trả lời,\nI/Q phát,\nkết quả", fontsize=9.5)
arrow((86, 89), (104, 89), (104, 80))
ax.text(89, 85.5, "USB-Blaster\nJTAG: .sof", fontsize=9.5)

group(29, 26, "otfs_core: chuỗi phát")
chain(43.5, ["prbs32", "qpsk_mapper", "grid_ram", "otfs_tx\n(IFFT theo hàng)", "cp_insert"], GREEN)
box(73.5, 31, "iq_quant", GREEN)
box(50, 31, "tx_ram", YELLOW)
box(14, 31, "training_gen\n(tùy chọn)", PINK)
arrow((105, 43.5), (105, 34.5), (89.5, 34.5))
arrow((73.5, 34.5), (66, 34.5))
arrow((30, 34.5), (50, 34.5))
ax.text(40, 35.8, "ghi trước", fontsize=9.5, ha="center")

group(3, 23, "otfs_core: chuỗi thu")
chain(14, ["rx_ram", "frame_sync\n(tùy chọn)", "channel_\nestimator (R2)", "cp_remove", "grid_ram"], GREEN)
for x, text, color in ((97, "cg_solver\n(R1, R2)", PINK), (73.5, "otfs_rx\n(FFT theo hàng)", GREEN),
                       (50, "qpsk_demapper", GREEN), (26.5, "ber_counter", GREEN)):
    box(x, 4.5, text, color)
arrow((105, 14), (105, 11.5))
for x in (97, 73.5, 50):
    arrow((x, 8), (x - 7.5, 8))

ax.text(60, 57, "frame_ctrl khởi động và đọc otfs_core (cả hai chuỗi)", fontsize=9.5, ha="center")
arrow((91, 61), (91, 55), both=True)

fig.savefig(Path(__file__).with_suffix(".png"), dpi=140, bbox_inches="tight", facecolor="white")
