# QuestaSim: run one testbench, or all of them. Run from the repository root.
#   vsim -c -do "do tb/run.do tb_crc32"                  batch, exit code 0 = PASS
#   vsim -c -do "do tb/run.do all"                       every case, summary at the end
#   do tb/run.do tb_crc32                                GUI Transcript: waves, stays open
#   do tb/run.do tb_cp_insert -gM=128 -gN=32 -gLCP=16    extra arguments go to vsim
# tb_host_uart is not here: it needs its Python driver, python -m tb.host_uart
source tb/questa.tcl
# questa.tcl quits on error, which would close the GUI.
if {![batch_mode]} {onerror {abort}}
quit -sim

# $finish = PASS, $stop = FAIL.
proc sim_one {bench opts waves} {
    if {$waves} {lappend opts -voptargs=+acc}
    if {[catch {
        vsim -onfinish stop -lib tb/work {*}$opts $bench
        if {$waves} {add wave sim:/$bench/*}
        run -all
    } msg]} {
        echo $msg
        return 0
    }
    return [expr {[lindex [runStatus -full] 2] eq {$finish}}]
}

set name ""
if {$argc > 0} {set name $1; shift}
set extra {}
while {$argc > 0} {lappend extra $1; shift}

# A job is {label bench vsim_options taps_words}.
set jobs {}
if {[llength $extra] && $name ne "all" && $name ne "tb_vectors_cg"} {
    lappend jobs [list "$name $extra" $name $extra {}]
} else {
    foreach file [lsort [glob tb/tb_*.v]] {
        set bench [file rootname [file tail $file]]
        if {$bench eq "tb_host_uart" || ($name ne "all" && $name ne $bench)} continue
        if {$bench eq "tb_vectors_cg"} {
            foreach line [split [exec python tb/cg_cases.py] "\n"] {
                lassign [split [string trim $line] ";"] label taps args
                lappend jobs [list "$bench $label" $bench [concat $args $extra] $taps]
            }
            continue
        }
        lappend jobs [list $bench $bench {} {}]
        if {$bench eq "tb_otfs_tx"} {lappend jobs [list "$bench RX=1" $bench -gRX=1 {}]}
        if {$bench eq "tb_fft_row_core"} {lappend jobs [list "$bench N=32" $bench -gN=32 {}]}
    }
}

if {![llength $jobs]} {
    echo "usage: do tb/run.do <testbench|all> \[vsim options\]   (testbench = file name in tb/ without .v)"
    if {[batch_mode]} {quit -f -code 1}
} else {
    if {![file isdirectory tb/work]} {vlib tb/work}
    file mkdir build

    # tb_frame_ctrl_g5 replaces otfs_core with a stub, so it compiles and runs first, on its own.
    set stubbed {}
    set real {}
    foreach job $jobs {
        if {[lindex $job 1] eq "tb_frame_ctrl_g5"} {lappend stubbed $job} else {lappend real $job}
    }

    set waves [expr {![batch_mode] && [llength $jobs] == 1}]
    set results {}
    set passed 0
    foreach group [list $stubbed $real] is_stub {1 0} {
        if {![llength $group]} continue
        if {$is_stub} {
            vlog -work tb/work rtl/board/frame_ctrl.v tb/stubs/otfs_core_tapstub.v tb/tb_frame_ctrl_g5.v
        } else {
            set benches {}
            foreach job $group {lappend benches [lindex $job 1]}
            compile_tests [lsort -unique $benches]
        }
        foreach job $group {
            lassign $job label bench opts taps
            # tb_vectors_cg reads taps.hex from the working directory.
            if {$taps ne ""} {
                set f [open taps.hex w]
                puts $f [join $taps "\n"]
                close $f
            }
            set start [clock seconds]
            set ok [sim_one $bench $opts $waves]
            set secs [expr {[clock seconds] - $start}]
            if {$taps ne ""} {file delete taps.hex}
            incr passed $ok
            lappend results [format "%s  %4ds  %s" [expr {$ok ? "PASS" : "FAIL"}] $secs $label]
            # A single GUI run stays loaded so its waves can be read.
            if {!$waves} {quit -sim}
        }
    }

    echo "-------- SUMMARY --------"
    foreach line $results {echo $line}
    echo "$passed/[llength $results] PASS"
    if {[batch_mode]} {quit -f -code [expr {$passed != [llength $results]}]}
}
