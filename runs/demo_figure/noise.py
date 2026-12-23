"""Figure: start offset, noise, back to 16 bits. Run: python3 -m runs.demo_figure.noise"""
import matplotlib.pyplot as plt
import numpy as np
from model.channel import apply_channel
from runs.demo_figure.channel import N, c, prof, table_style, taps, x, y

OFFSET, SNR_DB, SEED = 5, 20, 41

# step 1: place y late by OFFSET inside a window of N + 32 samples
late = np.zeros(N + 32, complex)
late[OFFSET:OFFSET + len(y)] = y
# step 2: noise, sized from the signal power over the last N samples of the burst
power = np.mean(np.abs(late[OFFSET:OFFSET + N]) ** 2)
var = power / 10 ** (SNR_DB / 10)
ni, nq = np.random.default_rng(SEED).standard_normal((2, len(late)))
noise = np.sqrt(var / 2) * (ni + 1j * nq)
r = late + noise
# step 3: back to Q2.14
raw = np.rint(np.column_stack((r.real, r.imag)) * 16384)
clips = int(np.count_nonzero((raw < -32768) | (raw > 32767)))
q = raw.clip(-32768, 32767).astype("<i2")

# check: same bytes as the project's channel function
iq, v, cl = apply_channel(x, taps, SNR_DB, SEED, OFFSET, prof)
assert np.array_equal(iq, q) and np.isclose(v, var) and cl == clips

fig = plt.figure(figsize=(15, 13))
gs = fig.add_gridspec(4, 2, height_ratios=[1, 1, .85, 1], width_ratios=[1.5, 1], hspace=.6, wspace=.2)

ax = fig.add_subplot(gs[0, :])
ax.plot(np.arange(len(y)), y.real, color="0.65", lw=1, label="Trước: y[n]")
ax.plot(late.real, color="C0", lw=1, label=f"Sau: trễ {OFFSET} mẫu")
ax.axvspan(0, OFFSET, color="orange", alpha=.3, label=f"{OFFSET} mẫu 0 ở đầu")
ax.set_title(f"1. Start offset: đặt tín hiệu trễ {OFFSET} mẫu trong cửa sổ {len(late)} mẫu (144 + 32). Phần thực", loc="left", weight="bold")
ax.set(xlabel="Chỉ số mẫu trong cửa sổ m", ylabel="Giá trị", xlim=(-2, len(late) + 1))
ax.legend(ncol=3, fontsize=9)

ax = fig.add_subplot(gs[1, 0])
ax.plot(late.real, color="C0", lw=1, label="Sạch")
ax.plot(r.real, color="C3", lw=1, alpha=.8, label="Có nhiễu")
ax.plot(noise.real, color="0.4", lw=1, label="Riêng nhiễu")
ax.set_title(f"2. Add noise: SNR {SNR_DB} dB (seed {SEED}). Phần thực", loc="left", weight="bold")
ax.set(xlabel="Chỉ số mẫu m", ylabel="Giá trị")
ax.legend(ncol=3, fontsize=9)
ax = fig.add_subplot(gs[1, 1])
ax.axis("off")
ax.text(0, .5, f"Công suất tín hiệu  P = {power:.4f}\n\nCông suất nhiễu  σ² = P / 10^({SNR_DB}/10) = {var:.6f}\n\n"
        "Nhiễu Gauss, chia đều cho\nphần thực và phần ảo (σ²/2 mỗi phần)", fontsize=12, va="center")

cells = []
for m in (0, OFFSET + 2, OFFSET + 21):
    i, k = q[m]
    cells.append([str(m), c(late[m]), c(noise[m]), c(r[m]), f"{i}, {k}", q[m].tobytes().hex(" ").upper()])
ax = fig.add_subplot(gs[2, :])
ax.axis("off")
ax.set_title("3. Back to 16 bits: nhân 16384 → làm tròn → giới hạn −32768…32767 → 4 byte (byte thấp trước)", loc="left", weight="bold")
table_style(ax.table(cellText=cells, colLabels=["m", "Sạch", "Nhiễu", "Sạch + nhiễu", "Số nguyên (I, Q)", "4 byte gửi về FPGA"],
                     colWidths=[.06, .2, .2, .2, .16, .18], loc="center", cellLoc="center"))

ax = fig.add_subplot(gs[3, 0])
ax.plot(q[:, 0], lw=1, label="I")
ax.plot(q[:, 1], lw=1, label="Q")
ax.set_title(f"Kết quả: {len(q)} mẫu = {q.nbytes} byte PC gửi về FPGA. Số giá trị bị cắt: {clips}", loc="left", weight="bold")
ax.set(xlabel="Chỉ số mẫu m", ylabel="Số nguyên 16 bit")
ax.legend(ncol=2, fontsize=9)
ax = fig.add_subplot(gs[3, 1])
ax.scatter(late[OFFSET:OFFSET + len(y)].real, late[OFFSET:OFFSET + len(y)].imag, s=14, color="0.7", label="Sạch")
ax.scatter(r[OFFSET:OFFSET + len(y)].real, r[OFFSET:OFFSET + len(y)].imag, s=14, color="C3", alpha=.6, label="Có nhiễu")
ax.set_title("Trên mặt phẳng phức", loc="left", weight="bold")
ax.set(xlabel="Phần thực", ylabel="Phần ảo", aspect="equal")
ax.legend(fontsize=9, loc="upper left", bbox_to_anchor=(1.02, 1))

fig.text(.125, .055, f"Vào: y[n] của hình trước (kênh doppler_three_tap). Offset {OFFSET}, SNR {SNR_DB} dB được chọn để minh họa; "
         "không phải kết quả của run gốc (identity, không nhiễu).", fontsize=10)
fig.savefig("runs/demo_figure/noise.png", dpi=150, bbox_inches="tight")
