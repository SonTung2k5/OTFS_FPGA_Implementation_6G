# Run from the repository root. Each test uses $finish for PASS, $stop for FAIL.
onerror {quit -f -code 1}
onbreak {resume}
if {![file isdirectory tb/work]} {vlib tb/work}

proc compile_tests {benches} {
    set files [glob rtl/common/*.v rtl/tx/*.v rtl/rx/*.v]
    lappend files {*}[glob -nocomplain rtl/board/*.v rtl/transport/*.v]
    foreach bench $benches {lappend files tb/$bench.v}
    vlog -work tb/work +incdir+tb +incdir+rtl/common {*}$files
}

proc check_tb {bench args} {
    vsim -onfinish stop -lib tb/work {*}$args $bench
    run -all
    # With -onfinish stop Questa breaks on both $stop and $finish.
    if {[lindex [runStatus -full] 2] ne {$finish}} {
        echo "FAIL $bench: [runStatus -full]"
        quit -f -code 1
    }
    quit -sim
}

# Thanh's shared control bench covers both CSI commands and mode 2.
# A passing stub alone cannot qualify the DSP path.
proc check_detector {benches} {
    if {[file exists tb/tb_frame_ctrl_g5.v]} {
        vlog -work tb/work rtl/board/frame_ctrl.v tb/stubs/otfs_core_tapstub.v tb/tb_frame_ctrl_g5.v
        check_tb tb_frame_ctrl_g5
    } else {
        echo "SKIP frame_ctrl CSI checks: core tests only"
    }
    compile_tests $benches
    foreach bench $benches {check_tb $bench}
    quit -f -code 0
}
