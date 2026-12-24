"""List the tb_vectors_cg cases for tb/run.do, one per line: label;taps_hex_words;vsim_args."""
import json
from pathlib import Path

# Same taps word and plusargs as tests/test_vectors_rtl.py (Icarus). Change both together.
# Paths are relative: run from the repository root.
lines = []
for name in ("p0", "p2"):
    base = Path("tb/vectors") / name
    manifest = json.loads((base / "manifest.json").read_text())
    for prefix, case in manifest["cg"].items():
        channel, mode = prefix[3:].rsplit("_r", 1)
        words = [f"{q & 65535:04x}{i & 65535:04x}{phase & 0xffffffff:08x}{d:04x}"
                 for d, phase, i, q in case["taps_q"]]
        args = [f"-gM={manifest['M']}", f"-gN={manifest['N']}", f"-gCP={manifest['LCP']}",
                f"+rx={base.as_posix()}/rx_{channel}.hex",
                f"+grid={base.as_posix()}/{prefix}_x_hat.hex", f"+mode={mode}",
                f"+train={case['data_start']//4096}", f"+count={len(words)}",
                f"+offset={case['timing']}", f"+rounds={case['iters']}",
                f"+errors={case['bit_errors']}", f"+seed={manifest['seed'][2:]}"]
        lines.append(f"{name}_{prefix};{' '.join(words)};{' '.join(args)}")
assert lines, "no cg cases in tb/vectors"
print("\n".join(lines))
