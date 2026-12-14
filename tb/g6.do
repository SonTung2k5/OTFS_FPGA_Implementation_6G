# vsim -c -do tb/g6.do
onerror {quit -f -code 1}
source tb/questa.tcl
check_detector {tb_training_gen tb_frame_sync tb_vec_angle tb_channel_estimator}
