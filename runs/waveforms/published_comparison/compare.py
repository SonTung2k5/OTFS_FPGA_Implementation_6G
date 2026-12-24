"""BER of this work against the LMMSE receiver of Li and Yu, IEEE Trans. Commun. 71(3), 2023, Fig. 5(a).

    python runs/waveforms/published_comparison/compare.py            100 new random channels
    python runs/waveforms/published_comparison/compare.py 100 42     100 channels from channel set 42 (any whole number from 0 to 9999)
    python runs/waveforms/published_comparison/compare.py 2000 0     the numbers on the slide

authors(): rebuilt in Python from https://github.com/Alga53/DISMMSE-Turbo-Equalizer-for-OTFS
           (DI_S_MMSE.m with iter = 1, Generate_HDD.m, MMSE_estimator.m).
ours():    the fixed-point model of our receiver in model/fixed.py; check_verilog.py compares it with the Verilog.
"""
import csv
import os
import random
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

os.environ.setdefault("OMP_NUM_THREADS", "1")
import numpy as np
import scipy.sparse as sp
from scipy.sparse.linalg import gmres

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[2]))
from model.channel import apply_channel
from model.config import load_profile
from model.fixed import fixed_cg, fixed_rx, fixed_tx, quantize_taps

M, N, CP, PATHS, MN = 64, 32, 16, 4, 2048
EBN0 = (0, 2, 4, 6, 8, 10, 12, 14, 16)
PUBLISHED = (14.2, 10.3, 6.7, 4.0, 2.2, 1.07, 0.47, 0.19, 0.084)  # percent, read from the LMMSE line of Fig. 5(a)
PROF = load_profile("p0")._replace(M=M, N=N, LCP=CP)
LEVEL = 0.5   # receive level: at 1.0 about 2% of frames overflow on very strong channels
TX_POWER = 0.5


def channel(k):
    """Four random paths: gain, delay in samples, Doppler in turns per frame. Both receivers get the same ones."""
    r = np.random.default_rng(10**6 + k)
    h = (r.standard_normal(PATHS) + 1j * r.standard_normal(PATHS)) / np.sqrt(2 * PATHS)
    return h, r.integers(0, 11, PATHS), r.integers(-6, 7, PATHS)


def authors(k):
    r = np.random.default_rng(7 * 10**6 + k)
    h, delay, doppler = channel(k)
    row = np.arange(MN)
    m, n = row % M, row // M
    H = sum(sp.csr_matrix((g * np.exp(2j * np.pi / MN * v * ((m - t) % M)) * np.where(m < t, np.exp(-2j * np.pi * n / N), 1),
                           (row, (m - t) % M + M * ((n - v) % N))), (MN, MN)) for g, t, v in zip(h, delay, doppler))
    bits = r.integers(0, 2, (MN, 2))
    x = ((1 - 2 * bits[:, 0]) + 1j * (1 - 2 * bits[:, 1])) / np.sqrt(2)
    noise = (r.standard_normal(MN) + 1j * r.standard_normal(MN)) / np.sqrt(2)
    HH = H.conj().T
    errors = []
    for e in EBN0:
        n0 = (MN + CP) / (2 * MN) / 10**(e / 10)
        f, _ = gmres(H @ HH + n0 * sp.identity(MN), H @ x + np.sqrt(n0) * noise, restart=5, rtol=1e-3, maxiter=100)
        u = HH @ f
        errors.append(int(((u.real < 0) != bits[:, 0]).sum() + ((u.imag < 0) != bits[:, 1]).sum()))
    return errors


def frame(k, ebn0):
    """One random channel and one received frame for our receiver."""
    taps = [(int(d), float(v) * PROF.FS / PROF.LDATA, complex(g)) for g, d, v in zip(*channel(k))]
    seed = 0x12345678 + k  # data bits, as in the FPGA's bit generator; the channel set only picks the channels
    tx = fixed_tx(seed, PROF)
    x = (tx["tx_iq16"][:, 0] + 1j * tx["tx_iq16"][:, 1]) / 16384
    y = sum(g * np.r_[np.zeros(d), x[:len(x) - d]] * np.exp(2j * np.pi * f * np.arange(len(x)) / PROF.FS) for d, f, g in taps)
    n0 = 10**(-(ebn0 + 10 * np.log10(2)) / 10)
    # The noise follows the transmitted power, as in the paper, so a weak channel really has a low SNR.
    snr = 10 * np.log10(np.mean(np.abs(y)**2) / (TX_POWER * n0))
    iq, _, _ = apply_channel(x * LEVEL, taps, snr, k * 100 + ebn0, 0, PROF)
    tq = quantize_taps([(d, f, g * LEVEL) for d, f, g in taps], PROF)
    lam = max(1, round(n0 * LEVEL**2 * 65536))
    out = fixed_cg(fixed_rx(iq, PROF, 0)["grid_rx"], tq, lam, 8, PROF)
    errors = int(((out["x_hat"] < 0).ravel() != tx["bits"]).sum())
    return seed, iq, tq, lam, out, errors


def ours(k):
    return [frame(k, e)[-1] for e in EBN0]


def both(k):
    return authors(k), ours(k)


def main(channels, chosen):
    if not (channels > 0 and 0 <= chosen <= 9999):
        raise SystemExit("usage: compare.py [channels] [channel set, 0 to 9999]")
    print(f"channel set {chosen}: {channels} random channels, the same for both receivers, {2 * MN} bits per frame\nraw bit errors in each frame, at Eb/N0 = {', '.join(map(str, EBN0))} dB\n")
    start, a, o = time.time(), [], []
    row = lambda v: " ".join(f"{x:5d}" for x in v)
    with ProcessPoolExecutor(min(10, os.cpu_count() or 1)) as pool:
        for n, (x, y) in enumerate(pool.map(both, range(10000 * chosen, 10000 * chosen + channels)), 1):
            a.append(x)
            o.append(y)
            print(f"channel {n:4d}   authors' method {row(x)}   |   this work {row(y)}", flush=True)
    a, o, bits = np.sum(a, axis=0), np.sum(o, axis=0), channels * 2 * MN
    with open(HERE / f"results_{channels}_set{chosen}.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow("ebn0_db channels bits_checked published_ber_read_from_graph errors_authors_method ber_authors_method errors_this_work ber_this_work".split())
        for i, e in enumerate(EBN0):
            w.writerow([e, channels, bits, PUBLISHED[i] / 100, a[i], a[i] / bits, o[i], o[i] / bits])
    print(f"\ntotal, {bits:,} bits per point, {time.time() - start:.0f} s\nEb/N0        authors' method: errors, BER      this work: errors, BER")
    for i, e in enumerate(EBN0):
        print(f"{e:3d} dB {a[i]:20,d} {100 * a[i] / bits:9.3g}% {o[i]:20,d} {100 * o[i] / bits:9.3g}%")


if __name__ == "__main__":
    args = [int(v) for v in sys.argv[1:3]]
    main(args[0] if args else 100, args[1] if len(args) > 1 else random.randint(1, 9999))
