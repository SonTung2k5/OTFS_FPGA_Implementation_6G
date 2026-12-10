// iq24 -> iq16 (spec 8.5): drop 4 low bits with round-half-even, then saturate. One register stage.
module iq_quant (
    input             clk,
    input             rst,
    input             s_valid,
    output            s_ready,
    input      [47:0] s_data,       // {Q[23:0], I[23:0]}
    input             s_sof,
    input             s_eof,
    output reg        m_valid,
    input             m_ready,
    output reg [31:0] m_data,       // {Q[15:0], I[15:0]}
    output reg        m_sof,
    output reg        m_eof,
    output reg        clip_pulse    // one cycle, when an accepted sample was saturated
);
    // Returns {clipped, value}.
    function [16:0] q16(input signed [23:0] x);
        reg signed [20:0] r;
        begin
            r = $signed(x[23:4]);
            if (x[3] && (|x[2:0] || x[4])) r = r + 21'sd1;     // above half, or half and odd
            if      (r >  21'sd32767) q16 = {1'b1, 16'h7FFF};
            else if (r < -21'sd32768) q16 = {1'b1, 16'h8000};
            else                      q16 = {1'b0, r[15:0]};
        end
    endfunction

    wire [16:0] i = q16(s_data[23:0]);
    wire [16:0] q = q16(s_data[47:24]);

    assign s_ready = !m_valid || m_ready;

    always @(posedge clk) begin
        clip_pulse <= 1'b0;
        if (rst) m_valid <= 1'b0;
        else if (s_ready) begin
            m_valid <= s_valid;
            if (s_valid) begin
                m_data     <= {q[15:0], i[15:0]};
                m_sof      <= s_sof;
                m_eof      <= s_eof;
                clip_pulse <= i[16] | q[16];
            end
        end
    end
endmodule
