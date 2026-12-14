// Complex multiply-accumulate on iq24 words (spec 8.8): m = sum of a*b, or of conj(a)*b when conj = 1.
// s_first starts a new sum, s_last ends it; m_valid pulses 2 cycles after s_last was accepted.
// Takes one pair per cycle, sums may be back to back. m_re/m_im are valid while m_valid = 1.
// Exact: no rounding or saturation, the user scales the result. F(m) = F(a) + F(b).
// 64 bits hold 2^15 pairs of any value; the longest sum is M*N = 4096.
module complex_mac (
    input                    clk,
    input                    rst,
    input                    conj,
    input                    s_valid,
    input                    s_first,
    input                    s_last,
    input      [47:0]        a,       // {Q, I}
    input      [47:0]        b,
    output reg               m_valid,
    output reg signed [63:0] m_re,
    output reg signed [63:0] m_im
);
    wire signed [23:0] ar = a[23:0], ai = a[47:24], br = b[23:0], bi = b[47:24];

    reg signed [47:0] p_rr, p_ii, p_ri, p_ir;
    reg               v, first, last, cj;

    wire signed [48:0] re = cj ? p_rr + p_ii : p_rr - p_ii;
    wire signed [48:0] im = cj ? p_ri - p_ir : p_ri + p_ir;

    always @(posedge clk) begin
        p_rr  <= ar * br;
        p_ii  <= ai * bi;
        p_ri  <= ar * bi;
        p_ir  <= ai * br;
        first <= s_first;
        last  <= s_last;
        cj    <= conj;
        if (v) begin
            m_re <= (first ? 64'sd0 : m_re) + re;
            m_im <= (first ? 64'sd0 : m_im) + im;
        end
        v       <= s_valid && !rst;
        m_valid <= v && last && !rst;
    end
endmodule
