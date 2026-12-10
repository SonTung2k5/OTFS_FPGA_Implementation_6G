// OTFS core (spec 8.5). One frame at a time: TX, then RX.
//   TX: seed -> bits -> QPSK -> grid -> IFFT -> CP -> iq16 in tx_ram
//   RX: rx_ram -> CP removal -> grid -> FFT -> QPSK decision -> bit error count
// Built so far: RX mode 0 (bypass). Modes 1/2, training and sync end with an error flag.
module otfs_core #(
    parameter M   = 16,
    parameter N   = 8,
    parameter LCP = 2
) (
    input                                   clk,
    input                                   rst,
    input                                   core_abort,
    // TX
    input                                   tx_start,
    input      [31:0]                       tx_seed,
    input                                   tx_train,      // shortcut: ignored, add training_gen in G6
    output                                  tx_busy,
    output                                  tx_done,
    output reg [15:0]                       tx_len,        // samples written to tx_ram
    input      [$clog2(N*(M+LCP))-1:0]      txr_addr,      // read tx_ram only while tx_busy = 0
    output     [31:0]                       txr_rdata,
    // RX
    input                                   rxw_we,        // write rx_ram
    input      [$clog2(N*(M+LCP)+32)-1:0]   rxw_addr,
    input      [31:0]                       rxw_wdata,
    input                                   rx_start,
    input      [1:0]                        rx_mode,
    input      [15:0]                       rx_timing,     // 0..16
    input                                   rx_train,
    input      [7:0]                        rx_max_iters,  // G5
    input      [31:0]                       rx_lambda_q16, // G5
    output                                  rx_busy,
    output                                  rx_done,
    // channel taps (G5/G6)
    input                                   csi_we,
    input      [1:0]                        csi_idx,
    input      [79:0]                       csi_wdata,
    input      [2:0]                        csi_count,
    input      [1:0]                        tap_raddr,
    output     [79:0]                       tap_rdata,
    output     [7:0]                        tap_count,
    // results
    output     [31:0]                       bits_checked,
    output     [31:0]                       bit_errors,
    output     [31:0]                       tx_cycles,
    output     [31:0]                       rx_cycles,
    output     [31:0]                       clip_tx,
    output     [31:0]                       clip_rx,
    output reg [31:0]                       flags,         // 0 SYNC_FAIL, 1 CSI_FAIL, 2 CG_FAIL, 3 TAP_TRUNCATED
    output     [7:0]                        cg_iters,
    output reg [15:0]                       sync_offset,
    input                                   inject_err
);
    localparam MN    = M * N;
    localparam LDATA = N * (M + LCP);
    localparam LRX   = LDATA + 32;
    localparam GW    = $clog2(MN);
    localparam T_IDLE = 3'd0, T_FILL = 3'd1, T_XFORM = 3'd2, T_SEND = 3'd3, T_DONE = 3'd4;
    localparam R_IDLE = 3'd0, R_CP = 3'd1, R_XFORM = 3'd2, R_DECIDE = 3'd3, R_DONE = 3'd4;

    reg [2:0] tstate, rstate;
    wire      clr    = rst | core_abort;                       // abort resets every sub-block
    wire      idle   = tstate == T_IDLE && rstate == R_IDLE;
    wire      go_tx  = tx_start && idle;
    wire      go_rx  = rx_start && idle && !tx_start;
    wire      rx_sync_bad = rx_train || rx_timing > 16'd16;    // includes 0xFFFF (self-sync, G6)
    wire      rx_csi_bad  = rx_mode != 2'd0;                   // detector arrives in G5
    wire      rx_bad      = rx_sync_bad || rx_csi_bad;

    assign tx_busy = tstate != T_IDLE;
    assign tx_done = tstate == T_DONE;
    assign rx_busy = rstate != R_IDLE;
    assign rx_done = rstate == R_DONE;

    assign tap_rdata = 80'd0;                                  // G5
    assign tap_count = 8'd0;
    assign cg_iters  = 8'd0;

    // ---------------------------------------------------------------- TX source
    // prbs32 -> qpsk_mapper -> grid_ram, and the same bits into ref_bit_ram
    wire          prbs_valid, prbs_ready, map_valid;
    wire [1:0]    prbs_data, ref_rdata;
    wire [GW-1:0] prbs_index, map_index, ref_raddr;
    wire [47:0]   map_data;

    prbs32 #(.M(M), .N(N)) u_prbs (.clk(clk), .rst(clr), .start(go_tx), .seed(tx_seed),
        .busy(), .done(), .m_valid(prbs_valid), .m_ready(prbs_ready), .m_data(prbs_data),
        .m_sof(), .m_eof(), .m_index(prbs_index));

    qpsk_mapper #(.MN(MN)) u_map (.clk(clk), .rst(clr), .s_valid(prbs_valid), .s_ready(prbs_ready),
        .s_data(prbs_data), .s_index(prbs_index), .m_valid(map_valid), .m_ready(1'b1),
        .m_data(map_data), .m_index(map_index));

    frame_ram #(.DEPTH(MN), .WIDTH(2)) ref_bit_ram (.clk(clk), .a_we(prbs_valid && prbs_ready),
        .a_addr(prbs_index), .a_wdata(prbs_data), .a_rdata(),
        .b_addr(ref_raddr), .b_rdata(ref_rdata));

    wire fill_done = tstate == T_FILL && map_valid && map_index == MN - 1;

    // ---------------------------------------------------------------- RX input
    wire                   cpr_done, cpr_we;
    wire [$clog2(LRX)-1:0] rx_raddr;
    wire [31:0]            rx_rdata;
    wire [GW-1:0]          cpr_waddr;
    wire [47:0]            cpr_wdata;

    frame_ram #(.DEPTH(LRX), .WIDTH(32)) rx_ram (.clk(clk), .a_we(rxw_we), .a_addr(rxw_addr),
        .a_wdata(rxw_wdata), .a_rdata(), .b_addr(rx_raddr), .b_rdata(rx_rdata));

    cp_remove #(.M(M), .N(N), .LCP(LCP)) u_cpr (.clk(clk), .rst(clr), .start(go_rx && !rx_bad),
        .busy(), .done(cpr_done), .data_start(rx_timing), .r_raddr(rx_raddr), .r_rdata(rx_rdata),
        .g_we(cpr_we), .g_waddr(cpr_waddr), .g_wdata(cpr_wdata));

    // ---------------------------------------------------------------- shared transform
    wire          t_done, t_we, r_done, r_we;
    wire [GW-1:0] t_addr, r_addr;
    wire [47:0]   t_wdata, r_wdata, grid_a, grid_b;
    wire          t_inv, t_mv, t_mr, t_msof, t_meof, t_sv, t_sr;
    wire          r_inv, r_mv, r_mr, r_msof, r_meof, r_sv, r_sr;
    wire [47:0]   t_md, t_sd, r_md, r_sd;
    wire          f_inv, f_sv, f_sr, f_ssof, f_seof, f_mv, f_mr, fft_sat;
    wire [47:0]   f_sd, f_md;

    otfs_tx #(.M(M), .N(N)) u_otfs_tx (.clk(clk), .rst(clr), .start(fill_done), .busy(),
        .done(t_done), .g_we(t_we), .g_addr(t_addr), .g_wdata(t_wdata), .g_rdata(grid_a),
        .inverse(t_inv), .m_valid(t_mv), .m_ready(t_mr), .m_data(t_md), .m_sof(t_msof),
        .m_eof(t_meof), .s_valid(t_sv), .s_ready(t_sr), .s_data(t_sd));

    otfs_rx #(.M(M), .N(N)) u_otfs_rx (.clk(clk), .rst(clr), .start(rstate == R_CP && cpr_done),
        .busy(), .done(r_done), .g_we(r_we), .g_addr(r_addr), .g_wdata(r_wdata), .g_rdata(grid_a),
        .inverse(r_inv), .m_valid(r_mv), .m_ready(r_mr), .m_data(r_md), .m_sof(r_msof),
        .m_eof(r_meof), .s_valid(r_sv), .s_ready(r_sr), .s_data(r_sd));

    fft_arbiter u_arb (.sel(rx_busy),
        .c0_inverse(t_inv), .c0_m_valid(t_mv), .c0_m_ready(t_mr), .c0_m_data(t_md),
        .c0_m_sof(t_msof), .c0_m_eof(t_meof), .c0_s_valid(t_sv), .c0_s_ready(t_sr), .c0_s_data(t_sd),
        .c1_inverse(r_inv), .c1_m_valid(r_mv), .c1_m_ready(r_mr), .c1_m_data(r_md),
        .c1_m_sof(r_msof), .c1_m_eof(r_meof), .c1_s_valid(r_sv), .c1_s_ready(r_sr), .c1_s_data(r_sd),
        .f_inverse(f_inv), .f_s_valid(f_sv), .f_s_ready(f_sr), .f_s_data(f_sd), .f_s_sof(f_ssof),
        .f_s_eof(f_seof), .f_m_valid(f_mv), .f_m_ready(f_mr), .f_m_data(f_md));

    fft_row_core #(.N(N)) u_fft (.clk(clk), .rst(clr), .inverse(f_inv),
        .s_valid(f_sv), .s_ready(f_sr), .s_data(f_sd), .s_sof(f_ssof), .s_eof(f_seof),
        .m_valid(f_mv), .m_ready(f_mr), .m_data(f_md), .m_sof(), .m_eof(), .sat_pulse(fft_sat));

    // grid_ram has one owner at a time; port A writes, port B is read by cp_insert or the demapper
    wire [GW-1:0] cp_raddr, dm_raddr;
    wire          filling = tstate == T_FILL;
    wire          removing = rstate == R_CP;

    frame_ram #(.DEPTH(MN), .WIDTH(48)) grid_ram (.clk(clk),
        .a_we    (filling ? map_valid : removing ? cpr_we    : rx_busy ? r_we    : t_we),
        .a_addr  (filling ? map_index : removing ? cpr_waddr : rx_busy ? r_addr  : t_addr),
        .a_wdata (filling ? map_data  : removing ? cpr_wdata : rx_busy ? r_wdata : t_wdata),
        .a_rdata (grid_a),
        .b_addr  (rx_busy ? dm_raddr : cp_raddr),
        .b_rdata (grid_b));

    // ---------------------------------------------------------------- TX output
    // cp_insert -> iq_quant -> tx_ram
    wire        cp_valid, cp_ready, cp_sof, cp_eof, q_valid, q_eof, q_clip;
    wire [47:0] cp_data;
    wire [31:0] q_data;

    cp_insert #(.M(M), .N(N), .LCP(LCP)) u_cp (.clk(clk), .rst(clr),
        .start(tstate == T_XFORM && t_done), .busy(), .done(), .g_raddr(cp_raddr), .g_rdata(grid_b),
        .m_valid(cp_valid), .m_ready(cp_ready), .m_data(cp_data), .m_sof(cp_sof), .m_eof(cp_eof));

    iq_quant u_quant (.clk(clk), .rst(clr), .s_valid(cp_valid), .s_ready(cp_ready),
        .s_data(cp_data), .s_sof(cp_sof), .s_eof(cp_eof), .m_valid(q_valid), .m_ready(1'b1),
        .m_data(q_data), .m_sof(), .m_eof(q_eof), .clip_pulse(q_clip));

    frame_ram #(.DEPTH(LDATA), .WIDTH(32)) tx_ram (.clk(clk), .a_we(q_valid),
        .a_addr(tx_len[$clog2(LDATA)-1:0]), .a_wdata(q_data), .a_rdata(),
        .b_addr(txr_addr), .b_rdata(txr_rdata));

    // ---------------------------------------------------------------- RX output
    // qpsk_demapper -> ber_counter
    wire          dm_done, dm_valid, dm_ready;
    wire [1:0]    dm_data;
    wire [GW-1:0] dm_index;

    qpsk_demapper #(.MN(MN)) u_demap (.clk(clk), .rst(clr), .start(rstate == R_XFORM && r_done),
        .busy(), .done(dm_done), .g_raddr(dm_raddr), .g_rdata(grid_b), .m_valid(dm_valid),
        .m_ready(dm_ready), .m_data(dm_data), .m_index(dm_index), .m_sof(), .m_eof());

    ber_counter #(.MN(MN)) u_ber (.clk(clk), .rst(clr), .clear(go_tx), .s_valid(dm_valid),
        .s_ready(dm_ready), .s_data(dm_data), .s_index(dm_index), .ref_raddr(ref_raddr),
        .ref_rdata(ref_rdata), .inject_err(inject_err), .frame_ok(flags[2:0] == 3'd0),
        .bits_checked(bits_checked), .bit_errors(bit_errors));

    perf_counters u_perf (.clk(clk), .rst(clr), .clear(go_tx), .tx_busy(tx_busy),
        .rx_busy(rx_busy), .quant_clip(q_clip), .fft_sat(fft_sat), .tx_cycles(tx_cycles),
        .rx_cycles(rx_cycles), .clip_tx(clip_tx), .clip_rx(clip_rx));

    // ---------------------------------------------------------------- sequencing
    always @(posedge clk) begin
        if (clr) tstate <= T_IDLE;
        else case (tstate)
            T_IDLE:  if (go_tx)            tstate <= T_FILL;
            T_FILL:  if (fill_done)        tstate <= T_XFORM;
            T_XFORM: if (t_done)           tstate <= T_SEND;
            T_SEND:  if (q_valid && q_eof) tstate <= T_DONE;
            default:                       tstate <= T_IDLE;
        endcase

        if (clr) rstate <= R_IDLE;
        else case (rstate)
            R_IDLE:   if (go_rx)    rstate <= rx_bad ? R_DONE : R_CP;
            R_CP:     if (cpr_done) rstate <= R_XFORM;
            R_XFORM:  if (r_done)   rstate <= R_DECIDE;
            R_DECIDE: if (dm_done)  rstate <= R_DONE;
            default:                rstate <= R_IDLE;
        endcase

        // results: cleared by a new frame or abort, otherwise held
        if (clr || go_tx) begin
            tx_len      <= 0;
            flags       <= 0;
            sync_offset <= 0;
        end else begin
            if (q_valid) tx_len <= tx_len + 1'b1;
            if (go_rx) begin
                flags       <= {30'd0, rx_csi_bad, rx_sync_bad};
                sync_offset <= rx_sync_bad ? 16'hFFFF : rx_timing;
            end
        end
    end
endmodule
