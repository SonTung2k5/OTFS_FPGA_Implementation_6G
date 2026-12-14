// Self-checking testbench for vec_alu. Run:
//   iverilog -g2001 -o /tmp/alu tb/tb_vec_alu.v rtl/common/vec_alu.v && vvp -N /tmp/alu
`timescale 1ns/1ps
module tb_vec_alu;
    localparam LAT = 2, RANDOMS = 20000;

    reg         clk = 0, rst = 1, sub = 0, s_valid = 0;
    reg  [31:0] k = 0;
    reg  [47:0] a = 0, b = 0;
    wire        m_valid, sat_pulse;
    wire [47:0] m_data;

    vec_alu dut (.clk(clk), .rst(rst), .sub(sub), .k(k), .s_valid(s_valid), .a(a), .b(b),
        .m_valid(m_valid), .m_data(m_data), .sat_pulse(sat_pulse));

    always #10 clk = ~clk;

    reg [48:0]    want [0:RANDOMS+63];              // {saturated, Q, I}
    reg [LAT-1:0] vpipe = 0;
    integer       sent = 0, got = 0, sats = 0, i, sh;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (word %0d, got %b %h, want %h)", why, got, sat_pulse, m_data, want[got]); $stop; end
    endtask

    // a +- k*b/65536, rounded half-even by division, then saturated. Returns {saturated, value}.
    function [24:0] want_of(input signed [23:0] x, input signed [23:0] y, input [31:0] kk, input s);
        reg signed [63:0] v, q, r, ks;
        begin
            ks = {32'd0, kk};
            v  = x * 64'sd65536 + (s ? -(ks * y) : ks * y);
            q  = v / 65536;
            r  = v - q * 65536;
            if (r < 0) begin q = q - 1; r = r + 65536; end
            if (r > 32768 || (r == 32768 && q[0])) q = q + 1;
            if      (q >  64'sd8388607) want_of = {1'b1, 24'h7FFFFF};
            else if (q < -64'sd8388608) want_of = {1'b1, 24'h800000};
            else                        want_of = {1'b0, q[23:0]};
        end
    endfunction

    always @(posedge clk) begin
        vpipe = rst ? 0 : {vpipe[LAT-2:0], s_valid};
        #1;
        if (!rst && m_valid !== vpipe[LAT-1]) fail("m_valid timing");
        if (m_valid === 1'b1) begin
            if ({sat_pulse, m_data} !== want[got]) fail("wrong value");
            if (sat_pulse) sats = sats + 1;
            got = got + 1;
        end else if (!rst && sat_pulse !== 1'b0) fail("sat_pulse without a word");
    end

    task send(input [47:0] x, input [47:0] y, input [31:0] kk, input s);
        reg [24:0] ri, rq;
        begin
            @(negedge clk); s_valid = 1; a = x; b = y; k = kk; sub = s;
            ri = want_of(x[23:0], y[23:0], kk, s);
            rq = want_of(x[47:24], y[47:24], kk, s);
            want[sent] = {ri[24] | rq[24], rq[23:0], ri[23:0]};
            sent = sent + 1;
        end
    endtask

    task pause;                                     // garbage must be ignored
        begin @(negedge clk); s_valid = 0; a = {$random, $random}; b = {$random, $random}; k = $random; sub = $random; end
    endtask

    task hand(input [47:0] x, input [47:0] y, input [31:0] kk, input s, input [48:0] answer);
        begin
            send(x, y, kk, s);
            if (want[sent-1] !== answer) begin $display("FAIL: reference disagrees with the hand value"); $stop; end
        end
    endtask

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        // worked by hand, {Q, I}
        hand({24'd7, 24'd100}, {24'd9, 24'd10}, 32'h0000_0000, 0, {1'b0, 24'd7, 24'd100});       // k = 0: copy
        hand({24'd7, 24'd100}, {24'd9, 24'd10}, 32'h0002_0000, 0, {1'b0, 24'd25, 24'd120});      // k = 2
        hand({24'd7, 24'd100}, {24'd9, 24'd10}, 32'h0002_0000, 1, {1'b0, -24'd11, 24'd80});      // minus
        hand({24'd0, 24'd1}, {24'd1, 24'd1}, 32'h0000_8000, 0, {1'b0, 24'd0, 24'd2});            // 0.5 -> 0, 1.5 -> 2
        hand({24'd0, 24'd1}, {24'd1, 24'd1}, 32'h0000_8000, 1, {1'b0, 24'd0, 24'd0});            // -0.5 -> 0, 0.5 -> 0
        hand({24'h800000, 24'h7FFFFF}, {24'd1, 24'd1}, 32'h0000_0000, 0, {1'b0, 24'h800000, 24'h7FFFFF}); // at the limit is fine
        hand({24'h800000, 24'h7FFFFF}, {-24'd1, 24'd1}, 32'h0001_0000, 0, {1'b1, 24'h800000, 24'h7FFFFF});
        hand({24'd0, 24'h7FFFFF}, {24'd0, 24'd1}, 32'h0001_0000, 0, {1'b1, 24'd0, 24'h7FFFFF});  // only I overflows
        hand({24'h800000, 24'd0}, {24'd1, 24'd0}, 32'h0001_0000, 1, {1'b1, 24'h800000, 24'd0});  // only Q overflows
        hand({24'd0, 24'd0}, {24'h800000, 24'h800000}, 32'hFFFF_FFFF, 1, {1'b1, 24'h7FFFFF, 24'h7FFFFF});
        hand({24'd0, 24'd0}, {24'h800000, 24'h7FFFFF}, 32'hFFFF_FFFF, 0, {1'b1, 24'h800000, 24'h7FFFFF});
        for (i = 0; i < RANDOMS; i = i + 1) begin
            while (($random & 3) == 0) pause;
            sh = {$random} % 32;                    // all sizes of k, from 2^-16 to 65535
            send({$random, $random}, {$random, $random}, $random >> sh, $random);
        end
        repeat (LAT + 1) pause;
        if (got != sent) fail("number of words");
        if (sats < 1000 || sats > RANDOMS - 1000) fail("random test covers one case only");
        send(48'd1, 48'd1, 1, 0); sent = sent - 1;  // reset drops what is inside
        @(negedge clk); s_valid = 0; rst = 1;
        @(negedge clk); rst = 0;
        repeat (LAT + 2) @(negedge clk);
        if (got != sent) fail("output after reset");
        $display("PASS tb_vec_alu (%0d words, %0d saturated)", got, sats);
        $finish;
    end

    initial begin #5000000; fail("timeout"); end
endmodule
