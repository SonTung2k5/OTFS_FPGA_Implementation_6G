"""Charts for chapter 4, drawn from committed run data and the numbers in the report tables.
Run from the repository root:  python docs/reports/latex/tools/charts.py"""
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

ROOT = Path(__file__).resolve().parents[4]
OUT = ROOT / "docs/reports/latex/figures/charts"
OUT.mkdir(parents=True, exist_ok=True)
plt.rcParams.update({"font.family": "Liberation Serif", "font.size": 10, "axes.spines.top": False,
                     "axes.spines.right": False, "axes.grid": True, "grid.alpha": .25,
                     "pdf.fonttype": 42})
BLUE, GREEN, RED, GREY = "#6C8EBF", "#82B366", "#B85450", "#888888"
MODE_COLOR = {"R0": BLUE, "R1": GREEN, "R2": RED}
MODE_MARK = {"R0": "o", "R1": "s", "R2": "^"}


def save(fig, name):
    fig.savefig(OUT / f"{name}.pdf", bbox_inches="tight")
    plt.close(fig)


def scaling():
    """Small to large configuration: ratios from runs/20261214_quartus/*.fit.summary and the cycle counts of the report."""
    items = [("Grid cells", 4096 / 128, GREY),
             ("Logic elements", 18830 / 13984, BLUE), ("Memory bits", 1580133 / 334128, BLUE), ("Multipliers", 124 / 124, BLUE),
             ("Cycles, transmission", 68612 / 1764, GREEN), ("Cycles, receive R0", 71684 / 1860, GREEN),
             ("Cycles, receive R1", 412585 / 13417, GREEN), ("Cycles, receive R2", 414528 / 15052, GREEN)]
    fig, (a, b) = plt.subplots(1, 2, figsize=(7.4, 3.2), gridspec_kw={"width_ratios": [1.9, 1]})
    names = [i[0] for i in items][::-1]; vals = [i[1] for i in items][::-1]; cols = [i[2] for i in items][::-1]
    bars = a.barh(names, vals, color=cols, height=.62)
    for bar, v in zip(bars, vals):
        a.text(v * 1.12, bar.get_y() + bar.get_height() / 2, f"\u00d7 {v:.1f}" if v < 10 else f"\u00d7 {v:.0f}", va="center", fontsize=8.5)
    a.axvline(32, color=GREY, ls="--", lw=1)
    a.set_xscale("log"); a.set_xlim(.8, 120); a.set_xlabel("Large configuration relative to small (log scale)")
    a.set_title("(a) Growth from small to large", fontsize=10); a.grid(axis="y", visible=False)
    slack = [1.335, .273]
    bars = b.bar(["Small", "Large"], slack, .5, color=[BLUE, GREEN])
    for bar, v in zip(bars, slack):
        b.text(bar.get_x() + bar.get_width() / 2, v + .04, f"{v:.3f} ns\n({v / 20 * 100:.1f} % of 20 ns)", ha="center", fontsize=8.5)
    b.set_ylim(0, 1.9); b.set_xlim(-.75, 1.75); b.set_ylabel("Timing slack at 50 MHz (ns)"); b.set_title("(b) Timing margin", fontsize=10)
    b.grid(axis="x", visible=False)
    fig.tight_layout(); save(fig, "scaling")


def frame_time():
    """FPGA time = (transmit + receive cycles) x 20 ns; serial time = bytes on the wire at 115,200 baud (8N1)."""
    names = ["Small, R0\n(no training)", "Small, R2\n(training)", "Large, R0\n(no training)", "Large, R2\n(training)"]
    fpga = [(1764 + 1860) * 20e-9, (1764 + 15052) * 20e-9, (68612 + 71684) * 20e-9, (68612 + 414528) * 20e-9]
    serial = [.12, 3.07, 3.34, 6.29]
    labels = [f"{n}\n{float(f'{t / f_:.2g}'):,.0f} \u00d7 slower" for n, t, f_ in zip(names, serial, fpga)]
    fig, ax = plt.subplots(figsize=(6.4, 3.0))
    x = np.arange(4); w = .38
    b1 = ax.bar(x - w / 2, fpga, w, color=GREEN, label="FPGA processing")
    b2 = ax.bar(x + w / 2, serial, w, color=GREY, label="Serial link")
    def fmt(v):
        return f"{v * 1e6:.0f} µs" if v < 1e-3 else f"{v * 1e3:.1f} ms" if v < 1 else f"{v:.2f} s"
    for bars, vals in ((b1, fpga), (b2, serial)):
        for bar, v in zip(bars, vals):
            ax.text(bar.get_x() + bar.get_width() / 2, v * 1.2, fmt(v), ha="center", fontsize=7.5)
    ax.set_yscale("log"); ax.set_ylim(1e-5, 40); ax.set_xticks(x, labels)
    ax.set_ylabel("Time per frame (log scale)"); ax.legend(frameon=False, loc="upper left", fontsize=8.5)
    ax.grid(axis="x", visible=False); fig.tight_layout(); save(fig, "frame_time")


def ber():
    """Bit error rate against SNR from runs/huy_fixed_p0/ber.csv (fixed-point model, small configuration, 50 frames per point)."""
    rows = list(csv.DictReader(open(ROOT / "runs/huy_fixed_p0/ber.csv")))
    cases = [("awgn_20", "Noise only"), ("static_two_tap", "Two static paths"), ("doppler_three_tap", "Three paths, Doppler")]
    fig, axes = plt.subplots(2, 3, figsize=(7.4, 4.6), sharex=True)
    for col, (case, title) in enumerate(cases):
        top, bot = axes[0, col], axes[1, col]
        for mode in ("R0", "R1", "R2"):
            pts = sorted((float(r["snr_db"]), float(r["ber"]) if r["ber"] else float("nan"), int(r["failed_frames"])) for r in rows
                         if r["case"] == case and r["mode"] == mode)
            xs = [p[0] for p in pts if p[1] == p[1]]; ys = [p[1] for p in pts if p[1] == p[1]]
            top.plot(xs, ys, marker=MODE_MARK[mode], ms=3.5, lw=1.2, color=MODE_COLOR[mode], label=mode)
            if mode == "R2":
                bot.plot([p[0] for p in pts], [p[2] for p in pts], marker="^", ms=3.5, lw=1.2, color=RED)
        top.set_yscale("symlog", linthresh=1e-4); top.set_ylim(0, .3); top.set_title(title, fontsize=9.5)
        bot.set_ylim(-2, 55); bot.set_xlabel("SNR (dB)")
        if col == 0:
            top.set_ylabel("Bit error rate"); bot.set_ylabel("Frames rejected in R2\n(out of 50)")
            top.legend(frameon=False, fontsize=8.5, loc="lower left")
    fig.tight_layout(); save(fig, "ber")


if __name__ == "__main__":
    scaling(); frame_time(); ber()
    print("charts written to", OUT)
