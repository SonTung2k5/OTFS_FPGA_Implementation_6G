# Icarus rerun, 16 December 2026

Code: main at 3090f7e. Simulator: Icarus Verilog version 12.0 (stable) (). No board measurement.

- benches.txt: every tb/tb_*.v (39 files), compiled with all of rtl/ (tb_frame_ctrl_g5 with the core stub). 37 PASS.
  The two NO RESULT lines are benches that need arguments: tb_vectors_cg (see vectors.log) and tb_host_uart (Questa host flow, not run).
- vectors.log: the 8 cases of tests/test_vectors_rtl.py (3 P0, 5 P2), all PASS. Run without pytest.
- The Python test suite was not run (pytest not installed).
