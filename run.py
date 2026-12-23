"""One entry point for project tasks. `python run.py` lists the commands."""
import csv
import datetime
import importlib.util
import json
import os
import pathlib
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent


SIZES = {"small": "p0", "large": "p2"}  # 16x8 and 128x32 frames
TAPS = {"2": "static_two_tap", "3": "doppler_three_tap", "4": "doppler_four_tap_p2"}
PARTS = {"known-paths": "g5", "measured-paths": "g6"}


def pick(names, table):
    unknown = [n for n in names if n not in table]
    if unknown:
        sys.exit(f"unknown: {' '.join(unknown)}. Choose from: {', '.join(table)}")
    return [table[n] for n in names or table]


def modelsim(tool):
    found = shutil.which(tool)
    if found:
        return found
    path = pathlib.Path(os.environ.get("MODELSIM", r"D:\modelsim_ase\win32aloem")) / f"{tool}.exe"
    if not path.exists():
        sys.exit(f"{tool} not found: set the MODELSIM environment variable to its folder")
    return str(path)


def ref(size="small"):
    """[small|large]   run the golden model, write its files to build/"""
    profile = pick([size], SIZES)[0]
    subprocess.run([sys.executable, "-m", "model.make_vectors", "--profile", profile,
                    "--out", f"build/{profile}"], cwd=ROOT, check=True, stdout=subprocess.DEVNULL)
    print(f"Done: build/{profile}")


def check(size="small"):
    """[small|large]   check the golden model still gives its saved outputs"""
    ref(size)
    profile = SIZES[size]
    saved = sorted((ROOT / "tb" / "vectors" / profile).glob("*.hex"))
    bad = []
    for path in saved:
        new = ROOT / "build" / profile / path.name
        # split() ignores Windows/Unix line-ending differences
        if not new.exists() or new.read_bytes().split() != path.read_bytes().split():
            bad.append(path.name)
    print(f"{len(saved) - len(bad)}/{len(saved)} files identical" + "".join(f"\nDIFFERS {n}" for n in bad))
    return bool(bad) or not saved


def test():
    """                test the Python models (runs them, not lint)"""
    skip = []
    if not importlib.util.find_spec("serial"):
        skip = ["--ignore=tests/test_g4_transport.py", "--ignore=tests/test_demo.py"]
        print("pyserial is not installed: skipping the transport and demo tests", flush=True)
    return subprocess.run([sys.executable, "-m", "pytest", "-q", "tests", *skip], cwd=ROOT).returncode


def sim(*parts):
    """[known-paths measured-paths]  Verilog tests in ModelSim"""
    failed = False
    for gate in pick(parts, PARTS):
        part = next(n for n, g in PARTS.items() if g == gate)
        result = subprocess.run([modelsim("vsim"), "-c", "-do", f"tb/{gate}.do"],
                                cwd=ROOT, capture_output=True, text=True)
        bad = [line for line in result.stdout.splitlines()
               if "FAIL" in line or "** Error" in line or "** Fatal" in line]
        ok = result.returncode == 0 and not bad
        failed |= not ok
        print(f"{part}: {'PASS' if ok else 'FAIL'}", *bad[:5], sep="\n  " if bad else "", flush=True)
    return failed


def refmodel(*sizes):
    """[small large]   Verilog echo removal against the golden model, bit for bit"""
    failed = False
    (ROOT / "build").mkdir(exist_ok=True)
    log = (ROOT / "build" / "refmodel.log").open("w", encoding="utf-8")
    for profile in pick(sizes, SIZES):
        size = next(n for n, p in SIZES.items() if p == profile)
        base = ROOT / "tb" / "vectors" / profile
        manifest = json.loads((base / "manifest.json").read_text())
        work = ROOT / "build" / f"cg_{profile}"
        work.mkdir(parents=True, exist_ok=True)
        sources = [str(p) for d in ("common", "tx", "rx") for p in sorted((ROOT / "rtl" / d).glob("*.v"))]
        subprocess.run([modelsim("vlib"), "work"], cwd=work, capture_output=True)
        subprocess.run([modelsim("vlog"), "-quiet", f"+incdir+{ROOT}/tb", f"+incdir+{ROOT}/rtl/common",
                        str(ROOT / "tb" / "tb_vectors_cg.v"), *sources], cwd=work, check=True)
        sizes = [f"-gtb_vectors_cg/{k}={manifest[f]}" for k, f in (("M", "M"), ("N", "N"), ("CP", "LCP"))]
        for prefix, case in manifest["cg"].items():
            channel, mode = prefix[3:].rsplit("_r", 1)
            words = [f"{q & 65535:04x}{i & 65535:04x}{phase & 0xffffffff:08x}{delay:04x}"
                     for delay, phase, i, q in case["taps_q"]]
            (work / "taps.hex").write_text("\n".join(words) + "\n", encoding="ascii")
            args = [f"+rx={base.as_posix()}/rx_{channel}.hex", f"+grid={base.as_posix()}/{prefix}_x_hat.hex",
                    f"+mode={mode}", f"+train={case['data_start'] // 4096}", f"+count={len(words)}",
                    f"+offset={case['timing']}", f"+rounds={case['iters']}",
                    f"+errors={case['bit_errors']}", f"+seed={manifest['seed'][2:]}"]
            result = subprocess.run([modelsim("vsim"), "-c", "-quiet", *sizes, "tb_vectors_cg", *args,
                                     "-do", "run -all; quit -f"], cwd=work, capture_output=True, text=True)
            who = "told the paths" if mode == "1" else "measures the paths"
            ok = "PASS tb_vectors_cg" in result.stdout
            log.write(f"=== {size} frame, {prefix} ({who}) ===\n{result.stdout}\n")
            failed |= not ok
            print(f"{size} frame, {channel.replace('_p2', '').replace('_', ' ')}, {who}: {'PASS' if ok else 'FAIL' + result.stdout[-400:]}", flush=True)
    log.close()
    print(f"Full log: {log.name}")
    return failed


