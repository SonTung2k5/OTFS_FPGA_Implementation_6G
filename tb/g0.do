# vsim -c -do tb/g0.do
onerror {quit -f -code 1}
source tb/questa.tcl
set benches {tb_reset_sync tb_uart_tx tb_uart_rx tb_byte_fifo tb_crc32 tb_cobs tb_packet_endpoint}
if {[file exists rtl/board/de2_115_top.v]} {
    lappend benches tb_frame_ctrl_g0 tb_top_g0
} else {
    echo "SKIP board HELLO: transport tests only"
}
compile_tests $benches
foreach bench $benches {check_tb $bench}
quit -f -code 0
