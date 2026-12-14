# Started by python -m tb.host_uart. Stop the simulation clock between packets.
onerror {quit -f -code 1}
source tb/questa.tcl
compile_tests tb_host_uart
set dir $env(OTFS_MAILBOX)
set options {}
if {$env(OTFS_FIFO)} {lappend options +FIFO}
vsim -onfinish stop -lib tb/work tb_host_uart +DIR=$dir {*}$options
for {set i 0} {1} {incr i} {
    set deadline [expr {[clock seconds] + 30}]
    while {![file exists $dir/request]} {
        if {[file exists $dir/done]} {quit -f -code 0}
        if {[clock seconds] > $deadline} {quit -f -code 1}
        after 2
    }
    run -all
    if {[lindex [runStatus -full] 2] eq {$finish}} {quit -f -code 1}
    file rename $dir/request $dir/sent$i
    file rename $dir/response $dir/received$i
}
