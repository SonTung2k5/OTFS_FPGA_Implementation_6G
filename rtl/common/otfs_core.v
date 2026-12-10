// OTFS core, TX part (spec 8.5): seed -> bits -> QPSK -> grid -> IFFT -> CP -> iq16 in tx_ram.
// RX ports are added in G3.
module otfs_core #(
    parameter M   = 16,
    parameter N   = 8,
    parameter LCP = 2
) (
    input                              clk,
    input                              rst,
    input                              core_abort,
    input                              tx_start,
    input      [31:0]                  tx_seed,
    input                              tx_train,   // shortcut: ignored, add training_gen in G6
    output                             tx_busy,
    output                             tx_done,
    output reg [15:0]                  tx_len,     // samples written to tx_ram
    input      [$clog2(N*(M+LCP))-1:0] txr_addr,   // read tx_ram only while tx_busy = 0
    output     [31:0]                  txr_rdata,
    output reg [31:0]                  tx_cycles,
    output reg [31:0]                  clip_tx
);
    localparam MN    = M * N;
    localparam LDATA = N * (M + LCP);
    localparam IDLE = 3'd0, FILL = 3'd1, XFORM = 3'd2, SEND = 3'd3, DONE = 3'd4;

    reg [2:0] state;
    wire      clr = rst | core_abort;              // abort resets every sub-block
    wire      go  = tx_start && state == IDLE;

    // prbs32 -> qpsk_mapper -> grid_ram, and the same bits into ref_bit_ram
    wire                  prbs_valid, prbs_ready, map_valid;
    wire [1:0]            prbs_data;
    wire [$clog2(MN)-1:0] prbs_index, map_index;
    wire [47:0]           map_data;

    prbs32 #(.M(M), .N(N)) u_prbs (.clk(clk), .rst(clr), .start(go), .seed(tx_seed),
        .busy(), .done(), .m_valid(prbs_valid), .m_ready(prbs_ready), .m_data(prbs_data),
        .m_sof(), .m_eof(), .m_index(prbs_index));

    qpsk_mapper #(.MN(MN)) u_map (.clk(clk), .rst(clr), .s_valid(prbs_valid), .s_ready(prbs_ready),
        .s_data(prbs_data), .s_index(prbs_index), .m_valid(map_valid), .m_ready(1'b1),
        .m_data(map_data), .m_index(map_index));

    frame_ram #(.DEPTH(MN), .WIDTH(2)) ref_bit_ram (.clk(clk), .a_we(prbs_valid && prbs_ready),
        .a_addr(prbs_index), .a_wdata(prbs_data), .a_rdata(),
        .b_addr({$clog2(MN){1'b0}}), .b_rdata());      // port B goes to ber_counter in G3

    wire fill_done = state == FILL && map_valid && map_index == MN - 1;

    // otfs_tx + fft_row_core: IFFT of every grid row, in place
    wire                  xf_done, xf_we, xf_inverse;
    wire [$clog2(MN)-1:0] xf_addr, cp_raddr;
    wire [47:0]           xf_wdata, grid_a, grid_b;
    wire                  to_valid, to_ready, to_sof, to_eof, from_valid, from_ready, fft_sat;
    wire [47:0]           to_data, from_data;

    otfs_tx #(.M(M), .N(N)) u_otfs_tx (.clk(clk), .rst(clr), .start(fill_done), .busy(),
        .done(xf_done), .g_we(xf_we), .g_addr(xf_addr), .g_wdata(xf_wdata), .g_rdata(grid_a),
        .inverse(xf_inverse), .m_valid(to_valid), .m_ready(to_ready), .m_data(to_data),
        .m_sof(to_sof), .m_eof(to_eof), .s_valid(from_valid), .s_ready(from_ready),
        .s_data(from_data));

    // fft_arbiter goes between these two in G3, when otfs_rx shares the FFT
    fft_row_core #(.N(N)) u_fft (.clk(clk), .rst(clr), .inverse(xf_inverse),
        .s_valid(to_valid), .s_ready(to_ready), .s_data(to_data), .s_sof(to_sof), .s_eof(to_eof),
        .m_valid(from_valid), .m_ready(from_ready), .m_data(from_data), .m_sof(), .m_eof(),
        .sat_pulse(fft_sat));

    // grid_ram: port A belongs to the mapper while filling, then to otfs_tx; port B to cp_insert
    wire                  filling = state == FILL;
    frame_ram #(.DEPTH(MN), .WIDTH(48)) grid_ram (.clk(clk),
        .a_we    (filling ? map_valid : xf_we),
        .a_addr  (filling ? map_index : xf_addr),
        .a_wdata (filling ? map_data  : xf_wdata),
        .a_rdata (grid_a),
        .b_addr  (cp_raddr),
        .b_rdata (grid_b));

    // cp_insert -> iq_quant -> tx_ram
    wire        cp_valid, cp_ready, cp_sof, cp_eof, q_valid, q_eof, q_clip;
    wire [47:0] cp_data;
    wire [31:0] q_data;

    cp_insert #(.M(M), .N(N), .LCP(LCP)) u_cp (.clk(clk), .rst(clr),
        .start(state == XFORM && xf_done), .busy(), .done(), .g_raddr(cp_raddr), .g_rdata(grid_b),
        .m_valid(cp_valid), .m_ready(cp_ready), .m_data(cp_data), .m_sof(cp_sof), .m_eof(cp_eof));

    iq_quant u_quant (.clk(clk), .rst(clr), .s_valid(cp_valid), .s_ready(cp_ready),
        .s_data(cp_data), .s_sof(cp_sof), .s_eof(cp_eof), .m_valid(q_valid), .m_ready(1'b1),
        .m_data(q_data), .m_sof(), .m_eof(q_eof), .clip_pulse(q_clip));

    frame_ram #(.DEPTH(LDATA), .WIDTH(32)) tx_ram (.clk(clk), .a_we(q_valid),
        .a_addr(tx_len[$clog2(LDATA)-1:0]), .a_wdata(q_data), .a_rdata(),
        .b_addr(txr_addr), .b_rdata(txr_rdata));

    assign tx_busy = state != IDLE;
    assign tx_done = state == DONE;

    always @(posedge clk) begin
        if (clr) state <= IDLE;
        else case (state)
            IDLE:  if (tx_start)          state <= FILL;
            FILL:  if (fill_done)         state <= XFORM;
            XFORM: if (xf_done)           state <= SEND;
            SEND:  if (q_valid && q_eof)  state <= DONE;
            default:                      state <= IDLE;
        endcase

        // results: cleared by a new frame or abort, otherwise held
        // shortcut: counters live here, move to perf_counters with rx_cycles in G3
        if (clr || go) begin
            tx_len    <= 0;
            tx_cycles <= 0;
            clip_tx   <= 0;
        end else begin
            if (q_valid)                                      tx_len    <= tx_len + 1'b1;
            if (tx_busy && tx_cycles != 32'hFFFFFFFF)         tx_cycles <= tx_cycles + 1'b1;
            if ((q_clip || fft_sat) && clip_tx != 32'hFFFFFFFF) clip_tx <= clip_tx + 1'b1;
        end
    end
endmodule
