// Reads the grid in order i = 0..MN-1 and decides 2 bits per point from the signs (spec 8.5).
// bI = (I < 0), bQ = (Q < 0); an exact zero gives bit 0.
module qpsk_demapper #(
    parameter MN = 128
) (
    input                        clk,
    input                        rst,
    input                        start,
    output                       busy,
    output                       done,
    output     [$clog2(MN)-1:0]  g_raddr,
    input      [47:0]            g_rdata,
    output                       m_valid,
    input                        m_ready,
    output     [1:0]             m_data,    // {bQ, bI}
    output     [$clog2(MN)-1:0]  m_index,
    output                       m_sof,
    output                       m_eof
);
    localparam IDLE = 2'd0, ADDR = 2'd1, SEND = 2'd2, DONE = 2'd3;

    reg [1:0]            state;
    reg [$clog2(MN)-1:0] idx;

    assign busy    = (state != IDLE);
    assign done    = (state == DONE);
    assign g_raddr = idx;
    assign m_valid = (state == SEND);
    assign m_data  = {g_rdata[47], g_rdata[23]};    // sign bits of Q and I
    assign m_index = idx;
    assign m_sof   = m_valid && idx == 0;
    assign m_eof   = m_valid && idx == MN - 1;

    always @(posedge clk) begin
        if (rst) begin
            state <= IDLE;
            idx   <= 0;
        end else case (state)
            IDLE: if (start) begin
                idx   <= 0;
                state <= ADDR;
            end
            ADDR: state <= SEND;                    // one cycle of RAM read latency
            SEND: if (m_ready) begin
                if (idx == MN - 1) state <= DONE;
                else begin
                    idx   <= idx + 1'b1;
                    state <= ADDR;
                end
            end
            default: state <= IDLE;
        endcase
    end
endmodule
