// Run: iverilog -g2001 -I tb -o build/tb_frame_ctrl_g5.vvp tb/tb_frame_ctrl_g5.v rtl/board/frame_ctrl.v tb/stubs/otfs_core_tapstub.v && vvp -N build/tb_frame_ctrl_g5.vvp
`timescale 1ns/1ps
// CAPS-bit probe: real START_TX(train=1) -> BEGIN_RX -> WRITE_RX -> COMMIT_RX -> START_RX mode 2 on a frame_ctrl with TRAIN_EN = 1 and no core.
// Reports the BEGIN_RX status (timing TM) and, when it was accepted, the START_RX mode 2 status.
module g5_caps_probe #(parameter CAPS = 8'h05, parameter [15:0] TM = 16'd0) (input clk, input rst, output reg [7:0] st_brx, output reg [7:0] st_srx, output reg done);
    reg rv, txd; reg [7:0] op; reg [15:0] len; reg [7:0] pl [0:159]; reg [7:0] pd; wire [9:0] pa; wire ack, rs;
    always @(posedge clk) pd <= pl[pa];
    frame_ctrl #(.CAPS(CAPS), .TRAIN_EN(1)) p (.clk(clk), .rst(rst), .req_valid(rv), .req_ack(ack), .req_opcode(op), .req_seq(16'd1),
        .req_frame_id(32'd1), .req_len(len), .pl_raddr(pa), .pl_rdata(pd), .rsp_start(rs), .rsp_busy(1'b0), .rb_ready(1'b1),
        .link_err_in(1'b0), .tx_busy(1'b0), .tx_done(txd), .tx_len(16'd4), .txr_rdata(32'd0), .rx_busy(1'b0), .rx_done(1'b0),
        .tap_rdata(80'd0), .tap_count(8'd0), .bits_checked(32'd0), .bit_errors(32'd0), .tx_cycles(32'd0), .rx_cycles(32'd0),
        .clip_tx(32'd0), .clip_rx(32'd0), .flags(32'd0), .cg_iters(8'd0), .sync_offset(16'd0));
    integer w, q;
    task rq(input [7:0] o, input [15:0] l);
        begin
            op = o; len = l; rv = 1; w = 0;
            @(posedge clk); while (!ack) begin @(posedge clk); w = w + 1; if (w > 400) begin $display("FAIL: probe no ack op=%h ph=%0d st=%h", op, p.ph, p.st); $stop; end end
            rv = 0; w = 0;
            @(posedge clk); while (p.ph !== 4'd0) begin @(posedge clk); w = w + 1; if (w > 400) begin $display("FAIL: probe no response"); $stop; end end
        end
    endtask
    initial begin
        rv = 0; txd = 0; done = 0; st_brx = 8'hFF; st_srx = 8'hFF; op = 0; len = 0;
        for (q = 0; q < 160; q = q + 1) pl[q] = 8'h00;
        wait (rst === 1'b0); repeat (2) @(posedge clk);
        pl[0] = 8'h78; pl[4] = 8'h01; rq(8'h02, 16'd5);                       // START_TX seed, flags 1 (train)
        @(negedge clk); txd = 1; @(negedge clk); txd = 0; @(negedge clk);                     // core finishes TX: TX_READY
        pl[0] = 8'd36; pl[1] = 8'd0; pl[4] = TM[7:0]; pl[5] = TM[15:8]; rq(8'h05, 16'd6); st_brx = p.st;   // sample_count = tx_len + 32
        if (st_brx == 8'd0) begin
            pl[0] = 8'd0; pl[4] = 8'd0; pl[5] = 8'd0; rq(8'h06, 16'd148); rq(8'h07, 16'd0);
            pl[0] = 8'd2; pl[1] = 8'd8; pl[2] = 8'h00; pl[3] = 8'h08; rq(8'h09, 16'd6); st_srx = p.st;
        end
        done = 1;
    end
endmodule

module tb_frame_ctrl_g5;
    localparam M = 16, N = 8, LCP = 2, TRAIN_EN = 1;
    localparam TXAW = $clog2(TRAIN_EN * 4096 + N * (M + LCP)), RXAW = $clog2(TRAIN_EN * 4096 + N * (M + LCP) + 32);
    reg clk, rst;
    initial clk = 0;
    always #10 clk = ~clk;

    // TB plays packet_endpoint; frame_ctrl drives the otfs_core tap stub (CAPS = 8'h07, TRAIN_EN = 1)
    reg req_valid, rsp_busy, rb_ready, link_err_in;
    reg [7:0] req_opcode, pl_rdata; reg [15:0] req_seq, req_len; reg [31:0] req_frame_id;
    wire req_ack, rsp_start, rb_valid, rb_last;
    wire [9:0] pl_raddr;
    wire [7:0] rsp_opcode, rb_data;
    wire [15:0] rsp_seq, rsp_len;
    wire [31:0] rsp_frame_id, link_errors;
    wire [2:0] state;

    wire        core_abort, tx_start, tx_train, tx_busy, tx_done, rxw_we, rx_start, rx_train, rx_busy, rx_done;
    wire        csi_we, inject_err;
    wire [31:0] tx_seed, txr_rdata, rxw_wdata, rx_lambda_q16, bits_checked, bit_errors, tx_cycles, rx_cycles;
    wire [31:0] clip_tx, clip_rx, flags;
    wire [15:0] tx_len, rx_timing, sync_offset;
    wire [TXAW-1:0] txr_addr;
    wire [RXAW-1:0] rxw_addr;
    wire [1:0]  rx_mode, csi_idx, tap_raddr;
    wire [7:0]  rx_max_iters, tap_count, cg_iters;
    wire [79:0] csi_wdata, tap_rdata;
    wire [2:0]  csi_count;

    frame_ctrl #(.PROFILE_ID(0), .CAPS(8'h07), .M(M), .N(N), .LCP(LCP), .TRAIN_EN(TRAIN_EN),
                    .TX_AW(TXAW), .RX_AW(RXAW)) dut (
        .clk(clk), .rst(rst),
        .req_valid(req_valid), .req_ack(req_ack), .req_opcode(req_opcode), .req_seq(req_seq),
        .req_frame_id(req_frame_id), .req_len(req_len), .pl_raddr(pl_raddr), .pl_rdata(pl_rdata),
        .rsp_start(rsp_start), .rsp_opcode(rsp_opcode), .rsp_seq(rsp_seq), .rsp_frame_id(rsp_frame_id),
        .rsp_len(rsp_len), .rb_valid(rb_valid), .rb_ready(rb_ready), .rb_data(rb_data), .rb_last(rb_last),
        .rsp_busy(rsp_busy), .link_err_in(link_err_in), .state(state), .link_errors(link_errors),
        .core_abort(core_abort), .tx_start(tx_start), .tx_seed(tx_seed), .tx_train(tx_train),
        .tx_busy(tx_busy), .tx_done(tx_done), .tx_len(tx_len), .txr_addr(txr_addr), .txr_rdata(txr_rdata),
        .rxw_we(rxw_we), .rxw_addr(rxw_addr), .rxw_wdata(rxw_wdata), .rx_start(rx_start), .rx_mode(rx_mode),
        .rx_timing(rx_timing), .rx_train(rx_train), .rx_max_iters(rx_max_iters), .rx_lambda_q16(rx_lambda_q16),
        .rx_busy(rx_busy), .rx_done(rx_done), .csi_we(csi_we), .csi_idx(csi_idx), .csi_wdata(csi_wdata),
        .csi_count(csi_count), .tap_raddr(tap_raddr), .tap_rdata(tap_rdata), .tap_count(tap_count),
        .bits_checked(bits_checked), .bit_errors(bit_errors), .tx_cycles(tx_cycles), .rx_cycles(rx_cycles),
        .clip_tx(clip_tx), .clip_rx(clip_rx), .flags(flags), .cg_iters(cg_iters), .sync_offset(sync_offset),
        .inject_err(inject_err));

    otfs_core #(.M(M), .N(N), .LCP(LCP), .TRAIN_EN(TRAIN_EN)) u_core (
        .clk(clk), .rst(rst), .core_abort(core_abort),
        .tx_start(tx_start), .tx_seed(tx_seed), .tx_train(tx_train), .tx_busy(tx_busy), .tx_done(tx_done),
        .tx_len(tx_len), .txr_addr(txr_addr), .txr_rdata(txr_rdata),
        .rxw_we(rxw_we), .rxw_addr(rxw_addr), .rxw_wdata(rxw_wdata), .rx_start(rx_start), .rx_mode(rx_mode),
        .rx_timing(rx_timing), .rx_train(rx_train), .rx_max_iters(rx_max_iters), .rx_lambda_q16(rx_lambda_q16),
        .rx_busy(rx_busy), .rx_done(rx_done), .csi_we(csi_we), .csi_idx(csi_idx), .csi_wdata(csi_wdata),
        .csi_count(csi_count), .tap_raddr(tap_raddr), .tap_rdata(tap_rdata), .tap_count(tap_count),
        .bits_checked(bits_checked), .bit_errors(bit_errors), .tx_cycles(tx_cycles), .rx_cycles(rx_cycles),
        .clip_tx(clip_tx), .clip_rx(clip_rx), .flags(flags), .cg_iters(cg_iters), .sync_offset(sync_offset),
        .inject_err(inject_err));

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    // request payload buffer, read with 1-cycle latency like packet_endpoint
    reg [7:0] pl [0:1023];
    always @(posedge clk) pl_rdata <= pl[pl_raddr];

    // --- endpoint model: latch rsp_start, collect rb_* with random rb_ready, rsp_busy until done
    integer seed, rlen, rsp_n, ack_n, ack_after_start;
    reg [7:0] rb [0:1023];
    reg [7:0] c_op; reg [15:0] c_seq; reg [31:0] c_fid;
    reg prev_v; reg [7:0] prev_d;
    // pulse counters, and an abort watch: cycles from core_abort until u_core.tx_busy = 0
    integer txs_n, abt_n, rxs_n, ab_cyc, csin_n; reg ab_watch, ab_busy;
    reg [1:0] cap_mode; reg [15:0] cap_tm; reg [7:0] cap_it; reg [31:0] cap_lam;   // core RX inputs at the rx_start edge
    always @(posedge clk) if (!rst) begin
        if (rsp_start && rsp_busy) fail("rsp_start while rsp_busy");
        if (req_ack && !req_valid) fail("req_ack without req_valid");
        if (req_ack) begin ack_n = ack_n + 1; if (rsp_n == 0 && !rsp_start) ack_after_start = 0; end
        if (prev_v && (!rb_valid || rb_data !== prev_d)) fail("rb_* changed while stalled");
        if (rsp_start) begin
            rsp_n = rsp_n + 1; rlen = 0; rsp_busy <= 1'b1;
            c_op = rsp_opcode; c_seq = rsp_seq; c_fid = rsp_frame_id;
        end
        if (rb_valid && rb_ready) begin
            if (!rsp_busy) fail("rb byte outside a response");
            if (rb_last !== (rlen == rsp_len - 1)) fail("rb_last wrong");
            rb[rlen] = rb_data; rlen = rlen + 1;
            if (rb_last) rsp_busy <= 1'b0;
        end
        prev_v = rb_valid && !rb_ready; prev_d = rb_data;
        rb_ready <= ({$random(seed)} % 3) != 0;
        if (tx_start) txs_n = txs_n + 1;
        if (csi_we) csin_n = csin_n + 1;
        if (rx_start) begin rxs_n = rxs_n + 1; cap_mode = rx_mode; cap_tm = rx_timing; cap_it = rx_max_iters; cap_lam = rx_lambda_q16; end
        if (ab_watch) begin ab_cyc = ab_cyc + 1; if (!u_core.tx_busy) ab_watch = 0; end
        if (core_abort) begin abt_n = abt_n + 1; ab_cyc = 0; ab_watch = 1; ab_busy = u_core.tx_busy; end
    end

    // req(op, id, len): payload already in pl[]; returns status and rb[0..rlen-1] (rb[0] = status)
    reg [7:0] status; reg [15:0] sq;
    reg [2:0] pre_state; reg [31:0] pre_id; integer pre_txs, pre_abt, pre_rxs, pre_csin; reg pre_loaded; reg [31:0] pre_rxw, exp_rxw;
    task req(input [7:0] op, input [31:0] id, input [15:0] len);
        integer t;
        begin
            pre_state = dut.state; pre_id = dut.active_frame_id; pre_rxw = dut.rx_written; pre_txs = txs_n; pre_abt = abt_n; pre_rxs = rxs_n; pre_csin = csin_n; pre_loaded = dut.csi_loaded;
            rsp_n = 0; ack_n = 0; ack_after_start = 1; sq = sq + 16'd1;
            req_opcode <= op; req_seq <= sq; req_frame_id <= id; req_len <= len; req_valid <= 1'b1;
            t = 0;
            @(posedge clk); while (!req_ack) begin @(posedge clk); t = t + 1; if (t > 2000) fail("no req_ack"); end
            req_valid <= 1'b0; req_opcode <= 8'hxx; req_seq <= 16'hxxxx; req_frame_id <= 32'hxxxxxxxx; req_len <= 16'hxxxx;
            t = 0;
            @(posedge clk); while (rsp_busy || rsp_n == 0) begin @(posedge clk); t = t + 1; if (t > 5000) fail("no response"); end
            @(posedge clk);
            if (rsp_n != 1 || ack_n != 1) fail("not one rsp_start + one req_ack");
            if (!ack_after_start) fail("req_ack before rsp_start");
            if (c_op !== (op | 8'h80) || c_seq !== sq || c_fid !== id) fail("header echo");
            status = rb[0];
        end
    endtask
    task expect_status(input [7:0] st);
        begin if (status !== st || (st != 8'h00 && rlen != 1)) fail("status"); end
    endtask
    task expect_unchanged;
        begin
            if (dut.state !== pre_state || dut.active_frame_id !== pre_id) fail("state/active_frame_id changed");
            if (dut.rx_written !== pre_rxw) fail("rx_written changed");
            if (txs_n != pre_txs || abt_n != pre_abt || rxs_n != pre_rxs) fail("core pulsed on a rejected request");
            if (csin_n != pre_csin || dut.csi_loaded !== pre_loaded) fail("csi write or csi_loaded changed");
        end
    endtask
    task start_pl(input [31:0] s, input [7:0] f);
        begin pl[0] = s[7:0]; pl[1] = s[15:8]; pl[2] = s[23:16]; pl[3] = s[31:24]; pl[4] = f; end
    endtask
    // GET_STATUS and compare state, active_frame_id, tx_bytes, rx_written (= exp_rxw)
    task get_status(input [7:0] st, input [31:0] id, input [31:0] txb);
        begin
            req(8'h03, 32'd0, 16'd0);
            if (rlen != 18 || status !== 8'h00) fail("GET_STATUS length/status");
            if (rb[1] !== st) fail("GET_STATUS state");
            if ({rb[5], rb[4], rb[3], rb[2]} !== id) fail("GET_STATUS active_frame_id");
            if ({rb[9], rb[8], rb[7], rb[6]} !== txb) fail("GET_STATUS tx_bytes");
            if ({rb[13], rb[12], rb[11], rb[10]} !== exp_rxw) fail("GET_STATUS rx_written");
        end
    endtask
    task wait_tx_ready;
        integer t;
        begin
            t = 0;
            while (!u_core.tx_done) begin
                if (dut.state !== 3'd1) fail("left MAKE_TX before tx_done");
                @(posedge clk); t = t + 1; if (t > 5000) fail("no tx_done");
            end
            @(posedge clk); #1;
            if (dut.state !== 3'd2) fail("not TX_READY after tx_done");
        end
    endtask

    reg [31:0] cid;
    reg [7:0] cs [0:48];
    task srx_pl(input [7:0] mode, input [7:0] it, input [31:0] lam);
        begin pl[0] = mode; pl[1] = it; pl[2] = lam[7:0]; pl[3] = lam[15:8]; pl[4] = lam[23:16]; pl[5] = lam[31:24]; end
    endtask
    // SET_CSI payload: count, then per tap delay u16, reserved u16, phase_inc i32, I i16, Q i16
    task csi_tap(input integer k, input [15:0] d, input [31:0] ph, input [15:0] ii, input [15:0] qq);
        begin
            pl[1+12*k] = d[7:0]; pl[2+12*k] = d[15:8]; pl[3+12*k] = 8'h00; pl[4+12*k] = 8'h00;
            pl[5+12*k] = ph[7:0]; pl[6+12*k] = ph[15:8]; pl[7+12*k] = ph[23:16]; pl[8+12*k] = ph[31:24];
            pl[9+12*k] = ii[7:0]; pl[10+12*k] = ii[15:8]; pl[11+12*k] = qq[7:0]; pl[12+12*k] = qq[15:8];
        end
    endtask
    // frame to RX_READY: START_TX(flags), wait TX_READY, BEGIN_RX(cnt, timing), WRITE_RX in 512-byte chunks, COMMIT_RX
    task to_rx_ready_t(input [31:0] id, input [7:0] flags, input [31:0] cnt, input [15:0] tm);
        integer t; reg [31:0] off, nb;
        begin
            cid = id; exp_rxw = 0;
            start_pl(32'h1234_5678, flags); req(8'h02, id, 16'd5); expect_status(8'h00);
            t = 0; while (dut.state !== 3'd2) begin @(posedge clk); t = t + 1; if (t > 200) fail("no TX_READY"); end
            pl[0] = cnt[7:0]; pl[1] = cnt[15:8]; pl[2] = cnt[23:16]; pl[3] = cnt[31:24]; pl[4] = tm[7:0]; pl[5] = tm[15:8];
            req(8'h05, id, 16'd6); expect_status(8'h00);
            for (off = 0; off < 4 * cnt; off = off + nb) begin
                nb = (4 * cnt - off > 512) ? 512 : 4 * cnt - off;
                pl[0] = off[7:0]; pl[1] = off[15:8]; pl[2] = off[23:16]; pl[3] = off[31:24];
                req(8'h06, id, nb[15:0] + 16'd4); expect_status(8'h00);
            end
            req(8'h07, id, 16'd0); expect_status(8'h00);
            if (dut.state !== 3'd4) fail("not RX_READY");
        end
    endtask
    task to_rx_ready(input [31:0] id);
        begin to_rx_ready_t(id, 8'h00, 32'd176, 16'd0); end
    endtask
    // START_TX(flags), wait TX_READY (BEGIN_RX parameters are set by the caller)
    task to_tx_ready(input [31:0] id, input [7:0] flags);
        integer t;
        begin
            start_pl(32'h1234_5678, flags); req(8'h02, id, 16'd5); expect_status(8'h00);
            t = 0; while (dut.state !== 3'd2) begin @(posedge clk); t = t + 1; if (t > 200) fail("no TX_READY"); end
        end
    endtask
    task begin_rx(input [31:0] id, input [31:0] cnt, input [15:0] tm, input [7:0] st);
        begin
            pl[0] = cnt[7:0]; pl[1] = cnt[15:8]; pl[2] = cnt[23:16]; pl[3] = cnt[31:24]; pl[4] = tm[7:0]; pl[5] = tm[15:8];
            req(8'h05, id, 16'd6); expect_status(st);
            if (st != 8'h00) expect_unchanged;
        end
    endtask
    // READ_TAPS reply of n taps against cs[]
    task chk_taps(input integer n);
        integer k;
        begin
            req(8'h0D, cid, 16'd0); expect_status(8'h00);
            if (rlen != 2 + 12 * n || rb[1] !== n) fail("READ_TAPS count/len");
            for (k = 0; k < n; k = k + 1) begin
                if ({rb[2+12*k+1], rb[2+12*k]} !== {cs[2+12*k], cs[1+12*k]} || {rb[2+12*k+3], rb[2+12*k+2]} !== 16'd0) fail("READ_TAPS delay/reserved");
                if ({rb[2+12*k+7], rb[2+12*k+6], rb[2+12*k+5], rb[2+12*k+4]} !== {cs[8+12*k], cs[7+12*k], cs[6+12*k], cs[5+12*k]}) fail("READ_TAPS phase");
                if ({rb[2+12*k+9], rb[2+12*k+8], rb[2+12*k+11], rb[2+12*k+10]} !== {cs[10+12*k], cs[9+12*k], cs[12+12*k], cs[11+12*k]}) fail("READ_TAPS IQ");
            end
        end
    endtask
    task wait_done;
        integer t;
        begin
            t = 0;
            while (dut.state !== 3'd7) begin
                if (dut.state !== 3'd5) fail("left RUN_RX without DONE");
                @(posedge clk); t = t + 1; if (t > 200) fail("no DONE");
            end
        end
    endtask

    // second instance, CAPS=0, forced into RX_READY: SET_CSI must stop at BAD_ARG
    reg req0; reg [7:0] pl0;
    wire ack0, rs0;
    frame_ctrl #(.CAPS(8'h00)) dut0 (.clk(clk), .rst(rst), .req_valid(req0), .req_ack(ack0), .req_opcode(8'h08), .req_seq(16'd1),
        .req_frame_id(32'd0), .req_len(16'd13), .pl_rdata(pl0), .rsp_start(rs0), .rsp_busy(1'b0), .rb_ready(1'b1),
        .link_err_in(1'b0), .tx_busy(1'b0), .tx_done(1'b0), .tx_len(16'd0), .txr_rdata(32'd0), .rx_busy(1'b0), .rx_done(1'b0),
        .tap_rdata(80'd0), .tap_count(8'd0), .bits_checked(32'd0), .bit_errors(32'd0), .tx_cycles(32'd0), .rx_cycles(32'd0),
        .clip_tx(32'd0), .clip_rx(32'd0), .flags(32'd0), .cg_iters(8'd0), .sync_offset(16'd0));

    // CAPS bits as separate causes: bit1 off -> START_RX mode 2 BAD_ARG; bit0 off -> BEGIN_RX timing 0xFFFF BAD_ARG
    wire [7:0] a_brx, a_srx, b_brx, b_srx; wire a_done, b_done;
    g5_caps_probe #(.CAPS(8'h05), .TM(16'd0)) pa_i (.clk(clk), .rst(rst), .st_brx(a_brx), .st_srx(a_srx), .done(a_done));
    g5_caps_probe #(.CAPS(8'h06), .TM(16'hFFFF)) pb_i (.clk(clk), .rst(rst), .st_brx(b_brx), .st_srx(b_srx), .done(b_done));

    integer q, w;
    initial begin
        rst = 1; req_valid = 0; rsp_busy = 0; rb_ready = 0; link_err_in = 0; pl_rdata = 0; req0 = 0; pl0 = 8'd1;
        req_opcode = 0; req_seq = 0; req_frame_id = 0; req_len = 0; sq = 0; seed = 7; rlen = 0; rsp_n = 0; ack_n = 0;
        prev_v = 0; txs_n = 0; abt_n = 0; rxs_n = 0; csin_n = 0; ab_watch = 0; exp_rxw = 0;
        for (q = 0; q < 1024; q = q + 1) pl[q] = 8'h00;
        repeat (4) @(posedge clk); rst <= 0; repeat (2) @(posedge clk);

        // mode1_no_csi: CAPS[2] set but nothing loaded
        to_rx_ready(32'd1);
        srx_pl(8'd1, 8'd8, 32'h0000_0800); req(8'h09, 32'd1, 16'd6); expect_status(8'h02); expect_unchanged;

        // set_csi_bad: count 0, 5, wrong length, wrong frame id; each leaves state, csi_loaded and csi_we alone
        pl[0] = 8'd0; req(8'h08, 32'd1, 16'd1); expect_status(8'h02); expect_unchanged;
        pl[0] = 8'd5; req(8'h08, 32'd1, 16'd61); expect_status(8'h02); expect_unchanged;
        pl[0] = 8'd3; req(8'h08, 32'd1, 16'd38); expect_status(8'h02); expect_unchanged;
        pl[0] = 8'd3; req(8'h08, 32'd1, 16'd36); expect_status(8'h02); expect_unchanged;
        pl[0] = 8'd3; req(8'h08, 32'd2, 16'd37); expect_status(8'h03); expect_unchanged;

        // set_csi_3_taps, then START_RX mode 1, then READ_TAPS
        pl[0] = 8'd3;
        csi_tap(0, 16'd0, 32'h0000_0000, 16'h7FFF, 16'h0000);
        csi_tap(1, 16'd3, 32'hFFFF_F000, 16'hE000, 16'h1234);
        csi_tap(2, 16'd7, 32'h0001_2345, 16'h0800, 16'h8001);
        for (q = 0; q < 49; q = q + 1) cs[q] = pl[q];
        req(8'h08, 32'd1, 16'd37); expect_status(8'h00);
        if (rlen != 1 || csin_n != 3 || dut.csi_loaded !== 1'b1 || dut.state !== 3'd4) fail("SET_CSI effects");
        for (q = 0; q < 3; q = q + 1)
            if (u_core.tap[q] !== {pl[11+12*q+1], pl[11+12*q], pl[9+12*q+1], pl[9+12*q], pl[5+12*q+3], pl[5+12*q+2], pl[5+12*q+1], pl[5+12*q], pl[1+12*q+1], pl[1+12*q]})
                fail("stored tap");
        // a rejected START_RX (lambda 0) after a loaded CSI must still leave csi_loaded set
        srx_pl(8'd1, 8'd8, 32'd0); req(8'h09, 32'd1, 16'd6); expect_status(8'h02); expect_unchanged;
        srx_pl(8'd1, 8'd0, 32'h800); req(8'h09, 32'd1, 16'd6); expect_status(8'h02); expect_unchanged;
        srx_pl(8'd1, 8'd17, 32'h800); req(8'h09, 32'd1, 16'd6); expect_status(8'h02); expect_unchanged;
        srx_pl(8'd1, 8'd8, 32'h0000_0800); req(8'h09, 32'd1, 16'd6); expect_status(8'h00);
        if (cap_mode !== 2'd1 || cap_it !== 8'd8 || cap_lam !== 32'h800 || dut.state !== 3'd5) fail("START_RX mode 1");
        wait_done;
        chk_taps(3);
        req(8'h0B, 32'd1, 16'd0); expect_status(8'h00);
        if (dut.csi_loaded !== 1'b0) fail("RELEASE keeps csi_loaded");

        // csi_loaded cleared by RELEASE and by ABORT: next frame needs a new SET_CSI
        to_rx_ready(32'd2);
        srx_pl(8'd1, 8'd8, 32'h800); req(8'h09, 32'd2, 16'd6); expect_status(8'h02); expect_unchanged;
        pl[0] = 8'd1; csi_tap(0, 16'd1, 32'd5, 16'd6, 16'd7); req(8'h08, 32'd2, 16'd13); expect_status(8'h00);
        if (dut.csi_loaded !== 1'b1) fail("csi_loaded after 1 tap");
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);
        if (dut.csi_loaded !== 1'b0) fail("ABORT keeps csi_loaded");
        to_rx_ready(32'd3);
        srx_pl(8'd1, 8'd8, 32'h800); req(8'h09, 32'd3, 16'd6); expect_status(8'h02); expect_unchanged;
        // set_csi_bad_state: SET_CSI in LOAD_RX is BAD_STATE
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);
        start_pl(32'h1234_5678, 8'h00); req(8'h02, 32'd4, 16'd5); expect_status(8'h00);
        while (dut.state !== 3'd2) @(posedge clk);
        pl[0] = 8'd176; pl[1] = 8'd0; pl[2] = 8'd0; pl[3] = 8'd0; pl[4] = 8'd0; pl[5] = 8'd0; req(8'h05, 32'd4, 16'd6); expect_status(8'h00);
        if (dut.state !== 3'd3) fail("not LOAD_RX");
        pl[0] = 8'd1; req(8'h08, 32'd4, 16'd13); expect_status(8'h01); expect_unchanged;
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);

        // set_csi_4_taps; a rejected SET_CSI (count 5) after a good load keeps csi_loaded; mode 1; READ_TAPS count 4
        to_rx_ready(32'd6);
        pl[0] = 8'd4;
        csi_tap(0, 16'd0, 32'h0000_0001, 16'h7FFF, 16'h0001);
        csi_tap(1, 16'd1, 32'hFFFF_F000, 16'hE000, 16'h1234);
        csi_tap(2, 16'd2, 32'h0001_2345, 16'h0800, 16'h8001);
        csi_tap(3, 16'd5, 32'h8000_0001, 16'h0123, 16'hFEDC);
        for (q = 0; q < 49; q = q + 1) cs[q] = pl[q];
        req(8'h08, 32'd6, 16'd49); expect_status(8'h00);
        if (csin_n < 4 || dut.csi_loaded !== 1'b1 || dut.csi_count !== 3'd4) fail("SET_CSI 4 taps");
        pl[0] = 8'd5; req(8'h08, 32'd6, 16'd61); expect_status(8'h02); expect_unchanged;
        if (dut.csi_loaded !== 1'b1) fail("rejected SET_CSI cleared csi_loaded");
        for (q = 0; q < 49; q = q + 1) pl[q] = cs[q];
        srx_pl(8'd1, 8'd8, 32'h800); req(8'h09, 32'd6, 16'd6); expect_status(8'h00);
        wait_done; chk_taps(4);
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);

        // G6 (CAPS = 07, TRAIN_EN = 1)
        // start_tx_train: flags 1 accepted, tx_bytes = 4 * (144 + 4096); flags 0 accepted too; flags 0x02 rejected
        start_pl(32'h1234_5678, 8'h02); req(8'h02, 32'd7, 16'd5); expect_status(8'h02); expect_unchanged;
        to_tx_ready(32'd7, 8'h01);
        if (dut.train !== 1'b1) fail("train not stored");
        exp_rxw = 0; get_status(8'd2, 32'd7, 32'd16960);
        // begin_rx_ffff: sample_count 4272 with timing 0xFFFF; 4271 and timing 17 rejected
        begin_rx(32'd7, 32'd4271, 16'hFFFF, 8'h02);
        begin_rx(32'd7, 32'd4272, 16'd17, 8'h02);
        begin_rx(32'd7, 32'd4272, 16'hFFFF, 8'h00);
        if (dut.timing !== 16'hFFFF) fail("timing not stored");
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);
        // ffff_without_train
        to_tx_ready(32'd8, 8'h00);
        begin_rx(32'd8, 32'd176, 16'hFFFF, 8'h02);
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);
        // mode2_ok: full train frame, START_RX mode 2, READ_TAPS count 2
        to_rx_ready_t(32'd9, 8'h01, 32'd4272, 16'hFFFF);
        srx_pl(8'd2, 8'd0, 32'h800); req(8'h09, 32'd9, 16'd6); expect_status(8'h02); expect_unchanged;
        srx_pl(8'd2, 8'd8, 32'd0); req(8'h09, 32'd9, 16'd6); expect_status(8'h02); expect_unchanged;
        srx_pl(8'd2, 8'd8, 32'h800); req(8'h09, 32'd9, 16'd6); expect_status(8'h00);
        if (cap_mode !== 2'd2 || cap_tm !== 16'hFFFF || cap_it !== 8'd8 || cap_lam !== 32'h800 || dut.state !== 3'd5) fail("START_RX mode 2");
        wait_done;
        req(8'h0D, 32'd9, 16'd0); expect_status(8'h00);
        if (rlen != 26 || rb[1] !== 8'd2) fail("READ_TAPS mode 2 count");
        req(8'h0B, 32'd9, 16'd0); expect_status(8'h00);
        // mode2_no_train: train = 0 frame
        to_rx_ready(32'd10);
        srx_pl(8'd2, 8'd8, 32'h800); req(8'h09, 32'd10, 16'd6); expect_status(8'h02); expect_unchanged;
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);

        // caps0_still_rejects
        @(posedge clk); dut0.fsm_state = 3'd4; @(posedge clk);
        req0 = 1; w = 0;
        while (!ack0) begin @(posedge clk); w = w + 1; if (w > 50) fail("dut0 no response"); end
        req0 <= 1'b0;
        if (dut0.st !== 8'd2 || dut0.csi_we !== 1'b0) fail("CAPS=0 SET_CSI not BAD_ARG");

        // caps_bit_causes
        w = 0; while (!(a_done && b_done)) begin @(posedge clk); w = w + 1; if (w > 2000) fail("caps probe stuck"); end
        if (a_brx !== 8'd0 || a_srx !== 8'd2) fail("CAPS[1]=0 mode 2 not BAD_ARG");
        if (b_brx !== 8'd2) fail("CAPS[0]=0 timing FFFF not BAD_ARG");

        $display("PASS tb_frame_ctrl_g5 set_csi_3_taps mode1_no_csi set_csi_bad start_rx_mode1_bad csi_loaded_cleared set_csi_bad_state caps0_still_rejects set_csi_4_taps csi_loaded_kept start_tx_train begin_rx_ffff ffff_without_train mode2_ok mode2_no_train caps_bit_causes");
        $finish;
    end
endmodule
