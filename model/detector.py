"""Delay-Doppler channel operator and float LMMSE solvers."""
import numpy as np

from .otfs import _grid, rx_reduced, tx_reduced

CG_FAIL = 4
DEFAULT_ITERS = 4
DEFAULT_TOL = 1e-3


def _channel_weights(taps, prof, data_start):
    time = data_start + np.arange(prof.LDATA)
    weights = []
    for delay, hz, gain in taps:
        if not 0 <= delay <= prof.LCP:
            raise ValueError("Tap delay must be within the cyclic prefix")
        weights.append((delay, gain * np.exp((2j * np.pi * hz / prof.FS) * time[delay:])))
    return weights


def _forward(x_dd, weights, prof):
    burst = tx_reduced(x_dd, prof)
    y = np.zeros_like(burst)
    for delay, phase in weights:
        y[delay:] += phase * burst[:len(phase)]
    return rx_reduced(y, prof, 0)


def _adjoint(y_dd, weights, prof):
    useful = np.fft.ifft(_grid(y_dd, prof), axis=1, norm="ortho")
    cp_length = prof.LCP
    padded = np.zeros((prof.N, prof.M + cp_length), dtype=np.complex128)
    padded[:, cp_length:] = useful.T
    z = padded.ravel()
    x = np.zeros_like(z)
    for delay, phase in weights:
        x[:len(phase)] += phase.conj() * z[delay:]
    columns = x.reshape(prof.N, prof.M + cp_length)
    # Transpose CP insertion: add each duplicated prefix sample to its source.
    columns[:, prof.M:] += columns[:, :cp_length]
    return np.fft.fft(columns[:, cp_length:].T, axis=1, norm="ortho")


def channel_op(x_dd, taps, prof, data_start=0):
    return _forward(x_dd, _channel_weights(taps, prof, data_start), prof)


def channel_adj(y_dd, taps, prof, data_start=0):
    return _adjoint(y_dd, _channel_weights(taps, prof, data_start), prof)


def _lambda(lam):
    if not np.isfinite(lam) or lam < 0:
        raise ValueError("LMMSE regularization must be finite and nonnegative")
    return lam


def detect_dense(ydd, taps, lam, prof, data_start=0):
    if (prof.M, prof.N, prof.LCP) != (16, 8, 2):
        raise ValueError("Dense detection is only supported for P0")
    lam = _lambda(lam)
    y = _grid(ydd, prof)
    weights = _channel_weights(taps, prof, data_start)
    basis = np.eye(prof.MN).reshape(prof.MN, prof.M, prof.N)
    h = np.column_stack([_forward(col, weights, prof).ravel() for col in basis])
    if not y.any():
        return np.zeros_like(y), 0, 0
    hh = h.conj().T
    try:
        x = np.linalg.solve(hh @ h + lam * np.eye(prof.MN), hh @ y.ravel())
    except np.linalg.LinAlgError:
        return np.zeros_like(y), 0, CG_FAIL
    return x.reshape(y.shape), 0, 0


def detect_cg(ydd, taps, lam, iters, prof, data_start=0, tol=DEFAULT_TOL):
    lam = _lambda(lam)
    if iters < 0 or not np.isfinite(tol) or tol < 0:
        raise ValueError("CG iteration count and tolerance must be nonnegative")
    y = _grid(ydd, prof)
    weights = _channel_weights(taps, prof, data_start)
    x = np.zeros_like(y)
    r = _adjoint(y, weights, prof)
    rho = np.vdot(r, r).real
    if not np.isfinite(rho):
        return x, 0, CG_FAIL
    if rho == 0:
        no_channel = not any(phase.any() for _, phase in weights)
        return x, 0, CG_FAIL if no_channel and lam == 0 and y.any() else 0
    target = tol**2 * rho
    p = r.copy()
    for used in range(1, iters + 1):
        q = _adjoint(_forward(p, weights, prof), weights, prof) + lam * p
        den = np.vdot(p, q).real
        # Scale the guard by ||p||² so a small residual can still converge.
        if not np.isfinite(den) or den <= 2**-30 * np.vdot(p, p).real:
            return x, used - 1, CG_FAIL
        alpha = rho / den
        x += alpha * p
        r -= alpha * q
        rho_new = np.vdot(r, r).real
        if not np.isfinite(rho_new):
            return x, used, CG_FAIL
        if rho_new <= target:
            return x, used, 0
        p = r + (rho_new / rho) * p
        rho = rho_new
    return x, iters, 0
