// Self-checking testbench for reset_sync. Run:
//   iverilog -g2001 -I tb -o build/tb_reset_sync.vvp tb/tb_reset_sync.v rtl/board/reset_sync.v && vvp -N build/tb_reset_sync.vvp
`timescale 1ns/1ps
module tb_reset_sync;
    reg clk = 0, rst_n_async;
    wire rst;

    reset_sync dut (.clk(clk), .rst_n_async(rst_n_async), .rst(rst));

    always #10 clk = ~clk;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    initial begin
        rst_n_async = 1; #1 rst_n_async = 0;
        #1; if (rst !== 1'b1) fail("rst not 1 during initial reset");
        repeat (3) @(posedge clk);
        // release just after a rising edge: two edges needed to deassert
        #1 rst_n_async = 1;
        #1 if (rst !== 1'b1) fail("rst dropped before any edge");
        @(posedge clk); #1;
        if (rst !== 1'b1) fail("rst low after 1st edge");
        @(posedge clk); #1;
        if (rst !== 1'b0) fail("rst not low after 2nd edge");
        repeat (3) @(posedge clk);
        // assert between edges: rst must go high asynchronously
        @(negedge clk); #2 rst_n_async = 0;
        #1 if (rst !== 1'b1) fail("rst not async-asserted");
        @(posedge clk); #1;
        if (rst !== 1'b1) fail("rst low while held");
        $display("PASS tb_reset_sync");
        $finish;
    end
endmodule
