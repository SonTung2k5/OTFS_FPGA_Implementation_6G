// End-to-end test of otfs_core (P0). TX: seed -> 144 iq16 samples, checked against a reference
// computed here with real numbers (bit-exact check comes with model/fixed.py).
// RX: the TX samples are copied into rx_ram (ideal channel) and the bit errors counted. Run:
//   iverilog -g2001 -o /tmp/core tb/tb_otfs_core.v rtl/common/*.v rtl/tx/*.v rtl/rx/*.v && vvp -N /tmp/core
`timescale 1ns/1ps
module tb_otfs_core;
    parameter  M = 16, N = 8, LCP = 2;                  // P2: -Ptb_otfs_core.M=128 ...N=32 ...LCP=16
    parameter  TRAIN_EN = 1;                            // 0 = the build without training
    localparam MN = M * N, LDATA = N * (M + LCP), BITS = 2 * MN;
    localparam LTX = TRAIN_EN * 4096 + LDATA;
    localparam AW = $clog2(LTX), RAW = $clog2(LTX + 32);
    localparam TOL = 3;                                   // LSB of iq16

    reg         clk = 0, rst = 1, core_abort = 0, tx_start = 0;
    reg  [31:0] tx_seed = 0;
    reg         train = 0;                        // tx_train and rx_train of the running frame
    reg         tx_train = 0, rx_train = 0;       // only true to `train` during the start pulse
    integer     base = 0;                         // where the data burst starts: 4096 with training
    reg  [AW-1:0]  txr_addr = 0;
    wire        tx_busy, tx_done;
    wire [15:0] tx_len;
    wire [31:0] txr_rdata, tx_cycles, clip_tx;

    reg         rxw_we = 0, rx_start = 0, inject_err = 0;
    reg  [RAW-1:0] rxw_addr = 0;
    reg  [31:0] rxw_wdata = 0;
    reg  [1:0]  rx_mode = 0;
    reg  [15:0] rx_timing = 0;
    wire        rx_busy, rx_done;
    wire [31:0] bits_checked, bit_errors, rx_cycles, clip_rx, flags;
    wire [15:0] sync_offset;

    reg         csi_we = 0;
    reg  [1:0]  csi_idx = 0, tap_raddr = 0;
    reg  [79:0] csi_wdata = 0;
    reg  [2:0]  csi_count = 0;
    wire [79:0] tap_rdata;
    wire [7:0]  tap_count, cg_iters;
    reg  [7:0]  rx_max_iters = 8;

    otfs_core #(.M(M), .N(N), .LCP(LCP), .TRAIN_EN(TRAIN_EN)) dut (.clk(clk), .rst(rst), .core_abort(core_abort),
        .tx_start(tx_start), .tx_seed(tx_seed), .tx_train(tx_train), .tx_busy(tx_busy),
        .tx_done(tx_done), .tx_len(tx_len), .txr_addr(txr_addr), .txr_rdata(txr_rdata),
        .tx_cycles(tx_cycles), .clip_tx(clip_tx),
        .rxw_we(rxw_we), .rxw_addr(rxw_addr), .rxw_wdata(rxw_wdata), .rx_start(rx_start),
        .rx_mode(rx_mode), .rx_timing(rx_timing), .rx_train(rx_train), .rx_max_iters(rx_max_iters),
        .rx_lambda_q16(32'd1), .rx_busy(rx_busy), .rx_done(rx_done), .csi_we(csi_we),
        .csi_idx(csi_idx), .csi_wdata(csi_wdata), .csi_count(csi_count), .tap_raddr(tap_raddr),
        .tap_rdata(tap_rdata), .tap_count(tap_count), .bits_checked(bits_checked), .bit_errors(bit_errors), .rx_cycles(rx_cycles),
        .clip_rx(clip_rx), .flags(flags), .cg_iters(cg_iters), .sync_offset(sync_offset),
        .inject_err(inject_err));

    always #10 clk = ~clk;

    integer busy_count = 0, total, t, want_clips;
    always @(posedge clk) if (tx_busy) busy_count = busy_count + 1;

    reg [1:0]  pair [0:MN-1];
    reg [31:0] air [0:LDATA-1];           // TX samples on their way to RX
    integer    rx_total, det_total, est_total = 0, n;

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
            want_clips = 0;                                       // P2 peaks can pass the iq16 range (seed 1 does)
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
                if (er > 32767.5 || er < -32768.5 || ei > 32767.5 || ei < -32768.5) want_clips = want_clips + 1;
                if (er > 32767.0) er = 32767.0;
                if (er < -32768.0) er = -32768.0;
                if (ei > 32767.0) ei = 32767.0;
                if (ei < -32768.0) ei = -32768.0;
                @(negedge clk); txr_addr = base + t;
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
            @(negedge clk); tx_seed = seed; tx_start = 1; tx_train = train; busy_count = 0;
            @(negedge clk); tx_start = 0; tx_train = !train;
        end
    endtask

    task frame(input [31:0] seed);
        begin
            make_bits(seed);
            base = (train && TRAIN_EN) ? 4096 : 0;
            pulse_start(seed);
            wait (tx_done);
            @(negedge clk);
            if (!tx_busy) fail("busy low during done");
            @(negedge clk);
            if (tx_busy || tx_done)          fail("busy/done not cleared");
            if (tx_len !== base + LDATA)     fail("tx_len");
            for (t = 0; t < base; t = t + 1) begin       // training: 0.5 every 256 samples
                @(negedge clk); txr_addr = t;
                @(posedge clk); #1;
                if (txr_rdata !== ((t % 256 == 0) ? 32'h0000_2000 : 32'h0)) fail("training sample");
            end
            if (tx_cycles !== busy_count)    fail("tx_cycles");
            for (t = 0; t < MN; t = t + 1)
                if (dut.ref_bit_ram.mem[t] !== pair[t]) fail("ref_bit_ram");
            check_samples;
            if (clip_tx !== want_clips)      fail("clipping");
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

    // the training part of rx_ram must not matter to data reception, so fill it with noise
    task junk;
        integer a;
        for (a = 0; a < base; a = a + 1) begin
            @(negedge clk); rxw_we = 1; rxw_addr = a; rxw_wdata = $random;
        end
    endtask

    // multipath channel: up to 4 paths, the same numbers go to the block as taps
    integer           pd [0:3];
    reg signed [31:0] pw [0:3];
    integer           pi [0:3], pq [0:3];

    task path(input integer k, input integer d, input signed [31:0] w, input integer gi, input integer gq);
        begin pd[k] = d; pw[k] = w; pi[k] = gi; pq[k] = gq; end
    endtask

    task load_paths(input integer count);
        integer k;
        begin
            csi_count = count;
            for (k = 0; k < count; k = k + 1) begin
                @(negedge clk); csi_we = 1; csi_idx = k; csi_wdata = {pq[k][15:0], pi[k][15:0], pw[k], pd[k][15:0]};
            end
            @(negedge clk); csi_we = 0;
        end
    endtask

    // tx_ram -> paths -> rx_ram, the whole burst starts `delay` samples late
    task multipath(input integer count, input integer delay);
        integer a, k;
        real    yi, yq, c, sn, xi, xq, ri, rq, ph;
        reg signed [15:0] oi, oq;
        begin
            for (a = 0; a < LDATA; a = a + 1) begin
                @(negedge clk); txr_addr = base + a;
                @(posedge clk); #1;
                air[a] = txr_rdata;
            end
            junk;
            for (a = 0; a < LDATA + 32; a = a + 1) begin
                yi = 0; yq = 0;
                for (k = 0; k < count; k = k + 1)
                    if (a - delay - pd[k] >= 0 && a - delay - pd[k] < LDATA) begin
                        ph = 2.0 * 3.14159265358979323846 * pw[k] * (a - delay + base) / 4294967296.0;
                        c  = $cos(ph); sn = $sin(ph);
                        xi = $itor($signed(air[a-delay-pd[k]][15:0]));
                        xq = $itor($signed(air[a-delay-pd[k]][31:16]));
                        ri = (pi[k] * c - pq[k] * sn) / 16384.0;
                        rq = (pi[k] * sn + pq[k] * c) / 16384.0;
                        yi = yi + ri * xi - rq * xq;
                        yq = yq + ri * xq + rq * xi;
                    end
                oi = $rtoi($floor(yi + 0.5)); oq = $rtoi($floor(yq + 0.5));
                @(negedge clk); rxw_we = 1; rxw_addr = base + a; rxw_wdata = {oq, oi};
            end
            @(negedge clk); rxw_we = 0;
        end
    endtask

    // one frame through the paths: the detector must fix what plain reception gets wrong
    task detect(input [31:0] seed, input integer count, input integer delay);
        begin
            frame(seed);
            multipath(count, delay);
            load_paths(count);
            receive(0, delay);
            if (flags !== 0 || bit_errors == 0) fail("channel too easy: no errors without detector");
            if (cg_iters !== 0 || tap_count !== 0) fail("mode 0 must not use the detector");
            frame(seed);
            multipath(count, delay);
            receive(1, delay);
            if (bits_checked !== BITS || bit_errors !== 0) begin
                $display("got (%0d, %0d) want (%0d, 0)", bits_checked, bit_errors, BITS);
                fail("detector bit count");
            end
            if (flags !== 0 || cg_iters == 0 || cg_iters > rx_max_iters || tap_count !== count || sync_offset !== delay ||
                clip_rx !== 0) fail("detector status");
            det_total = rx_cycles;
        end
    endtask

    // training + data through the channel into the whole of rx_ram, then RX finds the offset
    // count 0: no paths, just a delay
    task air_all(input [31:0] seed, input integer delay, input integer count);
        integer a, k, d;
        real    yi, yq, c, sn, xi, xq, ri, rq, ph;
        reg signed [15:0] oi, oq;
        begin
            frame(seed);
            for (a = 0; a < 4096 + LDATA + 32; a = a + 1) begin
                yi = 0; yq = 0;
                for (k = 0; k < (count == 0 ? 1 : count); k = k + 1) begin
                    d = a - delay - (count == 0 ? 0 : pd[k]);
                    if (d >= 0 && d < 4096 + LDATA) begin
                        @(negedge clk); txr_addr = d;
                        @(posedge clk); #1;
                        xi = $itor($signed(txr_rdata[15:0]));
                        xq = $itor($signed(txr_rdata[31:16]));
                        ph = count == 0 ? 0.0 : 2.0 * 3.14159265358979323846 * pw[k] * (a - delay) / 4294967296.0;
                        c  = $cos(ph); sn = $sin(ph);
                        ri = count == 0 ? 1.0 : (pi[k] * c - pq[k] * sn) / 16384.0;
                        rq = count == 0 ? 0.0 : (pi[k] * sn + pq[k] * c) / 16384.0;
                        yi = yi + ri * xi - rq * xq;
                        yq = yq + ri * xq + rq * xi;
                    end
                end
                oi = $rtoi($floor(yi + 0.5)); oq = $rtoi($floor(yq + 0.5));
                @(negedge clk); rxw_we = 1; rxw_addr = a; rxw_wdata = {oq, oi};
            end
            @(negedge clk); rxw_we = 0;
        end
    endtask

    // mode 2: the core must find `want` of the paths by itself; path 0 is in slot 0
    task measure(input [31:0] seed, input integer delay, input integer count, input [15:0] timing);
        integer k, e;
        begin
            air_all(seed, delay, count);
            receive(2, timing);
            if (flags !== 0 || sync_offset !== delay || tap_count !== count || cg_iters == 0 ||
                bits_checked !== BITS || bit_errors !== 0) begin
                $display("flags %0d offset %0d taps %0d rounds %0d errors %0d", flags, sync_offset, tap_count, cg_iters, bit_errors);
                fail("mode 2");
            end
            for (k = 0; k < count; k = k + 1) begin          // the host can read the taps back
                @(negedge clk); tap_raddr = k;
                @(posedge clk); #1;
                e = $signed(tap_rdata[47:16]) - pw[k];
                if (tap_rdata[15:0] !== pd[k] || e > 2000 || e < -2000) fail("mode 2 tap");
                e = $signed(tap_rdata[63:48]) - pi[k];
                if (e > 60 || e < -60) fail("mode 2 gain I");
                e = $signed(tap_rdata[79:64]) - pq[k];
                if (e > 60 || e < -60) fail("mode 2 gain Q");
            end
        end
    endtask

    task self_sync(input [31:0] seed, input integer delay, input integer count);
        begin
            air_all(seed, delay, count);
            if (count != 0) load_paths(count);
            receive(count != 0, 16'hFFFF);
            if (flags !== 0 || sync_offset !== delay || bits_checked !== BITS || bit_errors !== 0) begin
                $display("flags %0d offset %0d errors %0d", flags, sync_offset, bit_errors);
                fail("self-sync");
            end
        end
    endtask

    // copy tx_ram into rx_ram, delayed by `delay` samples; negate = invert the whole signal
    task channel(input integer delay, input negate);
        integer a;
        begin
            for (a = 0; a < LDATA; a = a + 1) begin
                @(negedge clk); txr_addr = base + a;
                @(posedge clk); #1;
                air[a] = txr_rdata;
                if (negate) air[a] = {16'd0 - txr_rdata[31:16], 16'd0 - txr_rdata[15:0]};
            end
            junk;
            for (a = 0; a < LDATA + 32; a = a + 1) begin
                @(negedge clk);
                rxw_we    = 1;
                rxw_addr  = base + a;
                rxw_wdata = (a >= delay && a < delay + LDATA) ? air[a - delay] : 32'd0;
            end
            @(negedge clk); rxw_we = 0;
        end
    endtask

    task receive(input [1:0] mode, input [15:0] timing);
        begin
            @(negedge clk); rx_mode = mode; rx_timing = timing; rx_start = 1; rx_train = train;
            @(negedge clk); rx_start = 0; rx_train = !train;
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
            if (bits_checked !== BITS || bit_errors !== errs) begin
                $display("got (%0d, %0d) want (%0d, %0d)", bits_checked, bit_errors, BITS, errs);
                fail("loopback bit count");
            end
            if (flags !== 0 || sync_offset !== delay || clip_rx !== 0 || rx_cycles == 0)
                fail("loopback status");
            rx_total = rx_cycles;
        end
    endtask

    // {Q, I, phase_inc, delay}: every field differs per tap and per set
    function [79:0] tap(input integer set, input integer k);
        reg [15:0] v;
        begin
            v   = 16 * set + k;
            tap = {16'hA100 + v, 16'hB200 + v, 32'hC3D40000 + v, 16'hE500 + v};
        end
    endfunction

    task load_taps(input integer set, input integer count);
        integer k;
        begin
            csi_count = count;
            for (k = 0; k < count; k = k + 1) begin
                @(negedge clk); csi_we = 1; csi_idx = k; csi_wdata = tap(set, k);
            end
            @(negedge clk); csi_we = 0; csi_wdata = 0;
        end
    endtask

    // back-to-back reads: data for address k must be there exactly one cycle later (frame_ctrl needs this)
    task check_taps(input integer set, input integer count);
        integer k;
        begin
            if (tap_count !== count) fail("tap_count");
            for (k = 0; k < count; k = k + 1) begin
                @(negedge clk); tap_raddr = k;
                @(posedge clk); #1;
                if (tap_rdata !== tap(set, k)) fail("tap_rdata");
            end
        end
    endtask

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        loopback(32'h12345678, 0, 0, 0, 0);       // identity: every bit, 0 errors
        loopback(32'h12345678, 0, 0, 1, 1);       // injected error is counted
        loopback(32'h00000001, 5, 0, 0, 0);       // delayed by 5 samples
        loopback(32'hDEADBEEF, 16, 0, 0, 0);      // largest delay
        loopback(32'h12345678, 0, 1, 0, BITS);     // inverted signal: every bit wrong

        frame(32'h12345678);                      // frames that cannot be received must not report bits
        receive(1, 0);
        if (flags !== 32'd2 || bits_checked !== 0) fail("mode 1 without taps should raise CSI_FAIL");
        csi_count = 1;                            // a tap is announced but was never written
        receive(1, 0);
        if (flags !== 32'd2 || bits_checked !== 0) fail("a tap never loaded should raise CSI_FAIL");
        receive(2, 0);
        if (flags !== 32'd2 || bits_checked !== 0) fail("mode 2 without training should raise CSI_FAIL");
        receive(3, 0);
        if (flags !== 32'd2 || bits_checked !== 0) fail("mode 3 should raise CSI_FAIL");
        receive(0, 16'hFFFF);
        if (flags !== 32'd1 || sync_offset !== 16'hFFFF || bits_checked !== 0)
            fail("self-sync should raise SYNC_FAIL");

        frame(32'h12345678);                      // tap table: written by SET_CSI, read by READ_TAPS
        load_taps(1, 4);
        receive(1, 0);
        check_taps(1, 4);
        receive(0, 0);
        if (tap_count !== 0) fail("mode 0 uses no taps");
        load_taps(2, 3);
        receive(1, 0);
        check_taps(2, 3);
        frame(32'h12345678);
        if (tap_count !== 0) fail("tap_count kept after a new frame");

        load_taps(3, 4);                          // abort right after the taps were used
        receive(1, 0);
        check_taps(3, 4);
        @(negedge clk); core_abort = 1;
        @(negedge clk); core_abort = 0;
        if (tap_count !== 0 || flags !== 0) fail("abort kept the tap count or flags");
        frame(32'h12345678);                      // abort while a frame with taps is running
        load_taps(4, 2);
        @(negedge clk); rx_mode = 1; rx_timing = 0; rx_start = 1; rx_train = train;
        @(negedge clk); rx_start = 0;
        if (!rx_busy || tap_count !== 2) fail("abort test: taps not in use");
        core_abort = 1;
        @(negedge clk); core_abort = 0;
        if (rx_busy || rx_done || tap_count !== 0 || flags !== 0) fail("abort with taps in use");
        loopback(32'h12345678, 0, 0, 0, 0);       // the next frames are clean, with and without taps
        load_taps(5, 3);
        receive(1, 0);
        check_taps(5, 3);

        path(0, 0, 0, 11000, 0);                  // detector: two strong paths, the second one moving
        path(1, 1, 32'sd6442451, 5000, 9000);     // +3000 Hz
        detect(32'h12345678, 2, 0);
        frame(32'h12345678);                      // the round limit is obeyed; on P0 4 rounds leave 1 error, as in model/detector.py
        multipath(2, 0);
        rx_max_iters = 4;
        receive(1, 0);
        rx_max_iters = 8;
        if (cg_iters !== 4 || bits_checked !== BITS || (MN == 128 && bit_errors !== 1)) fail("round limit");
        receive(0, 0);                            // same frame again without the detector
        if (cg_iters !== 0 || tap_count !== 0) fail("old detector results kept in mode 0");
        detect(32'hDEADBEEF, 2, 7);
        path(0, LCP, -32'sd8589935, 4000, 2000);    // three paths, not sorted by delay
        path(1, 0, 32'sd2147484, 9000, -8000);
        path(2, 1, 32'sd4294967, -5000, 5000);
        detect(32'h00000001, 3, 0);
        detect(32'hCAFEF00D, 3, 16);

        path(2, LCP + 1, 0, 5000, 0);                   // delay longer than the prefix
        frame(32'h12345678);
        load_paths(3);
        receive(1, 0);
        if (flags !== 32'd2 || bits_checked !== 0 || cg_iters !== 0) fail("long delay should raise CSI_FAIL");
        csi_count = 2;                            // the bad third path is not part of this frame
        receive(1, 0);
        if (flags[1]) fail("unused path must not matter");

        path(0, 0, 0, 32767, 0);                  // channel too strong for 24 bits
        path(1, 1, 0, 32767, 0);
        path(2, 2, 0, 32767, 0);
        frame(32'h12345678);
        multipath(1, 0);
        load_paths(3);
        receive(1, 0);
        if (flags !== 32'd4 || bits_checked !== 0 || bit_errors !== 0) fail("overflow should raise CG_FAIL");
        if (rx_cycles > 24 * MN) fail("a failed frame should stop at once");

        path(0, 0, 0, 11000, 0);                  // abort at many points of a detector frame
        path(1, 1, 32'sd6442451, 5000, 9000);
        for (n = 100; n < det_total; n = n + det_total / (MN > 1000 ? 4 : 11)) begin
            frame(32'h12345678);
            multipath(2, 0);
            load_paths(2);
            @(negedge clk); rx_mode = 1; rx_timing = 0; rx_start = 1; rx_train = train;
            @(negedge clk); rx_start = 0;
            repeat (n) @(negedge clk);
            if (!rx_busy) fail("abort test: detector frame already over");
            core_abort = 1;
            @(negedge clk); core_abort = 0;
            if (rx_busy || rx_done || tap_count !== 0 || cg_iters !== 0 || flags !== 0)
                fail("abort during the detector");
            detect(32'h12345678, 2, 0);
        end
        loopback(32'h12345678, 0, 0, 0, 0);       // plain frames still work after detector frames

        frame(32'h12345678);                      // abort during RX
        channel(0, 0);
        @(negedge clk); rx_mode = 0; rx_timing = 0; rx_start = 1; rx_train = train;
        @(negedge clk); rx_start = 0;
        repeat (rx_total / 2) @(negedge clk);
        core_abort = 1;
        @(negedge clk); core_abort = 0;
        repeat (3) @(negedge clk);
        if (rx_busy || rx_done) fail("abort did not stop RX");
        loopback(32'h12345678, 0, 0, 0, 0);

        if (TRAIN_EN) begin                       // frames with 4096 training samples in front
            train = 1;
            loopback(32'h12345678, 0, 0, 0, 0);
            loopback(32'hDEADBEEF, 16, 0, 0, 0);
            path(0, 0, 0, 11000, 0);
            path(1, 1, 32'sd6442451, 5000, 9000);
            detect(32'h12345678, 2, 0);
            path(0, LCP, -32'sd8589935, 4000, 2000);
            path(1, 0, 32'sd2147484, 9000, -8000);
            path(2, 1, 32'sd4294967, -5000, 5000);
            detect(32'hCAFEF00D, 3, 16);
            self_sync(32'h12345678, 0, 0);        // the core finds the offset itself
            self_sync(32'hDEADBEEF, 7, 0);
            self_sync(32'hCAFEF00D, 16, 0);
            path(0, 0, 0, 11000, 0);
            path(1, 1, 32'sd6442451, 5000, 9000);
            self_sync(32'h12345678, 9, 2);        // and then the detector, on the same frame
            csi_count = 0;                        // mode 2: no taps from the host
            measure(32'h12345678, 9, 2, 16'hFFFF);
            measure(32'hDEADBEEF, 4, 2, 4);       // offset from the host, taps from the training
            path(0, 0, 32'sd2147484, 9000, -8000);
            path(1, 1, 32'sd4294967, -5000, 5000);
            path(2, LCP, -32'sd8000000, 4000, 2000);          // 3725 Hz; the pulses can measure up to 3906
            measure(32'hCAFEF00D, 16, 3, 16'hFFFF);
            est_total = rx_cycles;
            measure(32'h12345678, 0, 1, 0);
            receive(0, 0);                        // same frame in mode 0: no taps, not counted as measured
            if (tap_count !== 0 || cg_iters !== 0 || flags !== 0) fail("mode 0 after mode 2");

            frame(32'h12345678);                  // estimate fails on an empty training: no bits, no taps
            for (n = 0; n < 4096; n = n + 1) begin
                @(negedge clk); rxw_we = 1; rxw_addr = n; rxw_wdata = 0;
            end
            @(negedge clk); rxw_we = 0;
            receive(2, 0);
            if (flags !== 32'd2 || bits_checked !== 0 || tap_count !== 0 || sync_offset !== 0) fail("empty training should raise CSI_FAIL");
            receive(2, 16'hFFFF);                 // and here the sync fails first
            if (flags !== 32'd1 || bits_checked !== 0 || tap_count !== 0) fail("empty training should raise SYNC_FAIL");
            receive(2, 17);
            if (flags !== 32'd1 || bits_checked !== 0) fail("mode 2 with a bad offset should raise SYNC_FAIL");
            if (dut.u_est.busy) fail("refused frame must not start the estimate");

            frame(32'h12345678);                  // a good frame right after a failed estimate
            channel(0, 0);
            for (n = 0; n < 4096; n = n + 1) begin
                @(negedge clk); rxw_we = 1; rxw_addr = n; rxw_wdata = 0;
            end
            @(negedge clk); rxw_we = 0;
            receive(2, 0);
            if (flags !== 32'd2 || dut.u_cpr.busy) fail("failed estimate must stop the frame");
            receive(0, 0);
            if (flags !== 0 || bits_checked !== BITS || bit_errors !== 0) fail("receive after a failed estimate");

            path(1, LCP + 1, 0, 100, 0);          // a bad tap from the host in slot 1 stays bad
            load_paths(2);                        // when the estimator writes only slot 0
            measure(32'h12345678, 0, 1, 0);
            csi_count = 2;
            receive(1, 0);
            if (flags !== 32'd2) fail("estimate must not clear another bad tap");
            path(1, 1, 32'sd4294967, -5000, 5000);

            if (LCP >= 5) begin                   // more paths than taps: flagged, the frame still counts
                air_all(32'h12345678, 2, 1);
                for (n = 1; n < 6; n = n + 1)
                    for (t = 0; t < 16; t = t + 1) begin
                        @(negedge clk); rxw_we = 1; rxw_addr = 2 + 256*t + n; rxw_wdata = 32'd40;
                    end
                @(negedge clk); rxw_we = 0;
                receive(2, 2);
                if (flags !== 32'd8 || tap_count !== 4 || bits_checked !== BITS || bit_errors !== 0) fail("TAP_TRUNCATED");
            end

            air_all(32'h12345678, 3, 1);          // abort during the estimate, then measure again
            @(negedge clk); rx_mode = 2; rx_timing = 16'hFFFF; rx_start = 1; rx_train = 1;
            @(negedge clk); rx_start = 0;
            while (!dut.u_est.busy) @(negedge clk);
            repeat (100) @(negedge clk);
            if (dut.u_cpr.busy) fail("data read before the estimate is done");
            core_abort = 1;
            @(negedge clk); core_abort = 0;
            repeat (3) @(negedge clk);
            if (rx_busy || rx_done || dut.u_est.busy) fail("abort did not stop the estimate");
            measure(32'h12345678, 3, 1, 16'hFFFF);

            frame(32'h12345678);                  // one sample past the limit
            channel(17, 0);
            receive(0, 16'hFFFF);
            if (flags !== 32'd1 || bits_checked !== 0 || sync_offset !== 16'hFFFF) fail("late frame should raise SYNC_FAIL");
            frame(32'h12345678);                  // self-sync without training has nothing to look at
            channel(0, 0);
            train = 0;
            receive(0, 16'hFFFF);
            train = 1;
            if (flags !== 32'd1 || bits_checked !== 0) fail("self-sync without training should fail");
            if (dut.u_sync.busy) fail("refused frame must not start the sync");
            frame(32'h12345678);                  // abort during sync, then sync again
            channel(5, 0);
            @(negedge clk); rx_mode = 0; rx_timing = 16'hFFFF; rx_start = 1; rx_train = 1;
            @(negedge clk); rx_start = 0;
            repeat (100) @(negedge clk);
            if (!rx_busy) fail("abort test: sync already over");
            core_abort = 1;
            @(negedge clk); core_abort = 0;
            repeat (3) @(negedge clk);
            if (rx_busy || rx_done || dut.u_sync.busy) fail("abort did not stop sync");
            self_sync(32'h12345678, 5, 0);
            frame(32'h12345678);                  // failed sync (noise for training), then the host
            channel(3, 0);                        // gives the offset at once
            receive(0, 16'hFFFF);
            if (flags !== 32'd1) fail("noise should raise SYNC_FAIL");
            receive(0, 3);
            if (flags !== 0 || bits_checked !== BITS || bit_errors !== 0) fail("receive after a failed sync");
            pulse_start(32'h12345678);            // abort while the training is being written
            while (dut.tx_len < 1000) @(negedge clk);
            core_abort = 1;
            @(negedge clk); core_abort = 0;
            repeat (3) @(negedge clk);
            if (tx_busy || tx_done || tx_len !== 0) fail("abort during training");
            loopback(32'h12345678, 3, 0, 0, 0);
            train = 0;
            loopback(32'h12345678, 0, 0, 0, 0);   // and back to a frame without training
        end else begin                            // built without training: flag ignored on TX, refused on RX
            train = 1;
            frame(32'h12345678);
            receive(0, 0);
            if (flags !== 32'd1 || bits_checked !== 0) fail("training should raise SYNC_FAIL");
            train = 0;
        end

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
        $display("PASS tb_otfs_core: TX %0d cycles, RX %0d cycles, loopback %0d bits 0 errors, detector RX %0d cycles, mode 2 RX %0d cycles",
                 total, rx_total, BITS, det_total, est_total);
        $finish;
    end

    initial begin #(64'd60000000 * (MN > 1000 ? 100 : 1)); fail("timeout"); end
endmodule
