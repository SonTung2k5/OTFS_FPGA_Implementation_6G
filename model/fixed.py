"""Integer reference for OTFS transforms, detection and channel estimation."""
import math
from operator import index

import numpy as np

from .prbs import prbs_bits
from .detector import CG_FAIL
from .estimator import CSI_FAIL, SYNC_FAIL, TAP_TRUNCATED
from .iq import quantize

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


# ROM generation only. All datapath operations below use integer arithmetic.
_TURN = 1 << 32
_COS = np.rint(65536 * np.cos(np.arange(17) * (np.pi / 32))).astype(np.int64)
_COS = np.append(_COS, 0)
_ATAN = tuple(round(math.atan(2**-i) * _TURN / math.tau) for i in range(24))


def _shift(values, bits):
    base = values >> bits
    remainder = values & ((1 << bits) - 1)
    half = 1 << (bits - 1)
    return base + ((remainder > half) | ((remainder == half) & ((base & 1) != 0)))


def _cosine(phase):
    r = (phase >> 14) & 65535
    r = np.where(phase & (1 << 30), 65536 - r, r)
    addr, fraction = r >> 12, r & 4095
    base = _COS[addr]
    value = base - (((base - _COS[addr + 1]) * fraction + 2048) >> 12)
    return np.where(((phase >> 31) ^ (phase >> 30)) & 1, -value, value)


def _oscillator(phase):
    return _cosine(phase), _cosine(phase - (1 << 30))


def quantize_taps(taps, prof):
    """Encode physical CSI as (delay, signed phase increment, I14, Q14)."""
    gains, clips = quantize([gain for _, _, gain in taps])
    if clips:
        raise ValueError("Tap gain exceeds Q2.14")
    return [(index(d), round(hz * _TURN / prof.FS), int(i), int(q))
            for (d, hz, _), (i, q) in zip(taps, gains)]


def _weights(taps_q, prof, data_start):
    if not 1 <= len(taps_q) <= 4:
        raise ValueError("Expected one to four CSI taps")
    # With delay <= CP each useful column undergoes a circular shift.
    t = (data_start + prof.LCP + np.arange(prof.M)[:, None]
         + (prof.M + prof.LCP) * np.arange(prof.N))
    weights = []
    for tap in taps_q:
        delay, inc, i, q = map(index, tap)
        if not (0 <= delay <= prof.LCP and -2**31 <= inc < 2**31
                and -32768 <= i <= 32767 and -32768 <= q <= 32767):
            raise ValueError("Invalid quantized CSI tap")
        c, s = _oscillator(t * inc)
        weights.append((delay, _shift(i*c - q*s, 12), _shift(i*s + q*c, 12)))
    return weights


def _sat24(values):
    clipped = np.clip(values, -8388608, 8388607)
    return clipped, bool(np.any(clipped != values))


def _fixed_channel(grid, weights, adjoint):
    time = grid
    total = np.zeros_like(time)
    for delay, c, s in weights:
        if adjoint:
            s = -s
        src = time if adjoint else np.roll(time, delay, axis=0)
        i, q = src[..., 0], src[..., 1]
        product = np.stack((i*c - q*s, i*s + q*c), axis=-1)
        # For H^H conjugate at the receiving time before undoing the delay.
        total += np.roll(product, -delay, axis=0) if adjoint else product
    return _sat24(_shift(total, 18))


def _dot(a, b):
    # Up to 8192 products of signed 24-bit components fit a signed 64-bit sum.
    return int(np.sum(a * b, dtype=np.int64))


def _ratio(num, den):
    if den <= 0:
        raise ArithmeticError("Nonpositive denominator")
    quotient = (num << 16) // den
    if quotient >= 1 << 32:
        raise ArithmeticError("Q16.16 quotient overflow")
    return quotient


def _axpy(a, k, b):
    return _sat24(_shift((a << 16) + k * b, 16))


