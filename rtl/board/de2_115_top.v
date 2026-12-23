// de2_115_top (spec 8.3): UART -> rxfifo -> packet_endpoint <-> frame_ctrl; packet_endpoint -> txfifo -> UART.
// SELFTEST=1: loopback_selftest drives u_core (KEY[1] starts), no UART blocks. SELFTEST=0: UART path, frame_ctrl drives u_core.
// LEDG[0] heartbeat, LEDG[3:1] state (0 in SELFTEST=1), LEDG[4] core busy, LEDG[5] selftest pass, LEDR[0] link error (sticky until reset),
// LEDR[1] last frame bit_errors != 0, LEDR[2] last frame clip_tx|clip_rx != 0 (both taken at rx_done, kept until the next rx_done or reset;
// the latch is outside the generate, so it is active in SELFTEST=1 too), other LEDs 0.
module de2_115_top #(parameter PROFILE_ID = 0, parameter CAPS = 8'h07, parameter TRAIN_EN = 1, parameter BAUD = 115200,
                     parameter TIMEOUT_CYC = 500_000, parameter SELFTEST = 0, parameter SELFTEST_FRAMES = 4000, parameter HEARTBEAT_HALF = 25_000_000) (
    input CLOCK_50, input [3:0] KEY, input UART_RXD, output UART_TXD,
    output [8:0] LEDG, output [17:0] LEDR,
    output [3:0] GPIO,
    input  [0:0] SW, output [7:0] DAC, output DAC_SYNC
);
    localparam M   = (PROFILE_ID == 2) ? 128 : 16;
    localparam N   = (PROFILE_ID == 2) ? 32 : 8;
    localparam LCP = (PROFILE_ID == 2) ? 16 : 2;
    // The loopback self-test only addresses data. UART modes share the core's RAM sizes.
    localparam CORE_TRAIN = TRAIN_EN && !SELFTEST;
    localparam [7:0] UART_CAPS = CORE_TRAIN ? CAPS : (CAPS & 8'h04);
    localparam TXAW = $clog2(CORE_TRAIN * 4096 + N * (M + LCP));
    localparam RXAW = $clog2(CORE_TRAIN * 4096 + N * (M + LCP) + 32);

    wire clk = CLOCK_50;
    wire rst;
    reset_sync urst (.clk(clk), .rst_n_async(KEY[0]), .rst(rst));

    // core control nets, driven by the selftest or by frame_ctrl
    wire        c_abort, c_tx_start, c_tx_train, c_rxw_we, c_rx_start, c_rx_train, c_csi_we, c_inject;
    wire [31:0] c_tx_seed, c_rxw_wdata, c_lambda, txr_rdata, bits_checked, bit_errors;
    wire [TXAW-1:0] c_txr_addr;
    wire [RXAW-1:0] c_rxw_addr;
    wire [1:0]  c_rx_mode, c_csi_idx, c_tap_raddr;
    wire [15:0] c_rx_timing;
    wire [7:0]  c_max_iters;
    wire [79:0] c_csi_wdata;
    wire [2:0]  c_csi_count;
    wire        core_tx_busy, core_rx_busy, core_tx_done, core_rx_done;
    wire [15:0] core_tx_len, core_sync_offset;
    wire [79:0] core_tap_rdata;
    wire [7:0]  core_tap_count, core_cg_iters;
    wire [31:0] core_tx_cycles, core_rx_cycles, core_clip_tx, core_clip_rx, core_flags;
    wire [2:0]  state;
    wire        link_err_in, st_pass;

    generate if (SELFTEST) begin : g_st
        // go: one-cycle pulse on the falling edge of KEY[1] after a 2-FF synchronizer
        reg k1a, k1b, k1c;
        always @(posedge clk) begin
            if (rst) begin k1a <= 1'b1; k1b <= 1'b1; k1c <= 1'b1; end
            else begin k1a <= KEY[1]; k1b <= k1a; k1c <= k1b; end
        end
        wire go = k1c & ~k1b;
        loopback_selftest #(.M(M), .N(N), .LCP(LCP), .FRAMES(SELFTEST_FRAMES)) lb (
            .clk(clk), .rst(rst), .go(go), .core_abort(c_abort), .tx_start(c_tx_start), .tx_seed(c_tx_seed),
            .tx_train(c_tx_train), .tx_done(core_tx_done), .txr_addr(c_txr_addr), .txr_rdata(txr_rdata),
            .rxw_we(c_rxw_we), .rxw_addr(c_rxw_addr), .rxw_wdata(c_rxw_wdata), .rx_start(c_rx_start),
            .rx_mode(c_rx_mode), .rx_timing(c_rx_timing), .rx_train(c_rx_train), .rx_max_iters(c_max_iters),
            .rx_lambda_q16(c_lambda), .rx_done(core_rx_done), .csi_we(c_csi_we), .csi_idx(c_csi_idx),
            .csi_wdata(c_csi_wdata), .csi_count(c_csi_count), .tap_raddr(c_tap_raddr), .inject_err(c_inject),
            .bits_checked(bits_checked), .bit_errors(bit_errors), .busy(), .pass(st_pass),
            .frames_done(), .bits_total(), .errors_total());
        assign UART_TXD = 1'b1;
        assign state = 3'd0;
        assign link_err_in = 1'b0;
    end else begin : g_g0
    wire       rx_valid, rx_ferr, f_ready, f_ovf, s_valid, s_ready, m_valid, m_ready;
    wire [7:0] rx_data, s_data, m_data;
    wire [10:0] f_level;
    uart_rx #(.CLK_HZ(50_000_000), .BAUD(BAUD)) urx (
        .clk(clk), .rst(rst), .rxd(UART_RXD), .m_valid(rx_valid), .m_data(rx_data), .frame_err(rx_ferr));
    byte_fifo #(.DEPTH(1024)) rxfifo (
        .clk(clk), .rst(rst), .s_valid(rx_valid), .s_ready(f_ready), .s_data(rx_data),
        .m_valid(s_valid), .m_ready(s_ready), .m_data(s_data), .overflow(f_ovf), .level(f_level));

    wire        req_valid, req_ack, rsp_start, rb_valid, rb_ready, rb_last, rsp_busy, pe_err;
    wire [7:0]  req_opcode, pl_rdata, rsp_opcode, rb_data;
    wire [15:0] req_seq, req_len, rsp_seq, rsp_len;
    wire [31:0] req_frame_id, rsp_frame_id, link_errors;
    wire [9:0]  pl_raddr;
    wire [2:0]  pe_err_code;
    packet_endpoint #(.MAX_PAYLOAD(520), .TIMEOUT_CYC(TIMEOUT_CYC)) pe (
        .clk(clk), .rst(rst),
        .s_valid(s_valid), .s_ready(s_ready), .s_data(s_data),
        .m_valid(m_valid), .m_ready(m_ready), .m_data(m_data),
        .req_valid(req_valid), .req_ack(req_ack), .req_opcode(req_opcode), .req_seq(req_seq),
        .req_frame_id(req_frame_id), .req_len(req_len), .pl_raddr(pl_raddr), .pl_rdata(pl_rdata),
        .rsp_start(rsp_start), .rsp_opcode(rsp_opcode), .rsp_seq(rsp_seq), .rsp_frame_id(rsp_frame_id),
        .rsp_len(rsp_len), .rb_valid(rb_valid), .rb_ready(rb_ready), .rb_data(rb_data), .rb_last(rb_last),
        .rsp_busy(rsp_busy), .err_pulse(pe_err), .err_code(pe_err_code));
    // txfifo.overflow is left out of link_err_in: it only marks backpressure (s_valid && !s_ready), never lost data
    wire       t_valid, t_ready, t_ovf;
    wire [7:0] t_data;
    wire [10:0] t_level;
    byte_fifo #(.DEPTH(1024)) txfifo (
        .clk(clk), .rst(rst), .s_valid(m_valid), .s_ready(m_ready), .s_data(m_data),
        .m_valid(t_valid), .m_ready(t_ready), .m_data(t_data), .overflow(t_ovf), .level(t_level));
    uart_tx #(.CLK_HZ(50_000_000), .BAUD(BAUD)) utx (
        .clk(clk), .rst(rst), .s_valid(t_valid), .s_ready(t_ready), .s_data(t_data), .txd(UART_TXD));

    assign link_err_in = pe_err | f_ovf | rx_ferr;
    frame_ctrl #(.PROFILE_ID(PROFILE_ID), .CAPS(UART_CAPS), .M(M), .N(N), .LCP(LCP), .TRAIN_EN(CORE_TRAIN), .TX_AW(TXAW), .RX_AW(RXAW)) fc (
        .clk(clk), .rst(rst),
        .req_valid(req_valid), .req_ack(req_ack), .req_opcode(req_opcode), .req_seq(req_seq),
        .req_frame_id(req_frame_id), .req_len(req_len), .pl_raddr(pl_raddr), .pl_rdata(pl_rdata),
        .rsp_start(rsp_start), .rsp_opcode(rsp_opcode), .rsp_seq(rsp_seq), .rsp_frame_id(rsp_frame_id),
        .rsp_len(rsp_len), .rb_valid(rb_valid), .rb_ready(rb_ready), .rb_data(rb_data), .rb_last(rb_last),
        .rsp_busy(rsp_busy), .link_err_in(link_err_in), .state(state), .link_errors(link_errors),
        .core_abort(c_abort), .tx_start(c_tx_start), .tx_seed(c_tx_seed), .tx_train(c_tx_train),
        .tx_busy(core_tx_busy), .tx_done(core_tx_done), .tx_len(core_tx_len), .txr_addr(c_txr_addr),
        .txr_rdata(txr_rdata), .rxw_we(c_rxw_we), .rxw_addr(c_rxw_addr), .rxw_wdata(c_rxw_wdata),
        .rx_start(c_rx_start), .rx_mode(c_rx_mode), .rx_timing(c_rx_timing), .rx_train(c_rx_train),
        .rx_max_iters(c_max_iters), .rx_lambda_q16(c_lambda), .rx_busy(core_rx_busy), .rx_done(core_rx_done),
        .csi_we(c_csi_we), .csi_idx(c_csi_idx), .csi_wdata(c_csi_wdata), .csi_count(c_csi_count),
        .tap_raddr(c_tap_raddr), .tap_rdata(core_tap_rdata), .tap_count(core_tap_count),
        .bits_checked(bits_checked), .bit_errors(bit_errors), .tx_cycles(core_tx_cycles), .rx_cycles(core_rx_cycles),
        .clip_tx(core_clip_tx), .clip_rx(core_clip_rx), .flags(core_flags), .cg_iters(core_cg_iters),
        .sync_offset(core_sync_offset), .inject_err(c_inject));
        assign st_pass = 1'b0;
    end endgenerate

    otfs_core #(.M(M), .N(N), .LCP(LCP), .TRAIN_EN(CORE_TRAIN)) u_core (
        .clk(clk), .rst(rst), .core_abort(c_abort),
        .tx_start(c_tx_start), .tx_seed(c_tx_seed), .tx_train(c_tx_train), .tx_busy(core_tx_busy),
        .tx_done(core_tx_done), .tx_len(core_tx_len), .txr_addr(c_txr_addr), .txr_rdata(txr_rdata),
        .rxw_we(c_rxw_we), .rxw_addr(c_rxw_addr), .rxw_wdata(c_rxw_wdata), .rx_start(c_rx_start), .rx_mode(c_rx_mode),
        .rx_timing(c_rx_timing), .rx_train(c_rx_train), .rx_max_iters(c_max_iters), .rx_lambda_q16(c_lambda),
        .rx_busy(core_rx_busy), .rx_done(core_rx_done),
        .csi_we(c_csi_we), .csi_idx(c_csi_idx), .csi_wdata(c_csi_wdata), .csi_count(c_csi_count),
        .tap_raddr(c_tap_raddr), .tap_rdata(core_tap_rdata), .tap_count(core_tap_count),
        .bits_checked(bits_checked), .bit_errors(bit_errors), .tx_cycles(core_tx_cycles), .rx_cycles(core_rx_cycles),
        .clip_tx(core_clip_tx), .clip_rx(core_clip_rx), .flags(core_flags), .cg_iters(core_cg_iters),
        .sync_offset(core_sync_offset), .inject_err(c_inject));

    reg [31:0] hb_cnt;
    reg        hb, link_led, ber_led, clip_led;
    always @(posedge clk) begin
        if (rst) begin hb_cnt <= 32'd0; hb <= 1'b0; link_led <= 1'b0; ber_led <= 1'b0; clip_led <= 1'b0; end
        else begin
            if (hb_cnt == HEARTBEAT_HALF - 1) begin hb_cnt <= 32'd0; hb <= ~hb; end
            else hb_cnt <= hb_cnt + 32'd1;
            if (link_err_in) link_led <= 1'b1;
            if (core_rx_done) begin ber_led <= bit_errors != 32'd0; clip_led <= (core_clip_tx | core_clip_rx) != 32'd0; end
        end
    end
    assign LEDG = {3'd0, st_pass, core_tx_busy | core_rx_busy, state, hb};
    assign LEDR = {15'd0, clip_led, ber_led, link_led};
    // SW[0] selects the waveform on the R2R DAC: 0 = before the channel, 1 = after
    dac_playback #(.LDATA(N * (M + LCP)), .TXAW(TXAW), .RXAW(RXAW)) u_dac (
        .clk(clk), .rst(rst), .sel_async(SW[0]), .state(state), .tx_len(core_tx_len),
        .txr_addr(c_txr_addr), .txr_rdata(txr_rdata),
        .rxw_we(c_rxw_we), .rxw_addr(c_rxw_addr), .rxw_wdata(c_rxw_wdata), .dac(DAC), .sync(DAC_SYNC));

    // Scope test points on JP5
    assign GPIO = {UART_RXD, UART_TXD, core_rx_busy, core_tx_busy};
endmodule
