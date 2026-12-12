"""Run reproducible R0, R1 and R2 BER sweeps and compare saved board runs."""
import argparse
import csv
import json
from pathlib import Path

import numpy as np

from .channel import apply_channel
from .config import TRAIN_LENGTH, case_taps, load_channel_cases, load_profile
from .detector import DEFAULT_ITERS, detect_cg
from .estimator import estimate, sync, training
from .fixed import fixed_rx, fixed_tx
from .iq import iq_to_complex, qpsk_demap, unpack_iq
from .make_vectors import DEFAULT_SEED, NOISE_SEED
from .otfs import rx_reduced

MODES = ("R0", "R1", "R2")
FATAL_FLAGS = 7


def _row(case, snr, mode, bits, errors, failures):
    return {
        "case": case, "snr_db": snr, "mode": mode, "bits_checked": bits,
        "bit_errors": errors, "ber": errors / bits if bits else None, "failed_frames": failures,
    }


def _counts(mode, iq, prof, bits, taps, variance, offset, train, iters, lam=None):
    if mode == "R0":
        result = fixed_rx(iq, prof, offset, bits, train)
        return result["bits_checked"], result["bit_errors"], 0
    y = iq_to_complex(iq)
    flags = 0
    if mode == "R2":
        offset, flags = sync(y, prof)
        if flags:
            return 0, 0, flags
        taps, flags = estimate(y, offset, prof)
        if flags & FATAL_FLAGS:
            return 0, 0, flags
    data_start = TRAIN_LENGTH if train else 0
    ydd = rx_reduced(y, prof, offset + data_start)
    if lam is None:
        lam = max(2 * variance, 2**-16)
    x, _, cg_flags = detect_cg(ydd, taps, lam, iters, prof, data_start)
    flags |= cg_flags
    if flags & FATAL_FLAGS:
        return 0, 0, flags
    errors = np.count_nonzero(bits != qpsk_demap(x.ravel()))
    return bits.size, int(errors), flags


def run_sweep(profile, cases, snrs, frames, seed=DEFAULT_SEED, iters=DEFAULT_ITERS):
    prof = load_profile(profile)
    fixtures = load_channel_cases()
    if frames < 1 or seed < 1 or seed + frames > 1 << 32 or iters < 1:
        raise ValueError("Require positive frames, iterations and a nonzero 32-bit seed range")
    for case in cases:
        if any(d > prof.LCP for d, _, _ in case_taps(fixtures[case])):
            raise ValueError(f"Tap delay in {case} exceeds CP for {profile}")
    rows, detail = [], []
    preamble = training(prof)
    tx_frames = [fixed_tx(seed + i, prof) for i in range(frames)]
    bursts = [np.concatenate((preamble, iq_to_complex(tx["tx_iq16"]))) for tx in tx_frames]
    for case in cases:
        taps = case_taps(fixtures[case])
        for snr in snrs:
            totals = {mode: [0, 0, 0] for mode in MODES}
            for i, (tx, burst) in enumerate(zip(tx_frames, bursts)):
                offset = (0, 8, 16)[i % 3]
                noise_seed = NOISE_SEED + i
                iq, variance, clips = apply_channel(burst, taps, snr, noise_seed, offset, prof)
                results = {}
                for mode in MODES:
                    bits, errors, flags = _counts(
                        mode, iq, prof, tx["bits"], taps, variance, offset, True, iters
                    )
                    results[mode] = {"bits_checked": bits, "bit_errors": errors, "flags": flags}
                    total = totals[mode]
                    total[0] += bits
                    total[1] += errors
                    total[2] += bool(flags & FATAL_FLAGS)
                detail.append({"case": case, "snr_db": snr, "frame_id": i + 1,
                               "seed": seed + i, "noise_seed": noise_seed, "offset": offset,
                               "noise_variance": variance, "clip_channel": clips, "results": results})
            rows.extend(_row(case, snr, mode, *totals[mode]) for mode in MODES)
    return rows, detail


