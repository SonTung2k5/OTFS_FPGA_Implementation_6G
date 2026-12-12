"""UART v1, PLAN §6.1. Only encode/decode include the final delimiter."""
from enum import IntEnum
from struct import Struct
from typing import NamedTuple
from zlib import crc32

HEADER = Struct("<BBHIHH")
CRC = Struct("<I")
MAX_PAYLOAD = 520
MAX_RAW = HEADER.size + MAX_PAYLOAD + CRC.size
MAX_WIRE = MAX_RAW + MAX_RAW // 254 + 2


class Op(IntEnum):
    HELLO = 1
    START_TX = 2
    GET_STATUS = 3
    READ_TX = 4
    BEGIN_RX = 5
    WRITE_RX = 6
    COMMIT_RX = 7
    SET_CSI = 8
    START_RX = 9
    READ_RESULT = 10
    RELEASE = 11
    ABORT = 12
    READ_TAPS = 13


class Packet(NamedTuple):
    version: int
    opcode: int
    seq: int
    frame_id: int
    payload: bytes


def cobs_encode(b: bytes) -> bytes:
    out = bytearray()
    blocks = b.split(b"\0")
    for i, block in enumerate(blocks):
        # A final full block needs no extra 01 unless a zero follows it.
        while len(block) > 254:
            out.append(255)
            out.extend(block[:254])
            block = block[254:]
        out.append(len(block) + 1)
        out.extend(block)
        if len(block) == 254 and i + 1 < len(blocks):
            out.append(1)
    return bytes(out)


def cobs_decode(b: bytes) -> bytes:
    if not b or b"\0" in b:
        raise ValueError("Invalid COBS data")
    out = bytearray()
    pos = 0
    while pos < len(b):
        code = b[pos]
        end = pos + code
        if end > len(b):
            raise ValueError("Truncated COBS block")
        out.extend(b[pos + 1:end])
        if code != 255 and end < len(b):
            out.append(0)
        pos = end
    return bytes(out)


def encode(opcode: int, seq: int, frame_id: int, payload: bytes) -> bytes:
    if len(payload) > MAX_PAYLOAD:
        raise ValueError("Payload exceeds 520 bytes")
    body = HEADER.pack(1, opcode, seq, frame_id, len(payload), 0) + payload
    return cobs_encode(body + CRC.pack(crc32(body))) + b"\0"


def decode(raw: bytes) -> Packet:
    if not raw.endswith(b"\0") or len(raw) > MAX_WIRE:
        raise ValueError("Missing delimiter or oversized packet")
    data = cobs_decode(raw[:-1])
    if not HEADER.size + CRC.size <= len(data) <= MAX_RAW:
        raise ValueError("Invalid packet size")
    version, opcode, seq, frame_id, size, reserved = HEADER.unpack_from(data)
    if version != 1 or reserved or len(data) != HEADER.size + size + CRC.size:
        raise ValueError("Invalid header or payload length")
    if crc32(data[:-CRC.size]) != CRC.unpack_from(data, -CRC.size)[0]:
        raise ValueError("CRC mismatch")
    return Packet(version, opcode, seq, frame_id, data[HEADER.size:-CRC.size])
