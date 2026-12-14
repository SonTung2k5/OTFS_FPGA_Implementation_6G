# vsim -c -do tb/g5.do
onerror {quit -f -code 1}
source tb/questa.tcl
check_detector {tb_complex_mac tb_vec_alu tb_fixed_div tb_phase_nco tb_chan_apply tb_cg_solver}
