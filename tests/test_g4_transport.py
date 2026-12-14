"""Serial double exercises the actual codec. Counters here are scripted, not board BER."""
import csv
import json
import struct

import numpy as np
import pytest

from host.bridge import PROFILES, ChannelCase, chunks, run_frame
from host.protocol import Op, decode, encode
from host.report import FrameResult, write_run
from host.serial_link import SerialLink

P0 = PROFILES["p0"]
IDENTITY = ChannelCase([(0, 0, 1)], None)
SEED = 0x12345678


class FakeSerial:
    def __init__(self, reply):
        self.reply = reply
        self.buffer = bytearray()
        self.writes = []

    def write(self, data):
        self.writes.append(data)
        if data != b"\0":
            self.buffer.extend(self.reply(decode(data)))
        return len(data)

    def read(self, size):
        return bytes([self.buffer.pop(0)]) if self.buffer else b""


def response(req, data=b"", status=0):
    return encode(req.opcode | 128, req.seq, req.frame_id, bytes([status]) + data)


def test_chunks():
    assert chunks(576) == [(0, 512), (512, 64)]
    assert chunks(704) == [(0, 512), (512, 192)]
    assert chunks(0) == []
    assert chunks(12, 8) == [(0, 8), (8, 4)]
    for args in [(-4,), (3,), (8, 513), (8, 0), (8, 6)]:
        with pytest.raises(ValueError):
            chunks(*args)


def test_partial_and_sequence_wrap():
    port = FakeSerial(lambda q: response(q, b"OK"))
    link = SerialLink(port)
    link.seq = 65535
    assert link.transact(1, 0, b"") == (0, b"OK")
    port.reply = lambda q: response(q)[:-2]
    with pytest.raises(TimeoutError):
        link.transact(1, 0, b"")
    assert port.writes[-1] == b"\0"
    assert decode(port.writes[1]).seq == 0
    port.reply = lambda q: response(q, status=3)
    assert link.transact(1, 0) == (3, b"")


@pytest.mark.parametrize("reply", [
    lambda q: encode(129, q.seq + 1, 0, b"\0"),
    lambda q: encode(129, q.seq, 1, b"\0"),
    lambda q: encode(130, q.seq, 0, b"\0"),
    lambda q: encode(129, q.seq, 0, b""),
    lambda q: response(q, b"unexpected", 4),
    lambda q: response(q)[:-2] + bytes([response(q)[-2] ^ 1, 0]),
])
def test_invalid_responses(reply):
    with pytest.raises(ValueError):
        SerialLink(FakeSerial(reply)).transact(1, 0)


def test_no_data(tmp_path):
    write_run(tmp_path, [FrameResult(1, 0, 0, flags=1)])
    summary = json.loads((tmp_path / "summary.json").read_text(encoding="utf-8"))
    assert summary["ber"] == "Không có dữ liệu"
    assert summary["sync_failures"] == 1


class Board:
    def __init__(self):
        self.state = self.active = 0
        self.calls = []
        self.fault = None
        self.tx = np.arange(288, dtype="<i2").tobytes()
        self.rx = bytearray()
        self.taps = struct.pack("<BHHihh", 1, 0, 0, 0, 16384, 0)

    def __call__(self, q):
        op = Op(q.opcode)
        self.calls.append(op)
        data = b""
        if op == Op.HELLO:
            assert not q.frame_id
            data = struct.pack("<BBHHHI", 0, 7, 16, 8, 2, 2000000)
        elif op == Op.GET_STATUS:
            assert not q.frame_id
            active = self.active + (self.fault == "id")
            data = struct.pack("<B4I", self.state, active, len(self.tx), len(self.rx), 0)
        elif op == Op.ABORT:
            assert not q.frame_id
            self.state = self.active = 0
        elif op == Op.START_TX:
            assert self.state == 0 and q.frame_id
            seed, train = struct.unpack("<IB", q.payload)
            assert seed == SEED
            self.tx = bytes(4096 * train * 4) + self.tx[-576:]
            self.rx.clear()
            self.state, self.active = 2, q.frame_id
        else:
            assert q.frame_id == self.active
            if op == Op.READ_TX:
                off, n = struct.unpack("<IH", q.payload)
                assert self.state == 2 and n <= 512
                data = struct.pack("<I", off + (self.fault == "offset")) + self.tx[off:off+n]
                if self.fault == "short":
                    data = data[:-4]
            elif op == Op.BEGIN_RX:
                samples, self.timing = struct.unpack("<IH", q.payload)
                assert samples == len(self.tx) // 4 + 32
                self.state = 3
            elif op == Op.WRITE_RX:
                assert self.state == 3 and len(self.rx) == struct.unpack_from("<I", q.payload)[0]
                self.rx.extend(q.payload[4:])
                data = struct.pack("<I", len(self.rx) + (self.fault == "ack"))
            elif op == Op.COMMIT_RX:
                assert len(self.rx) == len(self.tx) + 128
                if self.fault == "missing":
                    return response(q, status=1)
                self.state = 4
            elif op == Op.SET_CSI:
                assert self.state == 4 and q.payload == self.taps
            elif op == Op.START_RX:
                mode, iters, lam = struct.unpack("<BBI", q.payload)
                assert self.state == 4
                if mode:
                    assert 1 <= iters <= 16 and lam > 0
                self.mode = mode
                self.state = 7
            elif op == Op.READ_RESULT:
                assert self.state == 7
                data = struct.pack("<7IBBH", 256, 0, 1764, 1860, 0, 0, 0, 0,
                                   int(bool(self.mode)), 8 if self.mode == 2 else self.timing)
            elif op == Op.READ_TAPS:
                data = self.taps if self.mode else b"\0"
            elif op == Op.RELEASE:
                assert self.state == 7
                self.state = self.active = 0
            else:
                pytest.fail(str(op))
        return response(q, data)


