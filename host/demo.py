"""P0 channel demo. Run from the repository root with python -m host.demo."""
from contextlib import redirect_stdout
from datetime import datetime
import json
from pathlib import Path
from queue import Queue, Empty
from threading import Thread
import tkinter as tk
from tkinter import ttk, messagebox
from tkinter.scrolledtext import ScrolledText

import numpy as np
from serial.tools.list_ports import comports

from model.channel import apply_channel
from model.config import case_taps, load_channel_cases, load_profile
from model.fixed import fixed_training, fixed_tx
from model.iq import iq_to_complex, unpack_iq
from model.sweep import _counts
from . import bridge

P0 = load_profile("p0")
CASES = load_channel_cases()
LABELS = {"identity": "Kênh lý tưởng", "awgn_20": "AWGN",
          "static_two_tap": "Đa đường tĩnh", "doppler_three_tap": "Đa đường + Doppler"}
MODES = ("R0 · Bỏ qua cân bằng", "R1 · CSI từ PC", "R2 · Tự ước lượng")
NAVY, TEAL, ORANGE = "#112940", "#087c77", "#ba501e"


def simulate(name, mode, snr, offset, frames, emit):
    fixture = CASES[name]
    train = bool(fixture.get("train") or mode == 2)
    taps = case_taps(fixture)
    total = errors = failures = 0
    for i in range(frames):
        tx = fixed_tx(0x12345678 + i, P0)
        iq = tx["tx_iq16"]
        if train:
            iq = np.concatenate((fixed_training(P0), iq))
        rx, variance, clips = apply_channel(iq_to_complex(iq), taps, snr, 41+i, offset, P0)
        bits, err, flags = _counts(f"R{mode}", rx, P0, tx["bits"], taps,
                                    variance, offset, train, 8)
        total += bits
        errors += err
        failures += int(bool(flags & 7))
        emit(f"ID {i+1:2}   R{mode}   lỗi {err}/{bits}   flags={flags:#x}   clip kênh={clips}")
    return errors, total, failures, iq, rx


def board_args(port, image, name, mode, snr, offset, frames, folder):
    args = ["--serial", port, "--profile", "p0", "--bitstream", image,
            "--case", name, "--mode", str(mode), "--offset", str(offset),
            "--frames", str(frames), "--out", str(folder)]
    if snr is not None:
        args.extend(["--snr-db", str(snr)])
    return args


def hardware(args, folder, frames, emit):
    code = bridge.main(args)
    if "--probe" in args:
        return None
    data = json.loads((folder / "summary.json").read_text(encoding="utf-8"))
    last = data["frames"][-1]
    bad = (code or data["frame_ids"] != list(range(1, frames+1))
           or data["bits_checked"] != frames*256 or data["config"]["initial_link_errors"]
           or any(f["link_errors"] or f["flags"] for f in data["frames"]))
    emit(f"Clip TX / RX / kênh (ID {frames}) = {last['clip_tx']} / "
         f"{last['clip_rx']} / {last['clip_channel']}    link_errors={last['link_errors']}")
    tx, rx = (unpack_iq((folder / f"{frames}_{side}.iq").read_bytes()) for side in ("tx", "rx"))
    return data["bit_errors"], data["bits_checked"], bool(bad), tx, rx


class Output:
    def __init__(self, events):
        self.events = events

    def write(self, text):
        if text.strip():
            self.events.put(("log", text))
        return len(text)

    def flush(self):
        pass


