// Compares received bit pairs with ref_bit_ram and counts bits and errors (spec 8.5).
// A symbol is counted one cycle after it is accepted (ref_bit_ram read latency).
module ber_counter #(
    parameter MN = 128
) (
    input                        clk,
    input                        rst,
    input                        clear,
    input                        s_valid,
    output                       s_ready,
    input      [1:0]             s_data,      // {bQ, bI}
    input      [$clog2(MN)-1:0]  s_index,
    output     [$clog2(MN)-1:0]  ref_raddr,
    input      [1:0]             ref_rdata,
    input                        inject_err,  // debug: flip bI of symbol 0
    input                        frame_ok,    // 0 = frame failed, report nothing
    output     [31:0]            bits_checked,
    output     [31:0]            bit_errors
);
    reg        pending;
    reg [1:0]  got;
    reg [31:0] bits, errors;

    wire [1:0] diff  = got ^ ref_rdata;
    wire [1:0] wrong = diff[0] + diff[1];

    assign s_ready      = 1'b1;
    assign ref_raddr    = s_index;
    assign bits_checked = frame_ok ? bits   : 32'd0;
    assign bit_errors   = frame_ok ? errors : 32'd0;

    always @(posedge clk) begin
        if (rst || clear) begin
            pending <= 1'b0;
            bits    <= 32'd0;
            errors  <= 32'd0;
        end else begin
            pending <= s_valid;
            got     <= s_data ^ {1'b0, inject_err && s_index == 0};
            if (pending) begin             // both counters stop at 0xFFFFFFFF
                bits   <= (bits > 32'hFFFFFFFD)           ? 32'hFFFFFFFF : bits + 32'd2;
                errors <= (errors > 32'hFFFFFFFF - wrong) ? 32'hFFFFFFFF : errors + wrong;
            end
        end
    end
endmodule
