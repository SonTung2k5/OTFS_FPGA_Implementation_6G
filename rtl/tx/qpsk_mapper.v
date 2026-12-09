// bitpair {bQ, bI} -> iq24 QPSK point (+-0.5 at F18 = +-131072), one register stage (spec 8.5).
module qpsk_mapper #(
    parameter MN = 128
) (
    input                        clk,
    input                        rst,
    input                        s_valid,
    output                       s_ready,
    input      [1:0]             s_data,
    input      [$clog2(MN)-1:0]  s_index,
    output reg                   m_valid,
    input                        m_ready,
    output reg [47:0]            m_data,
    output reg [$clog2(MN)-1:0]  m_index
);
    assign s_ready = !m_valid || m_ready;

    always @(posedge clk) begin
        if (rst) m_valid <= 1'b0;
        else if (s_ready) begin
            m_valid <= s_valid;
            if (s_valid) begin
                m_data  <= {s_data[1] ? 24'hFE0000 : 24'h020000,    // Q
                            s_data[0] ? 24'hFE0000 : 24'h020000};   // I
                m_index <= s_index;
            end
        end
    end
endmodule
