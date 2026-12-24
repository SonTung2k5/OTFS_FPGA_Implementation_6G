# Comparison with a published OTFS receiver

Evidence for the slide "OTFS matches a published IEEE receiver". Everything here is simulation, not a board measurement.

**Published source:** H. Li and Q. Yu, "Doubly-Iterative Sparsified MMSE Turbo Equalization for OTFS Modulation", IEEE Transactions on Communications, vol. 71, no. 3, pp. 1336-1351, 2023. Paper: https://arxiv.org/abs/2207.00866 (Fig. 5(a), page 12, "LMMSE" line). Authors' MATLAB code: https://github.com/Alga53/DISMMSE-Turbo-Equalizer-for-OTFS

## Run it

| Command (from the repository root) | What it does | Time |
|---|---|---|
| `python runs/waveforms/published_comparison/compare.py` | 100 new random channels, raw errors of every frame | about 20 s |
| `python runs/waveforms/published_comparison/compare.py 100 42` | The same with a chosen channel set, 0 to 9999 | about 20 s |
| `python runs/waveforms/published_comparison/compare.py 2000 0` | The numbers on the slide | about 5 min |
| `python runs/waveforms/published_comparison/check_verilog.py` | Six frames through the Verilog, compared bit for bit with the model | about 1 min, needs ModelSim |

## Files

| File | Content |
|---|---|
| `compare.py` | `authors()` is the authors' LMMSE method, `ours()` is our receiver |
| `results_2000_set0.csv`, `results_2000_set0.log` | Bit and error counts behind the slide, and the output of that run |
| `verilog_check.log` | Output of `check_verilog.py` |
| `tb_published.v` | Testbench used by `check_verilog.py` |

## Limits

- The authors' method is our Python rebuild of their MATLAB code. Their original program was not run.
- The published values are read from the graph, so they are approximate. At high Eb/N0 the graph is higher than what the rebuilt method gives; the cause is not known.
- Our receive level is halved. At full level about 2% of frames overflow on very strong channels.
- Both receivers are told the paths. Both get the same random channels, but different data bits and noise. Short runs vary, mostly at 14 and 16 dB.
