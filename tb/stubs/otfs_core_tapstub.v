// Test-only otfs_core stand-in for tb_frame_ctrl_g5: same ports as rtl/common/otfs_core.v, fixed 20-cycle TX/RX,
// stores 4 taps from csi_*, tap_rdata = tap[tap_raddr] with 1-cycle latency (like a RAM).
// shortcut: delete once Khoi's G5 core has a real tap_ram; then point tb_frame_ctrl_g5 at the real core.
module otfs_core #(
    parameter M   = 16,
    parameter N   = 8,
    parameter LCP = 2,
    parameter TRAIN_EN = 0
) (
    input                                   clk,
    input                                   rst,
    input                                   core_abort,
    // TX
    input                                   tx_start,
    input      [31:0]                       tx_seed,
    input                                   tx_train,      // adds 4096 samples to tx_len (no training waveform)
    output                                  tx_busy,
    output                                  tx_done,
    output reg [15:0]                       tx_len,        // samples written to tx_ram
    input      [$clog2(TRAIN_EN*4096+N*(M+LCP))-1:0] txr_addr,      // read tx_ram only while tx_busy = 0
    output     [31:0]                       txr_rdata,
    // RX
    input                                   rxw_we,        // write rx_ram
    input      [$clog2(TRAIN_EN*4096+N*(M+LCP)+32)-1:0] rxw_addr,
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
    reg [4:0]  tc, rc;
    reg        tbusy, rbusy, txd, rxd;
    reg [79:0] tap [0:3];
    reg [7:0]  tapc;
    reg [79:0] trd;
    assign tx_busy = tbusy;  assign tx_done = txd;
    assign rx_busy = rbusy;  assign rx_done = rxd;
    assign txr_rdata = 32'd0;
    assign tap_rdata = trd;  assign tap_count = tapc;
    assign bits_checked = 2 * M * N;
    assign bit_errors = 32'd0; assign tx_cycles = 32'd0; assign rx_cycles = 32'd0;
    assign clip_tx = 32'd0; assign clip_rx = 32'd0; assign cg_iters = 8'd0;
    always @(posedge clk) begin
        trd <= tap[tap_raddr];
        if (csi_we) tap[csi_idx] <= csi_wdata;
        txd <= 1'b0; rxd <= 1'b0;
        if (rst || core_abort) begin
            tbusy <= 1'b0; rbusy <= 1'b0; tc <= 5'd0; rc <= 5'd0; tapc <= 8'd0; tx_len <= 16'd0; flags <= 32'd0; sync_offset <= 16'd0;
        end else begin
            if (tx_start && !tbusy) begin tbusy <= 1'b1; tc <= 5'd0; tx_len <= N * (M + LCP) + (tx_train ? 4096 : 0); end
            else if (tbusy) begin tc <= tc + 5'd1; if (tc == 5'd19) begin tbusy <= 1'b0; txd <= 1'b1; end end
            if (rx_start && !rbusy) begin rbusy <= 1'b1; rc <= 5'd0; tapc <= (rx_mode == 2'd1) ? {5'd0, csi_count} : (rx_mode == 2'd2) ? 8'd2 : 8'd0; end
            else if (rbusy) begin rc <= rc + 5'd1; if (rc == 5'd19) begin rbusy <= 1'b0; rxd <= 1'b1; end end
        end
    end
endmodule
