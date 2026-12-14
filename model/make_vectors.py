"""Generate deterministic fixed-point OTFS vectors for Verilog readmemh."""
import argparse
import json
from pathlib import Path

import numpy as np

from .channel import apply_channel
from .config import case_taps, load_channel_cases, load_profile
from .fixed import (fft_row_fixed, fixed_cg, fixed_rx, fixed_sync, fixed_taps,
                    fixed_training, fixed_tx, quantize_taps)
from .iq import iq_to_complex

DEFAULT_SEED = 0x12345678
NOISE_SEED = 41


def write_hex(path, words, digits):
    with Path(path).open("w", encoding="ascii", newline="\n") as stream:
        for word in words:
            if digits in (8, 12, 16):
                i, q = word
                width = digits * 2
                mask = (1 << width) - 1
                word = ((int(q) & mask) << width) | (int(i) & mask)
            stream.write(f"{int(word):0{digits}x}\n")


def _bit_pairs(bits):
    return bits[::2] | (bits[1::2] << 1)


def _fft_cases(n):
    impulse = np.zeros((n, 2), dtype=np.int64)
    impulse[0, 0] = 1 << 17
    phase = 2j * np.pi * np.arange(n) / n
    tone = np.exp(phase) * (1 << 17)
    return [
        impulse, np.tile(impulse[0], (n, 1)),
        np.rint(np.column_stack((tone.real, tone.imag))).astype(np.int64),
        np.random.default_rng(NOISE_SEED).integers(-(1 << 17), 1 << 17, (n, 2)),
    ]


def _detector_vectors(prof, tx, fixtures, emit):
    """Export solver inputs, first iteration and decisions for R1/R2."""
    cases = ["static_two_tap", "doppler_three_tap"]
    if prof.profile_id == 2:
        cases.append("doppler_four_tap_p2")
    result = {}
    emit("training", fixed_training(prof), 8)
    for case in cases:
        taps = case_taps(fixtures[case])
        train = int(fixtures[case].get("train", False))
        offset = 8 if train else 0
        burst = tx["tx_iq16"]
        if train:
            burst = np.concatenate((fixed_training(prof), burst))
        iq, _, clips = apply_channel(iq_to_complex(burst), taps, None, NOISE_SEED, offset, prof)
        emit(f"rx_{case}", iq, 8)
        grid = fixed_rx(iq, prof, offset, train=train)["grid_rx"]
        emit(f"rx_grid_{case}", grid.reshape(-1, 2), 12)
        modes = {"r1": quantize_taps(taps, prof)}
        if train:
            timing, flags = fixed_sync(iq, prof)
            if flags or timing != offset:
                raise ValueError(f"Training sync failed for {case}")
            modes["r2"], flags = fixed_taps(iq, timing, prof)
            if flags:
                raise ValueError(f"Channel estimation failed for {case}")
        for mode, taps_q in modes.items():
            prefix = f"cg_{case}_{mode}"
            cg = fixed_cg(grid, taps_q, 1, 4, prof, train * 4096)
            scalars = {}
            for key, value in cg["first"].items():
                if isinstance(value, np.ndarray):
                    emit(f"{prefix}_{key}", value.reshape(-1, 2), 12)
                else:
                    scalars[key] = value
            emit(f"{prefix}_u", cg["u"].reshape(-1, 2), 12)
            emit(f"{prefix}_x_hat", cg["x_hat"].reshape(-1, 2), 12)
            bits = (cg["x_hat"] < 0).ravel().astype(np.uint8)
            emit(f"{prefix}_bits", _bit_pairs(bits), 1)
            result[prefix] = dict(taps_q=taps_q, timing=offset, data_start=train * 4096,
                                  lambda_q16=1, max_iters=4, iters=cg["iters"], flags=cg["flags"],
                                  channel_clip=clips, first=scalars,
                                  bits_checked=0 if cg["flags"] else bits.size,
                                  bit_errors=0 if cg["flags"] else int(np.count_nonzero(bits != tx["bits"])))
    return result


