# Run: vsim -c -do tb/g3_board.do
onbreak {echo "TB FAILED"; quit -f -code 1}
onfinish stop
vlib work
vlog +incdir+tb rtl/board/loopback_selftest.v rtl/common/fft_arbiter.v rtl/common/fft_row_core.v rtl/common/frame_ram.v rtl/common/iq_quant.v rtl/common/otfs_core.v rtl/tx/cp_insert.v rtl/tx/otfs_tx.v rtl/tx/prbs32.v rtl/tx/qpsk_mapper.v rtl/rx/ber_counter.v rtl/rx/cp_remove.v rtl/rx/otfs_rx.v rtl/rx/perf_counters.v rtl/rx/qpsk_demapper.v tb/tb_loopback_selftest.v

vsim -c work.tb_loopback_selftest
run -all
quit -sim

quit -code 0
