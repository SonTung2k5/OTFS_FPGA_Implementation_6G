# vsim -c -do tb/g5.do
onerror {quit -f -code 1}
source tb/questa.tcl
check_detector 5 {tb_chan_apply tb_chan_adjoint tb_cg_solver tb_detector tb_g5}
