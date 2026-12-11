// Self-checking testbench for frame_ram at grid_ram size. Run:
//   iverilog -g2001 -o /tmp/ram tb/tb_frame_ram.v rtl/common/frame_ram.v && vvp -N /tmp/ram
`timescale 1ns/1ps
module tb_frame_ram;
    localparam DEPTH = 128, WIDTH = 48, OPS = 5000;

    reg              clk = 0, a_we = 0;
    reg  [6:0]       a_addr = 0, b_addr = 0;
    reg  [WIDTH-1:0] a_wdata = 0;
    wire [WIDTH-1:0] a_rdata, b_rdata;

    frame_ram #(.DEPTH(DEPTH), .WIDTH(WIDTH)) dut (.clk(clk), .a_we(a_we), .a_addr(a_addr),
        .a_wdata(a_wdata), .a_rdata(a_rdata), .b_addr(b_addr), .b_rdata(b_rdata));

    always #10 clk = ~clk;

    reg [WIDTH-1:0] shadow [0:DEPTH-1];
    reg [WIDTH-1:0] a_exp, b_exp;
    integer i;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (op %0d)", why, i); $stop; end
    endtask

    initial begin
        // fill every address through port A
        for (i = 0; i < DEPTH; i = i + 1) begin
            @(negedge clk);
            a_we = 1; a_addr = i; a_wdata = {$random, $random};
            shadow[i] = a_wdata;
        end
        // read every address back on both ports, in opposite order
        for (i = 0; i < DEPTH; i = i + 1) begin
            @(negedge clk);
            a_we = 0; a_addr = i; b_addr = DEPTH - 1 - i;
            @(posedge clk); #1;
            if (a_rdata !== shadow[i])             fail("port A readback");
            if (b_rdata !== shadow[DEPTH - 1 - i]) fail("port B readback");
        end
        // random writes on A with reads on both ports
        a_exp = a_rdata; b_exp = b_rdata;
        for (i = 0; i < OPS; i = i + 1) begin
            @(negedge clk);
            a_we = $random; a_addr = $random; b_addr = $random; a_wdata = {$random, $random};
            if (a_we && b_addr == a_addr) b_addr = a_addr + 1;
            #1;
            if (a_rdata !== a_exp || b_rdata !== b_exp) fail("output changed before the clock edge");
            a_exp = a_we ? a_wdata : shadow[a_addr];
            b_exp = shadow[b_addr];
            @(posedge clk); #1;
            if (a_rdata !== a_exp) fail("port A data");
            if (b_rdata !== b_exp) fail("port B data");
            if (a_we) shadow[a_addr] = a_wdata;
        end
        $display("PASS tb_frame_ram (%0d x %0d bit, %0d random cycles)", DEPTH, WIDTH, OPS);
        $finish;
    end
endmodule
