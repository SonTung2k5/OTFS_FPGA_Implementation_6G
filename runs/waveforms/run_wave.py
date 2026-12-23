#!/usr/bin/env python3
"""General waveform generator & GTKWave launcher for OTFS and OFDM RTL simulations.
All outputs (.vcd, .gtkw) are saved inside runs/waveforms/ (never .gemini/brain).

Examples:
  python3 runs/waveforms/run_wave.py --core otfs --config small --channel 3dopp --mode 1 --open
  python3 runs/waveforms/run_wave.py --core ofdm --config small --channel 3dopp --mode 1 --snr 14 --open
  python3 runs/waveforms/run_wave.py --core otfs --config large --channel 3dopp --mode 1 --open
  python3 runs/waveforms/run_wave.py --core ofdm --config large --channel 3dopp --mode 1 --doppler 6000 --snr 20 --open
"""
import argparse
from pathlib import Path
import subprocess
import sys
import numpy as np

REPO = Path(__file__).resolve().parents[2]
WAVE_DIR = Path(__file__).resolve().parent
OFDM_RTL = WAVE_DIR / "ofdm_rtl"
BUILD_DIR = WAVE_DIR / "_build"
BUILD_DIR.mkdir(exist_ok=True)
sys.path.insert(0, str(REPO))

from model.channel import apply_channel
from model.fixed import fixed_training, fixed_tx, quantize_taps


class Prof:
    def __init__(self, M, N, LCP):
        self.M, self.N, self.MN, self.LCP, self.FS = M, N, M * N, LCP, 2_000_000
        self.LDATA = N * (M + LCP)

    def lburst(self, train=0):
        return self.LDATA + (4096 if train else 0)


PROFILES = {"small": Prof(16, 8, 2), "large": Prof(128, 32, 16)}


def get_taps(channel, doppler_override):
    if channel == "ideal":
        return [(0, 0.0, 1.0 + 0.0j)]
    if channel == "2static":
        return [(0, 0.0, 13926 / 16384), (1, 0.0, (4915 - 1638j) / 16384)]
    if channel == "3dopp":
        f1 = float(doppler_override) if doppler_override is not None else 500.0
        f2 = -float(doppler_override) if doppler_override is not None else -1000.0
        return [(0, 0.0, 13926 / 16384), (1, f1, (4915 - 1638j) / 16384), (2, f2, (2949 + 1966j) / 16384)]
    if channel == "4dopp":
        return [
            (0, 0.0, 12288 / 16384),
            (2, 400.0, (5734 - 1638j) / 16384),
            (5, -750.0, (3277 + 2048j) / 16384),
            (9, 1200.0, (2048 - 1229j) / 16384),
        ]
    raise ValueError(f"Unknown channel: {channel}")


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


