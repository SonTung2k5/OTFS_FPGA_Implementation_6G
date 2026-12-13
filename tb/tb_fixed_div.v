// Self-checking testbench for fixed_div. Run:
//   iverilog -g2001 -o /tmp/div tb/tb_fixed_div.v rtl/common/fixed_div.v && vvp -N /tmp/div
// The quotient is checked by multiplying back: q*den <= num*65536 < (q+1)*den.
`timescale 1ns/1ps
module tb_fixed_div;
    localparam RANDOMS = 5000;

    reg                clk = 0, rst = 1, start = 0;
    reg  signed [63:0] num = 0, den = 0;
    wire               busy, done, err;
    wire [31:0]        q;

    fixed_div dut (.clk(clk), .rst(rst), .start(start), .busy(busy), .done(done),
        .num(num), .den(den), .q(q), .err(err));

    always #10 clk = ~clk;

    integer i, cycles, worst = 0, errs = 0, zeros = 0;
    reg signed [63:0] x, y;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (num %h, den %h, got q %h err %b)", why, x, y, q, err); $stop; end
    endtask

    task divide(input signed [63:0] n, input signed [63:0] d);
        reg [127:0] scaled, dd;
        reg         want_err;
        begin
            x = n; y = d;
            @(negedge clk); start = 1; num = n; den = d;
            @(negedge clk); start = 0; num = {$random, $random}; den = {$random, $random};   // inputs are latched
            cycles = 1;
            if (!busy) fail("not busy after start");
            while (!done) begin
                @(negedge clk); cycles = cycles + 1;
                if (cycles > 100) fail("no done");
            end
            if (cycles > worst) worst = cycles;
            scaled = {48'd0, n, 16'd0};
            dd     = {64'd0, d};
            want_err = d <= 0 || scaled >= (dd << 32);
            if (err !== want_err) fail("err");
            if (err && q !== 0) fail("q must be 0 on error");
            if (!err && (q * dd > scaled || (q + 128'd1) * dd <= scaled)) fail("wrong quotient");
            if (err) errs = errs + 1;
            else if (q == 0) zeros = zeros + 1;
            @(negedge clk);
            if (busy || done) fail("busy/done not cleared");
            if (err !== want_err) fail("result not held");
        end
    endtask

    localparam signed [63:0] BIG = 64'h7FFFFFFFFFFFFFFF;

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        divide(3, 2);      if (q !== 32'h0001_8000) fail("3/2");
        divide(1, 3);      if (q !== 32'h0000_5555) fail("1/3");
        divide(2, 3);      if (q !== 32'h0000_AAAA) fail("2/3 is rounded down");
        divide(0, 5);      if (q !== 0 || err)      fail("0/5");
        divide(BIG, BIG);  if (q !== 32'h0001_0000) fail("equal");
        divide(1, BIG);    if (q !== 0 || err)      fail("tiny");
        divide(65535, 1);  if (q !== 32'hFFFF_0000 || err) fail("largest whole number");
        divide(65536, 1);  if (!err) fail("65536 does not fit");
        divide(BIG, 64'sd140737488355328); if (q !== 32'hFFFF_FFFF || err) fail("largest quotient");   // den = 2^47
        divide(BIG, 64'sd140737488355327); if (!err) fail("just too large");
        divide(5, 0);      if (!err) fail("den = 0");
        divide(0, 0);      if (!err) fail("0/0");
        divide(5, -1);     if (!err) fail("den < 0");
        divide(5, 64'h8000000000000000); if (!err) fail("most negative den");
        for (i = 0; i < RANDOMS; i = i + 1) begin
            x = {$random, $random}; y = {$random, $random};
            divide((x & BIG) >> ({$random} % 63), (y & BIG) >> ({$random} % 63));
        end
        if (errs < 500 || errs > RANDOMS - 500 || zeros > RANDOMS - errs - 500) fail("random test covers one case only");
        @(negedge clk); start = 1; num = 3; den = 2;                                  // reset in the middle
        @(negedge clk); start = 0;
        repeat (5) @(negedge clk);
        rst = 1; @(negedge clk); rst = 0;
        repeat (40) begin @(negedge clk); if (busy || done) fail("reset did not stop the divider"); end
        divide(3, 2);      if (q !== 32'h0001_8000) fail("after reset");
        $display("PASS tb_fixed_div (%0d divisions, %0d errors, at most %0d cycles)", RANDOMS + 15, errs, worst);
        $finish;
    end

    initial begin #20000000; fail("timeout"); end
endmodule
