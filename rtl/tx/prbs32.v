// PRBS32 source (spec 8.5): MN bitpairs per start. Seed must be nonzero (frame_ctrl checks it).
module prbs32 #(
    parameter M = 16,
    parameter N = 8
) (
    input                          clk,
    input                          rst,
    input                          start,
    input      [31:0]              seed,
    output reg                     busy,
    output reg                     done,
    output                         m_valid,
    input                          m_ready,
    output     [1:0]               m_data,    // {bQ, bI}
    output                         m_sof,
    output                         m_eof,
    output     [$clog2(M*N)-1:0]   m_index
);
    localparam MN = M * N;

    function [31:0] step(input [31:0] x);
        step = (x >> 1) ^ (x[0] ? 32'h80200003 : 32'h0);
    endfunction

    reg  [31:0]             s;
    reg  [$clog2(MN)-1:0]   idx;
    wire [31:0]             s1 = step(s);

    assign m_valid = busy & ~done;
    assign m_data  = {s1[0], s[0]};
    assign m_index = idx;
    assign m_sof   = m_valid && idx == 0;
    assign m_eof   = m_valid && idx == MN - 1;

    always @(posedge clk) begin
        done <= 1'b0;
        if (rst) begin
            busy <= 1'b0;
            idx  <= 0;
        end else if (done) begin
            busy <= 1'b0;                      // busy stays high through the done pulse
        end else if (start && !busy) begin
            s    <= seed;
            idx  <= 0;
            busy <= 1'b1;
        end else if (m_valid && m_ready) begin
            s   <= step(s1);
            idx <= idx + 1'b1;
            if (idx == MN - 1) done <= 1'b1;
        end
    end
endmodule