def compile_sim(core, cfg, prof):
    bin_path = BUILD_DIR / f"sim_{core}_{cfg}"
    if core == "otfs":
        srcs = [str(p) for f in ("common", "tx", "rx") for p in sorted((REPO / "rtl" / f).glob("*.v"))]
        cmd = ["iverilog", "-g2001", "-s", "tb_matrix",
               f"-Ptb_matrix.M={prof.M}", f"-Ptb_matrix.N={prof.N}", f"-Ptb_matrix.CP={prof.LCP}",
               "-o", str(bin_path), str(OFDM_RTL / "tb_matrix.v"), *srcs]
    else:
        srcs = [
            str(REPO / "rtl/tx/prbs32.v"), str(REPO / "rtl/tx/qpsk_mapper.v"), str(REPO / "rtl/tx/cp_insert.v"),
            str(REPO / "rtl/common/frame_ram.v"), str(REPO / "rtl/common/fft_arbiter.v"),
            str(OFDM_RTL / "fft_col_core128.v"), str(REPO / "rtl/common/iq_quant.v"),
            str(REPO / "rtl/rx/cp_remove.v"), str(REPO / "rtl/rx/qpsk_demapper.v"),
            str(REPO / "rtl/rx/ber_counter.v"), str(REPO / "rtl/rx/perf_counters.v"), str(REPO / "rtl/rx/phase_nco.v"),
            str(OFDM_RTL / "ofdm_col_xform.v"), str(OFDM_RTL / "ofdm_eq_1tap.v"), str(OFDM_RTL / "ofdm_core.v"),
        ]
        cmd = ["iverilog", "-g2001", "-s", "tb_ofdm_compare",
               f"-Ptb_ofdm_compare.M={prof.M}", f"-Ptb_ofdm_compare.N={prof.N}", f"-Ptb_ofdm_compare.CP={prof.LCP}",
               "-o", str(bin_path), str(OFDM_RTL / "tb_ofdm_compare.v"), *srcs]
    c = subprocess.run(cmd, capture_output=True, text=True)
    if c.returncode != 0:
        sys.exit(f"iverilog compile failed:\n{c.stdout}{c.stderr}")
    return bin_path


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
[signals_width] 220
@28
tb_matrix.dut.clk
tb_matrix.dut.tx_start
tb_matrix.dut.tx_done
tb_matrix.dut.rx_start
tb_matrix.dut.rx_done
@24
tb_matrix.dut.tstate[2:0]
tb_matrix.dut.rstate[2:0]
tb_matrix.dut.tx_cycles[31:0]
tb_matrix.dut.rx_cycles[31:0]
tb_matrix.dut.bit_errors[31:0]
tb_matrix.dut.bits_checked[31:0]
tb_matrix.dut.cg_iters[7:0]
@28
tb_matrix.dut.u_otfs_tx.state[2:0]
@24
tb_matrix.dut.u_otfs_tx.row[{m_hi}:0]
tb_matrix.dut.u_otfs_tx.col[{n_hi}:0]
@28
tb_matrix.dut.u_fft.state[2:0]
[pattern_trace] 1
[pattern_trace] 0
"""
    else:
        body = f"""[timestart] 0
