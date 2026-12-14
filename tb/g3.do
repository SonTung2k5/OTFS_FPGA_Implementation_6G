# vsim -c -do tb/g3.do
onerror {quit -f -code 1}
source tb/questa.tcl
set benches {tb_cp_remove tb_qpsk_demapper tb_ber_counter tb_otfs_core}
set board {tb_loopback_selftest tb_top_selftest tb_p0_long}
if {[file exists rtl/board/loopback_selftest.v]} {
    lappend benches {*}$board
} else {
    echo "SKIP board self-test: loopback_selftest.v unavailable. Core regression only."
}
compile_tests [linsert $benches 0 tb_otfs_tx]
check_tb tb_otfs_tx -gRX=1
foreach bench $benches {check_tb $bench}
quit -f -code 0
