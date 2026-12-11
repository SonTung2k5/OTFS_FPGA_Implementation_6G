// Self-checking testbench for qpsk_demapper with a real grid_ram. Run:
//   iverilog -g2001 -o /tmp/dm tb/tb_qpsk_demapper.v rtl/rx/qpsk_demapper.v rtl/common/frame_ram.v && vvp -N /tmp/dm
`timescale 1ns/1ps
module tb_qpsk_demapper;
    localparam MN = 128;

    reg clk = 0, rst = 1, start = 0, m_ready = 0;
    always #10 clk = ~clk;
    always @(negedge clk) m_ready = ($random & 3) != 0;     // random stalls

    wire        busy, done, m_valid, m_sof, m_eof;
    wire [1:0]  m_data;
    wire [6:0]  g_raddr, m_index;
    wire [47:0] g_rdata, unused_a;

    frame_ram #(.DEPTH(MN), .WIDTH(48)) grid (.clk(clk), .a_we(1'b0), .a_addr(7'd0),
        .a_wdata(48'd0), .a_rdata(unused_a), .b_addr(g_raddr), .b_rdata(g_rdata));

    qpsk_demapper #(.MN(MN)) dut (.clk(clk), .rst(rst), .start(start), .busy(busy), .done(done),
        .g_raddr(g_raddr), .g_rdata(g_rdata), .m_valid(m_valid), .m_ready(m_ready),
        .m_data(m_data), .m_index(m_index), .m_sof(m_sof), .m_eof(m_eof));

    integer vi [0:MN-1];
    integer vq [0:MN-1];
    integer cnt = 0, i, frame;
    reg        stalled = 0;
    reg [11:0] held;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (frame %0d, symbol %0d)", why, frame, cnt); $stop; end
    endtask

    always @(posedge clk) if (!rst) begin
        if (stalled && held !== {m_valid, m_sof, m_eof, m_data, m_index}) fail("output changed while stalled");
        stalled <= m_valid && !m_ready;
        held    <= {m_valid, m_sof, m_eof, m_data, m_index};
        if (m_valid && m_ready) begin
            if (m_data[0] !== (vi[cnt] < 0))      fail("bI");
            if (m_data[1] !== (vq[cnt] < 0))      fail("bQ");
            if (m_index !== cnt)                  fail("index");
            if (m_sof !== (cnt == 0))             fail("sof");
            if (m_eof !== (cnt == MN - 1))        fail("eof");
            cnt = cnt + 1;
        end
        if (done && (cnt != MN || !busy))         fail("done at the wrong time");
    end else
        stalled <= 0;

    // small values, so zero and +-1 appear alongside ordinary noisy points
    function integer pick(input integer dummy);
        case ($random & 7)
            0: pick = 0;
            1: pick = 1;
            2: pick = -1;
            3: pick = 8388607;
            4: pick = -8388608;
            default: pick = $random % 262144;
        endcase
    endfunction

    task load_grid;
        begin
            for (i = 0; i < MN; i = i + 1) begin
                vi[i] = pick(0);
                vq[i] = pick(0);
                grid.mem[i] = {vq[i][23:0], vi[i][23:0]};
            end
        end
    endtask

    task pulse_start;
        begin
            @(negedge clk); cnt = 0; start = 1;
            @(negedge clk); start = 0;
        end
    endtask

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        for (frame = 0; frame < 20; frame = frame + 1) begin
            if (frame == 10) begin                           // reset in the middle of a frame
                load_grid;
                pulse_start;
                wait (cnt == 30);
                @(negedge clk); rst = 1;
                @(negedge clk); rst = 0;
                if (busy || m_valid) fail("reset did not stop it");
            end
            load_grid;
            pulse_start;
            wait (done);
            @(negedge clk);
            @(negedge clk);
            if (busy || done) fail("busy/done not cleared");
        end
        $display("PASS tb_qpsk_demapper (20 frames of %0d symbols)", MN);
        $finish;
    end

    initial begin #5000000; fail("timeout"); end
endmodule