def fixed_cg(grid_rx, taps_q, lambda_q16, max_iters, prof, data_start=0):
    """Apply cg_solver to post-CP iq24 samples, then FFT the solution."""
    y = np.asarray(grid_rx)
    if y.shape != (prof.M, prof.N, 2) or y.dtype.kind != "i":
        raise ValueError("Expected signed integer grid (M,N,2)")
    lam, budget = index(lambda_q16), index(max_iters)
    if not 0 <= lam < 2**32 or not 1 <= budget <= 16 or data_start not in (0, 4096):
        raise ValueError("Invalid lambda, iteration budget or burst start")
    weights = _weights(taps_q, prof, data_start)
    y, clipped = _sat24(y.astype(np.int64))
    r, sat = _fixed_channel(y, weights, True)
    failed = clipped or sat
    p = r
    u = np.zeros_like(y)
    rho = initial = _dot(r, r)
    first = {}
    used = 0
    while rho and used < budget:
        hp, sat_h = _fixed_channel(p, weights, False)
        q, sat_a = _fixed_channel(hp, weights, True)
        q, sat_q = _axpy(q, lam, p)
        den = _dot(p, q)
        try:
            alpha = _ratio(rho, den)
        except ArithmeticError:
            failed = True
            break
        u, sat_u = _axpy(u, alpha, p)
        r_next, sat_r = _axpy(r, -alpha, q)
        rho_next = _dot(r_next, r_next)
        used += 1
        failed |= sat_h or sat_a or sat_q or sat_u or sat_r
        if used == 1:
            first = dict(b=r, hp=hp, q=q, x=u, r=r_next, rho=rho,
                         den=den, alpha=alpha, rho_next=rho_next)
        if failed or rho_next <= initial >> 20 or used == budget:
            break
        try:
            beta = _ratio(rho_next, rho)
        except ArithmeticError:
            failed = True
            break
        p, sat_p = _axpy(r_next, beta, p)
        failed |= sat_p
        if used == 1:
            first.update(p=p, beta=beta)
        r, rho = r_next, rho_next
    x, clips = _fft_grid(u, inverse=False) if not failed else (np.zeros_like(u), 0)
    return dict(x_hat=x, u=u, iters=used, flags=CG_FAIL if failed else 0,
                first=first, clip_rx=clips)


def fixed_training(prof):
    iq = np.zeros((prof.lburst(1) - prof.LDATA, 2), dtype=np.int16)
    iq[::256, 0] = 8192
    return iq


def _training_energy(rx_iq):
    iq = np.asarray(rx_iq)
    if iq.ndim != 2 or iq.shape[1] != 2 or iq.dtype != np.int16:
        raise ValueError("Expected int16 training samples (L,2)")
    if len(iq) < 4096:
        return None, None, None
    pulses = iq[:4096].astype(np.int64).reshape(16, 256, 2)
    energy = np.sum(pulses * pulses, axis=(0, 2))
    # Threshold times 512 in raw squared Q2.14 units.
    threshold = max(6 * int(energy[64:96].sum()), 512 * 16)
    return pulses, energy, threshold


def fixed_sync(rx_iq, prof):
    _, energy, threshold = _training_energy(rx_iq)
    if energy is not None:
        hits = np.flatnonzero(32 * energy[:17 + prof.LCP] > threshold)
        if hits.size and hits[0] <= 16:
            return int(hits[0]), 0
    return None, SYNC_FAIL


def _angle(x, y):
    """Vectoring CORDIC, signed angle in turns scaled by 2^32."""
    x, y = int(x) << 20, int(y) << 20
    angle = 0
    if x < 0:
        angle = (1 << 31) if y >= 0 else -(1 << 31)
        x, y = -x, -y
    for k, step in enumerate(_ATAN):
        sign = 1 if y >= 0 else -1
        x, y = x + sign * (y >> k), y - sign * (x >> k)
        angle += sign * step
    return angle, x >> 20


def fixed_taps(rx_iq, offset, prof):
    """Estimate CSI directly in SET_CSI integers from the pulse train."""
    pulses, energy, threshold = _training_energy(rx_iq)
    if pulses is None or not 0 <= offset <= 16:
        return [], SYNC_FAIL
    powers = energy[offset:offset + prof.LCP + 1]
    hits = np.flatnonzero(32 * powers > threshold)
    if not hits.size:
        return [], CSI_FAIL
    flags = 0
    if hits.size > 4:
        hits = np.sort(hits[np.argsort(-powers[hits], kind="stable")[:4]])
        flags = TAP_TRUNCATED
    taps = []
    for delay in hits.tolist():
        i, q = pulses[:, offset + delay].T
        real = int(i[1:] @ i[:-1] + q[1:] @ q[:-1])
        imag = int(q[1:] @ i[:-1] - i[1:] @ q[:-1])
        angle, mag = _angle(real, imag)
        if (mag << 18) < (threshold // 2) * 25294 or (real < 0 and imag == 0):
            return [], flags | CSI_FAIL
        inc = (((angle + 128 + 2**31) % _TURN) - 2**31) >> 8
        c, s = _oscillator((256 * np.arange(16) + delay) * inc)
        gi = _round_shift(int(i @ c + q @ s), 19)
        gq = _round_shift(int(q @ c - i @ s), 19)
        if not (-32768 <= gi <= 32767 and -32768 <= gq <= 32767):
            return [], flags | CSI_FAIL
        taps.append((delay, inc, gi, gq))
    return taps, flags


def fixed_estimate(rx_iq, offset, prof):
    """Decode the fixed tap register values into Hz and physical gain."""
    taps, flags = fixed_taps(rx_iq, offset, prof)
    return [(d, inc * prof.FS / _TURN, complex(i, q) / 16384)
            for d, inc, i, q in taps], flags
