"""Project PRBS generator, with the least-significant bit emitted first."""
from operator import index

import numpy as np


def prbs_bits(seed, nbits):
    state = index(seed)
    if not 0 < state < 1 << 32:
        raise ValueError("seed must be a nonzero unsigned 32-bit integer")
    bits = np.empty(nbits, dtype=np.uint8)
    for i in range(nbits):
        bit = state & 1
        bits[i] = bit
        state = (state >> 1) ^ (0x80200003 if bit else 0)
    return bits
