import numpy as np
import pytest

from model.iq import ROUNDING_LIMIT
from model.channel import apply_channel
from model.config import load_profile
from model.fixed import fft_row_fixed, fixed_rx, fixed_tx, rs
from model.iq import iq_to_complex, qpsk_demap, qpsk_map
from model.make_vectors import main, write_hex
from model.otfs import grid_from_symbols, rx_reduced, tx_reduced
from model.prbs import prbs_bits

SEED = 0x12345678


def test_rs():
    assert [rs(v, 1) for v in (3, 5, -3, -5)] == [(2, False), (2, False), (-2, False), (-2, False)]
    assert rs(1 << 30, 0) == ((1 << 23) - 1, True)
    assert rs(-(1 << 30), 0) == (-(1 << 23), True)


@pytest.mark.parametrize("n", [8, 32])
@pytest.mark.parametrize("inverse", [False, True])
def test_fft_matches_float(n, inverse):
    rng = np.random.default_rng(41)
    impulse = np.zeros((n, 2), dtype=int)
    impulse[0, 0] = 131072
    for row, tolerance in (
        (impulse, 2), (np.tile(impulse[0], (n, 1)), 2),
        (rng.integers(-131072, 131073, (n, 2)), 32),
    ):
        result, clips = fft_row_fixed(row, inverse)
        transform = np.fft.ifft if inverse else np.fft.fft
        expected = transform(row[:, 0] + 1j * row[:, 1], norm="ortho")
        assert clips == 0
        assert np.max(abs(result[:, 0] + 1j * result[:, 1] - expected)) <= tolerance


@pytest.mark.parametrize("value", [(1 << 23) - 1, -(1 << 23), 1 << 24])
def test_fft_saturation(value):
    result, clips = fft_row_fixed(np.full((8, 2), value), False)
    assert clips > 0
    assert result.min() >= -(1 << 23) and result.max() < (1 << 23)


@pytest.mark.parametrize("name", ["p0", "p2"])
def test_fixed_tx(name):
    p = load_profile(name)
    tx = fixed_tx(SEED, p)
    np.testing.assert_array_equal(tx["bits"], prbs_bits(SEED, 2 * p.MN))
    x = tx_reduced(grid_from_symbols(qpsk_map(tx["bits"]), p), p)
    assert np.max(abs(iq_to_complex(tx["tx_iq16"]) - x)) <= ROUNDING_LIMIT
    assert tx["clip_tx"] == 0
    with pytest.raises(ValueError):
        fixed_tx(0, p)


@pytest.mark.parametrize("timing,train", [(0, 0), (5, 0), (16, 0), (8, 1)])
def test_fixed_rx_identity(timing, train):
    p = load_profile("p0")
    tx = fixed_tx(SEED, p)
    iq = np.zeros((p.lrx(train), 2), dtype=np.int16)
    start = timing + 4096 * train
    iq[start:start + p.LDATA] = tx["tx_iq16"]
    rx = fixed_rx(iq, p, timing, tx["bits"], train)
    assert (rx["bits_checked"], rx["bit_errors"], rx["clip_rx"]) == (256, 0, 0)
    np.testing.assert_array_equal(rx["grid_rx"][1, 2], iq[start + 2 * 18 + 2 + 1].astype(int) * 16)


def test_fixed_rx_errors_and_window():
    p = load_profile("p0")
    tx = fixed_tx(SEED, p)
    iq = np.pad(tx["tx_iq16"], ((0, 32), (0, 0)))
    # Inverting sample 6 moves four decisions across the QPSK boundary.
    index = 6
    iq[index, 0] = -iq[index, 0]
    assert fixed_rx(iq, p, 0, tx["bits"])["bit_errors"] == 4
    assert fixed_rx(iq, p, 0)["bits_checked"] == 0
    for timing in (-1, 17, 33):
        with pytest.raises(ValueError):
            fixed_rx(iq, p, timing)


def test_fixed_rx_awgn():
    p = load_profile("p0")
    tx = fixed_tx(SEED, p)
    iq, _, _ = apply_channel(iq_to_complex(tx["tx_iq16"]), [(0, 0, 1)], 20, 41, 0, p)
    bits = qpsk_demap(rx_reduced(iq_to_complex(iq), p, 0).ravel())
    assert np.count_nonzero(fixed_rx(iq, p, 0)["bits"] != bits) <= 2


def test_write_hex_negative(tmp_path):
    path = tmp_path / "word.hex"
    write_hex(path, [(-1, 1)], 12)
    assert path.read_bytes() == b"000001ffffff\n"


def test_vectors(tmp_path):
    import json

    args = ["--profile", "p0", "--out", str(tmp_path)]
    main(args)
    original = {path.name: path.read_bytes() for path in tmp_path.iterdir()}
    main(args)
    assert original == {path.name: path.read_bytes() for path in tmp_path.iterdir()}
    assert len(original["tx_iq.hex"].splitlines()) == 144
    assert len(original["rx_identity_s0.hex"].splitlines()) == 176
    assert len(original["fft_out.hex"].splitlines()) == 32
    outcome = json.loads(original["manifest.json"])["expected"]["rx_identity_s0"]
    assert (outcome["bits_checked"], outcome["bit_errors"]) == (256, 0)
    cg = json.loads(original["manifest.json"])["cg"]
    for key in ("cg_static_two_tap_r1", "cg_doppler_three_tap_r1", "cg_doppler_three_tap_r2"):
        assert cg[key]["flags"] == cg[key]["bit_errors"] == 0
        assert cg[key]["first"]["den"] > 0
        assert original[f"{key}_bits.hex"] == original["tx_bits.hex"]
        for stage in ("b", "hp", "q", "x", "r", "p", "x_hat"):
            words = original[f"{key}_{stage}.hex"].splitlines()
            assert len(words) == 128 and all(len(word) == 12 for word in words)