def compare_runs(run_roots):
    """Replay frames with saved RX I/Q and match records by run and frame ID."""
    for root in run_roots:
        for path in sorted(Path(root).rglob("summary.json")):
            summary = json.loads(path.read_text(encoding="utf-8"))
            config = summary.get("config", {})
            if "profile" not in config or "case" not in config:
                continue
            prof = load_profile(config["profile"])
            case = config["case"]
            taps = case_taps(config if "taps" in config else load_channel_cases()[case])
            for frame in summary.get("frames", []):
                fid = frame["frame_id"]
                dump = path.parent / f"{fid}_rx.iq"
                rx_exists = dump.is_file()
                mode = MODES[frame["mode"]]
                model_bits = model_errors = model_flags = None
                if rx_exists and frame.get("seed") and not frame.get("transport_error"):
                    train = bool(config.get("train")) or mode == "R2"
                    offset = config.get("offset", frame.get("sync_offset", 0))
                    iq = unpack_iq(dump.read_bytes())
                    tx = fixed_tx(frame["seed"], prof)
                    lam_q = frame.get("lambda_q16", 0)
                    model_bits, model_errors, model_flags = _counts(
                        mode, iq, prof, tx["bits"], taps, frame.get("noise_variance", 0),
                        offset, train, config.get("iters", DEFAULT_ITERS),
                        lam_q / 65536 if lam_q else None,
                    )
                yield {
                    "run": str(path.parent), "source": config.get("source", "host log"),
                    "case": case, "snr_db": config.get("snr_db"), "mode": mode,
                    "frame_id": fid, "board_bits": frame["bits_checked"],
                    "board_errors": frame["bit_errors"], "model_bits": model_bits,
                    "model_errors": model_errors, "model_flags": model_flags,
                    "rx_iq_saved": rx_exists,
                }


def _csv(path, rows):
    with path.open("w", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)


def _plots(out, rows, comparisons):
    try:
        import matplotlib.pyplot as plt
    except ImportError:
        return
    fig, ax = plt.subplots()
    for case, mode in sorted({(r["case"], r["mode"]) for r in rows}):
        points = sorted((r["snr_db"], r["ber"]) for r in rows
                        if r["case"] == case and r["mode"] == mode and r["ber"] is not None)
        if points:
            ax.plot(*zip(*points), marker=".", label=f"{case} {mode}")
    ax.set(xlabel="SNR (dB)", ylabel="Observed BER")
    if ax.lines:
        ax.legend(fontsize="small")
    fig.tight_layout()
    fig.savefig(out / "ber.png", dpi=160)
    plt.close(fig)

    matched = [row for row in comparisons if row["board_bits"] and row["model_bits"]]
    if matched:
        fig, ax = plt.subplots()
        for run in dict.fromkeys(row["run"] for row in matched):
            subset = [row for row in matched if row["run"] == run]
            position = [row["frame_id"] for row in subset]
            label = f"{Path(run).name} ({subset[0]['source']})"
            ax.plot(position, [r["board_errors"] / r["board_bits"] for r in subset],
                    marker="o", label=label)
            ax.plot(position, [r["model_errors"] / r["model_bits"] for r in subset],
                    marker="x", linestyle="--", label=f"{Path(run).name} model")
        ax.set(xlabel="Frame ID", ylabel="Observed BER")
        ax.legend(fontsize="small")
        fig.tight_layout()
        fig.savefig(out / "board_vs_model.png", dpi=160)
        plt.close(fig)


def _snrs(value):
    try:
        start, step, stop = map(float, value.split(":"))
        if not np.all(np.isfinite([start, step, stop])) or step <= 0 or start > stop:
            raise ValueError
        count = int(np.floor((stop - start) / step + 1e-12)) + 1
    except (ValueError, OverflowError) as exc:
        raise argparse.ArgumentTypeError("Use ascending SNR start:step:stop") from exc
    return [start + i * step for i in range(count)]


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--profile", choices=("p0", "p2"), required=True)
    parser.add_argument("--cases", required=True, help="Comma-separated channel fixtures")
    parser.add_argument("--snr", type=_snrs, required=True, help="Inclusive start:step:stop in dB")
    parser.add_argument("--frames", type=int, required=True)
    parser.add_argument("--seed", type=lambda value: int(value, 0), default=DEFAULT_SEED)
    parser.add_argument("--iters", type=int, default=DEFAULT_ITERS)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--board-runs", action="append", type=Path, help="Root to scan for host summary.json")
    args = parser.parse_args(argv)
    cases = args.cases.split(",")
    fixtures = load_channel_cases()
    if any(case not in fixtures for case in cases):
        parser.error("--cases must contain known channel fixtures")
    try:
        rows, detail = run_sweep(args.profile, cases, args.snr, args.frames, args.seed, args.iters)
    except ValueError as exc:
        parser.error(str(exc))
    comparisons = list(compare_runs(args.board_runs or [Path("runs")]))
    args.out.mkdir(exist_ok=True, parents=True)
    _csv(args.out / "ber.csv", rows)
    if comparisons:
        _csv(args.out / "board_comparison.csv", comparisons)
    (args.out / "manifest.json").write_text(json.dumps({
        "profile": args.profile, "iterations": args.iters, "numpy_version": np.__version__,
        "fixtures": {case: fixtures[case] for case in cases}, "frames": detail,
    }, indent=2) + "\n", encoding="utf-8")
    _plots(args.out, rows, comparisons)


if __name__ == "__main__":
    main()
