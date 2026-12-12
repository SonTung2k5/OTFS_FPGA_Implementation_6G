import numpy as np
import pytest

from model.channel import apply_channel
from model.config import load_profile
from model.iq import iq_to_complex, pack_iq, qpsk_demap, qpsk_map, quantize, unpack_iq
from model.otfs import grid_from_symbols, rx_full, rx_reduced, tx_full, tx_reduced
from model.prbs import prbs_bits


def test_profile_sizes():
    p0, p2 = load_profile("p0"), load_profile("p2")
    assert (p0.MN, p0.LDATA, p0.lrx(), p0.lburst(1)) == (128, 144, 176, 4240)
    assert (p2.MN, p2.LDATA, p2.lrx(), p2.lrx(1)) == (4096, 4608, 4640, 8736)
    assert (p0.profile_id, p2.profile_id) == (0, 2)
    with pytest.raises(ValueError):
        load_profile("p1")


def test_prbs_matches_lfsr():
    state = 0x12345678
    expected = []
    for _ in range(16):
        expected.append(state % 2)
        state = state // 2 ^ (0x80200003 if expected[-1] else 0)
    np.testing.assert_array_equal(prbs_bits(0x12345678, 16), expected)


@pytest.mark.parametrize("seed", [0, -1, 1 << 32])
def test_bad_seed(seed):
    with pytest.raises(ValueError):
        prbs_bits(seed, 16)


def test_qpsk():
    np.testing.assert_array_equal(
        qpsk_map([0, 0, 0, 1, 1, 1, 1, 0]), [.5+.5j, .5-.5j, -.5-.5j, -.5+.5j]
    )
    np.testing.assert_array_equal(qpsk_demap([0j]), [0, 0])
    bits = np.random.default_rng(41).integers(0, 2, 256)
    np.testing.assert_array_equal(qpsk_demap(qpsk_map(bits)), bits)


def test_quantize_and_pack():
    q, clips = quantize([2, -2, .5, .5 * 2**-14, 1.5 * 2**-14, -1.5j * 2**-14])
    assert q[:, 0].tolist() == [32767, -32768, 8192, 0, 2, 0]
    assert q[-1, 1] == -2 and clips == 1
    pair = np.array([[1, -2]], np.int16)
    assert pack_iq(pair) == bytes([1, 0, 254, 255])
    np.testing.assert_array_equal(unpack_iq(pack_iq(pair)), pair)
    with pytest.raises(ValueError):
        unpack_iq(b"\0")


@pytest.mark.parametrize("name", ["p0", "p2"])
@pytest.mark.parametrize("kind", ["impulse", "tone", "random"])
def test_full_equals_reduced(name, kind):
    p = load_profile(name)
    rng = np.random.default_rng(41)
    if kind == "impulse":
        grid = np.zeros((p.M, p.N), complex)
        grid[p.M - 2, 3] = 1j
    elif kind == "tone":
        grid = np.tile(np.exp(2j * np.pi * np.arange(p.N) / p.N), (p.M, 1))
    else:
        grid = rng.normal(size=(p.M, p.N)) + 1j * rng.normal(size=(p.M, p.N))
    tx = tx_full(grid, p)
    assert np.linalg.norm(tx - tx_reduced(grid, p)) <= 1e-10 * np.linalg.norm(tx)
    # Use a different input for RX so the TX cannot hide a shared ordering mistake.
    y = rng.normal(size=p.lrx()) + 1j * rng.normal(size=p.lrx())
    reference = rx_full(y, p, 5)
    assert np.linalg.norm(reference - rx_reduced(y, p, 5)) <= 1e-10 * np.linalg.norm(reference)


@pytest.mark.parametrize("name", ["p0", "p2"])
@pytest.mark.parametrize("offset", [0, 5])
def test_identity_loopback(name, offset):
    p = load_profile(name)
    bits = prbs_bits(0x12345678, 2 * p.MN)
    x = tx_reduced(grid_from_symbols(qpsk_map(bits), p), p)
    y, variance, clips = apply_channel(x, [(0, 0, 1)], None, 41, offset, p)
    assert (len(x), y.shape, variance, clips) == (p.LDATA, (p.lrx(), 2), 0, 0)
    np.testing.assert_array_equal(qpsk_demap(rx_reduced(iq_to_complex(y), p, offset).ravel()), bits)


def test_cp_and_short_window():
    p = load_profile("p0")
    grid = np.arange(p.MN).reshape(p.M, p.N)
    x = tx_reduced(grid, p).reshape(p.N, p.M + p.LCP)
    np.testing.assert_array_equal(x[:, :p.LCP], x[:, -p.LCP:])
    with pytest.raises(ValueError):
        rx_reduced(np.zeros(150), p, 10)
