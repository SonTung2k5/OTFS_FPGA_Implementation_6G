// Shared RAM (spec 8.2, 8.5): port A read/write, port B read only, 1-cycle read latency.
// grid_ram = frame_ram #(.DEPTH(M*N), .WIDTH(48)); tx_ram, rx_ram, ref_bit_ram and tap_ram write on A, read on B.
// Never read on B the address A is writing in the same cycle (spec 8.1).
module frame_ram #(
    parameter DEPTH = 128,
    parameter WIDTH = 48
) (
    input                          clk,
    input                          a_we,
    input      [$clog2(DEPTH)-1:0] a_addr,
    input      [WIDTH-1:0]         a_wdata,
    output reg [WIDTH-1:0]         a_rdata,
    input      [$clog2(DEPTH)-1:0] b_addr,
    output reg [WIDTH-1:0]         b_rdata
);
    reg [WIDTH-1:0] mem [0:DEPTH-1];

    // written in the form Quartus maps to block RAM: no reset, new data on port A during a write
    always @(posedge clk) begin
        if (a_we) begin
            mem[a_addr] <= a_wdata;
            a_rdata     <= a_wdata;
        end else begin
            a_rdata     <= mem[a_addr];
        end
    end

    always @(posedge clk) b_rdata <= mem[b_addr];
endmodule
