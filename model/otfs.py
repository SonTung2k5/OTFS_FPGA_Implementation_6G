"""Float64 OTFS full and reduced transforms for rectangular pulses."""
from operator import index

import numpy as np

from .config import Profile


def grid_from_symbols(sym, prof: Profile):
    sym = np.asarray(sym, dtype=np.complex128)
    if sym.shape != (prof.MN,):
        raise ValueError("Expected one symbol per delay-Doppler cell")
    return sym.reshape(prof.M, prof.N)


def _grid(x, prof):
    x = np.asarray(x, dtype=np.complex128)
    if x.shape != (prof.M, prof.N):
        raise ValueError("Expected grid shape (M, N)")
    return x


def _burst(grid_dt, prof):
    cp = grid_dt[prof.M - prof.LCP:]
    return np.concatenate((cp, grid_dt), axis=0).T.ravel()


def tx_full(xdd, prof):
    doppler = np.fft.ifft(_grid(xdd, prof), axis=1, norm="ortho")
    xtf = np.fft.fft(doppler, axis=0, norm="ortho")
    return _burst(np.fft.ifft(xtf, axis=0, norm="ortho"), prof)


def tx_reduced(xdd, prof):
    return _burst(np.fft.ifft(_grid(xdd, prof), axis=1, norm="ortho"), prof)


def _data_grid(y, prof, start):
    y = np.asarray(y, dtype=np.complex128)
    start = index(start)
    end = start + prof.LDATA
    if y.ndim != 1 or start < 0 or end > y.size:
        raise ValueError("RX window does not contain a full data burst")
    return y[start:end].reshape(prof.N, prof.M + prof.LCP)[:, prof.LCP:].T


def rx_full(y, prof, start):
    ytf = np.fft.fft(_data_grid(y, prof, start), axis=0, norm="ortho")
    delay = np.fft.ifft(ytf, axis=0, norm="ortho")
    return np.fft.fft(delay, axis=1, norm="ortho")


def rx_reduced(y, prof, start):
    return np.fft.fft(_data_grid(y, prof, start), axis=1, norm="ortho")
