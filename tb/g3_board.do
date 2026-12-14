# Run from the repository root: vsim -c -do tb/g3_board.do
# G3 board benches (tb/g3.do is Tung's full G3 run)
onerror {quit -f -code 1}
source tb/questa.tcl
set benches {tb_loopback_selftest tb_top_selftest}
compile_tests $benches
foreach bench $benches {check_tb $bench}
quit -f -code 0
