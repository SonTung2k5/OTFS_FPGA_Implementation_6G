"""One outstanding request per COM port. Never replay a timed-out command."""
from time import monotonic

import serial

from .protocol import MAX_WIRE, decode, encode


class SerialLink:
    def __init__(self, port, baud=115200, timeout=2, *, trace=None):
        if timeout <= 0:
            raise ValueError("timeout must be positive")
        self.timeout = timeout
        self.seq = 0
        self.trace = trace
        self.port = serial.Serial(
            port, baud, bytesize=8, parity="N", stopbits=1,
            timeout=timeout, write_timeout=timeout, xonxoff=False, rtscts=False,
        ) if isinstance(port, str) else port

    def close(self):
        self.port.close()

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self.close()

    def transact(self, opcode, frame_id, payload=b""):
        seq = self.seq
        request = encode(opcode, seq, frame_id, payload)
        self.seq = (seq + 1) & 0xFFFF
        deadline = monotonic() + self.timeout
        buf = bytearray()
        try:
            written = self.port.write(request)
            if written is not None and written != len(request):
                raise TimeoutError("Incomplete request")
            while True:
                remaining = deadline - monotonic()
                if remaining <= 0:
                    raise TimeoutError("UART deadline exceeded")
                # Read only what is already buffered, or wait for one byte.
                if hasattr(self.port, "timeout"):
                    self.port.timeout = remaining
                chunk = self.port.read(min(getattr(self.port, "in_waiting", 0) or 1,
                                           MAX_WIRE - len(buf)))
                if not chunk:
                    raise TimeoutError("Incomplete response")
                buf.extend(chunk)
                if buf.endswith(b"\0"):
                    break
                if len(buf) >= MAX_WIRE:
                    raise ValueError("Oversized response")
        except (TimeoutError, serial.SerialTimeoutException) as exc:
            self.port.write(b"\0")
            raise TimeoutError(f"UART timeout opcode={opcode:#x} seq={seq}") from exc
        finally:
            if hasattr(self.port, "timeout"):
                self.port.timeout = self.timeout
            if self.trace is not None:
                self.trace.write(f"{request.hex()} {buf.hex()}\n")

        packet = decode(bytes(buf))
        if (packet.opcode, packet.seq, packet.frame_id) != (opcode | 0x80, seq, frame_id):
            raise ValueError("Response opcode, sequence or frame ID mismatch")
        if not packet.payload:
            raise ValueError("Missing response status")
        status, data = packet.payload[0], packet.payload[1:]
        if status > 6 or (status and data):
            raise ValueError("Invalid error response")
        return status, data
