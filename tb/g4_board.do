# Run from the repository root: vsim -c -do tb/g4_board.do
# G4 hand-off regression: every board bench of g0, g3 and g4
onerror {quit -f -code 1}
source tb/questa.tcl
set benches {tb_reset_sync tb_uart_tx tb_uart_rx tb_byte_fifo tb_crc32 tb_cobs tb_packet_endpoint tb_frame_ctrl_g0 tb_top_g0 tb_loopback_selftest tb_top_selftest tb_frame_ctrl tb_dac_playback tb_top_g4}
compile_tests $benches
foreach bench $benches {check_tb $bench}
quit -f -code 0
