// Drops the cyclic prefix and puts rx_ram samples back into the grid (spec 8.5).
// Sample at data_start + n*(M+LCP) + LCP + m goes to grid[m*N + n], widened iq16 -> iq24.
module cp_remove #(
    parameter M   = 16,
    parameter N   = 8,
    parameter LCP = 2,
    parameter AW  = $clog2(N*(M+LCP) + 32)     // rx_ram address width
) (
    input                        clk,
    input                        rst,
    input                        start,
    output                       busy,
    output                       done,
    input      [15:0]            data_start,
    // rx_ram read port
    output     [AW-1:0]          r_raddr,
    input      [31:0]            r_rdata,
    // grid_ram write port
    output                       g_we,
    output     [$clog2(M*N)-1:0] g_waddr,
    output     [47:0]            g_wdata
);
    localparam IDLE = 2'd0, READ = 2'd1, WRITE = 2'd2, DONE = 2'd3;

    reg [1:0]           state;
    reg [$clog2(M)-1:0] m;                     // row
    reg [$clog2(N)-1:0] n;                     // column
    reg [15:0]          ptr;                   // current rx_ram address

    assign busy    = (state != IDLE);
    assign done    = (state == DONE);
    assign r_raddr = ptr[AW-1:0];
    assign g_we    = (state == WRITE);
    assign g_waddr = {m, n};                   // m*N + n
    assign g_wdata = {{4{r_rdata[31]}}, r_rdata[31:16], 4'b0,     // Q
                      {4{r_rdata[15]}}, r_rdata[15:0],  4'b0};    // I

    always @(posedge clk) begin
        if (rst) begin
            state <= IDLE;
            m     <= 0;
            n     <= 0;
        end else case (state)
            IDLE: if (start) begin
                m     <= 0;
                n     <= 0;
                ptr   <= data_start + LCP;     // skip the first prefix
                state <= READ;
            end
            READ: state <= WRITE;              // one cycle of RAM read latency
            WRITE: begin
                state <= READ;
                m     <= m + 1'b1;             // wraps to 0 after the last row
                if (m == M - 1) begin
                    ptr <= ptr + 1 + LCP;      // skip the next column's prefix
                    n   <= n + 1'b1;
                    if (n == N - 1) state <= DONE;
                end else
                    ptr <= ptr + 1'b1;
            end
            default: state <= IDLE;
        endcase
    end
endmodule
