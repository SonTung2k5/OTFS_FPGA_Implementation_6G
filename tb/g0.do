# Run: vsim -c -do tb/g0.do
onbreak {echo "TB FAILED"; quit -f -code 1}
onfinish stop
vlib work
vlog -sv +incdir+tb rtl/board/reset_sync.v tb/tb_reset_sync.v

vsim -c work.tb_reset_sync
run -all
quit -sim

quit -code 0