def test_ten_identity_frames(tmp_path):
    board = Board()
    link = SerialLink(FakeSerial(board))
    results = [run_frame(link, P0, IDENTITY, SEED, fid) for fid in range(1, 11)]
    assert board.rx == board.tx + bytes(128)
    assert board.calls.count(Op.RELEASE) == 10
    summary = write_run(tmp_path, results)
    assert summary["frame_ids"] == list(range(1, 11))
    assert (summary["bits_checked"], summary["bit_errors"], summary["ber"]) == (2560, 0, 0)
    assert len((tmp_path / "frames.csv").read_text().splitlines()) == 11
    with pytest.raises(ValueError):
        write_run(tmp_path, results + results[:1])


@pytest.mark.parametrize("fault", ["id", "offset", "short", "ack", "missing"])
def test_abort_and_next_id(fault):
    board = Board()
    link = SerialLink(FakeSerial(board))
    board.fault = fault
    with pytest.raises((ValueError, RuntimeError)):
        run_frame(link, P0, IDENTITY, SEED, 1)
    assert board.calls[-1] == Op.ABORT
    board.fault = None
    assert run_frame(link, P0, IDENTITY, SEED, 2).bits_checked == 256


@pytest.mark.parametrize("mode", [1, 2])
def test_csi(mode):
    board = Board()
    case = ChannelCase([(0, 0, 1)], None, offset=8, mode=mode, train=True)
    result = run_frame(SerialLink(FakeSerial(board)), P0, case, SEED, 1)
    assert board.mode == mode
    assert (Op.SET_CSI in board.calls) == (mode == 1)
    assert board.timing == (65535 if mode == 2 else 8)
    assert result.taps == [(0, 0, 16384, 0)]
    assert board.rx == bytes(32) + board.tx + bytes(96)


def test_csi_wire_signed_phase_and_gain():
    from host.bridge import encode_taps

    wire = encode_taps([(2, -1000, 0.18-0.12j)], P0.FS)
    assert struct.unpack("<BHHihh", wire) == (1, 2, 0, -2147484, 2949, -1966)


def test_awgn_and_doppler():
    from model.channel import apply_channel

    x = np.ones(144, dtype=complex) / 2
    noisy = (x, [(0, 0, 1)], 20, 41, 0, P0)
    iq, var, clips = apply_channel(*noisy)
    assert var == pytest.approx(0.0025)
    assert clips == 0 and np.any(iq[:, 1])
    assert np.array_equal(iq, apply_channel(*noisy)[0])
    trained = np.r_[np.zeros(4096), x]
    _, var2, _ = apply_channel(trained, [(0, 0, 1)], 20, 41, 16, P0)
    assert var2 == var

    for offset in (0, 8, 16):
        out, _, _ = apply_channel(x, [(1, 500, 1)], None, 41, offset, P0)
        assert not out[:offset + 1].any()
        assert out[offset + 1].tolist() == [8192, 13]
        assert out[offset + 144].any()  # keep the tail
    out, _, clips = apply_channel(x * 4, [(0, 0, 1)], None, 41, 0, P0)
    assert clips == 144 and out[0].tolist() == [32767, 0]


