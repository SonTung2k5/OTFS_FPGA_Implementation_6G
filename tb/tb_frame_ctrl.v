// Run: iverilog -g2001 -I tb -o build/tb_frame_ctrl.vvp tb/tb_frame_ctrl.v rtl/board/frame_ctrl.v rtl/common/*.v rtl/tx/*.v rtl/rx/*.v && vvp -N build/tb_frame_ctrl.vvp
`timescale 1ns/1ps
module tb_frame_ctrl;
    localparam M = 16, N = 8, LCP = 2;
    localparam TXAW = $clog2(N * (M + LCP)), RXAW = $clog2(N * (M + LCP) + 32);
    reg clk, rst;
    initial clk = 0;
    always #10 clk = ~clk;

    // TB plays packet_endpoint; frame_ctrl drives the real otfs_core (P0)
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

    frame_ctrl #(.PROFILE_ID(0), .CAPS(8'h00), .M(M), .N(N), .LCP(LCP), .TRAIN_EN(0)) dut (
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

    otfs_core #(.M(M), .N(N), .LCP(LCP)) u_core (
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
    integer txs_n, abt_n, rxs_n, ab_cyc; reg ab_watch, ab_busy;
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
        if (rx_start) begin rxs_n = rxs_n + 1; cap_mode = rx_mode; cap_tm = rx_timing; cap_it = rx_max_iters; cap_lam = rx_lambda_q16; end
        if (ab_watch) begin ab_cyc = ab_cyc + 1; if (!u_core.tx_busy) ab_watch = 0; end
        if (core_abort) begin abt_n = abt_n + 1; ab_cyc = 0; ab_watch = 1; ab_busy = u_core.tx_busy; end
    end

    // req(op, id, len): payload already in pl[]; returns status and rb[0..rlen-1] (rb[0] = status)
    reg [7:0] status; reg [15:0] sq;
    reg [2:0] pre_state; reg [31:0] pre_id; integer pre_txs, pre_abt, pre_rxs; reg [31:0] pre_rxw, exp_rxw;
    task req(input [7:0] op, input [31:0] id, input [15:0] len);
        integer t;
        begin
            pre_state = dut.state; pre_id = dut.active_frame_id; pre_rxw = dut.rx_written; pre_txs = txs_n; pre_abt = abt_n; pre_rxs = rxs_n;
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

    // READ_TX request: payload = offset u32 LE, length u16 LE
    task rd_pl(input [31:0] off, input [15:0] ln);
        begin
            pl[0] = off[7:0]; pl[1] = off[15:8]; pl[2] = off[23:16]; pl[3] = off[31:24];
            pl[4] = ln[7:0]; pl[5] = ln[15:8];
        end
    endtask
    // READ_TX(off, ln) must answer OK with echoed offset and every sample byte equal to u_core.u_tx_ram
    reg [31:0] cid;                              // frame id used by read_chk / wr_chk / ff_*
    reg [7:0] gotb [0:575]; integer zr, zg, ck;
    reg [31:0] smp;
    task read_chk(input [31:0] off, input [15:0] ln, input integer base);
        integer j, k;
        begin
            rd_pl(off, ln); req(8'h04, cid, 16'd6); expect_status(8'h00);
            if (rlen != 5 + ln) fail("READ_TX rsp_len");
            if ({rb[4], rb[3], rb[2], rb[1]} !== off) fail("READ_TX offset echo");
            for (j = 0; j < ln; j = j + 1) begin
                k = (off + j) / 4;
                smp = u_core.tx_ram.mem[k];
                if (rb[5 + j] !== smp[8*((off + j) % 4) +: 8]) fail("READ_TX data byte");
                gotb[base + j] = rb[5 + j];
            end
        end
    endtask

    // BEGIN_RX payload: sample_count u32 LE, timing u16 LE
    task brx_pl(input [31:0] sc, input [15:0] tm);
        begin
            pl[0] = sc[7:0]; pl[1] = sc[15:8]; pl[2] = sc[23:16]; pl[3] = sc[31:24]; pl[4] = tm[7:0]; pl[5] = tm[15:8];
        end
    endtask
    // WRITE_RX: payload = offset u32 LE + ln bytes of ex[off..] (ex filled by ex_fill)
    reg [7:0] ex [0:703];
    reg [31:0] rxsnap [0:175];
    task ex_fill(input zero);
        integer k;
        begin for (k = 0; k < 704; k = k + 1) ex[k] = zero ? 8'h00 : $random(seed); end
    endtask
    task wr_pl(input [31:0] off, input integer ln);
        integer k;
        begin
            pl[0] = off[7:0]; pl[1] = off[15:8]; pl[2] = off[23:16]; pl[3] = off[31:24];
            for (k = 0; k < ln; k = k + 1) pl[4 + k] = ex[off + k];
        end
    endtask
    // WRITE_RX ok: OK, next_offset = off + ln, rx_ram words match ex
    task wr_chk(input [31:0] off, input integer ln);
        integer k;
        begin
            wr_pl(off, ln); req(8'h06, cid, 16'd4 + ln); expect_status(8'h00);
            if (rlen != 5 || {rb[4], rb[3], rb[2], rb[1]} !== off + ln) fail("WRITE_RX next_offset");
            exp_rxw = off + ln;
            for (k = 0; k < ln; k = k + 4)
                if (u_core.rx_ram.mem[(off + k) / 4] !== {ex[off+k+3], ex[off+k+2], ex[off+k+1], ex[off+k]}) fail("rx_ram word");
        end
    endtask

    // START_RX payload: mode u8, max_iters u8, lambda_q16 u32 LE
    task srx_pl(input [7:0] mode, input [7:0] it, input [31:0] lam);
        begin pl[0] = mode; pl[1] = it; pl[2] = lam[7:0]; pl[3] = lam[15:8]; pl[4] = lam[23:16]; pl[5] = lam[31:24]; end
    endtask
    function [31:0] rbw(input integer o);   // u32 LE at rb[o]
        rbw = {rb[o+3], rb[o+2], rb[o+1], rb[o]};
    endfunction
    // wait for DONE (state 7) after START_RX
    task wait_done;
        integer t;
        begin
            t = 0;
            while (dut.state !== 3'd7) begin
                if (dut.state !== 3'd5) fail("left RUN_RX without DONE");
                @(posedge clk); t = t + 1; if (t > 20000) fail("no DONE");
            end
        end
    endtask
    // READ_RESULT in DONE: bits_checked 256, errors ne (0 or 1), flags 0, sync_offset sy, cycles > 0
    task chk_result(input [31:0] errs, input [15:0] sy);
        begin
            req(8'h0A, cid, 16'd0); expect_status(8'h00);
            if (rlen != 33) fail("READ_RESULT rsp_len");
            if (rbw(1) !== 32'd256 || rbw(5) !== errs) fail("bits_checked/bit_errors");
            if (rbw(9) == 0 || rbw(13) == 0) fail("tx_cycles/rx_cycles zero");
            if (rbw(9) !== tx_cycles || rbw(13) !== rx_cycles || rbw(17) !== clip_tx || rbw(21) !== clip_rx) fail("result fields vs core");
            if (rbw(25) !== 32'd0 || rb[29] !== cg_iters || rb[30] !== tap_count || {rb[32], rb[31]} !== sy) fail("flags/cg/tap/sync");
        end
    endtask
    // frame through BEGIN_RX: START_TX(sd), READ_TX x2 into gotb, BEGIN_RX(176,tm); ex = gotb placed at sample tm, zeros elsewhere
    task ff_begin(input [31:0] id, input [31:0] sd, input [15:0] tm);
        integer k;
        begin
            cid = id; exp_rxw = 0;
            start_pl(sd, 8'h00); req(8'h02, id, 16'd5); expect_status(8'h00);
            wait_tx_ready;
            ck = 0;
            rd_pl(0, 16'd512);   req(8'h04, id, 16'd6); expect_status(8'h00);
            for (k = 0; k < 512; k = k + 1) gotb[k] = rb[5 + k];
            rd_pl(512, 16'd64);  req(8'h04, id, 16'd6); expect_status(8'h00);
            for (k = 0; k < 64; k = k + 1) gotb[512 + k] = rb[5 + k];
            for (k = 0; k < 704; k = k + 1) ex[k] = (k >= 4 * tm && k < 4 * tm + 576) ? gotb[k - 4 * tm] : 8'h00;
            brx_pl(32'd176, tm); req(8'h05, id, 16'd6); expect_status(8'h00);
        end
    endtask
    task ff_load;
        begin wr_chk(0, 512); wr_chk(512, 192); req(8'h07, cid, 16'd0); expect_status(8'h00); end
    endtask
    // START_RX mode 0 (iters it, lambda lam) -> RUN_RX (busy check) -> DONE
    task ff_run(input [7:0] it, input [31:0] lam);
        begin
            srx_pl(8'd0, it, lam); req(8'h09, cid, 16'd6); expect_status(8'h00);
            if (rlen != 1 || rxs_n != pre_rxs + 1) fail("START_RX rsp_len / rx_start pulse");
            if (dut.state !== 3'd5 || !u_core.rx_busy) fail("not RUN_RX after START_RX");
            req(8'h0A, cid, 16'd0); expect_status(8'h05); expect_unchanged;   // busy_in_run_rx
            wait_done;
        end
    endtask

    // fake tap RAM, 1-cycle read: tap k = {Q 7k80, I 5k60, phase_inc 40+k 30+k 20+k A0+k, delay 10+k D0+k}
    reg [79:0] tapq;
    always @(posedge clk) tapq <= {8'h70 + {6'd0, tap_raddr}, 8'h80 + {6'd0, tap_raddr}, 8'h50 + {6'd0, tap_raddr}, 8'h60 + {6'd0, tap_raddr},
                                   8'h40 + {6'd0, tap_raddr}, 8'h30 + {6'd0, tap_raddr}, 8'h20 + {6'd0, tap_raddr}, 8'hA0 + {6'd0, tap_raddr},
                                   8'h10 + {6'd0, tap_raddr}, 8'hD0 + {6'd0, tap_raddr}};
    integer q;
    reg [31:0] txref [0:143];
    initial begin
        seed = 21; cid = 32'd3; sq = 0; exp_rxw = 0; txs_n = 0; abt_n = 0; rxs_n = 0; ab_watch = 0;
        rst = 1; req_valid = 0; rsp_busy = 0; rb_ready = 0; link_err_in = 0; prev_v = 0;
        repeat (5) @(posedge clk); #1 rst = 0;
        if (state !== 3'd0 || dut.active_frame_id !== 32'd0 || core_abort || tx_start) fail("reset values");

        // START_TX parameter errors in IDLE
        start_pl(32'd0, 8'h00);        req(8'h02, 32'd1, 16'd5); expect_status(8'h02); expect_unchanged; // start_tx_seed0
        start_pl(32'h12345678, 8'h02); req(8'h02, 32'd1, 16'd5); expect_status(8'h02); expect_unchanged; // start_tx_flags2
        start_pl(32'h12345678, 8'h01); req(8'h02, 32'd1, 16'd5); expect_status(8'h02); expect_unchanged; // start_tx_train_no_en
        start_pl(32'h12345678, 8'h00); req(8'h02, 32'd0, 16'd5); expect_status(8'h03); expect_unchanged; // start_tx_id0
        start_pl(32'h12345678, 8'h00); req(8'h02, 32'd1, 16'd4); expect_status(8'h02); expect_unchanged; // start_tx_len4
        // unknown_op
        req(8'h0E, 32'd0, 16'd0); expect_status(8'h02); expect_unchanged;
        req(8'h81, 32'd0, 16'd0); expect_status(8'h02); expect_unchanged;

        // start_tx_ok: OK at once, state 1 while the core runs
        start_pl(32'h12345678, 8'h00); req(8'h02, 32'd1, 16'd5); expect_status(8'h00);
        if (rlen != 1 || txs_n != pre_txs + 1) fail("START_TX rsp_len / tx_start pulse");
        if (dut.state !== 3'd1 || dut.active_frame_id !== 32'd1 || !u_core.tx_busy) fail("not MAKE_TX");
        if (u_core.tx_seed !== 32'h12345678 || u_core.tx_train !== 1'b0) fail("tx_seed/tx_train");
        // get_status_make_tx
        get_status(8'd1, 32'd1, 32'd0);
        if (!u_core.tx_busy) fail("core finished too early for the test");
        // busy_in_make_tx
        pl[0] = 0; pl[1] = 0; pl[2] = 0; pl[3] = 0; pl[4] = 8'h40; pl[5] = 0;
        req(8'h04, 32'd1, 16'd6); expect_status(8'h05); expect_unchanged;
        wait_tx_ready;
        get_status(8'd2, 32'd1, 32'd576);
        // 144 TX samples of seed 0x12345678 (P0) must equal the committed tb/vectors/g4/tx_dump.hex (source of
        // gen_vectors.py g4 until Huy's tb/vectors/p0/tx_iq.hex exists). To regenerate: cp build/tx_dump.hex tb/vectors/g4/
        // then python3 tb/gen_vectors.py g4. build/ exists: the runner and the Run line both write build/*.vvp first.
        $writememh("build/tx_dump.hex", u_core.tx_ram.mem, 0, 143);
        $readmemh("tb/vectors/g4/tx_dump.hex", txref);
        for (q = 0; q < 144; q = q + 1) if (txref[q] !== u_core.tx_ram.mem[q]) fail("tx_ram vs tb/vectors/g4/tx_dump.hex");
        if (dut.tx_bytes !== 32'd576) fail("tx_bytes");

        // start_tx_twice, release_wrong_state
        start_pl(32'h1, 8'h00); req(8'h02, 32'd2, 16'd5); expect_status(8'h01); expect_unchanged;
        req(8'h0B, 32'd1, 16'd0); expect_status(8'h01); expect_unchanged;

        // abort_from_tx_ready
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);
        if (rlen != 1 || abt_n != pre_abt + 1) fail("ABORT rsp_len / core_abort pulse");
        if (dut.state !== 3'd0 || dut.active_frame_id !== 32'd0) fail("ABORT did not clear");
        get_status(8'd0, 32'd0, 32'd0);
        // read_tx_wrong_state in IDLE (id 1 mismatches active id 0 -> 03; id 0 matches, state -> 01)
        if (dut.state !== 3'd0) fail("not IDLE");
        rd_pl(0, 16'd4); req(8'h04, 32'd1, 16'd6); expect_status(8'h03); expect_unchanged;
        rd_pl(0, 16'd4); req(8'h04, 32'd0, 16'd6); expect_status(8'h01); expect_unchanged;
        req(8'h0C, 32'd1, 16'd0); expect_status(8'h03); expect_unchanged;

        // abort_in_make_tx
        start_pl(32'hCAFEF00D, 8'h00); req(8'h02, 32'd2, 16'd5); expect_status(8'h00);
        if (!u_core.tx_busy) fail("core not busy before ABORT");
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);
        if (!ab_busy || ab_watch || ab_cyc > 4) fail("tx_busy not cleared within 4 cycles");
        if (dut.state !== 3'd0 || dut.active_frame_id !== 32'd0) fail("ABORT in MAKE_TX did not clear");
        start_pl(32'h12345678, 8'h00); req(8'h02, 32'd3, 16'd5); expect_status(8'h00);
        wait_tx_ready;
        get_status(8'd2, 32'd3, 32'd576);

        // READ_TX in TX_READY
        get_status(8'd2, 32'd3, 32'd576);
        // read_tx_len_field, then bad offset/length, each BAD_OFFSET (04) and unchanged
        rd_pl(0, 16'd4); req(8'h04, 32'd3, 16'd5); expect_status(8'h02); expect_unchanged;
        rd_pl(2, 16'd4);   req(8'h04, 32'd3, 16'd6); expect_status(8'h04); expect_unchanged;
        rd_pl(0, 16'd6);   req(8'h04, 32'd3, 16'd6); expect_status(8'h04); expect_unchanged;
        rd_pl(0, 16'd0);   req(8'h04, 32'd3, 16'd6); expect_status(8'h04); expect_unchanged;
        rd_pl(0, 16'd516); req(8'h04, 32'd3, 16'd6); expect_status(8'h04); expect_unchanged;
        rd_pl(512, 16'd128); req(8'h04, 32'd3, 16'd6); expect_status(8'h04); expect_unchanged;
        rd_pl(0, 16'd4);   req(8'h04, 32'd2, 16'd6); expect_status(8'h03); expect_unchanged;
        // read_tx_two_chunks
        read_chk(0, 16'd512, 0);
        read_chk(512, 16'd64, 512);
        read_chk(572, 16'd4, 0);                 // last sample alone
        // read_tx_zero_bytes: zero bytes of the 576 read-back vs the RAM
        read_chk(0, 16'd512, 0); read_chk(512, 16'd64, 512);
        zr = 0; zg = 0;
        for (q = 0; q < 144; q = q + 1) begin
            smp = u_core.tx_ram.mem[q];
            zr = zr + (smp[7:0] == 0) + (smp[15:8] == 0) + (smp[23:16] == 0) + (smp[31:24] == 0);
        end
        for (q = 0; q < 576; q = q + 1) zg = zg + (gotb[q] == 8'h00);
        if (zr != zg) fail("zero byte count");
        if (zr == 0) $display("NOTE: tx_ram has no 0x00 byte, zero check is weak");
        // write_rx / commit_rx / start_rx / read_result / read_taps / set_csi in TX_READY: wrong state (01)
        wr_pl(0, 4);     req(8'h06, 32'd3, 16'd8); expect_status(8'h01); expect_unchanged;
        req(8'h07, 32'd3, 16'd0); expect_status(8'h01); expect_unchanged;
        srx_pl(8'd0, 8'd0, 32'd0); req(8'h09, 32'd3, 16'd6); expect_status(8'h01); expect_unchanged;
        req(8'h0A, 32'd3, 16'd0); expect_status(8'h01); expect_unchanged;
        req(8'h0D, 32'd3, 16'd0); expect_status(8'h01); expect_unchanged;
        // begin_rx_bad: each 02 and unchanged
        brx_pl(32'd175, 16'd0);      req(8'h05, 32'd3, 16'd6); expect_status(8'h02); expect_unchanged;
        brx_pl(32'd176, 16'd17);     req(8'h05, 32'd3, 16'd6); expect_status(8'h02); expect_unchanged;
        brx_pl(32'd176, 16'hFFFF);   req(8'h05, 32'd3, 16'd6); expect_status(8'h02); expect_unchanged;
        // begin_rx_ok
        exp_rxw = 0;
        brx_pl(32'd176, 16'd0);      req(8'h05, 32'd3, 16'd6); expect_status(8'h00);
        if (rlen != 1 || dut.state !== 3'd3 || dut.rx_written !== 32'd0 || dut.rx_count !== 32'd176) fail("BEGIN_RX accept");
        get_status(8'd3, 32'd3, 32'd576);
        // read_tx_wrong_state in LOAD_RX (real path)
        rd_pl(0, 16'd4); req(8'h04, 32'd3, 16'd6); expect_status(8'h01); expect_unchanged;
        brx_pl(32'd176, 16'd0);      req(8'h05, 32'd3, 16'd6); expect_status(8'h01); expect_unchanged;
        // start_rx_bad_state: START_RX / READ_RESULT / READ_TAPS / SET_CSI in LOAD_RX
        srx_pl(8'd0, 8'd0, 32'd0); req(8'h09, 32'd3, 16'd6); expect_status(8'h01); expect_unchanged;
        req(8'h0A, 32'd3, 16'd0); expect_status(8'h01); expect_unchanged;
        req(8'h0D, 32'd3, 16'd0); expect_status(8'h01); expect_unchanged;
        req(8'h08, 32'd3, 16'd13); expect_status(8'h01); expect_unchanged;
        // write_rx bad: 04 (unchanged incl. rx_written and rx_ram)
        ex_fill(0);
        for (q = 0; q < 176; q = q + 1) rxsnap[q] = u_core.rx_ram.mem[q];
        wr_pl(0, 512);   req(8'h06, 32'd3, 16'd3); expect_status(8'h02); expect_unchanged;    // req_len 3 < 4
        req(8'h06, 32'd3, 16'd0); expect_status(8'h02); expect_unchanged;                     // req_len 0
        wr_pl(4, 512);   req(8'h06, 32'd3, 16'd516); expect_status(8'h04); expect_unchanged;  // out of order
        wr_pl(0, 6);     req(8'h06, 32'd3, 16'd10);  expect_status(8'h04); expect_unchanged;  // len 6
        wr_pl(0, 0);     req(8'h06, 32'd3, 16'd4);   expect_status(8'h04); expect_unchanged;  // len 0
        wr_pl(0, 516);   req(8'h06, 32'd3, 16'd520); expect_status(8'h04); expect_unchanged;  // len 516
        wr_pl(0, 512);   req(8'h06, 32'd3, 16'd515); expect_status(8'h04); expect_unchanged;  // len 511
        for (q = 0; q < 176; q = q + 1) if (u_core.rx_ram.mem[q] !== rxsnap[q]) fail("rx_ram changed by bad WRITE_RX");
        // commit before anything is written: 01
        req(8'h07, 32'd3, 16'd0); expect_status(8'h01); expect_unchanged;
        // write_rx_two_chunks
        wr_chk(0, 512);
        wr_pl(512, 256); req(8'h06, 32'd3, 16'd260); expect_status(8'h04); expect_unchanged;  // 768 > 704
        // commit_short
        req(8'h07, 32'd3, 16'd0); expect_status(8'h01); expect_unchanged;
        wr_chk(512, 192);
        wr_pl(704, 4);   req(8'h06, 32'd3, 16'd8); expect_status(8'h04); expect_unchanged;   // past the end
        req(8'h07, 32'd3, 16'd0); expect_status(8'h00);
        if (rlen != 1 || dut.state !== 3'd4) fail("COMMIT_RX accept");
        get_status(8'd4, 32'd3, 32'd576);
        // write_rx_after_commit
        wr_pl(704, 4);   req(8'h06, 32'd3, 16'd8); expect_status(8'h01); expect_unchanged;
        // second frame: all-zero 512-byte chunk over the old random contents, then random 192
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00); exp_rxw = 0;
        start_pl(32'h12345678, 8'h00); req(8'h02, 32'd3, 16'd5); expect_status(8'h00);
        wait_tx_ready;
        brx_pl(32'd176, 16'd16);     req(8'h05, 32'd3, 16'd6); expect_status(8'h00);
        if (dut.timing !== 16'd16) fail("timing");
        ex_fill(1); wr_chk(0, 512);
        for (q = 0; q < 128; q = q + 1) if (u_core.rx_ram.mem[q] !== 32'd0) fail("zero chunk not zero");
        ex_fill(0); wr_chk(512, 192);
        req(8'h07, 32'd3, 16'd0); expect_status(8'h00);
        if (dut.state !== 3'd4 || dut.rx_written !== 32'd704) fail("second COMMIT_RX");

        // RX_READY (frame 3, CAPS=0): read_result_wrong_state, set_csi_caps0, start_rx_bad, then abort
        req(8'h0A, 32'd3, 16'd0); expect_status(8'h01); expect_unchanged;
        req(8'h0D, 32'd3, 16'd0); expect_status(8'h01); expect_unchanged;
        pl[0] = 8'd1; req(8'h08, 32'd3, 16'd13); expect_status(8'h02); expect_unchanged;     // set_csi_caps0
        req(8'h08, 32'd0, 16'd13); expect_status(8'h03); expect_unchanged;                   // id rule first
        srx_pl(8'd1, 8'd4, 32'h0001_0000); req(8'h09, 32'd3, 16'd6); expect_status(8'h02); expect_unchanged;  // mode 1, CAPS=0
        srx_pl(8'd2, 8'd4, 32'h0001_0000); req(8'h09, 32'd3, 16'd6); expect_status(8'h02); expect_unchanged;  // mode 2, CAPS=0
        srx_pl(8'd3, 8'd4, 32'h0001_0000); req(8'h09, 32'd3, 16'd6); expect_status(8'h02); expect_unchanged;  // mode 3
        srx_pl(8'd0, 8'd0, 32'd0);         req(8'h09, 32'd3, 16'd5); expect_status(8'h02); expect_unchanged;  // req_len 5
        srx_pl(8'd0, 8'd0, 32'd0);         req(8'h09, 32'd2, 16'd6); expect_status(8'h03); expect_unchanged;  // frame id
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);

        // full_frame_identity: id 1
        ff_begin(32'd1, 32'h12345678, 16'd0); ff_load; ff_run(8'd0, 32'd0);
        get_status(8'd7, 32'd1, 32'd576);
        chk_result(32'd0, 16'd0);
        // read_taps_mode0: count 0
        req(8'h0D, 32'd1, 16'd0); expect_status(8'h00);
        if (rlen != 2 || rb[1] !== 8'd0) fail("READ_TAPS mode 0");
        req(8'h0D, 32'd1, 16'd1); expect_status(8'h02); expect_unchanged;
        // wrong state in DONE
        srx_pl(8'd0, 8'd0, 32'd0); req(8'h09, 32'd1, 16'd6); expect_status(8'h01); expect_unchanged;
        req(8'h07, 32'd1, 16'd0); expect_status(8'h01); expect_unchanged;
        // two_frames: RELEASE, then id 2 with another seed
        req(8'h0B, 32'd1, 16'd0); expect_status(8'h00);
        if (dut.state !== 3'd0 || dut.active_frame_id !== 32'd0) fail("RELEASE did not clear");
        exp_rxw = 0;
        get_status(8'd0, 32'd0, 32'd0);
        ff_begin(32'd2, 32'hA5C3_0F11, 16'd0); ff_load; ff_run(8'd0, 32'd0); chk_result(32'd0, 16'd0);
        req(8'h0B, 32'd2, 16'd0); expect_status(8'h00); exp_rxw = 0;
        get_status(8'd0, 32'd0, 32'd0);
        // abort_mid_load_rx: stop after one WRITE_RX, ABORT, then frame 3 in full
        ff_begin(32'd3, 32'h00C0FFEE, 16'd0); wr_chk(0, 512);
        req(8'h0C, 32'd0, 16'd0); expect_status(8'h00);
        if (dut.state !== 3'd0 || dut.rx_written !== 32'd0) fail("ABORT in LOAD_RX");
        exp_rxw = 0;
        get_status(8'd0, 32'd0, 32'd0);
        ff_begin(32'd3, 32'h00C0FFEE, 16'd0); ff_load; ff_run(8'd0, 32'd0); chk_result(32'd0, 16'd0);
        req(8'h0B, 32'd3, 16'd0); expect_status(8'h00);
        // errored_frame: inject_err forced for the RX run -> one bit error
        ff_begin(32'd4, 32'h13579BDF, 16'd0); ff_load;
        force u_core.inject_err = 1'b1;
        ff_run(8'd0, 32'd0);
        release u_core.inject_err;
        chk_result(32'd1, 16'd0);
        // read_taps_layout: fake 1-cycle tap RAM behind the core's (stub) tap port; count 6 clamps to 4
        force u_core.tap_count = 8'd6; force u_core.tap_rdata = tapq;
        req(8'h0D, 32'd4, 16'd0); expect_status(8'h00);
        if (rlen != 50 || rb[1] !== 8'd4) fail("READ_TAPS count/len");
        for (q = 0; q < 4; q = q + 1) begin
            if ({rb[2+12*q+1], rb[2+12*q]} !== {8'h10 + q[7:0], 8'hD0 + q[7:0]} || {rb[2+12*q+3], rb[2+12*q+2]} !== 16'd0 ||
                {rb[2+12*q+7], rb[2+12*q+6], rb[2+12*q+5], rb[2+12*q+4]} !== {8'h40 + q[7:0], 8'h30 + q[7:0], 8'h20 + q[7:0], 8'hA0 + q[7:0]} ||
                {rb[2+12*q+9], rb[2+12*q+8]} !== {8'h50 + q[7:0], 8'h60 + q[7:0]} || {rb[2+12*q+11], rb[2+12*q+10]} !== {8'h70 + q[7:0], 8'h80 + q[7:0]})
                fail("READ_TAPS tap layout");
        end
        force u_core.tap_count = 8'd2;
        req(8'h0D, 32'd4, 16'd0); expect_status(8'h00);
        if (rlen != 26 || rb[1] !== 8'd2) fail("READ_TAPS count 2");
        release u_core.tap_count; release u_core.tap_rdata;
        req(8'h0B, 32'd4, 16'd0); expect_status(8'h00);
        // rx_params_timing16: BEGIN_RX timing 16 (frame shifted by 16 samples), START_RX mode 0 with iters/lambda set
        ff_begin(32'd5, 32'h12345678, 16'd16); ff_load; ff_run(8'd7, 32'h0001_2345);
        if (cap_mode !== 2'd0 || cap_tm !== 16'd16 || cap_it !== 8'd7 || cap_lam !== 32'h0001_2345) fail("core RX ports at rx_start");
        chk_result(32'd0, 16'd16);
        req(8'h0B, 32'd5, 16'd0); expect_status(8'h00);

        $display("PASS tb_frame_ctrl full_frame_identity read_taps_mode0 two_frames abort_mid_load_rx start_rx_bad read_result_wrong_state busy_in_run_rx set_csi_caps0 errored_frame read_taps_layout read_tx_two_chunks read_tx_zero_bytes read_tx_bad_offsets read_tx_wrong_state read_tx_len_field start_tx_ok get_status_make_tx busy_in_make_tx start_tx_seed0 start_tx_flags2 start_tx_train_no_en start_tx_id0 start_tx_len4 start_tx_twice release_wrong_state abort_from_tx_ready abort_in_make_tx unknown_op begin_rx_ok begin_rx_bad write_rx_two_chunks write_rx_all_zero_chunk write_rx_bad commit_short write_rx_after_commit rx_params_timing16");
        $finish;
    end
endmodule
