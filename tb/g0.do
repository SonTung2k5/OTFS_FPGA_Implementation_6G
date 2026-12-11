# Run: vsim -c -do tb/g0.do
onbreak {echo "TB FAILED"; quit -f -code 1}
onfinish stop
vlib work
vlog +incdir+tb rtl/board/reset_sync.v rtl/transport/uart_tx.v rtl/transport/uart_rx.v tb/tb_reset_sync.v tb/tb_uart_tx.v tb/tb_uart_rx.v

vsim -c work.tb_reset_sync
run -all
quit -sim

vsim -c work.tb_uart_tx
run -all
quit -sim

vsim -c work.tb_uart_rx
run -all
quit -sim

quit -code 0
