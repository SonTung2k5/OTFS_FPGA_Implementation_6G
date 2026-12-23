import numpy as np
import pytest

from model.iq import ROUNDING_LIMIT
from model.channel import apply_channel
from model.config import case_taps, load_channel_cases, load_profile
from model.detector import CG_FAIL, channel_adj, channel_op, detect_cg, detect_dense
from model.iq import qpsk_demap, qpsk_map
from model.otfs import rx_reduced, tx_reduced
from model.prbs import prbs_bits

P0 = load_profile("p0")
CASES = load_channel_cases()


@pytest.mark.parametrize("case", ["static_two_tap", "doppler_three_tap"])
@pytest.mark.parametrize("data_start", [0, 4096])
def test_adjoint_and_channel(case, data_start):
    rng = np.random.default_rng(41)
    u, v = rng.normal(size=(2, P0.M, P0.N)) + 1j * rng.normal(size=(2, P0.M, P0.N))
    taps = case_taps(CASES[case])
    hu = channel_op(u, taps, P0, data_start)
    assert abs(np.vdot(hu, v) - np.vdot(u, channel_adj(v, taps, P0, data_start))) <= (
        1e-9 * np.linalg.norm(u) * np.linalg.norm(v)
    )
    x = np.pad(tx_reduced(u / 8, P0), (data_start, 0))
    y = np.array([
        sum(g * np.exp(2j * np.pi * f * t / P0.FS) * x[t - d]
            for d, f, g in taps if t >= d)
        for t in range(len(x))
    ])
    np.testing.assert_allclose(hu / 8, rx_reduced(y, P0, data_start), atol=1e-9)
    # Check the same convention against the existing quantizing PC channel.
    iq, _, clips = apply_channel(x, taps, None, 41, 5, P0)
    assert clips == 0
    y_wire = (iq[:, 0] + 1j * iq[:, 1]) * 2**-14
    assert np.linalg.norm(rx_reduced(y_wire, P0, data_start + 5) - hu / 8) <= (
        np.sqrt(P0.MN / 2) * 2**-14
    )


def test_dense_cg_and_bits():
    taps = case_taps(CASES["static_two_tap"])
    bits = prbs_bits(0x12345678, 2 * P0.MN)
    ydd = channel_op(qpsk_map(bits).reshape(P0.M, P0.N), taps, P0)
    dense, _, flags = detect_dense(ydd, taps, 2**-16, P0)
    assert flags == 0
    cg, used, flags = detect_cg(ydd, taps, 2**-16, 64, P0, tol=1e-10)
    assert 0 < used <= 64 and flags == 0
    np.testing.assert_allclose(cg, dense, atol=1e-6, rtol=0)
    cg, _, flags = detect_cg(ydd, taps, 2**-16, 8, P0)
    assert flags == 0
    np.testing.assert_array_equal(qpsk_demap(cg.ravel()), bits)


def test_zero_residual_and_singular_channel():
    zero = np.zeros((P0.M, P0.N))
    x, used, flags = detect_cg(zero, [(0, 0, 1)], 0, 8, P0)
    assert not x.any() and (used, flags) == (0, 0)
    _, _, flags = detect_cg(zero + 1, [(0, 0, 0)], 0, 8, P0)
    assert flags & CG_FAIL


@pytest.mark.parametrize("name,case", [("p0", "static_two_tap"), ("p0", "doppler_three_tap"),
                                       ("p2", "doppler_four_tap_p2")])
def test_fixed_detector(name, case):
    from model.fixed import fixed_cg, fixed_rx, fixed_tx, quantize_taps
    from model.iq import iq_to_complex
    from model.estimator import training

    prof = load_profile(name)
    taps = case_taps(CASES[case])
    train = int(CASES[case].get("train", False))
    tx = fixed_tx(0x12345678, prof)
    burst = iq_to_complex(tx["tx_iq16"])
    if train:
        burst = np.concatenate((training(prof), burst))
    iq, _, _ = apply_channel(burst, taps, None, 41, 8, prof)
    grid = fixed_rx(iq, prof, 8, train=train)["grid_rx"]
    result = fixed_cg(grid, quantize_taps(taps, prof), 1, 4, prof, train * 4096)
    assert result["flags"] == 0
    assert result["iters"] == 4
    assert result["first"]["q"].shape == grid.shape
    y = (grid[..., 0] + 1j * grid[..., 1]) / 2**18
    reference, _, flags = detect_cg(np.fft.fft(y, axis=1, norm="ortho"), taps, 2**-16, 4, prof, train * 4096)
    assert flags == 0
    x = result["x_hat"]
    np.testing.assert_allclose((x[..., 0] + 1j*x[..., 1]) / 2**18, reference, atol=ROUNDING_LIMIT, rtol=0)
    np.testing.assert_array_equal((x < 0).ravel(), tx["bits"])


def test_fixed_guards():
    from model.fixed import fixed_cg

    grid = np.zeros((16, 8, 2), dtype=np.int64)
    taps = [(0, 0, 16384, 0)]
    result = fixed_cg(grid, taps, 1, 8, P0, 0)
    assert (result["iters"], result["flags"]) == (0, 0)
    assert not result["x_hat"].any()
    grid.fill(1)
    assert fixed_cg(grid, taps, 1, 8, P0, 0)["flags"] == 0
    grid.fill(2**23 - 1)
    assert fixed_cg(grid, [(0, 0, 32767, 0)], 1, 8, P0, 0)["flags"] == CG_FAIL