[size] 1440 820
[pos] -1 -1
*{zoom} 0 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1
[sst_width] 240
[signals_width] 220
@28
tb_ofdm_compare.dut.clk
tb_ofdm_compare.dut.tx_start
tb_ofdm_compare.dut.tx_done
tb_ofdm_compare.dut.rx_start
tb_ofdm_compare.dut.rx_done
@24
tb_ofdm_compare.dut.tstate[2:0]
tb_ofdm_compare.dut.rstate[2:0]
tb_ofdm_compare.dut.tx_cycles[31:0]
tb_ofdm_compare.dut.rx_cycles[31:0]
tb_ofdm_compare.dut.bit_errors[31:0]
tb_ofdm_compare.dut.bits_checked[31:0]
@28
tb_ofdm_compare.dut.u_ofdm_tx.state[2:0]
tb_ofdm_compare.dut.u_eq.state[2:0]
tb_ofdm_compare.dut.u_fft.state[2:0]
[pattern_trace] 1
[pattern_trace] 0
"""
    gtkw_path.write_text(body, encoding="ascii")


def main():
    ap = argparse.ArgumentParser(
        prog="run_wave.py",
        formatter_class=argparse.RawTextHelpFormatter,
        description="Run OTFS/OFDM RTL sim -> saves .vcd + .gtkw in runs/waveforms/.",
        epilog=(
            "Examples:\n"
            "  python3 runs/waveforms/run_wave.py --core otfs --channel 3dopp --mode 1 --open\n"
            "  python3 runs/waveforms/run_wave.py --core ofdm --config large --doppler 6000 --snr 20 --open"
        ),
    )
    ap.add_argument("-c", "--core", choices=("otfs", "ofdm"), default="otfs", help="otfs|ofdm (def: otfs)")
    ap.add_argument("-g", "--config", choices=("small", "large"), default="small", help="small 16x8 | large 128x32 (def: small)")
    ap.add_argument("--channel", choices=("ideal", "2static", "3dopp", "4dopp"), default="3dopp", help="ideal|2static|3dopp|4dopp (def: 3dopp)")
    ap.add_argument("-m", "--mode", type=int, choices=(0, 1, 2), default=1, help="0=R0, 1=R1, 2=R2 (def: 1)")
    ap.add_argument("-s", "--snr", type=float, default=None, help="SNR dB (omit=noiseless)")
    ap.add_argument("-d", "--doppler", type=float, default=None, help="±Hz override for 3dopp")
    ap.add_argument("--offset", type=int, default=0, help="timing offset 0..16 (def: 0)")
    ap.add_argument("--seed", default="12345678", help="hex seed (def: 12345678)")
    ap.add_argument("--noise-seed", type=int, default=5000, help=argparse.SUPPRESS)
    ap.add_argument("-o", "--open", action="store_true", help="open in GTKWave")
    args = ap.parse_args()

    if args.core == "ofdm" and args.mode == 2:
        sys.exit("ofdm_core supports --mode 0 (R0) and --mode 1 (R1) only.")
    if args.channel == "4dopp" and args.config == "small":
        sys.exit("4dopp requires --config large (delay 9 exceeds small LCP=2).")

    prof = PROFILES[args.config]
    seed = int(args.seed, 16)
    taps = get_taps(args.channel, args.doppler)
    taps_q = quantize_taps(taps, prof)

    snr_tag = "infdB" if args.snr is None else f"{int(args.snr)}dB"
    dopp_tag = f"_d{int(args.doppler)}Hz" if args.doppler is not None else ""
    stem = f"{args.core}_{args.config}_{args.channel}{dopp_tag}_r{args.mode}_{snr_tag}_off{args.offset}"
    vcd_path = WAVE_DIR / f"{stem}.vcd"
    gtkw_path = WAVE_DIR / f"{stem}.gtkw"
    rx_hex = BUILD_DIR / f"{stem}_rx.hex"
    tap_hex = BUILD_DIR / f"{stem}_taps.hex"
    write_taps_hex(tap_hex, taps_q)

    sim_bin = compile_sim(args.core, args.config, prof)

    if args.core == "otfs":
        train = 1 if args.mode == 2 else 0
        tx_iq = fixed_tx(seed, prof)["tx_iq16"]
        burst = np.concatenate((fixed_training(prof), tx_iq), axis=0) if train else tx_iq
        burst_c = (burst[:, 0] + 1j * burst[:, 1]) / 16384.0
        rx_iq, _, _ = apply_channel(burst_c, taps, args.snr, args.noise_seed, args.offset, prof)
        write_iq_hex(rx_hex, rx_iq)
        cmd = ["vvp", "-N", str(sim_bin), f"+rx={rx_hex}", f"+mode={args.mode}", f"+train={train}",
               f"+count={len(taps_q)}", f"+offset={args.offset}", "+max_iters=8",
               f"+seed={seed:08x}", f"+vcd={vcd_path}"]
        if args.mode == 1:
            cmd.append(f"+taps={tap_hex}")
        r = subprocess.run(cmd, capture_output=True, text=True, check=True)
    else:
        tx_hex = BUILD_DIR / f"{stem}_tx.hex"
        subprocess.run(["vvp", "-N", str(sim_bin), "+phase=0", f"+seed={seed:08x}", f"+txout={tx_hex}"],
                       capture_output=True, text=True, check=True)
        tx_iq = read_iq_hex(tx_hex)
        tx_c = (tx_iq[:, 0] + 1j * tx_iq[:, 1]) / 16384.0
        rx_iq, _, _ = apply_channel(tx_c, taps, args.snr, args.noise_seed, args.offset, prof)
        write_iq_hex(rx_hex, rx_iq)
        cmd = ["vvp", "-N", str(sim_bin), "+phase=1", f"+seed={seed:08x}", f"+rx={rx_hex}",
               f"+mode={args.mode}", f"+count={len(taps_q)}", f"+offset={args.offset}", f"+vcd={vcd_path}"]
        if args.mode == 1:
            cmd.append(f"+taps={tap_hex}")
        r = subprocess.run(cmd, capture_output=True, text=True, check=True)

    write_gtkw(gtkw_path, args.core, prof)
    for ln in r.stdout.splitlines():
        if ln.startswith(("RES ", "RX_DONE ")):
            print(ln)
    print(f"VCD : {vcd_path}")
    print(f"Open: gtkwave {vcd_path} {gtkw_path} &")

    if args.open:
        subprocess.Popen(["gtkwave", str(vcd_path), str(gtkw_path)],
                         stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


if __name__ == "__main__":
    main()
