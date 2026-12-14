import numpy as np
import pytest

from model.channel import apply_channel
from model.config import case_taps, load_channel_cases, load_profile
from model.estimator import CSI_FAIL, SYNC_FAIL, TAP_TRUNCATED, estimate, sync, training
from model.fixed import fixed_estimate, fixed_sync, fixed_training
from model.iq import iq_to_complex

P0 = load_profile("p0")


@pytest.mark.parametrize("offset", [0, 8, 16])
def test_estimator(offset):
    taps = case_taps(load_channel_cases()["doppler_three_tap"])
    tx = np.pad(training(P0), (0, P0.LDATA))
    y, _, _ = apply_channel(tx, taps, None, 41, offset, P0)
    y_float = iq_to_complex(y)
    assert sync(y_float, P0) == fixed_sync(y, P0) == (offset, 0)
    np.testing.assert_array_equal(fixed_training(P0)[:, 0], training(P0).real * 16384)
    for estimated, flags in (estimate(y_float, offset, P0), fixed_estimate(y, offset, P0)):
        assert flags == 0
        assert [d for d, _, _ in estimated] == [0, 1, 2]
        for (_, f, g), (_, ef, eg) in zip(taps, estimated):
            assert abs(f - ef) <= 5 and abs(g - eg) <= 1e-3


def test_sync_failure_and_missing_taps():
    y = np.pad(training(P0), (17, 15 + P0.LDATA))
    assert sync(y, P0) == (None, SYNC_FAIL)
    assert sync(np.zeros_like(y), P0) == (None, SYNC_FAIL)
    assert estimate(np.zeros_like(y), 0, P0) == ([], CSI_FAIL)


def test_tap_truncation():
    p = load_profile("p2")
    taps = [(d, 0, gain) for d, gain in enumerate([1, .2, .6, .4, .8])]
    tx = np.pad(training(p), (0, p.LDATA))
    iq, _, _ = apply_channel(tx, taps, None, 41, 0, p)
    estimates, flags = estimate(iq_to_complex(iq), 0, p)
    assert flags == TAP_TRUNCATED
    assert [d for d, _, _ in estimates] == [0, 2, 3, 4]
    estimated_fixed, fixed_flags = fixed_estimate(iq, 0, p)
    assert fixed_flags == TAP_TRUNCATED
    assert [d for d, _, _ in estimated_fixed] == [0, 2, 3, 4]


def test_fixed_invalid_training():
    iq = np.zeros((P0.lrx(1), 2), np.int16)
    assert fixed_sync(iq, P0) == (None, SYNC_FAIL)
    assert fixed_estimate(iq, 0, P0) == ([], CSI_FAIL)
    iq[17:4096:256, 0] = 8192
    assert fixed_sync(iq, P0) == (None, SYNC_FAIL)
    iq.fill(0)
    iq[:4096:512, 0] = 8192
    assert fixed_estimate(iq, 0, P0) == ([], CSI_FAIL)
