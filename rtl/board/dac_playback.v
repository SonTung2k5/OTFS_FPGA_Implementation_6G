// Scope view of a frame on an 8-bit R2R DAC (spec 8.3). Listens to the tx_ram read bus and the rx_ram write bus,
// keeps the top 8 bits of I for the LDATA data samples, and replays them in a loop at 50 MHz / STEP.
// sel_async (SW0): 0 = before the channel, 1 = after. Until a whole RX frame has arrived the DAC runs a 0..255 ramp.
// The RX window does not follow the channel offset.
module dac_playback #(
    parameter LDATA = 144,            // data samples per frame
    parameter TXAW  = 13,
    parameter RXAW  = 13,
    parameter STEP  = 25,             // clocks per DAC sample
    parameter GAP   = 16              // mid-scale samples between repeats
) (
    input             clk,
    input             rst,
    input             sel_async,
    input      [2:0]  state,          // frame_ctrl state, 0 in SELFTEST builds
    input      [15:0] tx_len,
    input  [TXAW-1:0] txr_addr,
    input      [31:0] txr_rdata,      // {Q, I}, one clock after txr_addr
    input             rxw_we,
    input  [RXAW-1:0] rxw_addr,
    input      [31:0] rxw_wdata,      // {Q, I}
    output reg [7:0]  dac,
    output reg        sync            // high during the data samples (ramp: codes 0..127)
);
    localparam S_TX_READY = 3'd2, S_LOAD_RX = 3'd3;
    localparam LOOP = LDATA + GAP;
    localparam IW   = $clog2(LOOP > 256 ? LOOP : 256);
    localparam AW   = $clog2(2 * LDATA);

    // capture: lower half = before, upper half = after. The host never reads TX and writes RX at the same time.
    reg            tx_en;
    reg [TXAW-1:0] tx_addr;
    wire           rx_en   = state == S_LOAD_RX && rxw_we;
    wire [15:0]    base    = tx_len - LDATA;
    wire [15:0]    w_index = (rx_en ? rxw_addr : tx_addr) - base;       // before the window wraps to a large value
    wire           w_en    = (rx_en || tx_en) && w_index < LDATA;
    wire [15:0]    w_i     = rx_en ? rxw_wdata[15:0] : txr_rdata[15:0];
    wire [AW-1:0]  w_addr  = w_index + (rx_en ? LDATA : 0);
    reg            captured;
    always @(posedge clk) begin
        tx_en   <= state == S_TX_READY;
        tx_addr <= txr_addr;
        if (rst)                                         captured <= 1'b0;
        else if (rx_en && w_index == LDATA - 1)          captured <= 1'b1;
    end

    // replay
    reg [1:0]    sel;
    reg [4:0]    tick;
    reg [IW-1:0] index;
    wire [AW-1:0] r_addr = index + (sel[1] ? LDATA : 0);
    wire [7:0]    r_data;
    frame_ram #(.DEPTH(2 * LDATA), .WIDTH(8)) wave_ram (.clk(clk), .a_we(w_en), .a_addr(w_addr),
        .a_wdata({~w_i[15], w_i[14:8]}), .a_rdata(), .b_addr(r_addr), .b_rdata(r_data));

    reg       play, high;                                // index stage delayed to match r_data
    reg [7:0] ramp;
    always @(posedge clk) begin
        sel <= {sel[0], sel_async};
        if (rst) begin
            tick <= 0; index <= 0; play <= 1'b0; high <= 1'b0; ramp <= 8'd0; dac <= 8'd0; sync <= 1'b0;
        end else begin
            tick <= tick == STEP - 1 ? 5'd0 : tick + 5'd1;
            // >=: the index may be past the end of the shorter loop when the ramp stops
            if (tick == STEP - 1) index <= index >= (captured ? LOOP - 1 : 255) ? 0 : index + 1'b1;
            play <= captured;
            high <= index < (captured ? LDATA : 128);
            ramp <= index[7:0];
            dac  <= !play ? ramp : high ? r_data : 8'd128;
            sync <= high;
        end
    end
endmodule