def make_vectors(name, out, seed):
    prof = load_profile(name)
    tx = fixed_tx(seed, prof)
    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    stages = []

    def emit(name, words, digits):
        file = f"{name}.hex"
        write_hex(out / file, words, digits)
        width, frac = {1: (2, 0), 8: (16, 14), 12: (24, 18), 16: (32, 18)}[digits]
        fmt = {1: "bit_pair", 8: "iq16", 12: "iq24", 16: "iq32"}[digits]
        stages.append({"name": name, "file": file, "format": fmt,
                       "W": width, "F": frac, "words": len(words)})

    emit("tx_bits", _bit_pairs(tx["bits"]), 1)
    emit("grid_dd", tx["grid_dd"].reshape(-1, 2), 12)
    emit("grid_dt", tx["grid_dt"].reshape(-1, 2), 12)
    emit("tx_iq", tx["tx_iq16"], 8)
    fft_cases = _fft_cases(prof.N)
    emit("fft_in", np.concatenate(fft_cases), 12)
    for filename, inverse in (("fft_out", False), ("ifft_out", True)):
        emit(filename, np.concatenate([fft_row_fixed(row, inverse)[0] for row in fft_cases]), 12)

    manifest = {
        "profile": name, **prof._asdict(), "seed": f"0x{seed:08x}",
        "LDATA": prof.LDATA, "LRX": prof.lrx(), "numpy_version": np.__version__,
        "ordering": {"grid": "m*N+k", "burst": "n*(M+LCP)+j, CP first",
                     "hex": "{Q,I}", "bit_pair": "{bQ,bI}"},
        "stages": stages,
        "fft": {"case_order": ["impulse", "dc", "tone", "random"],
                "twiddle": "W18 F16, 32-point table",
                "scale": "odd log2(N) prescale by 46341/65536, first floor(log2(N)/2) stages shift right 1",
                "rounding": "half-even", "saturation": "signed 24-bit per component"},
        "iq16_quantizer": {"shift": 4, "rounding": "half-even", "saturation": "signed 16-bit per component"},
        "expected": {}, "cases": {},
    }
    fixtures = load_channel_cases()
    burst = iq_to_complex(tx["tx_iq16"])
    for case, offset in (("identity", 0), ("identity", 5), ("awgn_20", 0)):
        fixture = fixtures[case]
        suffix = f"{case}_s{offset}"
        key = f"rx_{suffix}"
        iq, variance, channel_clip = apply_channel(
            burst, case_taps(fixture), fixture["snr_db"], NOISE_SEED, offset, prof
        )
        rx = fixed_rx(iq, prof, offset, tx["bits"])
        emit(key, iq, 8)
        emit(f"rx_grid_{suffix}", rx["grid_dd"].reshape(-1, 2), 12)
        emit(f"rx_bits_{suffix}", _bit_pairs(rx["bits"]), 1)
        manifest["cases"][key] = {**fixture, "offset": offset, "noise_seed": NOISE_SEED,
                                  "noise_var": variance, "channel_clip": channel_clip}
        manifest["expected"][key] = {
            **{k: rx[k] for k in ("bits_checked", "bit_errors", "clip_rx")},
            "clip_tx": tx["clip_tx"],
        }
    manifest["cg_format"] = dict(vector="W24 F18", dot="W64 F36", alpha_beta="U32 F16",
                                 lambda_q16="U32 F16", min_den_raw=1, stop="rho <= rho0 >> 20",
                                 nco="16 segments per quadrant W18 F16", rounding="half-even, division floors",
                                 taps_q=["delay", "phase_inc_i32", "I_Q2.14", "Q_Q2.14"])
    manifest["cg"] = _detector_vectors(prof, tx, fixtures, emit)
    (out / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8", newline="\n"
    )


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--profile", choices=("p0", "p2"), required=True)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--seed", type=lambda value: int(value, 0), default=DEFAULT_SEED)
    args = parser.parse_args(argv)
    if not 0 < args.seed < 1 << 32:
        parser.error("--seed must be a nonzero unsigned 32-bit integer")
    make_vectors(args.profile, args.out, args.seed)


if __name__ == "__main__":
    main()
