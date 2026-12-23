"""Long BER sweep with the fixed-point model: same frames, seeds and receiver settings as model.sweep, more frames.

Run from the repository root:  OMP_NUM_THREADS=1 python3 runs/20261216_ber/ber_long.py
The first 50 small-configuration frames are checked against runs/huy_fixed_p0/ber.csv before the long run.
"""
import csv
import sys
from multiprocessing import Pool
from pathlib import Path

import numpy as np

sys.path.insert(0, '.')
from model.channel import apply_channel
from model.config import case_taps, load_channel_cases, load_profile
from model.detector import DEFAULT_ITERS
from model.fixed import fixed_training, fixed_tx
from model.iq import iq_to_complex
from model.make_vectors import DEFAULT_SEED, NOISE_SEED
from model.sweep import FATAL_FLAGS, MODES, _counts

FRAMES = {'p0': 4000, 'p2': 500}
CASES = {'p0': ['awgn_20', 'static_two_tap', 'doppler_three_tap'],
         'p2': ['awgn_20', 'static_two_tap', 'doppler_three_tap', 'doppler_four_tap_p2']}
SNRS = [float(s) for s in range(0, 31, 2)]
OUT = Path(__file__).parent


def point(job):
    profile, case, snr, frames = job
    prof = load_profile(profile)
    taps = case_taps(load_channel_cases()[case])
    preamble = iq_to_complex(fixed_training(prof))
    total = {m: [0, 0, 0] for m in MODES}  # bits, errors, rejected frames
    for i in range(frames):
        tx = fixed_tx(DEFAULT_SEED + i, prof)
        burst = np.concatenate((preamble, iq_to_complex(tx['tx_iq16'])))
        offset = (0, 8, 16)[i % 3]
        iq, variance, _ = apply_channel(burst, taps, snr, NOISE_SEED + i, offset, prof)
        for mode in MODES:
            bits, errors, flags = _counts(mode, iq, prof, tx['bits'], taps, variance, offset, True, DEFAULT_ITERS)
            total[mode][0] += bits
            total[mode][1] += errors
            total[mode][2] += bool(flags & FATAL_FLAGS)
    return [{'profile': profile, 'case': case, 'snr_db': snr, 'mode': m, 'frames': frames,
             'bits_checked': b, 'bit_errors': e, 'failed_frames': f} for m, (b, e, f) in total.items()]


def check(pool):
    old = {(r['case'], float(r['snr_db']), r['mode']): (int(r['bits_checked']), int(r['bit_errors']), int(r['failed_frames']))
           for r in csv.DictReader(open('runs/huy_fixed_p0/ber.csv'))}
    rows = sum(pool.map(point, [('p0', c, s, 50) for c in CASES['p0'] for s in (10.0, 14.0, 20.0)]), [])
    bad = [(r['case'], r['snr_db'], r['mode']) for r in rows
           if (r['case'], r['snr_db'], r['mode']) in old
           and old[r['case'], r['snr_db'], r['mode']] != (r['bits_checked'], r['bit_errors'], r['failed_frames'])]
    seen = sum((r['case'], r['snr_db'], r['mode']) in old for r in rows)
    print(f'check: {seen} old rows compared, {len(bad)} differ {bad[:5]}', flush=True)
    assert seen and not bad


if __name__ == '__main__':
    with Pool() as pool:
        check(pool)
        for profile in ('p0', 'p2'):
            jobs = [(profile, c, s, FRAMES[profile]) for c in CASES[profile] for s in SNRS]
            rows = sum(pool.map(point, jobs, chunksize=1), [])
            with open(OUT / f'ber_{profile}.csv', 'w', newline='') as f:
                w = csv.DictWriter(f, list(rows[0]))
                w.writeheader()
                w.writerows(rows)
            print(profile, 'done', len(rows), flush=True)
