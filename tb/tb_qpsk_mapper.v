// Self-checking testbench for qpsk_mapper. Run:
//   iverilog -g2001 -o /tmp/qm tb/tb_qpsk_mapper.v rtl/tx/qpsk_mapper.v && vvp -N /tmp/qm
`timescale 1ns/1ps
module tb_qpsk_mapper;
    localparam MN = 128, COUNT = 2000;

    reg         clk = 0, rst = 1, s_valid = 0, m_ready = 0;
    reg  [1:0]  s_data = 0;
    reg  [6:0]  s_index = 0;
    wire        s_ready, m_valid;
    wire [47:0] m_data;
    wire [6:0]  m_index;

    qpsk_mapper #(.MN(MN)) dut (.clk(clk), .rst(rst), .s_valid(s_valid), .s_ready(s_ready),
        .s_data(s_data), .s_index(s_index), .m_valid(m_valid), .m_ready(m_ready),
        .m_data(m_data), .m_index(m_index));

    always #10 clk = ~clk;
    initial begin #2000000; fail("timeout"); end

    integer    sent = 0, got = 0, i;
    reg [1:0]  queue [0:COUNT-1];
    reg        taken = 0, stalled = 0;
    reg [55:0] held;
    initial for (i = 0; i < COUNT; i = i + 1) queue[i] = $random;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (sent=%0d got=%0d)", why, sent, got); $stop; end
    endtask

    // Inputs change on negedge with random gaps; checks sample just before posedge.
    always @(negedge clk) if (!rst) begin
        m_ready = ($random & 3) != 0;
        if (!s_valid || taken) begin                       // previous word was consumed
            s_valid = (sent < COUNT) && (($random & 3) != 0);
            if (s_valid) begin s_data = queue[sent]; s_index = sent % MN; end
        end
    end

    always @(posedge clk) if (!rst) begin
        taken <= s_valid && s_ready;
        if (s_valid && s_ready) sent = sent + 1;
        if (m_valid && m_ready) begin
            if (m_data[23:0]  !== (queue[got][0] ? 24'hFE0000 : 24'h020000)) fail("I value");
            if (m_data[47:24] !== (queue[got][1] ? 24'hFE0000 : 24'h020000)) fail("Q value");
            if (m_index !== got % MN) fail("index");
            got = got + 1;
        end
        if (stalled && held !== {m_valid, m_data, m_index}) fail("output changed while stalled");
        stalled <= m_valid && !m_ready;
        held    <= {m_valid, m_data, m_index};
    end

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        wait (got == COUNT);
        repeat (3) @(negedge clk);
        if (m_valid) fail("extra output");
        $display("PASS tb_qpsk_mapper (%0d words, random stalls)", COUNT);
        $finish;
    end
endmodule
