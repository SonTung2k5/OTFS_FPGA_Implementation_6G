// G3 self-test FSM with the real otfs_core (P0, 3 frames). Run:
//   iverilog -g2001 -o build/lb.vvp tb/tb_loopback_selftest.v rtl/board/loopback_selftest.v rtl/common/*.v rtl/tx/*.v rtl/rx/*.v && vvp -N build/lb.vvp
`timescale 1ns/1ps
module tb_loopback_selftest;
    localparam M = 16, N = 8, LCP = 2, FRAMES = 3, LDATA = N * (M + LCP);
    localparam AW = $clog2(LDATA), RW = $clog2(LDATA + 32);

    reg clk = 0, rst = 1, go = 0;
    wire busy, pass;
    wire [31:0] frames_done, bits_total, errors_total;

    wire core_abort, tx_start, tx_train, rxw_we, rx_start, rx_train, csi_we, inject_err;
    wire [31:0] tx_seed, rxw_wdata, rx_lambda_q16, txr_rdata, bits_checked, bit_errors;
    wire [AW-1:0] txr_addr;
    wire [RW-1:0] rxw_addr;
    wire [1:0] rx_mode, csi_idx, tap_raddr;
    wire [15:0] rx_timing, tx_len;
    wire [7:0] rx_max_iters;
    wire [79:0] csi_wdata;
    wire [2:0] csi_count;
    wire tx_done, rx_done, tx_busy, rx_busy;

    otfs_core #(.M(M), .N(N), .LCP(LCP)) u_core (.clk(clk), .rst(rst), .core_abort(core_abort),
        .tx_start(tx_start), .tx_seed(tx_seed), .tx_train(tx_train), .tx_busy(tx_busy),
        .tx_done(tx_done), .tx_len(tx_len), .txr_addr(txr_addr), .txr_rdata(txr_rdata),
        .rxw_we(rxw_we), .rxw_addr(rxw_addr), .rxw_wdata(rxw_wdata), .rx_start(rx_start),
        .rx_mode(rx_mode), .rx_timing(rx_timing), .rx_train(rx_train),
        .rx_max_iters(rx_max_iters), .rx_lambda_q16(rx_lambda_q16), .rx_busy(rx_busy),
        .rx_done(rx_done), .csi_we(csi_we), .csi_idx(csi_idx), .csi_wdata(csi_wdata),
        .csi_count(csi_count), .tap_raddr(tap_raddr), .tap_rdata(), .tap_count(),
        .bits_checked(bits_checked), .bit_errors(bit_errors), .tx_cycles(), .rx_cycles(),
        .clip_tx(), .clip_rx(), .flags(), .cg_iters(), .sync_offset(), .inject_err(inject_err));

    loopback_selftest #(.M(M), .N(N), .LCP(LCP), .FRAMES(FRAMES)) dut (.clk(clk), .rst(rst),
        .go(go), .core_abort(core_abort), .tx_start(tx_start), .tx_seed(tx_seed),
        .tx_train(tx_train), .tx_done(tx_done), .txr_addr(txr_addr), .txr_rdata(txr_rdata),
        .rxw_we(rxw_we), .rxw_addr(rxw_addr), .rxw_wdata(rxw_wdata), .rx_start(rx_start),
        .rx_mode(rx_mode), .rx_timing(rx_timing), .rx_train(rx_train),
        .rx_max_iters(rx_max_iters), .rx_lambda_q16(rx_lambda_q16), .rx_done(rx_done),
        .csi_we(csi_we), .csi_idx(csi_idx), .csi_wdata(csi_wdata), .csi_count(csi_count),
        .tap_raddr(tap_raddr), .inject_err(inject_err), .bits_checked(bits_checked),
        .bit_errors(bit_errors), .busy(busy), .pass(pass), .frames_done(frames_done),
        .bits_total(bits_total), .errors_total(errors_total));

    always #10 clk = ~clk;

    integer cycles, i;
    reg watch = 0, go2 = 0;
    reg [31:0] prev = 0;
    always @(posedge clk) begin                           // counters must never fall mid-run
        if (watch && frames_done < prev) begin $display("FAIL: counters cleared by go while busy"); $stop; end
        prev <= frames_done;
    end

    wire busy2, pass2;
    wire [31:0] frames2, bits2, errors2;
    lb_seed0 u_seed0 (.clk(clk), .rst(rst), .go(go2), .busy(busy2), .pass(pass2),
                      .frames_done(frames2), .bits_total(bits2), .errors_total(errors2));

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (frames %0d bits %0d errors %0d pass %b)", why,
                       frames_done, bits_total, errors_total, pass); $stop; end
    endtask

    task pulse_go;
        begin @(negedge clk); go = 1; @(negedge clk); go = 0; end
    endtask

    task run_and_wait;
        begin
            cycles = 0;
            pulse_go;
            while (busy || cycles < 5) begin @(negedge clk); cycles = cycles + 1; end
        end
    endtask

    task check(input integer errs, input want_pass);
        begin
            if (frames_done !== FRAMES) fail("frames_done");
            if (bits_total !== 256 * FRAMES) fail("bits_total");
            if (errors_total !== errs) fail("errors_total");
            if (pass !== want_pass) fail("pass");
        end
    endtask

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        repeat (2) @(negedge clk);
        if (busy || pass || frames_done !== 0) fail("not idle after reset");

        run_and_wait;                                     // three_frames
        check(0, 1);
        $display("cycles per frame: %0d", cycles / FRAMES);
        for (i = 0; i < LDATA + 32; i = i + 1)            // rx_ram = tx_ram, then 32 zero samples
            if (u_core.rx_ram.mem[i] !== (i < LDATA ? u_core.tx_ram.mem[i] : 32'd0)) fail("rx_ram content");

        pulse_go;                                         // rerun_clears: 3 again, not 6
        repeat (3) @(negedge clk);
        if (!busy) fail("rerun did not start");
        while (busy) @(negedge clk);
        check(0, 1);

        pulse_go;                                         // go_while_busy: 2nd go after frame 1
        cycles = 0;
        while (frames_done < 1) begin @(negedge clk); cycles = cycles + 1; end
        if (!busy) fail("finished too early");
        watch = 1;
        pulse_go;
        while (busy) begin @(negedge clk); cycles = cycles + 1; end
        watch = 0;
        if (cycles > 3 * 3803 + 200) fail("run restarted by go");
        check(0, 1);

        force u_core.inject_err = 1'b1;                   // inject_err_counts
        run_and_wait;
        release u_core.inject_err;
        check(3, 0);

        go2 = 1; @(negedge clk); go2 = 0;                 // seed 0 mapping: SEED0+1 == 0 in frame 1
        repeat (3) @(negedge clk);
        while (busy2) @(negedge clk);
        if (frames2 !== 2 || bits2 !== 512 || errors2 !== 0 || !pass2) fail("seed 0 run");

        $display("PASS tb_loopback_selftest: %0d frames, %0d cycles per frame", FRAMES, cycles / FRAMES);
        $finish;
    end

    initial begin #60000000; fail("timeout"); end
endmodule

// Own core + selftest with SEED0 = 0xFFFFFFFF, 2 frames: frame 1 would use seed 0 -> must use 1
module lb_seed0 (input clk, input rst, input go, output busy, output pass,
                 output [31:0] frames_done, bits_total, errors_total);
    localparam M = 16, N = 8, LCP = 2, AW = $clog2(N*(M+LCP)), RW = $clog2(N*(M+LCP)+32);
    wire abort, txs, trn, we, rxs, rtn, csi_we, inj, txd, rxd;
    wire [31:0] seed, rdata, wdata, lam, bc, be;
    wire [AW-1:0] ta;
    wire [RW-1:0] wa;
    wire [1:0] mode, ci, tr;
    wire [15:0] timing;
    wire [7:0] iters;
    wire [79:0] cw;
    wire [2:0] cc;
    otfs_core #(.M(M), .N(N), .LCP(LCP)) core (.clk(clk), .rst(rst), .core_abort(abort),
        .tx_start(txs), .tx_seed(seed), .tx_train(trn), .tx_busy(), .tx_done(txd), .tx_len(),
        .txr_addr(ta), .txr_rdata(rdata), .rxw_we(we), .rxw_addr(wa), .rxw_wdata(wdata),
        .rx_start(rxs), .rx_mode(mode), .rx_timing(timing), .rx_train(rtn), .rx_max_iters(iters),
        .rx_lambda_q16(lam), .rx_busy(), .rx_done(rxd), .csi_we(csi_we), .csi_idx(ci),
        .csi_wdata(cw), .csi_count(cc), .tap_raddr(tr), .tap_rdata(), .tap_count(),
        .bits_checked(bc), .bit_errors(be), .tx_cycles(), .rx_cycles(), .clip_tx(), .clip_rx(),
        .flags(), .cg_iters(), .sync_offset(), .inject_err(inj));
    reg [31:0] last_seed = 0;
    always @(posedge clk) if (txs) begin
        if (seed == 0) begin $display("FAIL: seed 0 sent to core"); $stop; end
        last_seed <= seed;
    end
    loopback_selftest #(.M(M), .N(N), .LCP(LCP), .FRAMES(2), .SEED0(32'hFFFFFFFF)) st (.clk(clk),
        .rst(rst), .go(go), .core_abort(abort), .tx_start(txs), .tx_seed(seed), .tx_train(trn),
        .tx_done(txd), .txr_addr(ta), .txr_rdata(rdata), .rxw_we(we), .rxw_addr(wa),
        .rxw_wdata(wdata), .rx_start(rxs), .rx_mode(mode), .rx_timing(timing), .rx_train(rtn),
        .rx_max_iters(iters), .rx_lambda_q16(lam), .rx_done(rxd), .csi_we(csi_we), .csi_idx(ci),
        .csi_wdata(cw), .csi_count(cc), .tap_raddr(tr), .inject_err(inj), .bits_checked(bc),
        .bit_errors(be), .busy(busy), .pass(pass), .frames_done(frames_done),
        .bits_total(bits_total), .errors_total(errors_total));
endmodule
