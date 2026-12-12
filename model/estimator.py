"""Pulse-train synchronization and float channel estimation."""
import numpy as np

from .config import TRAIN_LENGTH
from .iq import IQ16_SCALE

SYNC_FAIL = 1
CSI_FAIL = 2
TAP_TRUNCATED = 8

_PULSE_GAP = 256
_PULSES = np.arange(0, TRAIN_LENGTH, _PULSE_GAP)
_AMPLITUDE = 0.5
_MAX_OFFSET = 16
_MIN_ENERGY = (4 / IQ16_SCALE)**2


def training(prof):
    burst = np.zeros(prof.lburst(1) - prof.LDATA, dtype=np.complex128)
    burst[_PULSES] = _AMPLITUDE
    return burst


def _window(y):
    window = np.asarray(y, dtype=np.complex128)
    if window.ndim != 1 or not np.all(np.isfinite(window)):
        raise ValueError("Expected a finite one-dimensional complex RX window")
    return window


def _energy(samples):
    return np.mean(samples.real**2 + samples.imag**2, axis=0)


def _threshold(y):
    # Search offset is at most 16; 64..95 remains between the received pulses.
    noise = _energy(y[_PULSES[:, None] + np.arange(64, 96)]).mean()
    return max(6 * noise, _MIN_ENERGY)


def sync(y, prof):
    y = _window(y)
    if len(y) <= _PULSES[-1] + max(95, _MAX_OFFSET + prof.LCP):
        return None, SYNC_FAIL
    candidates = np.arange(_MAX_OFFSET + prof.LCP + 1)
    energies = _energy(y[_PULSES[:, None] + candidates])
    hits = np.flatnonzero(energies > _threshold(y))
    if hits.size == 0 or hits[0] > _MAX_OFFSET:
        return None, SYNC_FAIL
    return int(hits[0]), 0


def estimate(y, offset, prof):
    y = _window(y)
    if not 0 <= offset <= _MAX_OFFSET or len(y) <= _PULSES[-1] + max(95, offset + prof.LCP):
        return [], SYNC_FAIL
    delays = np.arange(prof.LCP + 1)
    samples = y[offset + _PULSES[:, None] + delays]
    energy = _energy(samples)
    threshold = _threshold(y)
    hits = np.flatnonzero(energy > threshold)
    flags = 0
    if hits.size > 4:
        hits = np.sort(hits[np.argsort(-energy[hits], kind="stable")[:4]])
        flags |= TAP_TRUNCATED
    taps = []
    for delay in hits:
        z = samples[:, delay]
        corr = np.vdot(z[:-1], z[1:])
        if abs(corr) < (len(_PULSES) - 1) * threshold or abs(np.angle(corr)) >= np.pi:
            return [], flags | CSI_FAIL
        hz = float(np.angle(corr) * prof.FS / (2 * np.pi * _PULSE_GAP))
        gain = np.mean(z * np.exp(-2j * np.pi * hz * (_PULSES + delay) / prof.FS)) / _AMPLITUDE
        taps.append((int(delay), hz, complex(gain)))
    return taps, flags if taps else flags | CSI_FAIL
