"""Generate deterministic fixed-point OTFS vectors for Verilog readmemh."""
import argparse
import json
from pathlib import Path

import numpy as np

from .channel import apply_channel
from .config import case_taps, load_channel_cases, load_profile
from .fixed import fft_row_fixed, fixed_rx, fixed_tx
from .iq import iq_to_complex

DEFAULT_SEED = 0x12345678
NOISE_SEED = 41


def write_hex(path, words, digits):
    with Path(path).open("w", encoding="ascii", newline="\n") as stream:
        for word in words:
            if digits in (8, 12):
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


def make_vectors(name, out, seed):
    prof = load_profile(name)
    tx = fixed_tx(seed, prof)
    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    stages = []

    def emit(name, words, digits):
        file = f"{name}.hex"
        write_hex(out / file, words, digits)
        width, frac = {1: (2, 0), 8: (16, 14), 12: (24, 18)}[digits]
        fmt = {1: "bit_pair", 8: "iq16", 12: "iq24"}[digits]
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
