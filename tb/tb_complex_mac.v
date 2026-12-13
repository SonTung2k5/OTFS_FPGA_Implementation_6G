// Self-checking testbench for complex_mac. Run:
//   iverilog -g2001 -o /tmp/mac tb/tb_complex_mac.v rtl/common/complex_mac.v && vvp -N /tmp/mac
`timescale 1ns/1ps
module tb_complex_mac;
    localparam RUNS = 2000, LONGEST = 4096;              // LONGEST = M*N of P2

    reg         clk = 0, rst = 1, conj = 0, s_valid = 0, s_first = 0, s_last = 0;
    reg  [47:0] a = 0, b = 0;
    wire        m_valid;
    wire signed [63:0] m_re, m_im;

    complex_mac dut (.clk(clk), .rst(rst), .conj(conj), .s_valid(s_valid), .s_first(s_first),
        .s_last(s_last), .a(a), .b(b), .m_valid(m_valid), .m_re(m_re), .m_im(m_im));

    always #10 clk = ~clk;

    reg signed [63:0] exp_re [0:RUNS+7], exp_im [0:RUNS+7];
    reg signed [63:0] sum_re, sum_im;
    integer sent = 0, got = 0, i;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (sum %0d)", why, got); $stop; end
    endtask

    // every finished sum is compared with the next expected one
    always @(posedge clk) begin
        #1;
        if (m_valid === 1'bx) begin if (!rst) fail("m_valid undefined"); end
        else if (m_valid) begin
            if (got >= sent) fail("m_valid without a finished sum");
            if (m_re !== exp_re[got] || m_im !== exp_im[got]) begin
                $display("got (%0d,%0d) want (%0d,%0d)", m_re, m_im, exp_re[got], exp_im[got]);
                fail("wrong sum");
            end
            got = got + 1;
        end
    end

    // one pair; the expected sum is kept with the same maths written out in 64 bits
    task send(input [47:0] x, input [47:0] y, input c, input first, input last);
        reg signed [63:0] ar, ai, br, bi;
        begin
            @(negedge clk);
            a = x; b = y; conj = c; s_valid = 1; s_first = first; s_last = last;
            ar = $signed(x[23:0]); ai = $signed(x[47:24]);
            br = $signed(y[23:0]); bi = $signed(y[47:24]);
            if (c) ai = -ai;
            sum_re = (first ? 64'sd0 : sum_re) + ar * br - ai * bi;
            sum_im = (first ? 64'sd0 : sum_im) + ar * bi + ai * br;
            if (last) begin exp_re[sent] = sum_re; exp_im[sent] = sum_im; sent = sent + 1; end
        end
    endtask

    task pause;                                          // garbage on the inputs must be ignored
        begin
            @(negedge clk);
            s_valid = 0; a = {$random, $random}; b = {$random, $random};
            conj = $random; s_first = $random; s_last = $random;
        end
    endtask

    task sum(input integer len, input c, input gaps);
        integer n;
        for (n = 0; n < len; n = n + 1) begin
            while (gaps && ($random & 3) == 0) pause;
            send({$random, $random}, {$random, $random}, c, n == 0, n == len - 1);
        end
    endtask

    task expect_one(input signed [63:0] re, input signed [63:0] im);
        begin
            pause; pause; pause;
            if (got != sent) fail("sum missing");
            if (m_re !== re || m_im !== im) fail("hand-computed value");
        end
    endtask

    localparam [23:0] MIN = 24'h800000;                  // -2^23

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        // worked by hand: (1+2j)(3+4j) = -5+10j, conj(1+2j)(3+4j) = 11-2j
        send({24'd2, 24'd1}, {24'd4, 24'd3}, 0, 1, 1);  expect_one(-5, 10);
        send({24'd2, 24'd1}, {24'd4, 24'd3}, 1, 1, 1);  expect_one(11, -2);
        // largest possible sum: 4096 * 2 * 2^46 = 2^59
        for (i = 0; i < LONGEST; i = i + 1)
            send({MIN, MIN}, {MIN, MIN}, 1, i == 0, i == LONGEST - 1);
        expect_one(64'sd1 << 59, 0);
        // random lengths, some back to back, some with gaps
        for (i = 0; i < RUNS; i = i + 1) sum(1 + ({$random} % 9), $random, i[0]);
        // reset in the middle of a sum, then a clean one
        send({$random, $random}, {$random, $random}, 0, 1, 1);
        sent = sent - 1;                                 // this one is thrown away
        @(negedge clk); rst = 1; s_valid = 0;
        @(negedge clk); rst = 0;
        sum(5, 1, 0);
        pause; pause; pause;
        if (got != sent) fail("number of sums");
        $display("PASS tb_complex_mac (%0d sums, longest %0d)", got, LONGEST);
        $finish;
    end

    initial begin #5000000; fail("timeout"); end
endmodule
