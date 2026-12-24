# OTFS and OFDM RTL simulations

`suite/` holds the result tables and plots used in the report. `ofdm_rtl/` holds the OFDM core and the two testbenches. `published_comparison/` has its own README.

`run_wave.py` compiles by itself (Icarus Verilog). The scripts `run_suite_verilator.py`, `run_waterfall_verilator.py`, `run_doppler_sweep_verilator.py` and `plot_suite_a.py` need four Verilator programs in `_vbuild/`, which are not stored in Git. Build them from the repository root, in a Linux shell:

```bash
B=$PWD/runs/waveforms/_vbuild; O=runs/waveforms/ofdm_rtl; mkdir -p $B
F="--binary --language 1364-2005 --trace-fst --trace-depth 3 --Wno-fatal -j 8"
OTFS="rtl/common/*.v rtl/tx/*.v rtl/rx/*.v $O/tb_matrix.v"
OFDM="rtl/common/frame_ram.v rtl/common/fft_arbiter.v rtl/common/iq_quant.v rtl/tx/prbs32.v rtl/tx/qpsk_mapper.v rtl/tx/cp_insert.v rtl/rx/cp_remove.v rtl/rx/qpsk_demapper.v rtl/rx/ber_counter.v rtl/rx/perf_counters.v rtl/rx/phase_nco.v $O/fft_col_core128.v $O/ofdm_col_xform.v $O/ofdm_eq_1tap.v $O/ofdm_core.v $O/tb_ofdm_compare.v"
verilator $F -GM=16  -GN=8  -GCP=2  --top-module tb_matrix       -Mdir $B/obj_otfs_small -o $B/votfs_small $OTFS
verilator $F -GM=128 -GN=32 -GCP=16 --top-module tb_matrix       -Mdir $B/obj_otfs_large -o $B/votfs_large $OTFS
verilator $F -GM=16  -GN=8  -GCP=2  --top-module tb_ofdm_compare -Mdir $B/obj_ofdm_small -o $B/vofdm_small $OFDM
verilator $F -GM=128 -GN=32 -GCP=16 --top-module tb_ofdm_compare -Mdir $B/obj_ofdm_large -o $B/vofdm_large $OFDM
```
