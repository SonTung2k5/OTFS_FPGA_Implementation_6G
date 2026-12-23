#!/usr/bin/env python3
"""Unified Suite A (OTFS R0/R1/R2) + Suite B (OFDM R1) Verilator RTL benchmark.
Runs all 176 test points (7,844 RTL frames = 16.3M bits) + dumps 176 compressed .fst waveforms
and matching .gtkw files into runs/waveforms/suite/.
"""
from concurrent.futures import ThreadPoolExecutor, as_completed
import csv
from pathlib import Path
import subprocess
import sys
import threading
import time
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

REPO = Path("/home/legion/OTFS_FPGA_Implementation_6G")
WAVE_DIR = REPO / "runs/waveforms"
VBUILD = WAVE_DIR / "_vbuild"
SUITE_DIR = WAVE_DIR / "suite"
TMP_DIR = WAVE_DIR / "_suite_tmp"
SUITE_DIR.mkdir(parents=True, exist_ok=True)
TMP_DIR.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(REPO))

from model.channel import apply_channel
from model.fixed import fixed_training, fixed_tx, quantize_taps


class Prof:
    def __init__(self, name, M, N, LCP):
        self.name, self.M, self.N, self.MN, self.LCP, self.FS = name, M, N, M * N, LCP, 2_000_000
        self.LDATA = N * (M + LCP)

    def lburst(self, train=0):
        return self.LDATA + (4096 if train else 0)


PROFILES = {"small": Prof("small", 16, 8, 2), "large": Prof("large", 128, 32, 16)}

CHANNELS_COMMON = [
    ("1tap_ideal",  [(0, 0.0, 1.0 + 0.0j)]),
    ("2tap_static", [(0, 0.0, 13926 / 16384), (1, 0.0, (4915 - 1638j) / 16384)]),
    ("3tap_400Hz",  [(0, 0.0, 13926 / 16384), (1, 200.0, (4915 - 1638j) / 16384), (2, -400.0, (2949 + 1966j) / 16384)]),
    ("3tap_1000Hz", [(0, 0.0, 13926 / 16384), (1, 500.0, (4915 - 1638j) / 16384), (2, -1000.0, (2949 + 1966j) / 16384)]),
    ("3tap_8000Hz", [(0, 0.0, 13926 / 16384), (1, 4000.0, (4915 - 1638j) / 16384), (2, -8000.0, (2949 + 1966j) / 16384)]),
]
CH_4TAP = ("4tap_1200Hz", [
    (0, 0.0, 12288 / 16384),
    (2, 400.0, (5734 - 1638j) / 16384),
    (5, -750.0, (3277 + 2048j) / 16384),
    (9, 1200.0, (2048 - 1229j) / 16384),
])

SNRS = [None, 0, 15, 25]
SMALL_FR = 100
LARGE_FR = 25
BASE_SEED = 0x12345678
WORKERS = 16


def write_iq_hex(path, iq):
    path.write_text("\n".join(f"{int(q) & 0xFFFF:04x}{int(i) & 0xFFFF:04x}" for i, q in iq) + "\n", encoding="ascii")


def read_iq_hex(path):
    arr = []
    for ln in path.read_text().splitlines():
        w = int(ln.strip(), 16)
        i, q = w & 0xFFFF, (w >> 16) & 0xFFFF
        if i >= 32768: i -= 65536
        if q >= 32768: q -= 65536
        arr.append((i, q))
    return np.array(arr, dtype=np.int16)


def write_taps_hex(path, taps_q):
    path.write_text("\n".join(f"{q & 0xFFFF:04x}{i & 0xFFFF:04x}{ph & 0xFFFFFFFF:08x}{d:04x}" for d, ph, i, q in taps_q) + "\n", encoding="ascii")