def test_report_counts_bits_instead_of_averaging_frames(tmp_path):
    frames = [FrameResult(3, 256, 1), FrameResult(4, 8192, 0), FrameResult(5, 0, 0, flags=2)]
    summary = write_run(tmp_path, frames)
    assert summary["ber"] == 1 / (256 + 8192)
    assert summary["csi_failures"] == 1
    with pytest.raises(ValueError):
        write_run(tmp_path, frames[::2])


def test_cli_awgn(tmp_path, monkeypatch, capsys):
    from host.bridge import main

    board = Board()
    port = FakeSerial(board)
    port.close = lambda: None
    monkeypatch.setattr("serial.Serial", lambda *a, **kw: port)
    dest = tmp_path / "demo"
    assert main(["--serial", "FAKE", "--out", str(dest), "--case", "awgn_20"]) == 0
    assert (dest / "1_rx.iq").read_bytes() == board.rx != board.tx + bytes(128)
    summary = json.loads((dest / "summary.json").read_text(encoding="utf-8"))
    assert summary["frames"][0]["noise_seed"] == 41
    assert summary["config"]["snr_db"] == 20
    assert "ID 1 DONE" in capsys.readouterr().out


def test_caps_rejected_before_start():
    caps0 = struct.pack("<BBHHHI", 0, 0, 16, 8, 2, 2000000)
    port = FakeSerial(lambda q: response(q, caps0))
    with pytest.raises(ValueError, match="Unsupported"):
        run_frame(SerialLink(port), P0, ChannelCase([(0, 0, 1)], None, mode=2), SEED, 1)
    assert len(port.writes) == 1


def test_start_reply_lost_checks_ownership_before_abort():
    board = Board()

    def drop_start(q):
        wire = board(q)
        return wire[:-1] if q.opcode == Op.START_TX else wire

    with pytest.raises(TimeoutError):
        run_frame(SerialLink(FakeSerial(drop_start)), P0, IDENTITY, SEED, 1)
    assert board.calls == [Op.HELLO, Op.START_TX, Op.GET_STATUS, Op.ABORT]
    assert board.active == 0


def test_start_rejected_leaves_other_frame_alone():
    board = Board()
    board.active = 8
    port = FakeSerial(lambda q: response(q, status=1) if q.opcode == Op.START_TX else board(q))
    with pytest.raises(RuntimeError, match="BAD_STATE"):
        run_frame(SerialLink(port), P0, IDENTITY, SEED, 1)
    assert board.active == 8 and Op.ABORT not in board.calls


def test_compare_modes_same_rx_and_no_csi_upload_for_r2(tmp_path, monkeypatch):
    from host import compare

    cases = {name: {"taps": [[0, 0, 1, 0]], "train": name.startswith("doppler")}
             for name in ("static_two_tap", "doppler_three_tap")}
    fixtures = tmp_path / "cases.json"
    fixtures.write_text(json.dumps(cases))
    monkeypatch.setattr(compare, "CASES", fixtures)
    board = Board()
    offsets = iter([0, 8, 16])

    def reply(q):
        wire = board(q)
        if q.opcode == Op.READ_RESULT and board.mode == 2:
            assert board.timing == 0xFFFF
            return response(q, decode(wire).payload[1:-2] + struct.pack("<H", next(offsets)))
        return wire

    port = FakeSerial(reply)
    compare.compare_modes(SerialLink(port), tmp_path, "fake serial")
    with (tmp_path / "comparison.csv").open(encoding="utf-8") as f:
        rows = list(csv.DictReader(f))
    assert [int(r["frame_id"]) for r in rows] == list(range(1, 12))
    csi_ids = [q.frame_id for q in map(decode, port.writes) if q.opcode == Op.SET_CSI]
    assert csi_ids == [2, 4, 7, 10]
    for group in (rows[:2], rows[2:5], rows[5:8], rows[8:]):
        assert len({r["rx_sha256"] for r in group}) == 1


def test_tap_limits():
    from host.compare import check_taps

    frame = FrameResult(1, 256, 0, mode=2, taps=[(0, 2000, 16444, -60)])
    assert check_taps(frame, IDENTITY.taps, P0.FS)
    frame.mode = 1
    assert not check_taps(frame, IDENTITY.taps, P0.FS)
    frame.mode = 2
    frame.taps = [(0, 2001, 16384, 0)]
    assert not check_taps(frame, IDENTITY.taps, P0.FS)
    frame.taps = []
    assert not check_taps(frame, IDENTITY.taps, P0.FS)
