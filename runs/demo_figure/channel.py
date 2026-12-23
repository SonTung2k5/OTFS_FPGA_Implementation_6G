"""Figure: the 144 complex values through the channel paths. Run: python3 -m runs.demo_figure.channel"""
import matplotlib.pyplot as plt
import numpy as np
from model.channel import apply_channel
from model.config import case_taps, load_channel_cases, load_profile
from runs.demo_figure.convert import x

prof = load_profile("p0")
taps = case_taps(load_channel_cases()["doppler_three_tap"])
N, FS = len(x), prof.FS

# one row per path: delayed, rotated, scaled
delayed, rotated, parts = (np.zeros((len(taps), N + 2), complex) for _ in range(3))
angle = []
for p, (d, hz, g) in enumerate(taps):
    delayed[p, d:d + N] = x
    rot = np.exp(2j * np.pi * hz * np.arange(N + 2) / FS)
    rotated[p] = delayed[p] * rot
    parts[p] = g * rotated[p]
    angle.append(360 * hz * np.arange(N + 2) / FS)
y = parts.sum(0)

# check against the project's own channel function (no noise, offset 0)
iq, _, clips = apply_channel(x, taps, None, 0, 0, prof)
assert clips == 0 and np.abs((iq[:N + 2, 0] + 1j * iq[:N + 2, 1]) / 16384 - y).max() < 1e-4

c = lambda z: f"{z.real:+.4f} {z.imag:+.4f}j"
colors = ["C0", "C1", "C2"]
fig = plt.figure(figsize=(15, 15))
gs = fig.add_gridspec(4, 2, height_ratios=[.7, 1, 1.1, 1.15], width_ratios=[1.5, 1], hspace=.55, wspace=.2)

def table_style(t):
    t.auto_set_font_size(False)
    t.set_fontsize(10.5)
    t.scale(1, 1.7)

def table(row, title, cols, cells, widths):
    ax = fig.add_subplot(gs[row, :])
    ax.axis("off")
    ax.set_title(title, loc="left", weight="bold")
    t = ax.table(cellText=cells, colLabels=cols, colWidths=widths, loc="center", cellLoc="center")
    table_style(t)

table(0, "1. Kênh có 3 đường truyền. Mỗi đường: trễ → xoay Doppler → nhân gain, rồi cộng lại:  y[n] = Σ g · x[n − d] · e^(j2πf·n / Fs)",
      ["Đường", "Trễ d (mẫu)", "Doppler f (Hz)", "Gain g"],
      [[str(p + 1), str(d), f"{hz:+g}", c(g)] for p, (d, hz, g) in enumerate(taps)], [.1, .15, .15, .2])

n = 2
cells = [[str(p + 1), f"x[{n - d}] = {c(x[n - d])}", f"{angle[p][n]:+.2f}°", c(rotated[p, n]), c(parts[p, n])]
         for p, (d, _, _) in enumerate(taps)]
cells.append(["Cộng", "", "", "", f"y[{n}] = {c(y[n])}"])
table(1, f"2. Tính thử đầu ra mẫu n = {n}", ["Đường", "Trễ: lấy x[n − d]", "Góc xoay", "Sau khi xoay", "Nhân gain g"],
      cells, [.07, .26, .11, .2, .24])

ax = fig.add_subplot(gs[2, 0])
for p in range(3):
    ax.plot(parts[p].real, color=colors[p], lw=1, label=f"Đường {p + 1}")
ax.set_title("3. Phần thực của từng đường sau trễ, xoay và gain", loc="left", weight="bold")
ax.set(xlabel="Chỉ số mẫu n", ylabel="Giá trị")
ax.legend(ncol=3, fontsize=9)
ax = fig.add_subplot(gs[2, 1])
for p, (_, hz, _) in enumerate(taps):
    ax.plot(angle[p], color=colors[p], label=f"Đường {p + 1}: {hz:+g} Hz")
ax.set_title("Góc xoay Doppler tăng dần theo n", loc="left", weight="bold")
ax.set(xlabel="Chỉ số mẫu n", ylabel="Độ")
ax.legend(fontsize=9)

ax = fig.add_subplot(gs[3, 0])
ax.plot(x.real, color="0.65", lw=1, label="Vào: x[n]")
ax.plot(y.real, color="C3", lw=1, label="Ra: y[n]")
ax.set_title(f"4. Cộng 3 đường: {len(y)} giá trị ra (phần thực)", loc="left", weight="bold")
ax.set(xlabel="Chỉ số mẫu n", ylabel="Giá trị")
ax.legend(ncol=2, fontsize=9)
ax = fig.add_subplot(gs[3, 1])
ax.scatter(x.real, x.imag, s=14, color="0.7", label="Vào")
ax.scatter(y.real, y.imag, s=14, color="C3", alpha=.6, label="Ra")
ax.set_title("Trên mặt phẳng phức", loc="left", weight="bold")
ax.set(xlabel="Phần thực", ylabel="Phần ảo", aspect="equal")
ax.legend(fontsize=9)

fig.text(.125, .065, f"Vào: 144 giá trị của frame 1 (mô phỏng RTL). Kênh: doppler_three_tap tính trên PC, không nhiễu, Fs = {FS / 1e6:g} MHz. "
         "Run gốc dùng kênh identity, nên đây là minh họa bước xử lí, không phải kết quả của run đó.", fontsize=10)
fig.savefig("runs/demo_figure/channel.png", dpi=150, bbox_inches="tight")
