# Run: vsim -c -do tb/g0.do
onbreak {echo "TB FAILED"; quit -f -code 1}
onfinish stop
vlib work
vlog +incdir+tb rtl/board/reset_sync.v rtl/transport/uart_tx.v rtl/transport/uart_rx.v rtl/transport/byte_fifo.v rtl/transport/crc32.v rtl/transport/cobs_codec.v rtl/transport/packet_endpoint.v tb/tb_reset_sync.v tb/tb_uart_tx.v tb/tb_uart_rx.v tb/tb_byte_fifo.v tb/tb_crc32.v tb/tb_cobs.v tb/tb_packet_endpoint.v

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

quit -code 0
