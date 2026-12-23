`timescale 1ns/1ps
module tb_matrix;
    parameter M=16, N=8, CP=2;
    localparam MN=M*N, LRX=N*(M+CP)+4128, AW=$clog2(LRX);
    reg clk=0, rst=1, tx_start=0, rx_start=0, rx_we=0, csi_we=0;
    reg [AW-1:0] addr;
    reg [1:0] idx, raddr;
    reg [31:0] samples [0:LRX-1];
    reg [79:0] taps [0:3];
    reg [8*256-1:0] rxfile, tapfile, vcdfile;
    integer mode, train, count, offset, max_iters, i, seed;
    wire tx_done, rx_done;
    wire [31:0] flags, checked, bit_errors, tx_cyc, rx_cyc, clip_tx, clip_rx;
    wire [7:0] iters, tap_count;
    wire [15:0] sync_offset;
    wire [79:0] tap_rdata;
    always #10 clk = ~clk;
    otfs_core #(.M(M),.N(N),.LCP(CP),.TRAIN_EN(1)) dut (
        .clk(clk),.rst(rst),.core_abort(1'b0),.tx_start(tx_start),.tx_train(train[0]),
        .tx_seed(seed),.tx_done(tx_done),.txr_addr({AW{1'b0}}),
        .rxw_we(rx_we),.rxw_addr(addr),.rxw_wdata(samples[addr]),
        .rx_start(rx_start),.rx_train(train[0]),.rx_mode(mode[1:0]),
        .rx_timing(mode==2 ? 16'hffff : offset[15:0]),.rx_done(rx_done),
        .rx_max_iters(max_iters[7:0]),.rx_lambda_q16(32'd1),.inject_err(1'b0),
        .csi_we(csi_we),.csi_idx(idx),.csi_wdata(taps[idx]),
        .csi_count(mode==1 ? count[2:0] : 3'd0),.tap_raddr(raddr),.tap_rdata(tap_rdata),
        .tap_count(tap_count),.flags(flags),.bits_checked(checked),
        .bit_errors(bit_errors),.cg_iters(iters),.sync_offset(sync_offset),
        .tx_cycles(tx_cyc),.rx_cycles(rx_cyc),.clip_tx(clip_tx),.clip_rx(clip_rx));
    initial begin
        if ($value$plusargs("vcd=%s", vcdfile)) begin
            $dumpfile(vcdfile);
            $dumpvars(0, tb_matrix);
        end
        if (!$value$plusargs("rx=%s",rxfile) || !$value$plusargs("mode=%d",mode) ||
            !$value$plusargs("train=%d",train) || !$value$plusargs("count=%d",count) ||
            !$value$plusargs("offset=%d",offset) || !$value$plusargs("max_iters=%d",max_iters) ||
            !$value$plusargs("seed=%h",seed)) $stop;
        $readmemh(rxfile,samples,0,LRX-1-(1-train)*4096);
        if (mode==1 && $value$plusargs("taps=%s",tapfile))
            $readmemh(tapfile,taps,0,count-1);
        repeat(3) @(negedge clk);
        rst=0; tx_start=1;
        @(negedge clk); tx_start=0;
        wait(tx_done);
        repeat(2) @(negedge clk);
        if(mode==1) begin
            csi_we=1;
            for(i=0;i<count;i=i+1) begin
                idx=i;
                @(negedge clk);
            end
            csi_we=0;
        end
        rx_we=1;
        for(i=0;i<LRX-(1-train)*4096;i=i+1) begin
            addr=i;
            @(negedge clk);
        end
        rx_we=0; rx_start=1;
        @(negedge clk); rx_start=0;
        wait(rx_done);
        @(negedge clk);
        $display("RES flags=%0d checked=%0d errors=%0d iters=%0d offset=%0d taps=%0d tx_cyc=%0d rx_cyc=%0d clip_tx=%0d clip_rx=%0d",
                 flags,checked,bit_errors,iters,sync_offset,tap_count,tx_cyc,rx_cyc,clip_tx,clip_rx);
        for(i=0;i<tap_count;i=i+1) begin
            raddr=i[1:0];
            @(negedge clk);
            $display("TAP %0d %020h",i,tap_rdata);
        end
        $finish;
    end
    initial begin #50000000; $display("FAIL timeout"); $stop; end
endmodule
