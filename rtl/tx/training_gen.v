// Training burst for self-sync and channel estimation (spec 8.5): 4096 iq16 samples {Q, I},
// all zero except I = 0.5 at t = 0, 256, ..., 3840.
module training_gen (
    input             clk,
    input             rst,
    input             start,
    output            busy,
    output reg        done,
    output reg        m_valid,
    input             m_ready,
    output     [31:0] m_data,
    output            m_sof,
    output            m_eof
);
    reg [11:0] t;

    assign busy   = m_valid || done;
    assign m_data = (m_valid && t[7:0] == 0) ? 32'h0000_2000 : 32'h0;
    assign m_sof  = m_valid && t == 0;
    assign m_eof  = m_valid && &t;

    always @(posedge clk) begin
        done <= 1'b0;
        if (rst) begin
            m_valid <= 1'b0;
        end else if (!busy) begin
            if (start) begin
                m_valid <= 1'b1;
                t       <= 0;
            end
        end else if (m_valid && m_ready) begin
            t <= t + 1'b1;
            if (&t) begin
                m_valid <= 1'b0;
                done    <= 1'b1;
            end
        end
    end
endmodule
