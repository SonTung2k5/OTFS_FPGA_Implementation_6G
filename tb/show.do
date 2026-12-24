# Presentation waveform: one otfs_core, three P0 frames (ideal channel, 5-sample delay, 20 dB noise).
# From the repository root:  vsim -do tb/show.do      or, in the Questa Transcript:  do tb/show.do
# Uses tb_vectors_p0 unchanged. Guide: docs/guide/14_testbench_questasim.html
source tb/questa.tcl
onerror {abort}
quit -sim
compile_tests tb_vectors_p0
vsim -onfinish stop -voptargs=+acc -lib tb/work tb_vectors_p0

# State numbers from the localparams in rtl/common/otfs_core.v.
radix define tx_stage {
    3'd0 "idle" -color gray, 3'd1 "1 bits+QPSK" -color gold, 3'd2 "2 IFFT" -color cyan,
    3'd3 "3 add CP" -color orange, 3'd4 "done" -color green, 3'd5 "training" -color white, -default unsigned
}
radix define rx_stage {
    3'd0 "idle" -color gray, 3'd1 "4 remove CP" -color orange, 3'd2 "5 FFT" -color cyan,
    3'd3 "6 decide+BER" -color gold, 3'd4 "done" -color green, 3'd5 "detector" -color white,
    3'd6 "sync" -color white, 3'd7 "estimate" -color white, -default unsigned
}

set top sim:/tb_vectors_p0
set core $top/dut
set iq {-format Analog-Step -height 70 -radix decimal}

view wave
add wave -divider "PROGRESS"
add wave -label "RX input file" -radix ascii "$top/receive/iq_path\[143:0\]"
add wave -label "TX stage" -radix tx_stage -height 28 $core/tstate
add wave -label "RX stage" -radix rx_stage -height 28 $core/rstate

add wave -divider "TX (FPGA)"
add wave -label "QPSK symbol I" {*}$iq -min -200000 -max 200000 -color gold "$core/map_data\[23:0\]"
add wave -label "TX sample I" {*}$iq -min -33000 -max 33000 -color cyan "$core/q_data\[15:0\]"
add wave -label "TX sample Q" {*}$iq -min -33000 -max 33000 -color cyan "$core/q_data\[31:16\]"

add wave -divider "AFTER CHANNEL"
add wave -label "RX sample I" {*}$iq -min -33000 -max 33000 -color orange "$top/rxw_wdata\[15:0\]"
add wave -label "RX sample Q" {*}$iq -min -33000 -max 33000 -color orange "$top/rxw_wdata\[31:16\]"

add wave -divider "RX (FPGA)"
add wave -label "grid RAM out I" {*}$iq -height 110 -min -430000 -max 430000 -color gold "$core/grid_b\[23:0\]"
add wave -label "sent bits" -radix binary $core/ref_rdata
add wave -label "received bits" -radix binary $core/dm_data

add wave -divider "RESULT"
add wave -label "bits checked" -radix unsigned $top/bits_checked
add wave -label "bit errors" -radix unsigned -color red $top/bit_errors

configure wave -namecolwidth 150 -valuecolwidth 110 -timelineunits us -signalnamewidth 1

# Record when each stage starts, so the bookmarks follow the RTL if its timing changes.
foreach name {fill cp decide} {set at($name) {}}
when "$core/tstate == 3'd1" {lappend at(fill) $now}
when "$core/tstate == 3'd3" {lappend at(cp) $now}
when "$core/rstate == 3'd3" {lappend at(decide) $now}
run -all
nowhen *

# Bookmarks menu of the Wave window. $now is in ps, one clock is 20 ns.
# Questa 2024.3 cannot go to a bookmark whose name has spaces.
proc mark {name from_ps cycles} {
    set from [expr {$from_ps / 1000}]
    bookmark add wave $name [list "$from ns" "[expr {$from + $cycles * 20}] ns"] 0
}
set frame [expr {([lindex $at(fill) 1] - [lindex $at(fill) 0]) / 20000}]
mark 0_all_three_frames      0                       [expr {3 * $frame}]
mark 1_frame1_ideal          [lindex $at(fill) 0]    $frame
mark 2_frame2_5_samples_late [lindex $at(fill) 1]    $frame
mark 3_frame3_noise_20dB     [lindex $at(fill) 2]    $frame
mark 4_zoom_bits_to_QPSK     [lindex $at(fill) 0]    24
mark 5_zoom_cyclic_prefix    [lindex $at(cp) 0]      42
mark 6_zoom_decide_ideal     [lindex $at(decide) 0]  40
mark 7_zoom_decide_noise     [lindex $at(decide) 2]  40
update
bookmark goto wave 1_frame1_ideal
