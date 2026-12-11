// de2_115_top (spec 8.3), G0: UART -> rxfifo -> packet_endpoint <-> frame_ctrl; packet_endpoint -> txfifo -> UART.
// otfs_core is instantiated with every input tied to 0; frame_ctrl drives it from G4.
// LEDG[0] heartbeat, LEDG[3:1] state, LEDR[0] link error (sticky until reset), other LEDs 0.
module de2_115_top #(parameter PROFILE_ID = 0, parameter CAPS = 8'h00, parameter BAUD = 115200,
                     parameter TIMEOUT_CYC = 500_000, parameter HEARTBEAT_HALF = 25_000_000) (
    input CLOCK_50, input [3:0] KEY, input UART_RXD, output UART_TXD,
    output [8:0] LEDG, output [17:0] LEDR
);
    localparam M   = (PROFILE_ID == 2) ? 128 : 16;
    localparam N   = (PROFILE_ID == 2) ? 32 : 8;
    localparam LCP = (PROFILE_ID == 2) ? 16 : 2;
    localparam TXAW = $clog2(N * (M + LCP));
    localparam RXAW = $clog2(N * (M + LCP) + 32);

    wire clk = CLOCK_50;
    wire rst;
    reset_sync urst (.clk(clk), .rst_n_async(KEY[0]), .rst(rst));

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
    wire [2:0]  pe_err_code, state;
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

    wire link_err_in = pe_err | f_ovf | rx_ferr;
    frame_ctrl #(.PROFILE_ID(PROFILE_ID), .CAPS(CAPS), .M(M), .N(N), .LCP(LCP)) fc (
        .clk(clk), .rst(rst),
        .req_valid(req_valid), .req_ack(req_ack), .req_opcode(req_opcode), .req_seq(req_seq),
        .req_frame_id(req_frame_id), .req_len(req_len), .pl_raddr(pl_raddr), .pl_rdata(pl_rdata),
        .rsp_start(rsp_start), .rsp_opcode(rsp_opcode), .rsp_seq(rsp_seq), .rsp_frame_id(rsp_frame_id),
        .rsp_len(rsp_len), .rb_valid(rb_valid), .rb_ready(rb_ready), .rb_data(rb_data), .rb_last(rb_last),
        .rsp_busy(rsp_busy), .link_err_in(link_err_in), .state(state), .link_errors(link_errors));

    otfs_core #(.M(M), .N(N), .LCP(LCP)) u_core (
        .clk(clk), .rst(rst), .core_abort(1'b0),
        .tx_start(1'b0), .tx_seed(32'd0), .tx_train(1'b0), .tx_busy(), .tx_done(), .tx_len(),
        .txr_addr({TXAW{1'b0}}), .txr_rdata(),
        .rxw_we(1'b0), .rxw_addr({RXAW{1'b0}}), .rxw_wdata(32'd0), .rx_start(1'b0), .rx_mode(2'd0),
        .rx_timing(16'd0), .rx_train(1'b0), .rx_max_iters(8'd0), .rx_lambda_q16(32'd0),
        .rx_busy(), .rx_done(),
        .csi_we(1'b0), .csi_idx(2'd0), .csi_wdata(80'd0), .csi_count(3'd0), .tap_raddr(2'd0),
        .tap_rdata(), .tap_count(),
        .bits_checked(), .bit_errors(), .tx_cycles(), .rx_cycles(), .clip_tx(), .clip_rx(), .flags(),
        .cg_iters(), .sync_offset(), .inject_err(1'b0));

    reg [31:0] hb_cnt;
    reg        hb, link_led;
    always @(posedge clk) begin
        if (rst) begin hb_cnt <= 32'd0; hb <= 1'b0; link_led <= 1'b0; end
        else begin
            if (hb_cnt == HEARTBEAT_HALF - 1) begin hb_cnt <= 32'd0; hb <= ~hb; end
            else hb_cnt <= hb_cnt + 32'd1;
            if (link_err_in) link_led <= 1'b1;
        end
    end
    assign LEDG = {5'd0, state, hb};
    assign LEDR = {17'd0, link_led};
endmodule
