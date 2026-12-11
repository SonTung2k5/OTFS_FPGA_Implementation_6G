// Per-frame cycle and clipping counters (spec 8.5). All stop at 0xFFFFFFFF.
module perf_counters (
    input             clk,
    input             rst,
    input             clear,         // at tx_start
    input             tx_busy,
    input             rx_busy,
    input             quant_clip,    // from iq_quant (TX only)
    input             fft_sat,       // from fft_row_core (TX or RX)
    output reg [31:0] tx_cycles,
    output reg [31:0] rx_cycles,
    output reg [31:0] clip_tx,
    output reg [31:0] clip_rx
);
    function [31:0] bump(input [31:0] c, input en);
        bump = (en && c != 32'hFFFFFFFF) ? c + 32'd1 : c;
    endfunction

    always @(posedge clk) begin
        if (rst || clear) begin
            tx_cycles <= 0;
            rx_cycles <= 0;
            clip_tx   <= 0;
            clip_rx   <= 0;
        end else begin
            tx_cycles <= bump(tx_cycles, tx_busy);
            rx_cycles <= bump(rx_cycles, rx_busy);
            clip_tx   <= bump(clip_tx, tx_busy && (quant_clip || fft_sat));
            clip_rx   <= bump(clip_rx, rx_busy && fft_sat);
        end
    end
endmodule
