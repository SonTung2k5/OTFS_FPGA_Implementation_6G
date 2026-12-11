// Self-checking testbench for cp_remove with real rx_ram and grid_ram instances. Run:
//   iverilog -g2001 -o /tmp/cpr tb/tb_cp_remove.v rtl/rx/cp_remove.v rtl/common/frame_ram.v && vvp -N /tmp/cpr
// P2: add -Ptb_cp_remove.M=128 -Ptb_cp_remove.N=32 -Ptb_cp_remove.LCP=16
`timescale 1ns/1ps
module tb_cp_remove;
    parameter M = 16, N = 8, LCP = 2;
    localparam MN = M * N, LDATA = N * (M + LCP), LRX = LDATA + 32;
    localparam AW = $clog2(LRX), GW = $clog2(MN);

    reg         clk = 0, rst = 1, start = 0;
    reg  [15:0] data_start = 0;
    always #10 clk = ~clk;

    wire          busy, done, g_we;
    wire [AW-1:0] r_raddr;
    wire [GW-1:0] g_waddr;
    wire [31:0]   r_rdata, unused_rx;
    wire [47:0]   g_wdata, unused_a, unused_b;

    frame_ram #(.DEPTH(LRX), .WIDTH(32)) rx (.clk(clk), .a_we(1'b0), .a_addr({AW{1'b0}}),
        .a_wdata(32'd0), .a_rdata(unused_rx), .b_addr(r_raddr), .b_rdata(r_rdata));

    frame_ram #(.DEPTH(MN), .WIDTH(48)) grid (.clk(clk), .a_we(g_we), .a_addr(g_waddr),
        .a_wdata(g_wdata), .a_rdata(unused_a), .b_addr({GW{1'b0}}), .b_rdata(unused_b));

    cp_remove #(.M(M), .N(N), .LCP(LCP)) dut (.clk(clk), .rst(rst), .start(start), .busy(busy),
        .done(done), .data_start(data_start), .r_raddr(r_raddr), .r_rdata(r_rdata),
        .g_we(g_we), .g_waddr(g_waddr), .g_wdata(g_wdata));

    integer writes = 0, i, m, n, want_i, want_q;
    reg [31:0] s;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (data_start %0d, row %0d, col %0d)", why, data_start, m, n); $stop; end
    endtask

    always @(posedge clk) if (g_we) writes = writes + 1;

    task pulse_start(input [15:0] ds);
        begin
            @(negedge clk); data_start = ds; start = 1; writes = 0;
            @(negedge clk); start = 0; data_start = 16'hFFFF;     // must be latched at start
        end
    endtask

    task frame(input [15:0] ds);
        begin
            for (i = 0; i < MN; i = i + 1) grid.mem[i] = 48'bx;
            pulse_start(ds);
            wait (done);
            @(negedge clk);
            if (!busy) fail("busy low during done");
            @(negedge clk);
            if (busy || done) fail("busy/done not cleared");
            if (writes != MN) fail("number of grid writes");
            for (n = 0; n < N; n = n + 1)
                for (m = 0; m < M; m = m + 1) begin
                    s = rx.mem[ds + n*(M+LCP) + LCP + m];
                    want_i = $signed(s[15:0]) * 16;               // iq16 -> iq24
                    want_q = $signed(s[31:16]) * 16;
                    if (grid.mem[m*N+n] !== {want_q[23:0], want_i[23:0]}) fail("grid value");
                end
        end
    endtask

    initial begin
        for (i = 0; i < LRX; i = i + 1) rx.mem[i] = $random;
        rx.mem[LCP] = 32'h8000_7FFF;                              // most negative / positive
        repeat (3) @(negedge clk);
        rst = 0;
        frame(0);
        frame(5);
        frame(16);                                                // largest allowed offset
        pulse_start(3);                                           // reset in the middle
        repeat (50) @(negedge clk);
        rst = 1;
        @(negedge clk); rst = 0;
        if (busy || g_we) fail("reset did not stop it");
        frame(0);
        $display("PASS tb_cp_remove M=%0d N=%0d LCP=%0d", M, N, LCP);
        $finish;
    end

    initial begin #5000000; fail("timeout"); end
endmodule
