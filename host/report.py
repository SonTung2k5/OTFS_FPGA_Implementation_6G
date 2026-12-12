"""Per-frame evidence and aggregate BER. Failed frames never supply valid bits."""
import csv
import json
from dataclasses import asdict, dataclass, field, fields
from pathlib import Path


def ber(errors, bits):
    return errors / bits if bits else "Không có dữ liệu"


@dataclass
class FrameResult:
    frame_id: int
    bits_checked: int
    bit_errors: int
    flags: int = 0
    tx_cycles: int = 0
    rx_cycles: int = 0
    t_uart_tx_s: float = 0
    t_uart_rx_s: float = 0
    t_channel_s: float = 0
    t_total_s: float = 0
    clip_tx: int = 0
    clip_rx: int = 0
    clip_channel: int = 0
    noise_variance: float = 0
    seed: int = 0
    noise_seed: int = 0
    mode: int = 0
    cg_iters: int = 0
    lambda_q16: int = 0
    sync_offset: int = 0
    taps: list = field(default_factory=list)
    link_errors: int = 0
    tx_iq: list = field(default_factory=list)
    rx_iq: list = field(default_factory=list)
    transport_error: str = ""


def write_run(run_dir, results, config=None):
    path = Path(run_dir)
    path.mkdir(parents=True, exist_ok=True)
    ids = [r.frame_id for r in results]
    if ids and ids != list(range(ids[0], ids[0] + len(ids))):
        raise ValueError("Missing, duplicate or out-of-order frame ID")
    valid = [r for r in results if not r.transport_error and not r.flags & 7]
    bits = sum(r.bits_checked for r in valid)
    errors = sum(r.bit_errors for r in valid)
    summary = dict(config=config or {}, frame_ids=ids, bits_checked=bits,
                   bit_errors=errors, ber=ber(errors, bits),
                   transport_failures=sum(bool(r.transport_error) for r in results),
                   sync_failures=sum(bool(r.flags & 1) for r in results),
                   csi_failures=sum(bool(r.flags & 2) for r in results),
                   cg_failures=sum(bool(r.flags & 4) for r in results))
    summary["frames"] = [dict(asdict(r), ber=ber(r.bit_errors, r.bits_checked)) for r in results]
    with (path / "frames.csv").open("w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, [x.name for x in fields(FrameResult)] + ["ber"])
        writer.writeheader()
        writer.writerows(summary["frames"])
    (path / "summary.json").write_text(
        json.dumps(summary, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    return summary
