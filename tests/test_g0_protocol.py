import struct
import zlib

import pytest

from host.protocol import HEADER, Packet, cobs_decode, cobs_encode, decode, encode


@pytest.mark.parametrize("raw,encoded", [
    (b"", b"\x01"),
    (b"\0", b"\x01\x01"),
    (b"\x11\x22\0\x33", b"\x03\x11\x22\x02\x33"),
    (b"a" * 254, b"\xff" + b"a" * 254),
    (b"a" * 255, b"\xff" + b"a" * 254 + b"\x02a"),
    (b"a" * 254 + b"\0", b"\xff" + b"a" * 254 + b"\x01\x01"),
    (b"a" * 508 + b"\0x", (b"\xff" + b"a" * 254) * 2 + b"\x01\x02x"),
])
def test_cobs(raw, encoded):
    assert cobs_encode(raw) == encoded
    assert b"\0" not in encoded
    assert cobs_decode(encoded) == raw


@pytest.mark.parametrize("raw", [b"", b"\0", b"\x03x", b"\x02\0"])
def test_bad_cobs(raw):
    with pytest.raises(ValueError):
        cobs_decode(raw)


def test_hello_wire():
    assert HEADER.size == 12
    assert zlib.crc32(b"123456789") == 0xCBF43926
    wire = encode(1, 7, 0, b"")
    assert wire == bytes.fromhex("04 01 01 07 01 01 01 01 01 01 01 01 05 b9 4e 22 c3 00")
    assert decode(wire) == Packet(1, 1, 7, 0, b"")
    with pytest.raises(ValueError):
        decode(wire[:-1])
    with pytest.raises(ValueError, match="CRC"):
        decode(wire[:-2] + b"\xc2\0")


@pytest.mark.parametrize("version,length,reserved", [(2, 0, 0), (1, 1, 0), (1, 0, 1), (1, 521, 0)])
def test_bad_header_even_with_valid_crc(version, length, reserved):
    data = HEADER.pack(version, 1, 7, 0, length, reserved)
    if length == 521:
        data += bytes(length)
    with pytest.raises(ValueError):
        decode(cobs_encode(data + struct.pack("<I", zlib.crc32(data))) + b"\0")


def test_max_payload():
    raw = bytes(range(256)) * 2 + bytes(8)
    assert decode(encode(6, 65535, 0xFFFFFFFF, raw)).payload == raw
    with pytest.raises(ValueError):
        encode(6, 0, 1, raw + b"\0")
