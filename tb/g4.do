# vsim -c -do tb/g4.do
onerror {quit -f -code 1}
source tb/questa.tcl
if {![file exists rtl/board/de2_115_top.v]} {
    echo "G4 requires board RTL and its UART vectors. See docs/guide/11_host_pc_quartus.md"
    quit -f -code 2
}
# tb_frame_ctrl writes the actual TX RAM dump for comparison with the fixture.
file mkdir build
set benches {tb_frame_ctrl tb_top_g4}
compile_tests $benches
foreach bench $benches {check_tb $bench}
quit -f -code 0