def write_gtkw(gtkw_path, core, prof):
    m_hi = prof.M.bit_length() - 2
    n_hi = prof.N.bit_length() - 2
    zoom = "-25.5" if prof.M == 16 else "-29.0"
    if core == "otfs":
        body = f"""[timestart] 0
[size] 1440 820
[pos] -1 -1
*{zoom} 0 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1
[sst_width] 240
[signals_width] 240
@28
TOP.tb_matrix.dut.clk
TOP.tb_matrix.dut.tx_start
TOP.tb_matrix.dut.tx_done
TOP.tb_matrix.dut.rx_start
TOP.tb_matrix.dut.rx_done
@24
TOP.tb_matrix.dut.tstate[2:0]
TOP.tb_matrix.dut.rstate[2:0]
TOP.tb_matrix.dut.tx_cycles[31:0]
TOP.tb_matrix.dut.rx_cycles[31:0]
TOP.tb_matrix.dut.bit_errors[31:0]
TOP.tb_matrix.dut.bits_checked[31:0]
TOP.tb_matrix.dut.cg_iters[7:0]
@28
TOP.tb_matrix.dut.u_fft.state[2:0]
TOP.tb_matrix.dut.u_cg.state[3:0]
TOP.tb_matrix.dut.u_est.state[2:0]
[pattern_trace] 1
[pattern_trace] 0
"""
    else:
        body = f"""[timestart] 0
[size] 1440 820
[pos] -1 -1
*{zoom} 0 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1
[sst_width] 240
[signals_width] 240
@28
TOP.tb_ofdm_compare.dut.clk
TOP.tb_ofdm_compare.dut.tx_start
TOP.tb_ofdm_compare.dut.tx_done
TOP.tb_ofdm_compare.dut.rx_start
TOP.tb_ofdm_compare.dut.rx_done
@24
TOP.tb_ofdm_compare.dut.tstate[2:0]
TOP.tb_ofdm_compare.dut.rstate[2:0]
TOP.tb_ofdm_compare.dut.tx_cycles[31:0]
TOP.tb_ofdm_compare.dut.rx_cycles[31:0]
TOP.tb_ofdm_compare.dut.bit_errors[31:0]
TOP.tb_ofdm_compare.dut.bits_checked[31:0]
@28
TOP.tb_ofdm_compare.dut.u_ofdm_tx.state[2:0]
TOP.tb_ofdm_compare.dut.u_ofdm_rx.state[2:0]
TOP.tb_ofdm_compare.dut.u_eq.state[2:0]
TOP.tb_ofdm_compare.dut.u_fft.state[2:0]
@24
TOP.tb_ofdm_compare.dut.u_eq.row[{m_hi}:0]
TOP.tb_ofdm_compare.dut.u_eq.col[{n_hi}:0]
[pattern_trace] 1
[pattern_trace] 0
"""
    gtkw_path.write_text(body, encoding="ascii")


