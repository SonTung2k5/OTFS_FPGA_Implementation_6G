"""Check the committed fixed detector vectors against the real otfs_core."""
import json
from pathlib import Path
import shutil
import subprocess

import pytest

ROOT = Path(__file__).resolve().parents[1]


@pytest.mark.skipif(not (shutil.which("iverilog") and shutil.which("vvp")),
                    reason="Icarus Verilog required")
@pytest.mark.parametrize("name", ["p0", "p2"])
def test_cg_rtl(name, tmp_path):
    base = ROOT / "tb" / "vectors" / name
    manifest = json.loads((base / "manifest.json").read_text())
    sources = [str(path) for folder in ("common", "tx", "rx")
               for path in sorted((ROOT / "rtl" / folder).glob("*.v"))]
    params = [f"-Ptb_vectors_cg.{key}={manifest[field]}"
              for key, field in (("M", "M"), ("N", "N"), ("CP", "LCP"))]
    subprocess.run(["iverilog", "-g2001", "-s", "tb_vectors_cg", *params, "-o", "sim",
                    str(ROOT / "tb" / "tb_vectors_cg.v"), *sources], cwd=tmp_path, check=True)
    for prefix, case in manifest["cg"].items():
        channel, mode = prefix[3:].rsplit("_r", 1)
        words = [f"{q & 65535:04x}{i & 65535:04x}{phase & 0xffffffff:08x}{d:04x}"
                 for d, phase, i, q in case["taps_q"]]
        (tmp_path / "taps.hex").write_text("\n".join(words) + "\n", encoding="ascii")
        args = [f"+rx={base.as_posix()}/rx_{channel}.hex",
                f"+grid={base.as_posix()}/{prefix}_x_hat.hex", f"+mode={mode}",
                f"+train={case['data_start']//4096}", f"+count={len(words)}",
                f"+offset={case['timing']}", f"+rounds={case['iters']}",
                f"+errors={case['bit_errors']}", f"+seed={manifest['seed'][2:]}"]
        run = subprocess.run(["vvp", "-N", "sim", *args], cwd=tmp_path,
                             capture_output=True, text=True, timeout=120)
        assert run.returncode == 0 and "PASS tb_vectors_cg" in run.stdout, (
            prefix, run.stdout, run.stderr
        )
