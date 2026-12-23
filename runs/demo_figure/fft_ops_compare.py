"""Visual comparison: Direct IFFT (N^2) vs Radix-2 DIT ((N/2)*log2(N)) complex multiplies per row.
Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.fft_ops_compare
"""
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Circle

Ns = np.array([4, 8, 16, 32])
direct = Ns ** 2
radix2 = (Ns // 2) * np.log2(Ns).astype(int)
ratio = direct / radix2

fig = plt.figure(figsize=(15.5, 6.8), facecolor="#ffffff")

# Top title banner
ax_top = fig.add_axes([0.02, 0.84, 0.96, 0.13])
ax_top.set_xlim(0, 15.5); ax_top.set_ylim(0, 1.3); ax_top.axis("off")
ax_top.add_patch(FancyBboxPatch((0.05, 0.12), 15.4, 1.05, boxstyle="round,pad=0.02,rounding_size=0.14",
                                fc="#e8f1fc", ec="#3b6ea5", lw=1.5))
ax_top.text(0.35, 0.80, "So sánh số phép nhân phức / 1 hàng:  Không dùng  vs.  Có dùng Radix-2 DIT",
            fontsize=14.5, weight="bold", va="center", color="#0f172a")
ax_top.text(0.35, 0.36, "Tính theo đúng cấu hình fft_row_core.v hỗ trợ (N = 4, 8, 16, 32) · Mỗi cánh bướm = 1 phép nhân phức (b × W)",
            fontsize=9.3, va="center", color="#334155")

# Left plot: Bar chart (Direct vs Radix-2 DIT)
ax1 = fig.add_axes([0.07, 0.17, 0.48, 0.61])
x = np.arange(len(Ns))
w = 0.36
b1 = ax1.bar(x - w / 2, direct, width=w, color="#ef4444", edgecolor="#991b1b", lw=1.0, label="Không dùng (DFT/IDFT trực tiếp: N²)")
b2 = ax1.bar(x + w / 2, radix2, width=w, color="#16a34a", edgecolor="#166534", lw=1.0, label="Có dùng (Radix-2 DIT: (N/2)·log₂N)")

for rect, val in zip(b1, direct):
    ax1.text(rect.get_x() + rect.get_width() / 2, val + 18, f"{val}", ha="center", va="bottom",
             fontsize=9.2, weight="bold", color="#991b1b")
for rect, val, r in zip(b2, radix2, ratio):
    ax1.text(rect.get_x() + rect.get_width() / 2, val + 18, f"{val}\n(−{r:.1f}×)", ha="center", va="bottom",
             fontsize=8.3, weight="bold", color="#166534")

xlabels = ["N = 4", "N = 8\n(cấu hình nhỏ)", "N = 16\n(cấu hình lớn)", "N = 32"]
ax1.set_xticks(x)
ax1.set_xticklabels(xlabels, fontsize=9.5, weight="bold")
ax1.set_ylim(0, 1180)
ax1.set_ylabel("Số phép nhân phức / 1 hàng", fontsize=10, weight="bold")
ax1.set_title("Càng tăng N, Radix-2 DIT càng tiết kiệm", fontsize=11, weight="bold", color="#0f172a", pad=10)
ax1.grid(axis="y", ls=":", alpha=0.55)
ax1.legend(loc="upper left", fontsize=8.8, frameon=True)
ax1.spines["top"].set_visible(False)
ax1.spines["right"].set_visible(False)

# Right panel: Visual dot comparison for N = 8 (Frame 1)
ax2 = fig.add_axes([0.59, 0.14, 0.39, 0.66])
ax2.set_xlim(0, 10); ax2.set_ylim(0, 8.2); ax2.axis("off")
ax2.add_patch(FancyBboxPatch((0.08, 0.15), 9.84, 7.9, boxstyle="round,pad=0.02,rounding_size=0.18",
                             fc="#f8fafc", ec="#94a3b8", lw=1.3))
ax2.text(5.0, 7.55, "Nhìn trực quan cho N = 8 (Frame 1)", ha="center", va="center",
         fontsize=11.0, weight="bold", color="#0f172a")

# Left dot grid: 8x8 = 64 red dots
ax2.text(2.55, 6.95, "Trực tiếp: 8 × 8 = 64 phép nhân", ha="center", va="center",
         fontsize=9.1, weight="bold", color="#991b1b")
for r in range(8):
    for c in range(8):
        cx = 1.05 + c * 0.43
        cy = 2.95 + r * 0.46
        ax2.add_patch(Circle((cx, cy), 0.16, fc="#fca5a5", ec="#991b1b", lw=0.8))
ax2.text(2.55, 2.35, "Phải tính lại nhiều lần\ncùng một tổng con", ha="center", va="top",
         fontsize=8.3, color="#64748b")

# Right dot grid: 3 stages x 4 butterflies = 12 green dots
ax2.text(7.55, 6.95, "Radix-2 DIT: 3 × 4 = 12 phép nhân", ha="center", va="center",
         fontsize=9.1, weight="bold", color="#166534")
stage_lbls = ["St 0", "St 1", "St 2"]
for s in range(3):
    cx = 6.35 + s * 1.20
    ax2.text(cx, 6.25, stage_lbls[s], ha="center", va="center", fontsize=8.0, weight="bold", color="#166534")
    for b in range(4):
        cy = 3.55 + b * 0.72
        ax2.add_patch(Circle((cx, cy), 0.24, fc="#86efac", ec="#166534", lw=1.1))
ax2.text(7.55, 2.35, "Mỗi phép nhân b×W dùng chung\ncho 2 đầu ra (a+t và a−t)", ha="center", va="top",
         fontsize=8.3, color="#166534")

# VS divider + big speedup pill
ax2.plot([5.1, 5.1], [2.4, 6.6], color="#cbd5e1", ls="--", lw=1.2)
ax2.add_patch(FancyBboxPatch((2.15, 0.52), 5.7, 0.85, boxstyle="round,pad=0.02,rounding_size=0.14",
                             fc="#dcfce7", ec="#15803d", lw=1.4))
ax2.text(5.0, 0.945, "N = 8: giảm 5.3×   ·   N = 16: giảm 8.0×", ha="center", va="center",
         fontsize=10.0, weight="bold", color="#14532d")

# Footer note (honest about extra scaling pass for odd log2(N))
fig.text(0.07, 0.055,
         "Lưu ý RTL (fft_row_core.v): với log₂N lẻ (N = 8, 32), lõi FFT chạy thêm 1 lượt nhân thực ×1/√2 (8 phần tử cho N = 8, 32 cho N = 32) để chuẩn hóa đơn vị — vẫn ít hơn rất nhiều so với N².",
         fontsize=8.2, color="#475569")

out_path = Path("runs/demo_figure/fft_ops_compare.png")
fig.savefig(out_path, dpi=145, bbox_inches="tight")
print("Saved", out_path)
