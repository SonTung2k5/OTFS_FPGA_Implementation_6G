// Reads grid_ram column by column and adds the cyclic prefix (spec 8.5).
// For each column n: rows M-LCP..M-1 (the prefix), then rows 0..M-1. M and N are powers of two.
module cp_insert #(
    parameter M   = 16,
    parameter N   = 8,
    parameter LCP = 2
) (
    input                        clk,
    input                        rst,
    input                        start,
    output                       busy,
    output                       done,
    output     [$clog2(M*N)-1:0] g_raddr,
    input      [47:0]            g_rdata,
    output                       m_valid,
    input                        m_ready,
    output     [47:0]            m_data,
    output                       m_sof,
    output                       m_eof
);
    localparam JW = $clog2(M + LCP);
    localparam IDLE = 2'd0, ADDR = 2'd1, SEND = 2'd2, DONE = 2'd3;

    reg [1:0]           state;
    reg [$clog2(N)-1:0] n;                     // column
    reg [JW-1:0]        j;                     // position inside the column, 0..M+LCP-1

    wire [JW-1:0] shifted = j - LCP;           // low bits = (j - LCP) mod M = the row
    wire          last_j  = (j == M + LCP - 1);

    assign g_raddr = {shifted[$clog2(M)-1:0], n};   // row*N + n
    assign busy    = (state != IDLE);
    assign done    = (state == DONE);
    assign m_valid = (state == SEND);
    assign m_data  = g_rdata;                  // stable in SEND because the address is held
    assign m_sof   = m_valid && n == 0 && j == 0;
    assign m_eof   = m_valid && n == N - 1 && last_j;

    always @(posedge clk) begin
        if (rst) begin
            state <= IDLE;
            n     <= 0;
            j     <= 0;
        end else case (state)
            IDLE: if (start) begin
                n     <= 0;
                j     <= 0;
                state <= ADDR;
            end
            ADDR: state <= SEND;               // one cycle of RAM read latency
            SEND: if (m_ready) begin
                state <= ADDR;
                if (last_j) begin
                    j <= 0;
                    n <= n + 1'b1;
                    if (n == N - 1) state <= DONE;
                end else
                    j <= j + 1'b1;
            end
            default: state <= IDLE;
        endcase
    end
endmodule
