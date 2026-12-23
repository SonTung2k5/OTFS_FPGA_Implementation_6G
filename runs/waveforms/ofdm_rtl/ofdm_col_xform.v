// Column-wise FFT/IFFT sequencer for ofdm_core (mirrors rtl/tx/otfs_tx.v, iterating columns).
// Streams each column col=0..N-1 (rows 0..M-1) through fft_row_core #(.N(M)) and writes back in place.
module ofdm_col_xform #(
    parameter M = 16,
    parameter N = 8,
    parameter INVERSE = 1'b1
) (
    input                        clk,
    input                        rst,
    input                        start,
    output                       busy,
    output                       done,
    output                       g_we,
    output     [$clog2(M*N)-1:0] g_addr,
    output     [47:0]            g_wdata,
    input      [47:0]            g_rdata,
    output                       inverse,
    output                       m_valid,
    input                        m_ready,
    output     [47:0]            m_data,
    output                       m_sof,
    output                       m_eof,
    input                        s_valid,
    output                       s_ready,
    input      [47:0]            s_data
);
    localparam IDLE = 3'd0, ADDR = 3'd1, SEND = 3'd2, RECV = 3'd3, DONE = 3'd4;

    reg [2:0]           state;
    reg [$clog2(M)-1:0] row;
    reg [$clog2(N)-1:0] col;

    assign busy    = (state != IDLE);
    assign done    = (state == DONE);
    assign g_addr  = {row, col};
    assign g_we    = (state == RECV) && s_valid;
    assign g_wdata = s_data;
    assign inverse = INVERSE;
    assign m_valid = (state == SEND);
    assign m_data  = g_rdata;
    assign m_sof   = m_valid && row == 0;
    assign m_eof   = m_valid && row == M - 1;
    assign s_ready = (state == RECV);

    always @(posedge clk) begin
        if (rst) begin
            state <= IDLE;
            row   <= 0;
            col   <= 0;
        end else case (state)
            IDLE: if (start) begin
                row   <= 0;
                col   <= 0;
                state <= ADDR;
            end
            ADDR: state <= SEND;
            SEND: if (m_ready) begin
                row   <= row + 1'b1;
                state <= (row == M - 1) ? RECV : ADDR;
            end
            RECV: if (s_valid) begin
                row <= row + 1'b1;
                if (row == M - 1) begin
                    col   <= col + 1'b1;
                    state <= (col == N - 1) ? DONE : ADDR;
                end
            end
            default: state <= IDLE;
        endcase
    end
endmodule
