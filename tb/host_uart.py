"""Run the G4 Python host against the real board RTL in Questa, without a COM port."""
import argparse
from datetime import datetime
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
from time import monotonic, sleep

from host.bridge import ChannelCase, PROFILES, revision, run_frame, show_frame
from host.compare import compare_modes
from host.report import write_run
from host.serial_link import SerialLink


class QuestaPort:
    def __init__(self, directory, sim):
        self.directory = directory
        self.sim = sim
        self.data = b""
        self.trace = []

    def write(self, request):
        path = self.directory
        (path / "pending").write_text(request.hex(" "), encoding="ascii")
        (path / "pending").rename(path / "request")
        deadline = monotonic() + 30
        response = path / f"received{len(self.trace)}"
        while True:
            try:
                self.data = bytes.fromhex(response.read_text(encoding="ascii"))
                break
            except (FileNotFoundError, PermissionError):
                # Windows can expose the name before Tcl releases its handle.
                if self.sim.poll() is not None or monotonic() > deadline:
                    raise RuntimeError("Questa stopped or failed to answer")
                sleep(0.002)
        self.trace.append(f"{request.hex()} {self.data.hex()}")
        return len(request)

    def read(self, size):
        chunk, self.data = self.data[:size], self.data[size:]
        return chunk


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--detector", action="store_true",
                        help="G5/G6 comparison at the byte FIFOs, bypass UART bit timing")
    args = parser.parse_args()
    out = Path(datetime.now().strftime("runs/%Y%m%d-%H%M%S_questa"))
    out.mkdir(parents=True)
    interface = "byte FIFO" if args.detector else "UART 3125000 baud"
    print(f"RTL simulation, {interface}, simulator wall time only | {out}")
    with TemporaryDirectory(dir="tb") as temp:
        directory = Path(temp).resolve().relative_to(Path.cwd())
        env = dict(os.environ, OTFS_MAILBOX=directory.as_posix(), OTFS_FIFO=str(int(args.detector)))
        with subprocess.Popen(["vsim", "-c", "-do", "tb/host_uart.do"], env=env) as sim:
            port = QuestaPort(directory, sim)
            link = SerialLink(port, timeout=45)
            try:
                cases = [("identity", 1, 10, None), ("awgn_20", 11, 1, 20)]
                if args.detector:
                    compare_modes(link, out, "Questa RTL byte FIFO, simulator wall time")
                    cases = []
                for name, first, count, snr in cases:
                    results = []
                    for i in range(count):
                        case = ChannelCase([(0, 0, 1)], snr, noise_seed=41 + i)
                        result = run_frame(link, PROFILES["p0"], case, 0x12345678 + i,
                                           first + i, dump_dir=out / name)
                        show_frame(result)
                        results.append(result)
                    config = dict(source="Questa RTL simulation", profile="p0", case=name,
                                  snr_db=snr, taps=[[0, 0, 1, 0]], code=revision(),
                                  baud=3125000, timing="simulator wall time")
                    summary = write_run(out / name, results, config)
                    if (summary["bits_checked"] != 256 * count or
                            any(r.flags or r.link_errors for r in results) or
                            (snr is None and summary["bit_errors"] != 0)):
                        raise RuntimeError(f"Failed {name} regression")
            finally:
                (directory / "done").touch()
                (out / "uart.hex").write_text("\n".join(port.trace) + "\n", encoding="ascii")
            if sim.wait(timeout=30):
                raise RuntimeError("Questa failed")


if __name__ == "__main__":
    main()
