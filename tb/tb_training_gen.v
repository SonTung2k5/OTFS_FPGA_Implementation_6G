// Self-checking testbench for training_gen. Run:
//   iverilog -g2001 -o /tmp/tr tb/tb_training_gen.v rtl/tx/training_gen.v && vvp -N /tmp/tr
`timescale 1ns/1ps
module tb_training_gen;
    reg         clk = 0, rst = 1, start = 0, m_ready = 0;
    wire        busy, done, m_valid, m_sof, m_eof;
    wire [31:0] m_data;

    training_gen dut (.clk(clk), .rst(rst), .start(start), .busy(busy), .done(done), .m_valid(m_valid),
        .m_ready(m_ready), .m_data(m_data), .m_sof(m_sof), .m_eof(m_eof));

    always #10 clk = ~clk;

    integer n = 0, pulses = 0, dones = 0, stalls = 0, run;
    reg        held;
    reg [33:0] last;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (sample %0d, data %h)", why, n, m_data); $stop; end
    endtask

    always @(posedge clk) if (!rst) begin
        if (done) dones = dones + 1;
        if (held && (!m_valid || {m_sof, m_eof, m_data} !== last)) fail("changed while stalled");
        if (m_valid && m_ready) begin
            if (m_data !== ((n % 256 == 0) ? 32'h0000_2000 : 32'h0)) fail("sample");      // I = 0.5, Q = 0
            if (m_sof !== (n == 0) || m_eof !== (n == 4095)) fail("sof/eof");
            if (m_data != 0) pulses = pulses + 1;
            n = n + 1;
        end
        held = m_valid && !m_ready;
        if (held) stalls = stalls + 1;
        last = {m_sof, m_eof, m_data};
    end

    initial begin
        held = 0;
        repeat (3) @(negedge clk);
        rst = 0;
        if (busy || m_valid || done) fail("not idle after reset");
        for (run = 0; run < 2; run = run + 1) begin              // run 1 stalls at random
            n = 0; pulses = 0; dones = 0;
            @(negedge clk); start = 1; m_ready = (run == 0);
            @(negedge clk); start = 0;
            if (!busy) fail("not busy after start");
            while (!done) begin
                @(negedge clk);
                m_ready = (run == 0) || ($random & 1);
            end
            if (!busy) fail("busy low during done");
            @(negedge clk); @(negedge clk);
            if (busy || done || m_valid) fail("not idle after done");
            if (n != 4096 || pulses != 16 || dones != 1) fail("sample, pulse or done count");
        end
        if (stalls < 1000) fail("stall test too weak");
        @(negedge clk); start = 1; m_ready = 1; n = 0;           // reset in the middle, then a fresh start
        @(negedge clk); start = 0;
        repeat (300) @(negedge clk);
        rst = 1; @(negedge clk); rst = 0;
        if (busy || m_valid) fail("reset did not stop it");
        n = 0;
        @(negedge clk); start = 1;
        @(negedge clk); start = 0;
        wait (done);
        if (n != 4096) fail("restart after reset");
        $display("PASS tb_training_gen (4096 samples, 16 pulses, %0d stalls)", stalls);
        $finish;
    end

    initial begin #2000000; fail("timeout"); end
endmodule
