// End-to-end test of otfs_core (P0). TX: seed -> 144 iq16 samples, checked against a reference
// computed here with real numbers (bit-exact check comes with model/fixed.py).
// RX: the TX samples are copied into rx_ram (ideal channel) and the bit errors counted. Run:
//   iverilog -g2001 -o /tmp/core tb/tb_otfs_core.v rtl/common/*.v rtl/tx/*.v rtl/rx/*.v && vvp -N /tmp/core
`timescale 1ns/1ps
module tb_otfs_core;
    localparam M = 16, N = 8, LCP = 2, MN = M * N, LDATA = N * (M + LCP);
    localparam TOL = 3;                                   // LSB of iq16

    reg         clk = 0, rst = 1, core_abort = 0, tx_start = 0;
    reg  [31:0] tx_seed = 0;
    reg  [7:0]  txr_addr = 0;
    wire        tx_busy, tx_done;
    wire [15:0] tx_len;
    wire [31:0] txr_rdata, tx_cycles, clip_tx;

    reg         rxw_we = 0, rx_start = 0, inject_err = 0;
    reg  [7:0]  rxw_addr = 0;
    reg  [31:0] rxw_wdata = 0;
    reg  [1:0]  rx_mode = 0;
    reg  [15:0] rx_timing = 0;
    wire        rx_busy, rx_done;
    wire [31:0] bits_checked, bit_errors, rx_cycles, clip_rx, flags;
    wire [15:0] sync_offset;

    otfs_core #(.M(M), .N(N), .LCP(LCP)) dut (.clk(clk), .rst(rst), .core_abort(core_abort),
        .tx_start(tx_start), .tx_seed(tx_seed), .tx_train(1'b0), .tx_busy(tx_busy),
        .tx_done(tx_done), .tx_len(tx_len), .txr_addr(txr_addr), .txr_rdata(txr_rdata),
        .tx_cycles(tx_cycles), .clip_tx(clip_tx),
        .rxw_we(rxw_we), .rxw_addr(rxw_addr), .rxw_wdata(rxw_wdata), .rx_start(rx_start),
        .rx_mode(rx_mode), .rx_timing(rx_timing), .rx_train(1'b0), .rx_max_iters(8'd0),
        .rx_lambda_q16(32'd0), .rx_busy(rx_busy), .rx_done(rx_done), .csi_we(1'b0),
        .csi_idx(2'd0), .csi_wdata(80'd0), .csi_count(3'd0), .tap_raddr(2'd0), .tap_rdata(),
        .tap_count(), .bits_checked(bits_checked), .bit_errors(bit_errors), .rx_cycles(rx_cycles),
        .clip_rx(clip_rx), .flags(flags), .cg_iters(), .sync_offset(sync_offset),
        .inject_err(inject_err));

    always #10 clk = ~clk;

    integer busy_count = 0, total, t;
    always @(posedge clk) if (tx_busy) busy_count = busy_count + 1;

    reg [1:0]  pair [0:MN-1];
    reg [31:0] air [0:LDATA-1];           // TX samples on their way to RX
    integer    rx_total;

    task fail(input [8*48-1:0] why);
        begin $display("FAIL: %0s (seed %h, index %0d)", why, tx_seed, t); $stop; end
    endtask

    task make_bits(input [31:0] seed);
        reg [31:0] s;
        integer i, b;
        begin
            s = seed;
            for (i = 0; i < MN; i = i + 1)
                for (b = 0; b < 2; b = b + 1) begin
                    pair[i][b] = s[0];
                    s = (s >> 1) ^ (s[0] ? 32'h80200003 : 32'h0);
                end
        end
    endtask

    task check_samples;
        integer n, j, m, k, got_r, got_i;
        real    er, ei, a, xr, xi;
        begin
            for (t = 0; t < LDATA; t = t + 1) begin
                n = t / (M + LCP);
                j = t % (M + LCP);
                if (j < LCP) m = M - LCP + j;
                else         m = j - LCP;
                er = 0;
                ei = 0;
                for (k = 0; k < N; k = k + 1) begin       // unitary IDFT of row m, sample n
                    xr = pair[m*N+k][0] ? -8192.0 : 8192.0;
                    xi = pair[m*N+k][1] ? -8192.0 : 8192.0;
                    a  = 2.0 * 3.14159265358979323846 * n * k / N;
                    er = er + xr * $cos(a) - xi * $sin(a);
                    ei = ei + xr * $sin(a) + xi * $cos(a);
                end
                er = er / $sqrt(1.0 * N);
                ei = ei / $sqrt(1.0 * N);
                @(negedge clk); txr_addr = t;
                @(posedge clk); #1;
                got_r = $signed(txr_rdata[15:0]);
                got_i = $signed(txr_rdata[31:16]);
                if (^txr_rdata === 1'bx) fail("sample is undefined");
                if (got_r - er > TOL || er - got_r > TOL || got_i - ei > TOL || ei - got_i > TOL) begin
                    $display("got (%0d,%0d) want (%0.1f,%0.1f)", got_r, got_i, er, ei);
                    fail("wrong TX sample");
                end
            end
        end
    endtask

    task pulse_start(input [31:0] seed);
        begin
            @(negedge clk); tx_seed = seed; tx_start = 1; busy_count = 0;
            @(negedge clk); tx_start = 0;
        end
    endtask

    task frame(input [31:0] seed);
        begin
            make_bits(seed);
            pulse_start(seed);
            wait (tx_done);
            @(negedge clk);
            if (!tx_busy) fail("busy low during done");
            @(negedge clk);
            if (tx_busy || tx_done)          fail("busy/done not cleared");
            if (tx_len !== LDATA)            fail("tx_len");
            if (clip_tx !== 0)               fail("clipping");
            if (tx_cycles !== busy_count)    fail("tx_cycles");
            for (t = 0; t < MN; t = t + 1)
                if (dut.ref_bit_ram.mem[t] !== pair[t]) fail("ref_bit_ram");
            check_samples;
        end
    endtask

    task abort_after(input integer cycles);
        begin
            pulse_start(32'hCAFEF00D);
            repeat (cycles) @(negedge clk);
            if (!tx_busy) fail("abort test: frame already over");
            core_abort = 1;
            @(negedge clk); core_abort = 0;
            repeat (3) @(negedge clk);
            if (tx_busy || tx_done) fail("abort did not stop the core");
        end
    endtask

    // copy tx_ram into rx_ram, delayed by `delay` samples; negate = invert the whole signal
    task channel(input integer delay, input negate);
        integer a;
        begin
            for (a = 0; a < LDATA; a = a + 1) begin
                @(negedge clk); txr_addr = a;
                @(posedge clk); #1;
                air[a] = txr_rdata;
                if (negate) air[a] = {16'd0 - txr_rdata[31:16], 16'd0 - txr_rdata[15:0]};
            end
            for (a = 0; a < LDATA + 32; a = a + 1) begin
                @(negedge clk);
                rxw_we    = 1;
                rxw_addr  = a;
                rxw_wdata = (a >= delay && a < delay + LDATA) ? air[a - delay] : 32'd0;
            end
            @(negedge clk); rxw_we = 0;
        end
    endtask

    task receive(input [1:0] mode, input [15:0] timing);
        begin
            @(negedge clk); rx_mode = mode; rx_timing = timing; rx_start = 1;
            @(negedge clk); rx_start = 0;
            while (!rx_done) @(negedge clk);
            @(negedge clk);
            if (rx_busy || rx_done) fail("rx busy/done not cleared");
        end
    endtask

    task loopback(input [31:0] seed, input integer delay, input negate, input inject,
                  input integer errs);
        begin
            frame(seed);
            channel(delay, negate);
            inject_err = inject;
            receive(0, delay);
            inject_err = 0;
            if (bits_checked !== 256 || bit_errors !== errs) begin
                $display("got (%0d, %0d) want (256, %0d)", bits_checked, bit_errors, errs);
                fail("loopback bit count");
            end
            if (flags !== 0 || sync_offset !== delay || clip_rx !== 0 || rx_cycles == 0)
                fail("loopback status");
            rx_total = rx_cycles;
        end
    endtask

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        loopback(32'h12345678, 0, 0, 0, 0);       // identity: 256 bits, 0 errors
        loopback(32'h12345678, 0, 0, 1, 1);       // injected error is counted
        loopback(32'h00000001, 5, 0, 0, 0);       // delayed by 5 samples
        loopback(32'hDEADBEEF, 16, 0, 0, 0);      // largest delay
        loopback(32'h12345678, 0, 1, 0, 256);     // inverted signal: every bit wrong

        frame(32'h12345678);                      // modes not built yet must not report bits
        receive(1, 0);
        if (flags !== 32'd2 || bits_checked !== 0) fail("mode 1 should raise CSI_FAIL");
        receive(0, 16'hFFFF);
        if (flags !== 32'd1 || sync_offset !== 16'hFFFF || bits_checked !== 0)
            fail("self-sync should raise SYNC_FAIL");

        frame(32'h12345678);                      // abort during RX
        channel(0, 0);
        @(negedge clk); rx_mode = 0; rx_timing = 0; rx_start = 1;
        @(negedge clk); rx_start = 0;
        repeat (rx_total / 2) @(negedge clk);
        core_abort = 1;
        @(negedge clk); core_abort = 0;
        repeat (3) @(negedge clk);
        if (rx_busy || rx_done) fail("abort did not stop RX");
        loopback(32'h12345678, 0, 0, 0, 0);

        frame(32'h12345678);
        total = tx_cycles;
        frame(32'h00000001);
        abort_after(50);                       // while filling the grid
        frame(32'h12345678);
        abort_after(total / 2);                // during the IFFT
        frame(32'hDEADBEEF);
        abort_after(total - 60);               // while writing tx_ram
        frame(32'h12345678);
        loopback(32'h12345678, 0, 0, 0, 0);
        $display("PASS tb_otfs_core: TX %0d cycles, RX %0d cycles, loopback 256 bits 0 errors",
                 total, rx_total);
        $finish;
    end

    initial begin #20000000; fail("timeout"); end
endmodule