def main():
    t_start = time.time()
    bins = {
        ("otfs", "small"): VBUILD / "votfs_small",
        ("otfs", "large"): VBUILD / "votfs_large",
        ("ofdm", "small"): VBUILD / "vofdm_small",
        ("ofdm", "large"): VBUILD / "vofdm_large",
    }
    for k, p in bins.items():
        assert p.exists(), f"Missing Verilator binary {p}"

    # Pre-cache TX bursts for all seeds (OTFS from fixed_tx, OFDM from Verilator phase=0)
    print("Pre-computing TX bursts for Small (100 seeds) and Large (25 seeds)...", flush=True)
    otfs_tx_cache = {}
    ofdm_tx_cache = {}
    train_cache = {cfg: fixed_training(prof) for cfg, prof in PROFILES.items()}

    def prep_seed(cfg, k):
        prof = PROFILES[cfg]
        seed = BASE_SEED + k
        otfs_iq = fixed_tx(seed, prof)["tx_iq16"]
        tx_hex = TMP_DIR / f"ofdm_tx_{cfg}_{k}.hex"
        subprocess.run([str(bins[("ofdm", cfg)]), "+phase=0", f"+seed={seed:08x}", f"+txout={tx_hex}"],
                       capture_output=True, text=True, check=True)
        ofdm_iq = read_iq_hex(tx_hex)
        tx_hex.unlink(missing_ok=True)
        return cfg, k, otfs_iq, ofdm_iq

    with ThreadPoolExecutor(max_workers=WORKERS) as ex:
        futs = [ex.submit(prep_seed, "small", k) for k in range(SMALL_FR)]
        futs += [ex.submit(prep_seed, "large", k) for k in range(LARGE_FR)]
        for f in as_completed(futs):
            cfg, k, otfs_iq, ofdm_iq = f.result()
            otfs_tx_cache[(cfg, k)] = otfs_iq
            ofdm_tx_cache[(cfg, k)] = ofdm_iq
    print(f"TX cache ready in {time.time() - t_start:.1f}s", flush=True)

    # Build list of all 176 test points
    points = []
    for cfg in ("small", "large"):
        ch_list = CHANNELS_COMMON if cfg == "small" else CHANNELS_COMMON + [CH_4TAP]
        for ch_name, taps in ch_list:
            for snr in SNRS:
                for core, mode in [("otfs", 0), ("otfs", 1), ("otfs", 2), ("ofdm", 1)]:
                    n_fr = 1 if snr is None else (SMALL_FR if cfg == "small" else LARGE_FR)
                    points.append((cfg, ch_name, taps, snr, core, mode, n_fr))
    print(f"Launching {len(points)} test points across {WORKERS} threads...", flush=True)

    # Pre-write tap hex files per (cfg, ch_name)
    tap_files = {}
    for cfg in ("small", "large"):
        prof = PROFILES[cfg]
        ch_list = CHANNELS_COMMON if cfg == "small" else CHANNELS_COMMON + [CH_4TAP]
        for ch_name, taps in ch_list:
            tq = quantize_taps(taps, prof)
            tf = TMP_DIR / f"taps_{cfg}_{ch_name}.hex"
            write_taps_hex(tf, tq)
            tap_files[(cfg, ch_name)] = (tf, tq, [d for d, _, _ in taps])

    def run_point(pt_idx, pt):
        cfg, ch_name, taps, snr, core, mode, n_fr = pt
        prof = PROFILES[cfg]
        tf, tq, true_delays = tap_files[(cfg, ch_name)]
        snr_tag = "infdB" if snr is None else f"{snr}dB"
        stem = f"{core}_{cfg}_{ch_name}_r{mode}_{snr_tag}"
        fst_path = SUITE_DIR / f"{stem}.fst"
        gtkw_path = SUITE_DIR / f"{stem}.gtkw"
        write_gtkw(gtkw_path, core, prof)

        tid = threading.get_ident()
        rx_hex = TMP_DIR / f"rx_{pt_idx}_{tid}.hex"
        sim_bin = bins[(core, cfg)]

        tot_bits = tot_err = rejected = sync_ok = exact_del = 0
        tx_cyc_sum = rx_cyc_sum = 0
        train = 1 if (core == "otfs" and mode == 2) else 0

        for k in range(n_fr):
            seed = BASE_SEED + k
            noise_seed = 10000 + (0 if snr is None else snr * 100) + k
            if core == "otfs":
                tx_iq = otfs_tx_cache[(cfg, k)]
                burst = np.concatenate((train_cache[cfg], tx_iq), axis=0) if train else tx_iq
                burst_c = (burst[:, 0] + 1j * burst[:, 1]) / 16384.0
                rx_iq, _, _ = apply_channel(burst_c, taps, snr, noise_seed, 0, prof)
                write_iq_hex(rx_hex, rx_iq)
                cmd = [str(sim_bin), f"+rx={rx_hex}", f"+mode={mode}", f"+train={train}",
                       f"+count={len(tq)}", "+offset=0", "+max_iters=8", f"+seed={seed:08x}"]
                if mode == 1:
                    cmd.append(f"+taps={tf}")
                if k == 0:
                    cmd.append(f"+vcd={fst_path}")
                r = subprocess.run(cmd, capture_output=True, text=True, check=True)
                res_ln = [l for l in r.stdout.splitlines() if l.startswith("RES ")][0]
                kv = dict(tok.split("=") for tok in res_ln.split()[1:])
                flags = int(kv["flags"])
                tx_cyc_sum += int(kv["tx_cyc"])
                rx_cyc_sum += int(kv["rx_cyc"])
                if flags & 7:
                    rejected += 1
                else:
                    tot_bits += int(kv["checked"])
                    tot_err += int(kv["errors"])
                    if mode == 2:
                        if int(kv["offset"]) == 0:
                            sync_ok += 1
                        est_del = [int(l.split()[2], 16) & 0xFFFF for l in r.stdout.splitlines() if l.startswith("TAP ")]
                        if est_del == true_delays:
                            exact_del += 1
            else:
                tx_iq = ofdm_tx_cache[(cfg, k)]
                tx_c = (tx_iq[:, 0] + 1j * tx_iq[:, 1]) / 16384.0
                rx_iq, _, _ = apply_channel(tx_c, taps, snr, noise_seed, 0, prof)
                write_iq_hex(rx_hex, rx_iq)
                cmd = [str(sim_bin), "+phase=1", f"+seed={seed:08x}", f"+rx={rx_hex}",
                       f"+mode={mode}", f"+count={len(tq)}", "+offset=0", f"+taps={tf}"]
                if k == 0:
                    cmd.append(f"+vcd={fst_path}")
                r = subprocess.run(cmd, capture_output=True, text=True, check=True)
                res_ln = [l for l in r.stdout.splitlines() if l.startswith("RX_DONE ")][0]
                kv = dict(tok.split("=") for tok in res_ln.split()[1:])
                tot_bits += int(kv["checked"])
                tot_err += int(kv["errors"])
                tx_cyc_sum += int(kv["tx_cyc"])
                rx_cyc_sum += int(kv["rx_cyc"])

        rx_hex.unlink(missing_ok=True)
        ber = (tot_err / tot_bits) if tot_bits > 0 else float("nan")
        return {
            "config": cfg, "channel": ch_name, "snr_db": "inf" if snr is None else str(snr),
            "core": core, "mode": f"R{mode}", "frames": n_fr,
            "bits_checked": tot_bits, "bit_errors": tot_err,
            "ber": f"{ber:.6e}" if tot_bits > 0 else "REJECTED",
            "rejected_pct": f"{rejected / n_fr * 100:.1f}",
            "sync_ok_pct": f"{sync_ok / n_fr * 100:.1f}" if (core == "otfs" and mode == 2) else "",
            "exact_delay_pct": f"{exact_del / n_fr * 100:.1f}" if (core == "otfs" and mode == 2) else "",
            "avg_tx_cyc": round(tx_cyc_sum / n_fr),
            "avg_rx_cyc": round(rx_cyc_sum / n_fr),
            "fst_file": fst_path.name,
        }

    results = [None] * len(points)
    done = 0
    with ThreadPoolExecutor(max_workers=WORKERS) as ex:
        fut_map = {ex.submit(run_point, i, pt): i for i, pt in enumerate(points)}
        for f in as_completed(fut_map):
            i = fut_map[f]
            results[i] = f.result()
            done += 1
            if done % 22 == 0 or done == len(points):
                print(f"  Progress: {done}/{len(points)} points ({time.time() - t_start:.1f}s)", flush=True)

    # Save CSV
    csv_path = SUITE_DIR / "results.csv"
    with open(csv_path, "w", newline="", encoding="utf-8") as fp:
        w = csv.DictWriter(fp, fieldnames=list(results[0].keys()))
        w.writeheader()
        w.writerows(results)

    # Generate concise 2x2 summary plot (OTFS R1 vs OFDM R1 across 3 real-world Doppler channels)
    fig, axes = plt.subplots(1, 2, figsize=(13.5, 5.2), facecolor="#ffffff")
    ch_plot = [("3tap_400Hz", "400 Hz\n(Car 3.5G)"), ("3tap_1000Hz", "1000 Hz\n(HSR 3.5G)"), ("3tap_8000Hz", "8000 Hz\n(HSR 28G)")]
    lookup = {(r["config"], r["channel"], r["snr_db"], r["core"], r["mode"]): r for r in results}

    for ax, (cfg, title) in zip(axes, [("small", "Small (16×8) — 25,600 bits/pt"), ("large", "Large (128×32) — 204,800 bits/pt")]):
        x = np.arange(len(ch_plot))
        w_bar = 0.20
        for off_idx, (snr_s, core, lbl, col) in enumerate([
            ("15", "ofdm", "OFDM R1 @ 15 dB", "#ef4444"),
            ("15", "otfs", "OTFS R1 @ 15 dB", "#2563eb"),
            ("25", "ofdm", "OFDM R1 @ 25 dB", "#f97316"),
            ("25", "otfs", "OTFS R1 @ 25 dB", "#16a34a"),
        ]):
            vals = []
            for ch_k, _ in ch_plot:
                r = lookup[(cfg, ch_k, snr_s, core, "R1")]
                v = float(r["ber"]) if r["ber"] != "REJECTED" else 0.0
                vals.append(max(v, 1e-6))
            bars = ax.bar(x + (off_idx - 1.5) * w_bar, vals, width=w_bar, color=col, label=lbl, edgecolor="#1e293b", lw=0.6)
            for b, ch_k in zip(bars, [c[0] for c in ch_plot]):
                err = lookup[(cfg, ch_k, snr_s, core, "R1")]["bit_errors"]
                ax.text(b.get_x() + b.get_width() / 2, b.get_height() * 1.18,
                        "0" if err == 0 else str(err), ha="center", va="bottom", fontsize=7.5, weight="bold")
        ax.set_yscale("log")
        ax.set_ylim(5e-7, 0.08)
        ax.set_xticks(x)
        ax.set_xticklabels([c[1] for c in ch_plot], fontsize=9.5, weight="bold")
        ax.set_ylabel("BER (log scale; bar at 1e-6 = 0 errors)", fontsize=9)
        ax.set_title(title, fontsize=11, weight="bold")
        ax.grid(axis="y", ls=":", alpha=0.55)
        ax.legend(fontsize=8.2, loc="upper left")

    fig.suptitle("Verilator RTL Head-to-Head: OTFS R1 vs. OFDM R1 on 3 Real-World Doppler Channels",
                 fontsize=12.5, weight="bold")
    fig.tight_layout()
    plot_path = SUITE_DIR / "otfs_vs_ofdm_summary.png"
    fig.savefig(plot_path, dpi=145, bbox_inches="tight")

    # Print key headline table
    print("\n=== HEADLINE: OTFS R1 vs OFDM R1 (15 dB & 25 dB) ===", flush=True)
    for cfg in ("small", "large"):
        ch_list = CHANNELS_COMMON if cfg == "small" else CHANNELS_COMMON + [CH_4TAP]
        for ch_name, _ in ch_list:
            for snr_s in ("15", "25"):
                ro = lookup[(cfg, ch_name, snr_s, "ofdm", "R1")]
                rt = lookup[(cfg, ch_name, snr_s, "otfs", "R1")]
                r2 = lookup[(cfg, ch_name, snr_s, "otfs", "R2")]
                print(f"  {cfg:<5} {ch_name:<12} {snr_s:>2}dB | OFDM R1: {ro['bit_errors']:5d} ({ro['ber']}) | "
                      f"OTFS R1: {rt['bit_errors']:5d} ({rt['ber']}) | OTFS R2: {r2['bit_errors']:5d} (rej={r2['rejected_pct']}%)")
    print(f"\nDONE in {time.time() - t_start:.1f}s! CSV={csv_path}  PLOT={plot_path}", flush=True)


if __name__ == "__main__":
    main()
