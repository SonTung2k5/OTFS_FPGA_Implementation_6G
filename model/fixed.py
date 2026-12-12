"""Integer reference for the RTL mode-0 datapath (iq24 W24 F18)."""
from operator import index

import numpy as np

from .prbs import prbs_bits
from .estimator import estimate, sync, training
from .iq import iq_to_complex, quantize

_QCOS = (65536, 64277, 60547, 54491, 46341, 36410, 25080, 12785, 0)


def _round_shift(value, shift):
    q = value >> shift
    if shift:
        remainder = value - (q << shift)
        half = 1 << (shift - 1)
        q += remainder > half or (remainder == half and q & 1)
    return q


def rs(v, sh):
    """Round a signed integer right shift half-even and saturate to 24 bits."""
    q = _round_shift(int(v), sh)
    clipped = max(-(1 << 23), min((1 << 23) - 1, q))
    return clipped, clipped != q


def fft_row_fixed(row, inverse):
    n = len(row)
    if n not in (4, 8, 16, 32):
        raise ValueError("The RTL FFT supports 4, 8, 16 or 32 samples")
    if np.shape(row) != (n, 2):
        raise ValueError("An FFT row must have shape (N, 2)")
    levels = n.bit_length() - 1
    mem = [(0, 0)] * n
    sat = 0
    for addr, (i, q) in enumerate(row):
        real, sat_i = rs(index(i), 0)
        imag, sat_q = rs(index(q), 0)
        sat += sat_i or sat_q
        if levels % 2:
            real, sat_i = rs(real * 46341, 16)
            imag, sat_q = rs(imag * 46341, 16)
            sat += sat_i or sat_q
        bitrev = int(f"{addr:0{levels}b}"[::-1], 2)
        mem[bitrev] = (real, imag)

    for stage in range(levels):
        half = 1 << stage
        shift = int(stage < levels // 2)
        for base in range(0, n, 2 * half):
            for pos in range(half):
                a, b = base + pos, base + pos + half
                ar, ai = mem[a]
                br, bi = mem[b]
                k = pos << (4 - stage)
                wr = _QCOS[k] if k <= 8 else -_QCOS[16 - k]
                wi = _QCOS[abs(8 - k)] * (1 if inverse else -1)
                tr, ctr = rs(br * wr - bi * wi, 16)
                ti, cti = rs(br * wi + bi * wr, 16)
                xr, cxr = rs(ar + tr, shift)
                xi, cxi = rs(ai + ti, shift)
                yr, cyr = rs(ar - tr, shift)
                yi, cyi = rs(ai - ti, shift)
                mem[a], mem[b] = (xr, xi), (yr, yi)
                sat += ctr or cti or cxr or cxi or cyr or cyi
    return np.array(mem, dtype=np.int64), sat


def _fft_grid(grid, inverse):
    out = np.empty_like(grid)
    clips = 0
    for m, row in enumerate(grid):
        out[m], sat = fft_row_fixed(row, inverse)
        clips += sat
    return out, clips


def fixed_tx(seed, prof):
    bits = prbs_bits(seed, 2 * prof.MN)
    grid_dd = ((1 - 2 * bits.astype(np.int64)) << 17).reshape(prof.M, prof.N, 2)
    grid_dt, clips = _fft_grid(grid_dd, inverse=True)
    burst = np.concatenate((grid_dt[prof.M - prof.LCP:], grid_dt), axis=0)
    burst = burst.transpose(1, 0, 2).reshape(-1, 2)
    q = burst >> 4
    remainder = burst & 15
    q += (remainder > 8) | ((remainder == 8) & ((q & 1) != 0))
    clips += int(np.count_nonzero(np.any((q < -32768) | (q > 32767), axis=1)))
    return {
        "bits": bits, "grid_dd": grid_dd, "grid_dt": grid_dt,
        "tx_iq16": q.clip(-32768, 32767).astype(np.int16), "clip_tx": clips,
    }


def fixed_rx(rx_iq, prof, timing, ref_bits=None, train=0):
    iq = np.asarray(rx_iq)
    timing = index(timing)
    start = timing + prof.lburst(train) - prof.LDATA
    end = start + prof.LDATA
    if not 0 <= timing <= 16 or iq.ndim != 2 or iq.shape[1] != 2 or end > len(iq):
        raise ValueError("RX window does not contain a full data burst")
    if iq.dtype.kind not in ("i", "u") or np.any((iq < -32768) | (iq > 32767)):
        raise ValueError("RX I/Q must contain signed 16-bit integer values")
    useful = iq[start:end].reshape(prof.N, prof.M + prof.LCP, 2)[:, prof.LCP:]
    grid_rx = useful.transpose(1, 0, 2).astype(np.int64) << 4
    grid_dd, clips = _fft_grid(grid_rx, inverse=False)
    bits = (grid_dd < 0).astype(np.uint8).ravel()
    checked, errors = 0, 0
    if ref_bits is not None:
        ref = np.asarray(ref_bits)
        if ref.shape != bits.shape:
            raise ValueError("Reference bit count must match the profile")
        checked = bits.size
        errors = int(np.count_nonzero(bits != ref))
    return {
        "grid_rx": grid_rx, "grid_dd": grid_dd, "bits": bits,
        "bits_checked": checked, "bit_errors": errors, "clip_rx": clips,
    }


def fixed_training(prof):
    """Training ROM samples in the wire Q2.14 format."""
    return quantize(training(prof))[0]


def fixed_sync(rx_iq, prof):
    """Run the synchronization reference on Q2.14 wire samples."""
    return sync(iq_to_complex(rx_iq), prof)


def fixed_estimate(rx_iq, offset, prof):
    """Estimate from Q2.14 input with float phase and gain as a reference."""
    return estimate(iq_to_complex(rx_iq), offset, prof)
