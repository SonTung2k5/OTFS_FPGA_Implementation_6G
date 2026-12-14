# vsim -c -do tb/g2.do
onerror {quit -f -code 1}
source tb/questa.tcl
set benches {tb_frame_ram tb_iq_quant tb_prbs32 tb_qpsk_mapper tb_fft_row_core tb_otfs_tx tb_cp_insert tb_otfs_core}
if {[file exists tb/tb_vectors_p0.v]} {
    lappend benches tb_vectors_p0
} else {
    echo "SKIP P0 fixed-point comparison: missing tb/tb_vectors_p0.v"
}
compile_tests $benches
foreach bench $benches {check_tb $bench}
quit -f -code 0
