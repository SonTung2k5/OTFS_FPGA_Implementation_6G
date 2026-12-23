// Standalone ofdm_core with 100% identical input/output parameters & ports to otfs_core.
// Reuses untouched prbs32, qpsk_mapper, frame_ram, fft_arbiter, fft_row_core (#(.N(M))),
// cp_insert, iq_quant, cp_remove, qpsk_demapper, ber_counter, perf_counters.
// RX order: cp_remove -> ofdm_rx (col FFT) -> [ofdm_eq_1tap, mode 1] -> qpsk_demapper -> ber_counter.
module ofdm_core #(
    parameter M   = 16,
    parameter N   = 8,
    parameter LCP = 2
) (
    input                        clk,
    input                        rst,
    input                        tx_start,
    input      [31:0]            tx_seed,
    output                       tx_busy,
    output                       tx_done,
    output reg [15:0]            tx_len,
    input      [$clog2(N*(M+LCP))-1:0]    txr_addr,
    output     [31:0]            txr_rdata,
    input                        rxw_we,
    input      [$clog2(N*(M+LCP)+32)-1:0] rxw_addr,
    input      [31:0]            rxw_wdata,
    input                        rx_start,
    input      [1:0]             rx_mode,   // 0 = R0 no eq, 1 = R1 1-tap eq with true paths
    input      [15:0]            rx_timing,
    output                       rx_busy,
    output                       rx_done,
    input                        csi_we,
    input      [1:0]             csi_idx,
    input      [79:0]            csi_wdata,
    input      [2:0]             csi_count,
    output     [31:0]            bits_checked,
    output     [31:0]            bit_errors,
    output     [31:0]            tx_cycles,
    output     [31:0]            rx_cycles,
    output     [31:0]            clip_tx,
    output     [31:0]            clip_rx
);
    localparam MN    = M * N;
    localparam LDATA = N * (M + LCP);
    localparam LRX   = LDATA + 32;
    localparam GW    = $clog2(MN);

    localparam T_IDLE = 3'd0, T_FILL = 3'd1, T_XFORM = 3'd2, T_SEND = 3'd3, T_DONE = 3'd4;
    localparam R_IDLE = 3'd0, R_CP = 3'd1, R_XFORM = 3'd2, R_EQ = 3'd3, R_DECIDE = 3'd4, R_DONE = 3'd5;

    reg [2:0] tstate, rstate;
    wire      idle  = (tstate == T_IDLE) && (rstate == R_IDLE);
    wire      go_tx = tx_start && idle;
    wire      go_rx = rx_start && idle && !tx_start;

    assign tx_busy = (tstate != T_IDLE);
    assign tx_done = (tstate == T_DONE);
    assign rx_busy = (rstate != R_IDLE);
    assign rx_done = (rstate == R_DONE);

    // Channel tap RAM (exact same 80-bit format as otfs_core)
    wire [1:0]  eq_tap;
    wire [79:0] tap_rdata;
    frame_ram #(.DEPTH(4), .WIDTH(80)) tap_ram (
        .clk(clk), .a_we(csi_we), .a_addr(csi_idx), .a_wdata(csi_wdata), .a_rdata(),
        .b_addr(eq_tap), .b_rdata(tap_rdata)
    );

    // TX source: prbs32 -> qpsk_mapper -> grid_ram + ref_bit_ram
    wire          prbs_valid, prbs_ready, map_valid;
    wire [1:0]    prbs_data, ref_rdata;
    wire [GW-1:0] prbs_index, map_index, ref_raddr;
    wire [47:0]   map_data;

    prbs32 #(.M(M), .N(N)) u_prbs (
        .clk(clk), .rst(rst), .start(go_tx), .seed(tx_seed),
        .busy(), .done(), .m_valid(prbs_valid), .m_ready(prbs_ready),
        .m_data(prbs_data), .m_sof(), .m_eof(), .m_index(prbs_index)
    );

    qpsk_mapper #(.MN(MN)) u_map (
        .clk(clk), .rst(rst), .s_valid(prbs_valid), .s_ready(prbs_ready),
        .s_data(prbs_data), .s_index(prbs_index),
        .m_valid(map_valid), .m_ready(1'b1), .m_data(map_data), .m_index(map_index)
    );

    frame_ram #(.DEPTH(MN), .WIDTH(2)) ref_bit_ram (
        .clk(clk), .a_we(prbs_valid && prbs_ready), .a_addr(prbs_index), .a_wdata(prbs_data),
        .a_rdata(), .b_addr(ref_raddr), .b_rdata(ref_rdata)
    );

    wire fill_done = (tstate == T_FILL) && map_valid && (map_index == MN - 1);

    // RX input: rx_ram -> cp_remove -> grid_ram
    wire                   cpr_done, cpr_we;
    wire [$clog2(LRX)-1:0] cpr_raddr;
    wire [31:0]            rx_rdata;
    wire [GW-1:0]          cpr_waddr;
    wire [47:0]            cpr_wdata;

    frame_ram #(.DEPTH(LRX), .WIDTH(32)) rx_ram (
        .clk(clk), .a_we(rxw_we), .a_addr(rxw_addr), .a_wdata(rxw_wdata), .a_rdata(),
        .b_addr(cpr_raddr), .b_rdata(rx_rdata)
    );

    cp_remove #(.M(M), .N(N), .LCP(LCP), .AW($clog2(LRX))) u_cpr (
        .clk(clk), .rst(rst), .start(go_rx), .busy(), .done(cpr_done),
        .data_start(rx_timing), .r_raddr(cpr_raddr), .r_rdata(rx_rdata),
        .g_we(cpr_we), .g_waddr(cpr_waddr), .g_wdata(cpr_wdata)
    );

    // Shared M-point column FFT/IFFT
    wire          t_done, t_we, r_done, r_we;
    wire [GW-1:0] t_addr, r_addr;
    wire [47:0]   t_wdata, r_wdata, grid_a, grid_b;
    wire          t_inv, t_mv, t_mr, t_msof, t_meof, t_sv, t_sr;
    wire          r_inv, r_mv, r_mr, r_msof, r_meof, r_sv, r_sr;
    wire [47:0]   t_md, t_sd, r_md, r_sd;
    wire          f_inv, f_sv, f_sr, f_ssof, f_seof, f_mv, f_mr, fft_sat;
    wire [47:0]   f_sd, f_md;

    ofdm_col_xform #(.M(M), .N(N), .INVERSE(1'b1)) u_ofdm_tx (
        .clk(clk), .rst(rst), .start(fill_done), .busy(), .done(t_done),
        .g_we(t_we), .g_addr(t_addr), .g_wdata(t_wdata), .g_rdata(grid_a),
        .inverse(t_inv), .m_valid(t_mv), .m_ready(t_mr), .m_data(t_md),
        .m_sof(t_msof), .m_eof(t_meof), .s_valid(t_sv), .s_ready(t_sr), .s_data(t_sd)
    );

    ofdm_col_xform #(.M(M), .N(N), .INVERSE(1'b0)) u_ofdm_rx (
        .clk(clk), .rst(rst), .start(rstate == R_CP && cpr_done), .busy(), .done(r_done),
        .g_we(r_we), .g_addr(r_addr), .g_wdata(r_wdata), .g_rdata(grid_a),
        .inverse(r_inv), .m_valid(r_mv), .m_ready(r_mr), .m_data(r_md),
        .m_sof(r_msof), .m_eof(r_meof), .s_valid(r_sv), .s_ready(r_sr), .s_data(r_sd)
    );

    fft_arbiter u_arb (
        .sel(rx_busy),
        .c0_inverse(t_inv), .c0_m_valid(t_mv), .c0_m_ready(t_mr), .c0_m_data(t_md),
        .c0_m_sof(t_msof), .c0_m_eof(t_meof), .c0_s_valid(t_sv), .c0_s_ready(t_sr), .c0_s_data(t_sd),
        .c1_inverse(r_inv), .c1_m_valid(r_mv), .c1_m_ready(r_mr), .c1_m_data(r_md),
        .c1_m_sof(r_msof), .c1_m_eof(r_meof), .c1_s_valid(r_sv), .c1_s_ready(r_sr), .c1_s_data(r_sd),
        .f_inverse(f_inv), .f_s_valid(f_sv), .f_s_ready(f_sr), .f_s_data(f_sd),
        .f_s_sof(f_ssof), .f_s_eof(f_seof), .f_m_valid(f_mv), .f_m_ready(f_mr), .f_m_data(f_md)
    );

    fft_col_core128 #(.N(M)) u_fft (
        .clk(clk), .rst(rst), .inverse(f_inv),
        .s_valid(f_sv), .s_ready(f_sr), .s_data(f_sd), .s_sof(f_ssof), .s_eof(f_seof),
        .m_valid(f_mv), .m_ready(f_mr), .m_data(f_md), .m_sof(), .m_eof(), .sat_pulse(fft_sat)
    );

    // 1-tap frequency-domain equalizer (runs AFTER ofdm_rx in mode 1)
    wire          eq_done, eq_we;
    wire [GW-1:0] eq_raddr, eq_waddr;
    wire [47:0]   eq_wdata;
    wire          equalizing = (rstate == R_EQ);

    ofdm_eq_1tap #(.M(M), .N(N), .LCP(LCP)) u_eq (
        .clk(clk), .rst(rst), .start(rstate == R_XFORM && r_done && rx_mode == 2'd1),
        .busy(), .done(eq_done), .tap_count(csi_count),
        .tap_raddr(eq_tap), .tap_rdata(tap_rdata),
        .g_raddr(eq_raddr), .g_rdata(grid_b),
        .g_we(eq_we), .g_waddr(eq_waddr), .g_wdata(eq_wdata)
    );

    // Shared grid_ram
    wire [GW-1:0] cp_raddr, dm_raddr;
    wire          filling  = (tstate == T_FILL);
    wire          removing = (rstate == R_CP);

    frame_ram #(.DEPTH(MN), .WIDTH(48)) grid_ram (
        .clk(clk),
        .a_we    (filling ? map_valid : removing ? cpr_we    : equalizing ? eq_we    : rx_busy ? r_we    : t_we),
        .a_addr  (filling ? map_index : removing ? cpr_waddr : equalizing ? eq_waddr : rx_busy ? r_addr  : t_addr),
        .a_wdata (filling ? map_data  : removing ? cpr_wdata : equalizing ? eq_wdata : rx_busy ? r_wdata : t_wdata),
        .a_rdata (grid_a),
        .b_addr  (equalizing ? eq_raddr : rx_busy ? dm_raddr : cp_raddr),
        .b_rdata (grid_b)
    );

    // TX output: cp_insert -> iq_quant -> tx_ram
    wire        cp_valid, cp_ready, cp_sof, cp_eof, q_valid, q_eof, q_clip;
    wire [47:0] cp_data;
    wire [31:0] q_data;

    cp_insert #(.M(M), .N(N), .LCP(LCP)) u_cp (
        .clk(clk), .rst(rst), .start(tstate == T_XFORM && t_done), .busy(), .done(),
        .g_raddr(cp_raddr), .g_rdata(grid_b),
        .m_valid(cp_valid), .m_ready(cp_ready), .m_data(cp_data), .m_sof(cp_sof), .m_eof(cp_eof)
    );

    iq_quant u_quant (
        .clk(clk), .rst(rst), .s_valid(cp_valid), .s_ready(cp_ready),
        .s_data(cp_data), .s_sof(cp_sof), .s_eof(cp_eof),
        .m_valid(q_valid), .m_ready(1'b1), .m_data(q_data),
        .m_sof(), .m_eof(q_eof), .clip_pulse(q_clip)
    );

    frame_ram #(.DEPTH(LDATA), .WIDTH(32)) tx_ram (
        .clk(clk), .a_we(q_valid), .a_addr(tx_len[$clog2(LDATA)-1:0]), .a_wdata(q_data),
        .a_rdata(), .b_addr(txr_addr), .b_rdata(txr_rdata)
    );

    // RX output: qpsk_demapper -> ber_counter
    wire          dm_done, dm_valid, dm_ready;
    wire [1:0]    dm_data;
    wire [GW-1:0] dm_index;
    wire          dm_start = (rstate == R_XFORM && r_done && rx_mode == 2'd0) || (rstate == R_EQ && eq_done);

    qpsk_demapper #(.MN(MN)) u_demap (
        .clk(clk), .rst(rst), .start(dm_start), .busy(), .done(dm_done),
        .g_raddr(dm_raddr), .g_rdata(grid_b),
        .m_valid(dm_valid), .m_ready(dm_ready), .m_data(dm_data), .m_index(dm_index),
        .m_sof(), .m_eof()
    );

    ber_counter #(.MN(MN)) u_ber (
        .clk(clk), .rst(rst), .clear(go_tx),
        .s_valid(dm_valid), .s_ready(dm_ready), .s_data(dm_data), .s_index(dm_index),
        .ref_raddr(ref_raddr), .ref_rdata(ref_rdata), .inject_err(1'b0), .frame_ok(1'b1),
        .bits_checked(bits_checked), .bit_errors(bit_errors)
    );

    perf_counters u_perf (
        .clk(clk), .rst(rst), .clear(go_tx), .tx_busy(tx_busy), .rx_busy(rx_busy),
        .quant_clip(q_clip), .fft_sat(fft_sat),
        .tx_cycles(tx_cycles), .rx_cycles(rx_cycles), .clip_tx(clip_tx), .clip_rx(clip_rx)
    );

    // Sequencing
    always @(posedge clk) begin
        if (rst) tstate <= T_IDLE;
        else case (tstate)
            T_IDLE:  if (go_tx)            tstate <= T_FILL;
            T_FILL:  if (fill_done)        tstate <= T_XFORM;
            T_XFORM: if (t_done)           tstate <= T_SEND;
            T_SEND:  if (q_valid && q_eof) tstate <= T_DONE;
            default:                       tstate <= T_IDLE;
        endcase

        if (rst) rstate <= R_IDLE;
        else case (rstate)
            R_IDLE:   if (go_rx)    rstate <= R_CP;
            R_CP:     if (cpr_done) rstate <= R_XFORM;
            R_XFORM:  if (r_done)   rstate <= (rx_mode == 2'd1) ? R_EQ : R_DECIDE;
            R_EQ:     if (eq_done)  rstate <= R_DECIDE;
            R_DECIDE: if (dm_done)  rstate <= R_DONE;
            default:                rstate <= R_IDLE;
        endcase

        if (rst || go_tx) tx_len <= 0;
        else if (q_valid) tx_len <= tx_len + 1'b1;
    end
endmodule