def sweep(size="small", frames="20", snr="0:5:30", taps="3", rounds="4"):
    """[small|large] [frames] [from:step:to dB] [taps 2|3|4] [rounds 1-16]  bit errors against noise (Python, not FPGA)"""
    profile = pick([size], SIZES)[0]
    case = pick([taps], TAPS)[0]
    if taps == "4" and size != "large":
        sys.exit("4 taps need the large frame: the longest delay does not fit the small one")
    if not (rounds.isdigit() and 1 <= int(rounds) <= 16):
        sys.exit("solver rounds must be 1 to 16")
    stamp = datetime.datetime.now().strftime("%Y-%m-%d_%H-%M")
    out, n = ROOT / "build" / f"sweep_{size}_{stamp}", 2
    while out.exists():  # a second run in the same minute must not overwrite the first
        out, n = ROOT / "build" / f"sweep_{size}_{stamp}_{n}", n + 1
    subprocess.run([sys.executable, "-m", "model.sweep", "--profile", profile, "--cases", case, "--iters", rounds,
                    "--frames", frames, "--snr", snr, "--out", str(out),
                    "--board-runs", str(out)], cwd=ROOT, check=True)
    names = {"R1": "told the taps", "R2": "measures the taps"}
    with open(out / "ber.csv", newline="", encoding="utf-8") as handle:
        rows = [r for r in csv.DictReader(handle) if r["mode"] in names]
        for row in rows:
            rate = f"{float(row['ber']):.2e}" if row["ber"] else "no data"
            print(f"{float(row['snr_db']):5.1f} dB  {names[row['mode']]:18}  {rate}  "
                  f"({row['bit_errors']} wrong of {row['bits_checked']} bits, {row['failed_frames']} failed frames)")
    with open(out / "ber.csv", "w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)
    print(f"Table and plot (ber.csv, ber.png): {out}")


def rounding(seed="0x12345678", rounds="4"):
    """[seed] [rounds 1-16]     floating point against fixed point: the largest rounding difference"""
    try:
        seed_value, iters = int(seed, 0), int(rounds)
    except ValueError:
        sys.exit("seed and rounds must be whole numbers")
    if not (0 < seed_value < 1 << 32 and 1 <= iters <= 16):
        sys.exit("seed must be 1 to 0xFFFFFFFF, rounds 1 to 16")
    import numpy as np
    from model.channel import apply_channel
    from model.config import case_taps, load_channel_cases, load_profile
    from model.detector import detect_cg
    from model.estimator import training
    from model.fixed import fixed_cg, fixed_rx, fixed_tx, quantize_taps
    from model.iq import ROUNDING_LIMIT, iq_to_complex, qpsk_map
    from model.otfs import grid_from_symbols, tx_reduced

    cases, failed = load_channel_cases(), False

    def report(part, size, count, worst, limit=ROUNDING_LIMIT):
        nonlocal failed
        failed |= bool(worst > limit)
        print(f"{part:12} {size:6} {count:6} values  largest difference {worst * 16384:5.2f} steps  "
              f"allowed {limit * 16384:.0f} steps  {'PASS' if worst <= limit else 'FAIL'}")

    for size, profile in SIZES.items():
        prof = load_profile(profile)
        tx = fixed_tx(seed_value, prof)
        exact = np.ravel(tx_reduced(grid_from_symbols(qpsk_map(tx["bits"]), prof), prof))
        stored = np.ravel(iq_to_complex(tx["tx_iq16"]))
        report("transmitter", size, exact.size, np.abs(exact - stored).max())
        worst, count = 0.0, 0
        for name in ("static_two_tap", "doppler_three_tap", "doppler_four_tap_p2"):
            taps = case_taps(cases[name])
            if max(d for d, _, _ in taps) > prof.LCP:
                continue  # longest delay does not fit this frame
            train = int(cases[name].get("train", False))
            burst = iq_to_complex(tx["tx_iq16"])
            if train:
                burst = np.concatenate((training(prof), burst))
            iq, _, _ = apply_channel(burst, taps, None, 41, 8, prof)
            grid = fixed_rx(iq, prof, 8, train=train)["grid_rx"]
            x = fixed_cg(grid, quantize_taps(taps, prof), 1, iters, prof, train * 4096)["x_hat"]
            y = (grid[..., 0] + 1j * grid[..., 1]) / 2**18
            ref = detect_cg(np.fft.fft(y, axis=1, norm="ortho"), taps, 2**-16, iters, prof, train * 4096)[0]
            worst = max(worst, np.abs((x[..., 0] + 1j * x[..., 1]) / 2**18 - ref).max())
            count += ref.size
        report("receiver", size, count, worst)
    return failed


# To add a feature: write a function with a one-line docstring and list it here.
COMMANDS = {f.__name__: f for f in (ref, check, test, sim, refmodel, sweep, rounding)}

if __name__ == "__main__":
    if len(sys.argv) < 2 or sys.argv[1] not in COMMANDS:
        print("usage: python run.py <command>\n")
        for name, function in COMMANDS.items():
            print(f"  {name:9} {function.__doc__}")
        print("\n  small = 16x8 frame, large = 128x32 frame. No option = all."
              f"\n  Settings files: {ROOT / 'configs'}")
        sys.exit(len(sys.argv) > 1)
    sys.exit(int(bool(COMMANDS[sys.argv[1]](*sys.argv[2:]))))
