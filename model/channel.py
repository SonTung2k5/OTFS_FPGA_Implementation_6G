"""Local PC channel, PLAN §4.2. Input is the actual complex TX burst."""
import numpy as np


def apply_channel(x, taps, snr_db, noise_seed, offset, prof):
    data_len = prof.N * (prof.M + prof.LCP)
    if len(x) - data_len not in (0, 4096) or not 0 <= offset <= 16:
        raise ValueError("Invalid burst length or sample offset")

    y = np.zeros(len(x) + 32, dtype=np.complex128)
    for delay, hz, gain in taps:
        if not 0 <= delay <= prof.LCP:
            raise ValueError("Delay exceeds CP")
        # The Doppler clock starts at the burst, independent of window offset.
        phase = 2j * np.pi * hz * (np.arange(len(x)) + delay) / prof.FS
        start = offset + delay
        y[start:start + len(x)] += gain * x * np.exp(phase)

    variance = 0.0
    if snr_db is not None:
        end = offset + len(x)
        power = np.mean(np.abs(y[end - data_len:end]) ** 2)
        variance = float(power * 10 ** (-snr_db / 10))
        rng = np.random.default_rng(noise_seed)
        ni, nq = rng.standard_normal((2, len(y)))
        y += np.sqrt(variance / 2) * (ni + 1j * nq)

    iq = np.rint(np.column_stack((y.real, y.imag)) * 16384)
    clips = int(np.count_nonzero((iq < -32768) | (iq > 32767)))
    return iq.clip(-32768, 32767).astype(np.int16), variance, clips
