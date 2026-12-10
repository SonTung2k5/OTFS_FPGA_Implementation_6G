// Self-checking testbench for iq_quant: hand-worked edge cases, then random words with stalls. Run:
//   iverilog -g2001 -o /tmp/iq tb/tb_iq_quant.v rtl/common/iq_quant.v && vvp -N /tmp/iq
`timescale 1ns/1ps
module tb_iq_quant;
    localparam EDGES = 20, COUNT = 5000;

    reg         clk = 0, rst = 1, s_valid = 0, s_sof = 0, s_eof = 0, m_ready = 0;
    reg  [47:0] s_data = 0;
    wire        s_ready, m_valid, m_sof, m_eof, clip_pulse;
    wire [31:0] m_data;

    iq_quant dut (.clk(clk), .rst(rst), .s_valid(s_valid), .s_ready(s_ready), .s_data(s_data),
        .s_sof(s_sof), .s_eof(s_eof), .m_valid(m_valid), .m_ready(m_ready), .m_data(m_data),
        .m_sof(m_sof), .m_eof(m_eof), .clip_pulse(clip_pulse));

    always #10 clk = ~clk;
    initial begin #5000000; fail("timeout"); end

    integer in_i [0:COUNT-1];
    integer in_q [0:COUNT-1];
    integer hand_out [0:EDGES-1];
    integer hand_clip [0:EDGES-1];
    integer sent = 0, got = 0, k;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (sent=%0d got=%0d)", why, sent, got); $stop; end
    endtask

    task edge_case(input integer n, input integer x, input integer y, input integer clip);
        begin in_i[n] = x; hand_out[n] = y; hand_clip[n] = clip; end
    endtask

    // reference: round x/16 half-even, no saturation
    function integer rnd(input integer x);
        integer q, r;
        begin
            q = x >>> 4;
            r = x - q * 16;
            if (r > 8 || (r == 8 && q[0])) q = q + 1;
            rnd = q;
        end
    endfunction
    function integer sat(input integer v);
        sat = (v > 32767) ? 32767 : (v < -32768) ? -32768 : v;
    endfunction
    function clips(input integer x);
        clips = (rnd(x) != sat(rnd(x)));
    endfunction

    initial begin
        edge_case( 0,        0,      0, 0);
        edge_case( 1,        7,      0, 0);
        edge_case( 2,        8,      0, 0);   //  0.5 -> even 0
        edge_case( 3,        9,      1, 0);
        edge_case( 4,       24,      2, 0);   //  1.5 -> 2
        edge_case( 5,       40,      2, 0);   //  2.5 -> 2
        edge_case( 6,       -8,      0, 0);
        edge_case( 7,      -24,     -2, 0);
        edge_case( 8,      -40,     -2, 0);
        edge_case( 9,   131072,   8192, 0);   //  QPSK 0.5
        edge_case(10,   524272,  32767, 0);   //  2 - 2^-14
        edge_case(11,   524279,  32767, 0);
        edge_case(12,   524280,  32767, 1);   //  32767.5 rounds to 32768, clips
        edge_case(13,   524288,  32767, 1);   //  +2
        edge_case(14,  -524272, -32767, 0);
        edge_case(15,  -524288, -32768, 0);   //  -2 fits
        edge_case(16,  -524296, -32768, 0);   // -32768.5 -> even -32768
        edge_case(17,  -524297, -32768, 1);
        edge_case(18,  8388607,  32767, 1);
        edge_case(19, -8388608, -32768, 1);
        for (k = 0; k < COUNT; k = k + 1) begin
            if (k >= EDGES) in_i[k] = (k & 1) ? $random % 8388608 : $random % 600000;
        end
        for (k = 0; k < COUNT; k = k + 1)
            in_q[k] = (k < EDGES) ? in_i[(k + 7) % EDGES] : $random % 600000;
    end

    reg        taken = 0, stalled = 0, exp_clip = 0;
    reg [34:0] held;

    always @(negedge clk) if (!rst) begin
        m_ready = ($random & 3) != 0;
        if (!s_valid || taken) begin
            s_valid = (sent < COUNT) && (($random & 3) != 0);
            if (s_valid) begin
                s_data = {in_q[sent][23:0], in_i[sent][23:0]};
                s_sof  = (sent % 144 == 0);
                s_eof  = (sent % 144 == 143);
            end
        end
    end

    always @(posedge clk) if (!rst) begin
        if (clip_pulse !== exp_clip) fail("clip_pulse");
        exp_clip <= s_valid && s_ready && (clips(in_i[sent]) || clips(in_q[sent]));
        taken <= s_valid && s_ready;
        if (s_valid && s_ready) sent = sent + 1;
        if (m_valid && m_ready) begin
            if ($signed(m_data[15:0])  !== sat(rnd(in_i[got]))) fail("I value");
            if ($signed(m_data[31:16]) !== sat(rnd(in_q[got]))) fail("Q value");
            if (got < EDGES && $signed(m_data[15:0]) !== hand_out[got])    fail("hand-worked value");
            if (got < EDGES && clips(in_i[got]) !== (hand_clip[got] != 0)) fail("hand-worked clip");
            if (m_sof !== (got % 144 == 0) || m_eof !== (got % 144 == 143)) fail("sof/eof");
            got = got + 1;
        end
        if (stalled && held !== {m_valid, m_sof, m_eof, m_data}) fail("output changed while stalled");
        stalled <= m_valid && !m_ready;
        held    <= {m_valid, m_sof, m_eof, m_data};
    end

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        wait (got == COUNT);
        repeat (3) @(negedge clk);
        if (m_valid) fail("extra output");
        $display("PASS tb_iq_quant (%0d edge cases, %0d words)", EDGES, COUNT);
        $finish;
    end
endmodule
