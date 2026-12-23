#!/usr/bin/env python3
"""Minimal GTK3 sidebar browser for the latest Test A & Test B waveforms."""
import csv
from pathlib import Path
import subprocess
import gi

gi.require_version("Gtk", "3.0")
from gi.repository import Gtk

WAVE_DIR = Path(__file__).resolve().parent / "latest"
CSV_PATH = WAVE_DIR / "results.csv"


def load_rows():
    with CSV_PATH.open(encoding="utf-8") as f:
        return list(csv.DictReader(f))


class WaveBrowser(Gtk.Window):
    def __init__(self):
        super().__init__(title="OTFS / OFDM Waveforms (Test A & Test B)")
        self.set_default_size(460, 820)
        self.move(0, 40)
        self.proc = None
        self.active_test = "All"
        self.rows = load_rows()

        box = Gtk.Box(orientation=Gtk.Orientation.VERTICAL, spacing=6)
        box.set_margin_top(6)
        box.set_margin_bottom(6)
        box.set_margin_start(6)
        box.set_margin_end(6)
        self.add(box)

        # Quick filter tabs: All / Test A / Test B
        tab_box = Gtk.Box(orientation=Gtk.Orientation.HORIZONTAL, spacing=4)
        first_btn = None
        for name in ("All", "Test A", "Test B"):
            btn = Gtk.RadioButton.new_with_label_from_widget(first_btn, name)
            btn.set_mode(False)
            if first_btn is None:
                first_btn = btn
            btn.connect("toggled", self.on_tab, name)
            tab_box.pack_start(btn, True, True, 0)
        box.pack_start(tab_box, False, False, 0)

        self.search = Gtk.SearchEntry()
        self.search.set_placeholder_text("Filter: e.g. 8000 R2 12 dB  or  OFDM 8000")
        self.search.connect("search-changed", lambda *_: self.refilter())
        box.pack_start(self.search, False, False, 0)

        self.replace_chk = Gtk.CheckButton(label="Replace previous GTKWave window")
        self.replace_chk.set_active(True)
        box.pack_start(self.replace_chk, False, False, 0)

        self.store = Gtk.ListStore(str, str, str, str)  # label, errors, ber, fst_file
        self.tree = Gtk.TreeView(model=self.store)
        self.tree.set_activate_on_single_click(True)
        self.tree.connect("row-activated", self.on_open)

        for idx, title in enumerate(["Case", "Err", "BER"]):
            col = Gtk.TreeViewColumn(title, Gtk.CellRendererText(), text=idx)
            col.set_resizable(True)
            self.tree.append_column(col)

        scroll = Gtk.ScrolledWindow()
        scroll.add(self.tree)
        box.pack_start(scroll, True, True, 0)

        self.status = Gtk.Label(xalign=0)
        box.pack_start(self.status, False, False, 0)

        self.refilter()
        self.connect("destroy", self.on_quit)

    def on_tab(self, btn, name):
        if btn.get_active():
            self.active_test = name
            self.refilter()

    def refilter(self):
        terms = self.search.get_text().lower().split()
        self.store.clear()
        shown = 0
        for r in self.rows:
            if self.active_test != "All" and r["test"] != self.active_test:
                continue
            hay = f"{r['label']} {r['ber']} {r['fst_file']}".lower()
            if all(t in hay for t in terms):
                self.store.append([r["label"], r["err"], r["ber"], r["fst_file"]])
                shown += 1
        self.status.set_text(f"{shown}/{len(self.rows)} cases — click any row to open in GTKWave")

    def on_open(self, tree, path, _col):
        fst = WAVE_DIR / self.store[path][3]
        gtkw = fst.with_suffix(".gtkw")
        if self.replace_chk.get_active() and self.proc and self.proc.poll() is None:
            self.proc.terminate()
        cmd = ["gtkwave", str(fst)] + ([str(gtkw)] if gtkw.exists() else [])
        self.proc = subprocess.Popen(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        self.status.set_text(f"Opened {fst.name}")

    def on_quit(self, *_):
        if self.proc and self.proc.poll() is None:
            self.proc.terminate()
        Gtk.main_quit()


if __name__ == "__main__":
    win = WaveBrowser()
    win.show_all()
    Gtk.main()