class Demo(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("OTFS   /   DE2-115   •   P0")
        self.minsize(880, 610)
        self.geometry("1060x740")
        self.configure(bg="white")
        self.events = Queue()
        self.busy = False
        self.samples = None
        self.protocol("WM_DELETE_WINDOW", self.close_app)
        style = ttk.Style(self)
        style.theme_use("clam")
        style.configure(".", font=("Segoe UI", 10))
        style.configure("TButton", padding=7)
        style.configure("Go.TButton", background=TEAL, foreground="white")
        style.map("Go.TButton", background=[("active", "#06635f")])
        tk.Label(self, text="  OTFS    /    Phòng thực hành kênh truyền       •       P0    16 × 8     QPSK     2 MS/s",
                 font=("Segoe UI", 15, "bold"), bg=NAVY, fg="white", pady=13, anchor="w").pack(fill="x")
        side = tk.Frame(self, bg="#eef3f6", padx=17, pady=10)
        side.pack(side="left", fill="y")
        main = tk.Frame(self, bg="white", padx=18, pady=10)
        main.pack(side="right", expand=True, fill="both")
        self.controls = []

        def field(title, choices=None, default=""):
            tk.Label(side, text=title, bg=side["bg"], fg=NAVY,
                     font=("Segoe UI", 10, "bold")).pack(anchor="w", pady=(5, 1))
            box = ttk.Combobox(side, values=choices or (), width=26,
                               state="readonly" if choices else "normal")
            box.set(choices[0] if choices else default)
            box.pack(fill="x", ipady=2)
            self.controls.append(box)
            return box

        self.source = field("Thiết bị", ("Mô phỏng Python", "Board DE2-115"))
        self.port = field("Cổng USB–RS-232")
        row = tk.Frame(side, bg=side["bg"])
        row.pack(fill="x", pady=4)
        self.scan = ttk.Button(row, text="Quét COM", command=self.refresh)
        self.scan.pack(side="left")
        self.probe = ttk.Button(row, text="HELLO", command=lambda: self.start(True))
        self.probe.pack(side="right")
        self.image = field("Bản đã nạp (ghi vào log)", default="de2_115.sof")
        self.case = field("Kênh trên PC", tuple(LABELS.values()))
        self.mode = field("Bộ thu", MODES)
        self.snr = field("SNR (dB) • trống để tắt nhiễu")
        self.offset = field("Offset (mẫu)", ("0", "8", "16"))
        self.frames = field("Số frame", ("10", "1", "5"))
        self.run = ttk.Button(side, text="Chạy thử", style="Go.TButton", command=self.start)
        self.run.pack(fill="x", pady=(13, 0), ipady=4)
        self.controls += [self.scan, self.probe, self.run]
        self.status = tk.Label(main, bg="white", fg=TEAL, font=("Segoe UI", 13, "bold"))
        self.status.pack(anchor="w")
        self.detail = tk.Label(main, bg="white", fg=NAVY, justify="left", font=("Segoe UI", 10))
        self.detail.pack(anchor="w", pady=5)
        self.metric = tk.Label(main, text="Chưa có dữ liệu", bg="#e5f5f2", fg=NAVY,
                               font=("Segoe UI", 14, "bold"), pady=8)
        self.metric.pack(fill="x")
        self.canvas = tk.Canvas(main, bg="white", height=215, highlightthickness=0)
        self.canvas.pack(fill="both", expand=True)
        self.canvas.bind("<Configure>", lambda e: self.plot())
        self.log = ScrolledText(main, height=10, bg=NAVY, fg="#e1f4fa", font=("Consolas", 10),
                                wrap="word", relief="flat", width=50, padx=9, pady=8)
        self.log.pack(fill="both", expand=True)
        self.case.bind("<<ComboboxSelected>>", self.choose)
        self.source.bind("<<ComboboxSelected>>", self.update_source)
        self.mode.bind("<<ComboboxSelected>>", self.describe)
        self.refresh()
        self.update_source()
        self.choose()
        self.after(80, self.poll)

    def refresh(self):
        ports = list(comports())
        self.port["values"] = [p.device for p in ports]
        self.port.set("")
        self.note("Cổng hiện có • chọn đúng adapter USB theo tên thiết bị")
        for p in ports:
            self.note(f"{p.device}   {p.description}")

    def update_source(self, event=None):
        real = self.source.current() == 1
        for widget in (self.port, self.scan, self.probe, self.image):
            widget.state(["!disabled" if real else "disabled"])
        self.run.config(text="Chạy trên FPGA" if real else "Chạy mô phỏng")
        self.status.config(text="FPGA TX  →  PC mô phỏng kênh  →  FPGA RX" if real
                           else "Mô phỏng Python   /   Không sử dụng board")
        self.metric.config(text="Chưa có dữ liệu")
        self.samples = None
        self.plot()

    def choose(self, event=None):
        self.name = tuple(LABELS)[self.case.current()]
        self.snr.set("20" if self.name == "awgn_20" else "")
        self.frames.set("10" if self.name == "identity" else "1")
        self.describe()

    def describe(self, event=None):
        fixture = CASES[self.name]
        train = fixture.get("train") or self.mode.current() == 2
        taps = "   •   ".join(f"{d} mẫu / {hz} Hz" for d, hz, _, _ in fixture["taps"])
        self.detail.config(text=f"{taps}\nTraining {'4.096 mẫu' if train else 'tắt'}   ·   CP 2 mẫu   ·   256 bit/frame")

    def note(self, text):
        self.log.insert("end", str(text) + "\n")
        self.log.see("end")

    def start(self, probe=False):
        if self.busy:
            return
        real = self.source.current() == 1
        port = self.port.get().strip()
        image = self.image.get().strip()
        if real and (not port or not image):
            return messagebox.showwarning("Kết nối", "Chọn COM và ghi tên bản nạp.")
        value = self.snr.get().strip()
        try:
            snr = float(value.replace(",", ".")) if value and not probe else None
            if snr is not None and not -10 <= snr <= 80:
                raise ValueError
            if not probe and snr is None and self.name == "awgn_20":
                raise ValueError
        except ValueError:
            return messagebox.showwarning("SNR", "Nhập từ −10 đến 80 dB. AWGN cần SNR.")
        frames, offset, mode = int(self.frames.get()), int(self.offset.get()), self.mode.current()
        name = self.name
        folder = Path("runs") / datetime.now().strftime("board_gui_%Y%m%d_%H%M%S_%f")
        args = board_args(port, image, name, mode, snr, offset, frames, folder)
        origin = f"FPGA {port}" if real else "Python"
        self.note(f"\n{origin}  •  " + ("HELLO" if probe else
                  f"{name}  R{mode}  SNR={snr}  offset={offset}  N={frames}"))
        if real and not probe:
            self.note(folder)
        self.samples = None
        self.plot()
        self.metric.config(text="Đang chạy…")
        self.busy = True
        for widget in self.controls:
            widget.state(["disabled"])

        def work():
            out = Output(self.events)
            try:
                if real:
                    with redirect_stdout(out):
                        result = hardware(args + (["--probe"] if probe else []), folder, frames, out.write)
                else:
                    result = simulate(name, mode, snr, offset, frames, out.write)
                self.events.put(("done", (result, offset, origin, frames)))
            except Exception as exc:
                self.events.put(("error", str(exc)))

        Thread(target=work).start()

    def poll(self):
        try:
            while True:
                kind, data = self.events.get_nowait()
                if kind == "log":
                    self.note(data)
                    continue
                self.busy = False
                for widget in self.controls:
                    widget.state(["!disabled"])
                self.update_source()
                if kind == "error":
                    self.metric.config(text="Lỗi • xem nhật ký bên dưới")
                    self.note(data)
                    continue
                result, offset, origin, frames = data
                if result is None:
                    self.metric.config(text="HELLO thành công • kiểm tra caps và link_errors")
                    continue
                err, bits, bad, tx, rx = result
                ber = f"{err/bits:.4g}" if bits else "—"
                warn = "  •  Kiểm tra log" if bad else ""
                self.metric.config(text=f"{origin}    {err}/{bits} bit lỗi    BER {ber}{warn}")
                start = len(tx) - P0.LDATA
                self.samples = tx[start:], rx[start+offset:start+offset+P0.LDATA], frames
                self.plot()
        except Empty:
            pass
        self.after(80, self.poll)

    def plot(self):
        c = self.canvas
        c.delete("all")
        w, h = c.winfo_width(), c.winfo_height()
        if not self.samples:
            c.create_text(w/2, h/2, text="Chạy một lượt để so sánh I/Q trước và sau kênh", fill=NAVY)
            return
        tx, rx, fid = self.samples
        c.create_text(6, 14, anchor="w", text=f"ID {fid}   •   144 mẫu dữ liệu, đã căn theo offset đặt", fill=NAVY)
        for j, (label, color) in enumerate((("TX", TEAL), ("RX", ORANGE))):
            c.create_text(w-75+j*45, 14, fill=color, text=label, font=("Segoe UI", 10, "bold"))
        for j, label in enumerate("IQ"):
            height = (h-35)/2
            y = 27 + (j+.5)*height
            c.create_text(10, y, text=label, fill=NAVY)
            c.create_line(25, y, w-7, y, fill="#cedbe1")
            for arr, color in ((tx, TEAL), (rx, ORANGE)):
                pts = [(25+i*(w-32)/(len(arr)-1), y-float(v)*height/65536)
                       for i, v in enumerate(arr[:, j])]
                c.create_line(*pts, fill=color, width=1.6, dash=(4, 2) if arr is rx else ())

    def close_app(self):
        if self.busy:
            messagebox.showinfo("OTFS", "Đợi kết thúc lượt để giữ đủ log và giải phóng COM.")
        else:
            self.destroy()


if __name__ == "__main__":
    Demo().mainloop()
