// Copy of tb/tb_vectors_cg.v with the tap file, lambda and 8 solver rounds set from outside. Run by check_verilog.py.
`timescale 1ns/1ps
module tb_published;
    parameter M=16, N=8, CP=2;
    localparam MN=M*N, LRX=N*(M+CP)+4128, AW=$clog2(LRX);
    reg clk=0, rst=1, tx_start=0, rx_start=0, rx_we=0, csi_we=0;
    reg [AW-1:0] addr;
    reg [1:0] idx;
    reg [31:0] samples [0:LRX-1];
    reg [47:0] expected [0:MN-1];
    reg [79:0] taps [0:3];
    reg [8*256-1:0] rxfile, gridfile;
    reg [31:0] lam; reg [8*256-1:0] tapfile; initial if (!$value$plusargs("taps=%s",tapfile) || !$value$plusargs("lam=%d",lam)) $stop;
    integer mode, train, count, offset, rounds, i, errors, seed;
    wire tx_done, rx_done;
    wire [31:0] flags, checked, bit_errors;
    wire [7:0] iters, tap_count;
    wire [15:0] sync_offset;
    always #10 clk = ~clk;
    otfs_core #(.M(M),.N(N),.LCP(CP),.TRAIN_EN(1)) dut (
        .clk(clk),.rst(rst),.core_abort(1'b0),.tx_start(tx_start),.tx_train(train[0]),
        .tx_seed(seed),.tx_done(tx_done),.txr_addr({AW{1'b0}}),
        .rxw_we(rx_we),.rxw_addr(addr),.rxw_wdata(samples[addr]),
        .rx_start(rx_start),.rx_train(train[0]),.rx_mode(mode[1:0]),
        .rx_timing(mode==2 ? 16'hffff : offset[15:0]),.rx_done(rx_done),
        .rx_max_iters(8'd8),.rx_lambda_q16(lam),.inject_err(1'b0),
        .csi_we(csi_we),.csi_idx(idx),.csi_wdata(taps[idx]),
        .csi_count(mode==1 ? count[2:0] : 3'd0),.tap_raddr(2'd0),
        .tap_count(tap_count),.flags(flags),.bits_checked(checked),
        .bit_errors(bit_errors),.cg_iters(iters),.sync_offset(sync_offset));
    initial begin
        if (!$value$plusargs("rx=%s",rxfile) || !$value$plusargs("grid=%s",gridfile) ||
            !$value$plusargs("mode=%d",mode) || !$value$plusargs("train=%d",train) ||
            !$value$plusargs("count=%d",count) || !$value$plusargs("offset=%d",offset) ||
            !$value$plusargs("rounds=%d",rounds) || !$value$plusargs("errors=%d",errors) ||
            !$value$plusargs("seed=%h",seed)) $stop;
        $readmemh(rxfile,samples,0,LRX-1-(1-train)*4096);
        $readmemh(gridfile,expected);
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
        if(flags!==0 || checked!==2*MN || bit_errors!==errors || iters!==rounds ||
           sync_offset!==offset || tap_count!==count) begin
            $display("FAIL flags=%h checked=%d errors=%d iters=%d offset=%d taps=%d",
                     flags,checked,bit_errors,iters,sync_offset,tap_count);
            $stop;
        end
        for(i=0;i<count;i=i+1)
            if(dut.tap_ram.mem[i]!==taps[i]) begin
                $display("FAIL tap %d: %h expected %h",i,dut.tap_ram.mem[i],taps[i]);
                $stop;
            end
        for(i=0;i<MN;i=i+1)
            if(dut.grid_ram.mem[i]!==expected[i]) begin
                $display("FAIL grid %d: %h expected %h",i,dut.grid_ram.mem[i],expected[i]);
                $stop;
            end
        $display("checked_bits=%0d bit_errors=%0d solver_rounds=%0d frame_offset=%0d taps=%0d",checked,bit_errors,iters,sync_offset,tap_count);
        for(i=0;i<count;i=i+1) $display("tap %0d: hardware=%h golden=%h",i,dut.tap_ram.mem[i],taps[i]);
        $display("grid: all %0d recovered values identical to golden model",MN);
        $display("PASS tb_published");
        $finish;
    end
    initial begin #50000000; $display("FAIL timeout"); $stop; end
endmodule
