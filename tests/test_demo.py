import numpy as np
import pytest

pytest.importorskip("tkinter")
from host.demo import simulate, board_args, hardware


def test_python_identity():
    errors, bits, failed, tx, rx = simulate("identity", 0, None, 0, 10, lambda _: None)
    assert (errors, bits, failed) == (0, 2560, 0)
    assert len(tx) == 144 and len(rx) == 176
    np.testing.assert_array_equal(tx, rx[:144])


def test_python_channel():
    clean = simulate("awgn_20", 0, 20, 0, 1, print)
    noisy = simulate("awgn_20", 0, 0, 0, 1, print)
    np.testing.assert_array_equal(clean[3], noisy[3])
    assert noisy[0] > clean[0]
    result = simulate("doppler_three_tap", 2, None, 8, 1, print)
    assert result[:3] == (0, 256, 0)
    assert len(result[3]) == 4240


def test_gui_serial(tmp_path, monkeypatch):
    from test_g4_transport import Board, FakeSerial
    port = FakeSerial(Board())
    port.close = lambda: None
    monkeypatch.setattr("serial.Serial", lambda *a, **kw: port)
    dest = tmp_path / "demo"
    args = board_args("FAKE", "demo.sof", "identity", 0, None, 0, 1, dest)
    assert hardware(args + ["--probe"], dest, 1, print) is None
    assert not dest.exists()
    err, bits, failed, tx, rx = hardware(args, dest, 1, print)
    assert (err, bits, failed) == (0, 256, False)
    np.testing.assert_array_equal(tx, rx[:144])
    assert (dest / "uart.hex").stat().st_size > 0
