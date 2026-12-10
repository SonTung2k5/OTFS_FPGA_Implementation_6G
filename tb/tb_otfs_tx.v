// otfs_tx or otfs_rx + grid_ram + fft_row_core, checked against a real-number (I)DFT per row. Run:
//   iverilog -g2001 -o /tmp/tx tb/tb_otfs_tx.v rtl/tx/otfs_tx.v rtl/common/fft_row_core.v rtl/common/frame_ram.v && vvp -N /tmp/tx
// For otfs_rx: add -Ptb_otfs_tx.RX=1 and the file rtl/rx/otfs_rx.v
`timescale 1ns/1ps
module tb_otfs_tx;
    parameter  RX = 0;
    localparam M = 16, N = 8, MN = M * N, TOL = 32;

    reg clk = 0, rst = 1, start = 0, go_in = 0, go_out = 0;
    always #10 clk = ~clk;
    // random stalls in both directions between otfs_tx and the FFT core
    always @(negedge clk) begin
        go_in  = ($random % 3) != 0;
        go_out = ($random % 3) != 0;
    end

    wire        busy, done, g_we, inverse, tx_valid, tx_sof, tx_eof, tx_sready;
    wire        core_sready, core_valid, core_sof, core_eof, sat;
    wire [6:0]  g_addr;
    wire [47:0] g_wdata, g_rdata, tx_data, core_data, unused_b;

    frame_ram #(.DEPTH(MN), .WIDTH(48)) grid (.clk(clk), .a_we(g_we), .a_addr(g_addr),
        .a_wdata(g_wdata), .a_rdata(g_rdata), .b_addr(7'd0), .b_rdata(unused_b));

    generate if (RX) begin : g
        otfs_rx #(.M(M), .N(N)) dut (.clk(clk), .rst(rst), .start(start), .busy(busy), .done(done),
                .g_we(g_we), .g_addr(g_addr), .g_wdata(g_wdata), .g_rdata(g_rdata), .inverse(inverse),
                .m_valid(tx_valid), .m_ready(core_sready & go_in), .m_data(tx_data), .m_sof(tx_sof),
                .m_eof(tx_eof), .s_valid(core_valid & go_out), .s_ready(tx_sready), .s_data(core_data));
    end else begin : g
        otfs_tx #(.M(M), .N(N)) dut (.clk(clk), .rst(rst), .start(start), .busy(busy), .done(done),
                .g_we(g_we), .g_addr(g_addr), .g_wdata(g_wdata), .g_rdata(g_rdata), .inverse(inverse),
                .m_valid(tx_valid), .m_ready(core_sready & go_in), .m_data(tx_data), .m_sof(tx_sof),
                .m_eof(tx_eof), .s_valid(core_valid & go_out), .s_ready(tx_sready), .s_data(core_data));
    end endgenerate

    fft_row_core #(.N(N)) fft (.clk(clk), .rst(rst), .inverse(inverse),
        .s_valid(tx_valid & go_in), .s_ready(core_sready), .s_data(tx_data), .s_sof(tx_sof),
        .s_eof(tx_eof), .m_valid(core_valid), .m_ready(tx_sready & go_out), .m_data(core_data),
        .m_sof(core_sof), .m_eof(core_eof), .sat_pulse(sat));

    integer xr [0:MN-1];
    integer xi [0:MN-1];
    integer frame, i, cycles;

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (frame %0d, address %0d)", why, frame, i); $stop; end
    endtask

    always @(posedge clk) if (sat) fail("FFT saturated");

    task load_grid;
        begin
            for (i = 0; i < MN; i = i + 1) begin
                if (RX) begin                                  // received samples: any value
                    xr[i] = $random % 262144;
                    xi[i] = $random % 262144;
                end else begin                                 // QPSK points
                    xr[i] = ($random & 1) ? -131072 : 131072;
                    xi[i] = ($random & 1) ? -131072 : 131072;
                end
                grid.mem[i] = {xi[i][23:0], xr[i][23:0]};
            end
        end
    endtask

    task pulse_start;
        begin
            @(negedge clk); start = 1;
            @(negedge clk); start = 0;
        end
    endtask

    task check_grid;
        integer m, n, k, got_r, got_i;
        real    er, ei, a;
        begin
            for (m = 0; m < M; m = m + 1)
                for (n = 0; n < N; n = n + 1) begin
                    er = 0;
                    ei = 0;
                    for (k = 0; k < N; k = k + 1) begin
                        a  = (RX ? -2.0 : 2.0) * 3.14159265358979323846 * n * k / N;
                        er = er + xr[m*N+k] * $cos(a) - xi[m*N+k] * $sin(a);
                        ei = ei + xr[m*N+k] * $sin(a) + xi[m*N+k] * $cos(a);
                    end
                    er = er / $sqrt(1.0 * N);
                    ei = ei / $sqrt(1.0 * N);
                    i = m*N + n;
                    got_r = $signed(grid.mem[i][23:0]);
                    got_i = $signed(grid.mem[i][47:24]);
                    if (got_r - er > TOL || er - got_r > TOL || got_i - ei > TOL || ei - got_i > TOL)
                        fail("wrong value in grid");
                end
        end
    endtask

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        for (frame = 0; frame < 4; frame = frame + 1) begin
            if (frame == 2) begin                              // reset in the middle of a frame
                load_grid;
                pulse_start;
                repeat (300) @(negedge clk);
                rst = 1;
                @(negedge clk); rst = 0;
                if (busy) fail("reset did not stop it");
            end
            load_grid;
            pulse_start;
            cycles = 0;
            while (!done) begin
                @(negedge clk);
                cycles = cycles + 1;
                if (cycles > 20000) fail("timeout");
            end
            if (!busy) fail("busy low during done");
            @(negedge clk);
            if (busy || done) fail("busy/done not cleared");
            check_grid;
        end
        $display("PASS tb_otfs_tx RX=%0d (last frame took %0d cycles with stalls)", RX, cycles);
        $finish;
    end
endmodule
