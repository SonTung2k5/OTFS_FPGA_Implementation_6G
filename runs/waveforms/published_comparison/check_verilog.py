"""Run six frames of compare.py through the Verilog and compare every recovered value bit for bit.

    python runs/waveforms/published_comparison/check_verilog.py
"""
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

from compare import CP, HERE, M, N, frame
import run
from model.make_vectors import write_hex

WORK = run.ROOT / "build" / "published_comparison"
FRAMES = ((0, 0), (1, 4), (2, 8), (3, 12), (4, 16), (191, 10))  # channel number, Eb/N0; 191 is a very strong channel


def check(item):
    k, ebn0 = item
    seed, iq, taps, lam, out, errors = frame(k, ebn0)
    name = f"{k}_{ebn0}"
    write_hex(WORK / f"rx{name}.hex", iq, 8)
    write_hex(WORK / f"grid{name}.hex", out["x_hat"].reshape(-1, 2), 12)
    (WORK / f"taps{name}.hex").write_text("".join(f"{q & 65535:04x}{i & 65535:04x}{p & 0xffffffff:08x}{d:04x}\n" for d, p, i, q in taps))
    log = subprocess.run([run.modelsim("vsim"), "-c", "-onfinish", "stop", f"-gtb_published/M={M}", f"-gtb_published/N={N}", f"-gtb_published/CP={CP}",
                          "tb_published", f"+rx=rx{name}.hex", f"+grid=grid{name}.hex", f"+taps=taps{name}.hex", "+mode=1", "+train=0", f"+count={len(taps)}",
                          "+offset=0", f"+rounds={out['iters']}", f"+errors={errors}", f"+seed={seed:08x}", f"+lam={lam}", "-do", "run -all; quit -f"],
                         cwd=WORK, capture_output=True, text=True, timeout=300).stdout
    ok = "PASS tb_published" in log
    print(f"channel {k:3d}, {ebn0:2d} dB: {errors:4d} bit errors in {2 * M * N} bits, {'PASS, Verilog = model bit for bit' if ok else 'FAIL ' + log[-400:]}", flush=True)
    return ok


if __name__ == "__main__":
    WORK.mkdir(parents=True, exist_ok=True)
    src = [str(f) for d in ("common", "tx", "rx") for f in sorted((run.ROOT / "rtl" / d).glob("*.v"))]
    subprocess.run([run.modelsim("vlib"), "work"], cwd=WORK, capture_output=True)
    subprocess.run([run.modelsim("vlog"), "-quiet", f"+incdir+{run.ROOT}/tb", f"+incdir+{run.ROOT}/rtl/common", str(HERE / "tb_published.v"), *src], cwd=WORK, check=True)
    with ThreadPoolExecutor(3) as pool:
        sys.exit(not all(list(pool.map(check, FRAMES))))
