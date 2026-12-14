// Run: iverilog -g2001 -I tb -o build/tb_byte_fifo.vvp tb/tb_byte_fifo.v rtl/transport/byte_fifo.v && vvp -N build/tb_byte_fifo.vvp
`timescale 1ns/1ps
module tb_byte_fifo;
    reg clk, rst;
    reg s_valid, m_ready;
    reg [7:0] s_data;
    wire s_ready, m_valid, overflow;
    wire [7:0] m_data;
    wire [10:0] level;
    always #10 clk = ~clk;

    byte_fifo #(.DEPTH(1024)) dut (.clk(clk), .rst(rst), .s_valid(s_valid), .s_ready(s_ready),
        .s_data(s_data), .m_valid(m_valid), .m_ready(m_ready), .m_data(m_data),
        .overflow(overflow), .level(level));

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    // reference queue (indices monotonic)
    reg [7:0] q [0:65535];
    integer qw, qr, n_ovf, i, seed;
    reg [7:0] hold_d; reg hold;

    // scoreboard: sample on posedge before DUT updates
    always @(posedge clk) begin
        if (rst) begin hold <= 0; qr = qw; end // reset flushes the model
        else begin
            if (level !== (qw - qr)) fail("level != model count");
            if (s_ready !== ((qw - qr) != 1024)) fail("s_ready != model");
            if (overflow) n_ovf = n_ovf + 1;
            if (hold && (!m_valid || m_data !== hold_d)) fail("m_data/m_valid not stable under stall");
            hold <= m_valid && !m_ready; hold_d <= m_data;
            if (m_valid && m_ready) begin
                if (qr >= qw) fail("read from empty model");
                if (m_data !== q[qr]) fail("data mismatch");
                qr = qr + 1;
            end
            if (s_valid && s_ready) begin q[qw] = s_data; qw = qw + 1; end
        end
    end

    task put(input [7:0] d);
        begin s_valid = 1; s_data = d; @(posedge clk); #1; s_valid = 0; end
    endtask

    task drain;
        begin m_ready = 1; repeat (4000) @(posedge clk); #1; m_ready = 0;
            if (qr != qw) fail("drain incomplete"); end
    endtask

    initial begin
        clk = 0; rst = 1; s_valid = 0; m_ready = 0; s_data = 0; qw = 0; qr = 0; n_ovf = 0;
        hold = 0; hold_d = 0; seed = 7;
        repeat (3) @(posedge clk); #1 rst = 0;

        // fwft
        put(8'hA5); @(posedge clk); #1;
        if (!m_valid || m_data !== 8'hA5 || level !== 1) fail("fwft");
        drain;

        // fill_full
        for (i = 0; i < 1024; i = i + 1) put(i[7:0] ^ (i >> 8));
        if (level !== 1024 || s_ready !== 0) fail("fill_full");
        // overflow
        n_ovf = 0;
        for (i = 0; i < 3; i = i + 1) put(8'hEE);
        @(posedge clk); #1;
        if (n_ovf !== 3) fail("overflow pulses");
        if (level !== 1024) fail("level after overflow");
        drain;
        if (level !== 0 || m_valid) fail("not empty after drain");

        // random_stall
        for (i = 0; i < 5000; i = i + 1) begin
            s_valid = ($random(seed) & 3) != 0; s_data = $random(seed);
            m_ready = ($random(seed) & 3) == 0;
            @(posedge clk); #1;
        end
        s_valid = 0; drain;

        // random_bypass: mostly-ready reads, sparse writes -> empty/bypass path
        for (i = 0; i < 5000; i = i + 1) begin
            s_valid = ({$random(seed)} % 10) < 3; s_data = $random(seed);
            m_ready = ({$random(seed)} % 10) < 9;
            @(posedge clk); #1;
        end
        s_valid = 0; drain;

        // reset_clears
        for (i = 0; i < 10; i = i + 1) put(i[7:0]);
        rst = 1; @(posedge clk); #1; rst = 0; @(posedge clk); #1;
        if (level !== 0 || m_valid !== 0 || overflow !== 0) fail("reset_clears");

        $display("PASS tb_byte_fifo");
        $finish;
    end
endmodule
