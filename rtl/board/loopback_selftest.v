// G3 board self-test: FRAMES x (TX -> copy tx_ram into rx_ram -> RX) on an ideal channel.
// Control ports of otfs_core are exposed reverse (outputs drive the core, inputs take its outputs).
module loopback_selftest #(
    parameter M      = 16,
    parameter N      = 8,
    parameter LCP    = 2,
    parameter FRAMES = 4000,
    parameter [31:0] SEED0 = 32'h12345678
) (
    input                                   clk,
    input                                   rst,
    input                                   go,            // synchronized; ignored while busy
    output                                  core_abort,
    output                                  tx_start,
    output     [31:0]                       tx_seed,
    output                                  tx_train,
    input                                   tx_done,
    output     [$clog2(N*(M+LCP))-1:0]      txr_addr,
    input      [31:0]                       txr_rdata,
    output                                  rxw_we,
    output     [$clog2(N*(M+LCP)+32)-1:0]   rxw_addr,
    output     [31:0]                       rxw_wdata,
    output                                  rx_start,
    output     [1:0]                        rx_mode,
    output     [15:0]                       rx_timing,
    output                                  rx_train,
    output     [7:0]                        rx_max_iters,
    output     [31:0]                       rx_lambda_q16,
    input                                   rx_done,
    output                                  csi_we,
    output     [1:0]                        csi_idx,
    output     [79:0]                       csi_wdata,
    output     [2:0]                        csi_count,
    output     [1:0]                        tap_raddr,
    output                                  inject_err,
    input      [31:0]                       bits_checked,
    input      [31:0]                       bit_errors,
    output                                  busy,
    output                                  pass,
    output reg [31:0]                       frames_done,
    output reg [31:0]                       bits_total,
    output reg [31:0]                       errors_total
);
    localparam LDATA = N * (M + LCP);
    localparam CW    = $clog2(LDATA + 32) + 1;
    localparam S_IDLE = 3'd0, S_TX = 3'd1, S_TXW = 3'd2, S_COPY = 3'd3,
               S_RX = 3'd4, S_RXW = 3'd5, S_DONE = 3'd6;

    reg [2:0]    state;
    reg [CW-1:0] cnt;

    assign core_abort    = 1'b0;
    assign tx_train      = 1'b0;
    assign rx_train      = 1'b0;
    assign rx_mode       = 2'd0;
    assign rx_timing     = 16'd0;
    assign rx_max_iters  = 8'd0;
    assign rx_lambda_q16 = 32'd0;
    assign csi_we        = 1'b0;
    assign csi_idx       = 2'd0;
    assign csi_wdata     = 80'd0;
    assign csi_count     = 3'd0;
    assign tap_raddr     = 2'd0;
    assign inject_err    = 1'b0;

    assign tx_start   = state == S_TX;
    assign rx_start   = state == S_RX;
    assign txr_addr   = cnt[$clog2(N*(M+LCP))-1:0];
    // cycle with cnt=c: txr_rdata holds sample c-1, so write rx_ram[c-1]; samples LDATA.. are 0
    assign rxw_we    = state == S_COPY && cnt != 0;
    assign rxw_addr  = cnt - 1'b1;
    assign rxw_wdata = cnt > LDATA ? 32'd0 : txr_rdata;
    assign busy       = state != S_IDLE && state != S_DONE;
    assign pass       = frames_done == FRAMES && errors_total == 0 && bits_total == FRAMES * 2 * M * N;

    wire [31:0] seed_n = SEED0 + frames_done;
    assign tx_seed = seed_n == 0 ? 32'd1 : seed_n;
    wire [32:0] bsum   = {1'b0, bits_total} + bits_checked;
    wire [32:0] esum   = {1'b0, errors_total} + bit_errors;

    always @(posedge clk) begin
        if (rst) begin
            state <= S_IDLE; cnt <= 0;
            frames_done <= 0; bits_total <= 0; errors_total <= 0;
        end else case (state)
            S_IDLE, S_DONE: if (go) begin
                frames_done <= 0; bits_total <= 0; errors_total <= 0;
                state <= S_TX;
            end
            S_TX: state <= S_TXW;
            S_TXW: if (tx_done) begin cnt <= 0; state <= S_COPY; end   // tx_busy is 0 next cycle
            S_COPY: begin
                cnt <= cnt + 1'b1;
                if (cnt == LDATA + 32) state <= S_RX;
            end
            S_RX: state <= S_RXW;
            S_RXW: if (rx_done) begin
                frames_done  <= frames_done + 1'b1;
                bits_total   <= bsum[32] ? 32'hFFFFFFFF : bsum[31:0];
                errors_total <= esum[32] ? 32'hFFFFFFFF : esum[31:0];
                state <= frames_done + 1 == FRAMES ? S_DONE : S_TX;
            end
            default: state <= S_IDLE;
        endcase
    end
endmodule
