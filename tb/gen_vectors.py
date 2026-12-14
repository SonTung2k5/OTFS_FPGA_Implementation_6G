#!/usr/bin/env python3
"""Generate wire-level packet vectors: python3 tb/gen_vectors.py g0|g4
.hex format: one hex byte per line; lines 0-1 = length n (little-endian), then n bytes."""
import os
import struct
import sys
import zlib

HDR = "<BBHIHH"  # version, opcode, seq, frame_id, payload_len, reserved


def cobs_encode(raw: bytes) -> bytes:
    """COBS without the trailing 0x00. Max block 254 non-zero bytes (code FF); no extra 01
    when data ends exactly at the end of an FF block (matches rtl/transport/cobs_codec.v)."""
    out, blk, last_ff = bytearray(), bytearray(), False
    for b in raw:
        if b:
            blk.append(b)
            if len(blk) == 254:
                out += b"\xff" + blk
                blk, last_ff = bytearray(), True
        else:
            out += bytes([len(blk) + 1]) + blk
            blk, last_ff = bytearray(), False
    if blk or not last_ff or not raw:
        out += bytes([len(blk) + 1]) + blk
    return bytes(out)


def packet(opcode, seq, frame_id, payload=b"", version=1, reserved=0, payload_len=None, bad_crc=False):
    n = len(payload) if payload_len is None else payload_len
    m = struct.pack(HDR, version, opcode, seq, frame_id, n, reserved) + payload
    crc = zlib.crc32(m) ^ (1 if bad_crc else 0)
    return cobs_encode(m + struct.pack("<I", crc)) + b"\x00"


def write_hex(path, data: bytes):
    with open(path, "w") as f:
        f.write("".join(f"{b:02x}\n" for b in struct.pack("<H", len(data)) + data))


def self_check():
    assert zlib.crc32(b"123456789") == 0xCBF43926
    m = b"123456789"
    assert zlib.crc32(m + struct.pack("<I", zlib.crc32(m))) == 0x2144DF1C
    assert struct.calcsize(HDR) == 12
    nz = bytes(range(1, 255))
    for raw, cod in [(b"", b"\x01"), (b"\x00", b"\x01\x01"), (b"\x11\x22\x00\x33", b"\x03\x11\x22\x02\x33"),
                     (nz, b"\xff" + nz), (nz + b"\xff", b"\xff" + nz + b"\x02\xff"),
                     (nz + b"\x00", b"\xff" + nz + b"\x01\x01"), (b"\x00\x00\x00", b"\x01\x01\x01\x01"),
                     (b"\x00\x11", b"\x01\x02\x11"), (b"\x11\x00", b"\x02\x11\x01")]:
        assert cobs_encode(raw) == cod, raw.hex()


def vectors():
    h = bytes.fromhex
    rsp = lambda op, seq, fid, p: packet(op | 0x80, seq, fid, p)
    pl = bytes(range(16))
    return {
        "pkt_hello": packet(0x01, 7, 0),
        "rsp_hello_p0": rsp(0x01, 7, 0, h("00 00 00 10 00 08 00 02 00 80 84 1E 00")),
        "pkt_get_status": packet(0x03, 8, 0),
        "rsp_get_status_idle": rsp(0x03, 8, 0, bytes(18)),
        "pkt_bad_crc": packet(0x01, 9, 0, bad_crc=True),
        "pkt_bad_len": packet(0x01, 10, 0, payload=b"\x00", payload_len=0),
        "pkt_bad_ver": packet(0x01, 11, 0, version=2),
        "pkt_bad_rsv": packet(0x01, 12, 0, reserved=1),
        "pkt_trunc": packet(0x01, 7, 0)[:10],
        "pkt_len536": packet(0x55, 13, 0, payload=bytes(520)),
        "pkt_len537": packet(0x55, 13, 0, payload=bytes(521)),
        "pkt_hello_id5": packet(0x01, 14, 5),
        "rsp_bad_frame_id": rsp(0x01, 14, 5, b"\x03"),
        "pkt_start_tx_g0": packet(0x02, 15, 1, payload=h("78 56 34 12 00")),
        "rsp_bad_arg_g0": rsp(0x02, 15, 1, b"\x02"),
        "pkt_payload16": packet(0x55, 16, 0, payload=pl),
    }


def tx_samples(path):
    """576 READ_TX bytes from a $writememh dump of tx_ram (one 32-bit word per line, sample bytes little-endian)."""
    words = [int(l, 16) for l in open(path).read().split("\n") if l.strip() and not l.startswith("//")]
    assert len(words) == 144, len(words)
    return b"".join(struct.pack("<I", w) for w in words)


def vectors_g4(tb_dir):
    # source: tb/vectors/g4/tx_dump.hex written by tb_frame_ctrl (real otfs_core, P0, seed 0x12345678);
    # switch to Huy's tb/vectors/p0/tx_iq.hex when it exists
    tx = tx_samples(os.path.join(tb_dir, "vectors", "g4", "tx_dump.hex"))
    rx = tx + bytes(128)                               # identity channel: 144 samples + 32 zero samples
    u32, u16 = (lambda v: struct.pack("<I", v)), (lambda v: struct.pack("<H", v))
    start = u32(0x12345678) + b"\x00"
    return {
        "start_tx": packet(0x02, 1, 1, start),
        "read_tx_0": packet(0x04, 2, 1, u32(0) + u16(512)),
        "read_tx_512": packet(0x04, 3, 1, u32(512) + u16(64)),
        "begin_rx": packet(0x05, 4, 1, u32(176) + u16(0)),
        "write_rx_0": packet(0x06, 5, 1, u32(0) + rx[:512]),
        "write_rx_512": packet(0x06, 6, 1, u32(512) + rx[512:]),
        "commit_rx": packet(0x07, 7, 1),
        "start_rx": packet(0x09, 8, 1, b"\x00\x00" + u32(0)),
        "read_result": packet(0x0A, 9, 1),
        "release": packet(0x0B, 10, 1),
        "get_status": packet(0x03, 11, 0),
        "start_tx_bad_crc": packet(0x02, 12, 1, start, bad_crc=True),
        "read_tx_wrong_id": packet(0x04, 13, 9, u32(0) + u16(512)),
        "tx_bytes": tx,
    }


def main():
    self_check()
    if sys.argv[1:] not in (["g0"], ["g4"]):
        sys.exit("usage: gen_vectors.py g0|g4")
    tb_dir = os.path.dirname(os.path.abspath(__file__))
    d = os.path.join(tb_dir, "vectors", sys.argv[1])
    os.makedirs(d, exist_ok=True)
    for name, data in (vectors() if sys.argv[1] == "g0" else vectors_g4(tb_dir)).items():
        write_hex(os.path.join(d, name + ".hex"), data)
        print(f"{name}.hex  {len(data)} bytes")


if __name__ == "__main__":
    main()
