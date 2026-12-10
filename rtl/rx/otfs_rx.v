// OTFS RX transform (spec 8.5): forward FFT of every grid_ram row, written back in place.
// Same row walk as otfs_tx with the FFT direction flipped.
module otfs_rx #(
    parameter M = 16,
    parameter N = 8
) (
    input                        clk,
    input                        rst,
    input                        start,
    output                       busy,
    output                       done,
    // grid_ram port A
    output                       g_we,
    output     [$clog2(M*N)-1:0] g_addr,
    output     [47:0]            g_wdata,
    input      [47:0]            g_rdata,
    // to FFT core
    output                       inverse,
    output                       m_valid,
    input                        m_ready,
    output     [47:0]            m_data,
    output                       m_sof,
    output                       m_eof,
    // from FFT core
    input                        s_valid,
    output                       s_ready,
    input      [47:0]            s_data
);
    otfs_tx #(.M(M), .N(N), .INVERSE(1'b0)) u_rows (
        .clk(clk), .rst(rst), .start(start), .busy(busy), .done(done),
        .g_we(g_we), .g_addr(g_addr), .g_wdata(g_wdata), .g_rdata(g_rdata),
        .inverse(inverse), .m_valid(m_valid), .m_ready(m_ready), .m_data(m_data),
        .m_sof(m_sof), .m_eof(m_eof), .s_valid(s_valid), .s_ready(s_ready), .s_data(s_data));
endmodule
