# vsim -c -do tb/g6.do
onerror {quit -f -code 1}
source tb/questa.tcl
check_detector 6 {tb_training_gen tb_frame_sync tb_channel_estimator tb_estimator tb_g6}
