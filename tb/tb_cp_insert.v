// Self-checking testbench for cp_insert: each grid slot holds its own address. Run:
//   iverilog -g2001 -o /tmp/cp tb/tb_cp_insert.v rtl/tx/cp_insert.v rtl/common/frame_ram.v && vvp -N /tmp/cp
// P2: add -Ptb_cp_insert.M=128 -Ptb_cp_insert.N=32 -Ptb_cp_insert.LCP=16
`timescale 1ns/1ps
module tb_cp_insert;
    parameter M = 16, N = 8, LCP = 2;
    localparam MN = M * N, LDATA = N * (M + LCP);

    reg clk = 0, rst = 1, start = 0, m_ready = 0;
    always #10 clk = ~clk;
    always @(negedge clk) m_ready = ($random & 3) != 0;     // random stalls

    wire                  busy, done, m_valid, m_sof, m_eof;
    wire [$clog2(MN)-1:0] g_raddr;
    wire [47:0]           g_rdata, m_data, unused_a;

    frame_ram #(.DEPTH(MN), .WIDTH(48)) grid (.clk(clk), .a_we(1'b0), .a_addr({$clog2(MN){1'b0}}),
        .a_wdata(48'd0), .a_rdata(unused_a), .b_addr(g_raddr), .b_rdata(g_rdata));

    cp_insert #(.M(M), .N(N), .LCP(LCP)) dut (.clk(clk), .rst(rst), .start(start), .busy(busy),
        .done(done), .g_raddr(g_raddr), .g_rdata(g_rdata), .m_valid(m_valid), .m_ready(m_ready),
        .m_data(m_data), .m_sof(m_sof), .m_eof(m_eof));

    integer cnt = 0, i;
    reg        stalled = 0;
    reg [50:0] held;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (word %0d)", why, cnt); $stop; end
    endtask

    // expected grid address of output word t
    function integer want(input integer t);
        integer n, j, m;
        begin
            n = t / (M + LCP);
            j = t % (M + LCP);
            if (j < LCP) m = M - LCP + j;
            else         m = j - LCP;
            want = m * N + n;
        end
    endfunction

    always @(posedge clk) if (!rst) begin
        if (stalled && held !== {m_valid, m_sof, m_eof, m_data}) fail("output changed while stalled");
        stalled <= m_valid && !m_ready;
        held    <= {m_valid, m_sof, m_eof, m_data};
        if (m_valid && m_ready) begin
            if (m_data !== want(cnt))          fail("wrong sample");
            if (m_sof !== (cnt == 0))          fail("sof");
            if (m_eof !== (cnt == LDATA - 1))  fail("eof");
            cnt = cnt + 1;
        end
        if (done && (cnt != LDATA || !busy))   fail("done at the wrong time");
    end else
        stalled <= 0;

    task pulse_start;
        begin
            @(negedge clk); cnt = 0; start = 1;
            @(negedge clk); start = 0;
        end
    endtask

    task full_frame;
        begin
            pulse_start;
            wait (done);
            @(negedge clk);
            @(negedge clk);
            if (busy || done) fail("busy/done not cleared");
        end
    endtask

    initial begin
        for (i = 0; i < MN; i = i + 1) grid.mem[i] = i;
        repeat (3) @(negedge clk);
        rst = 0;
        full_frame;
        full_frame;
        pulse_start;                                         // reset in the middle of a frame
        wait (cnt == 30);
        @(negedge clk); rst = 1;
        @(negedge clk); rst = 0;
        if (busy || m_valid) fail("reset did not stop it");
        full_frame;
        $display("PASS tb_cp_insert M=%0d N=%0d LCP=%0d (%0d samples)", M, N, LCP, LDATA);
        $finish;
    end

    initial begin #5000000; fail("timeout"); end
endmodule
