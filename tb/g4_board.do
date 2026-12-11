# Run: vsim -c -do tb/g4_board.do
# G4 hand-off regression: every TB of g0, g3 and g4
onbreak {echo "TB FAILED"; quit -f -code 1}
onfinish stop
vlib work
vlog +incdir+tb rtl/board/reset_sync.v rtl/transport/uart_tx.v rtl/transport/uart_rx.v rtl/transport/byte_fifo.v rtl/transport/crc32.v rtl/transport/cobs_codec.v rtl/transport/packet_endpoint.v rtl/board/frame_ctrl.v rtl/board/loopback_selftest.v rtl/board/de2_115_top.v rtl/common/fft_arbiter.v rtl/common/fft_row_core.v rtl/common/frame_ram.v rtl/common/iq_quant.v rtl/common/otfs_core.v rtl/tx/cp_insert.v rtl/tx/otfs_tx.v rtl/tx/prbs32.v rtl/tx/qpsk_mapper.v rtl/rx/ber_counter.v rtl/rx/cp_remove.v rtl/rx/otfs_rx.v rtl/rx/perf_counters.v rtl/rx/qpsk_demapper.v tb/tb_reset_sync.v tb/tb_uart_tx.v tb/tb_uart_rx.v tb/tb_byte_fifo.v tb/tb_crc32.v tb/tb_cobs.v tb/tb_packet_endpoint.v tb/tb_frame_ctrl_g0.v tb/tb_top_g0.v tb/tb_loopback_selftest.v tb/tb_top_selftest.v tb/tb_frame_ctrl.v tb/tb_top_g4.v

vsim -c work.tb_reset_sync
run -all
quit -sim

vsim -c work.tb_uart_tx
run -all
quit -sim

vsim -c work.tb_uart_rx
run -all
quit -sim

vsim -c work.tb_byte_fifo
run -all
quit -sim

vsim -c work.tb_crc32
run -all
quit -sim

vsim -c work.tb_cobs
run -all
quit -sim

vsim -c work.tb_packet_endpoint
run -all
quit -sim

vsim -c work.tb_frame_ctrl_g0
run -all
quit -sim

vsim -c work.tb_top_g0
run -all
quit -sim

vsim -c work.tb_loopback_selftest
run -all
quit -sim

vsim -c work.tb_top_selftest
run -all
quit -sim

vsim -c work.tb_frame_ctrl
run -all
quit -sim

vsim -c work.tb_top_g4
run -all
quit -sim

quit -code 0
