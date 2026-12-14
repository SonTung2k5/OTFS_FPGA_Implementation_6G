// Byte FIFO, first-word-fall-through. DEPTH bytes total (RAM + output register).
// RAM has a synchronous read (M9K); a prefetch stage fills the output register.
module byte_fifo #(parameter DEPTH = 1024) (
    input clk, input rst,
    input s_valid, output s_ready, input [7:0] s_data,
    output m_valid, input m_ready, output [7:0] m_data,
    output reg overflow,
    output [$clog2(DEPTH):0] level
);
    // DEPTH must be a power of two (pointers wrap by truncation).
    localparam AW = $clog2(DEPTH);

    reg [7:0] mem [0:DEPTH-1];
    reg [AW:0] wr_ptr, rd_ptr;
    reg [7:0] ram_q, out_data;
    reg pending, out_valid;          // pending: ram_q holds a fetched byte for next cycle

    wire [AW:0] in_ram = wr_ptr - rd_ptr;
    assign level   = in_ram + pending + out_valid;
    assign s_ready = (level != DEPTH);
    assign m_valid = out_valid;
    assign m_data  = out_data;

    wire do_wr   = s_valid && s_ready;
    wire out_free = !out_valid || m_ready;   // output empty after this cycle (pending is 0 when we issue)
    // bypass: empty FIFO and free output register -> byte goes straight to output (m_valid next cycle)
    wire bypass  = do_wr && (in_ram == 0) && !pending && out_free;
    wire do_rd   = (in_ram != 0) && !pending && out_free;

    always @(posedge clk) begin
        if (do_wr && !bypass) mem[wr_ptr[AW-1:0]] <= s_data;
        ram_q <= mem[rd_ptr[AW-1:0]];
    end

    always @(posedge clk) begin
        if (rst) begin
            wr_ptr <= 0; rd_ptr <= 0; pending <= 0; out_valid <= 0; overflow <= 0;
        end else begin
            overflow <= s_valid && !s_ready;
            if (do_wr && !bypass) wr_ptr <= wr_ptr + 1'b1;
            if (do_rd) rd_ptr <= rd_ptr + 1'b1;
            pending <= do_rd;
            if (pending) begin out_data <= ram_q; out_valid <= 1'b1; end
            else if (bypass) begin out_data <= s_data; out_valid <= 1'b1; end
            else if (m_ready) out_valid <= 1'b0;
        end
    end
endmodule
