import csv
import json

import numpy as np

from model.config import load_profile
from model.fixed import fixed_tx
from model.iq import pack_iq
from model.sweep import compare_runs, main


def test_sweep_csv_and_seed_manifest(tmp_path):
    out = tmp_path / "sweep"
    main(["--profile", "p0", "--cases", "awgn_20", "--snr", "20:10:30",
          "--frames", "2", "--out", str(out), "--board-runs", str(tmp_path / "logs")])
    with (out / "ber.csv").open(newline="") as stream:
        rows = list(csv.DictReader(stream))
    assert len(rows) == 6
    assert {r["mode"] for r in rows} == {"R0", "R1", "R2"}
    assert all(int(r["bits_checked"]) == 512 for r in rows)
    data = json.loads((out / "manifest.json").read_text(encoding="utf-8"))
    assert [(f["frame_id"], f["seed"], f["noise_seed"], f["offset"]) for f in data["frames"]] == [
        (1, 0x12345678, 41, 0), (2, 0x12345679, 42, 8),
    ] * 2


def test_compare_run_replays_saved_iq(tmp_path):
    seed = 0x12345678
    p = load_profile("p0")
    tx = fixed_tx(seed, p)
    iq = np.pad(tx["tx_iq16"], ((5, 27), (0, 0)))
    (tmp_path / "10_rx.iq").write_bytes(pack_iq(iq))
    frames = [{"frame_id": i, "seed": seed, "bits_checked": 256,
               "bit_errors": 0, "mode": 0, "sync_offset": 5} for i in (10, 11)]
    (tmp_path / "summary.json").write_text(
        json.dumps({"config": {"profile": "p0", "case": "identity"}, "frames": frames}),
        encoding="utf-8",
    )
    with_iq, without_iq = compare_runs([tmp_path])
    assert with_iq["frame_id"] == 10
    assert (with_iq["model_bits"], with_iq["model_errors"], with_iq["model_flags"]) == (256, 0, 0)
    assert without_iq["model_bits"] is None and not without_iq["rx_iq_saved"]


def test_questa_uart_replay():
    from pathlib import Path

    root = Path(__file__).resolve().parents[1] / "runs" / "20261212-193805_questa"
    frames = list(compare_runs([root]))
    assert sorted(row["frame_id"] for row in frames) == list(range(1, 12))
    for row in frames:
        assert row["model_bits"] == row["board_bits"] == 256
        assert row["model_errors"] == row["board_errors"] == 0
        assert row["model_flags"] == 0
