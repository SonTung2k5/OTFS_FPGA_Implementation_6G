"""QPSK and signed little-endian Q2.14 samples."""
import numpy as np

IQ16_SCALE = 1 << 14


# Allowed floating-vs-fixed difference: 0.5% of the QPSK symbol level 0.5 (41 steps of 1/16384).
ROUNDING_LIMIT = 0.005 * 0.5


def qpsk_map(bits):
    bits = np.asarray(bits)
    if bits.ndim != 1 or bits.size % 2 or np.any((bits != 0) & (bits != 1)):
        raise ValueError("QPSK requires a flat sequence of bit pairs")
    levels = 0.5 - bits.astype(np.float64)
    return levels[::2] + 1j * levels[1::2]


def qpsk_demap(sym):
    sym = np.asarray(sym, dtype=np.complex128)
    return np.column_stack((sym.real < 0, sym.imag < 0)).astype(np.uint8).ravel()


def quantize(x):
    x = np.asarray(x, dtype=np.complex128)
    if not np.all(np.isfinite(x)):
        raise ValueError("I/Q components must be finite")
    q = np.rint(np.column_stack((x.real, x.imag)) * IQ16_SCALE)
    clips = np.count_nonzero((q < -32768) | (q > 32767))
    return q.clip(-32768, 32767).astype(np.int16), int(clips)


def pack_iq(q):
    q = np.asarray(q)
    if q.ndim != 2 or q.shape[1] != 2 or q.dtype.kind != "i" or q.dtype.itemsize != 2:
        raise ValueError("Expected int16 samples with shape (L, 2)")
    return q.astype("<i2", copy=False).tobytes()


def unpack_iq(b):
    if len(b) % 4:
        raise ValueError("I/Q byte count must be divisible by four")
    return np.frombuffer(b, dtype="<i2").astype(np.int16).reshape(-1, 2)


def iq_to_complex(q):
    """Convert Q2.14 columns I and Q to complex baseband samples."""
    q = np.asarray(q)
    return (q[:, 0] + 1j * q[:, 1]) / IQ16_SCALE
