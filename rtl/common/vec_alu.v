// Vector update for the CG detector (spec 8.8): m = a + k*b, or a - k*b when sub = 1, one iq24 word per cycle.
// a and b are {Q, I}, k is real and unsigned Q16.16, like lambda in START_RX. No stall, m_valid 2 cycles after s_valid.
//
// Arithmetic that model/fixed.py must copy bit for bit, I and Q separately:
//   m = (a * 65536 +- k * b) / 65536, rounded once half-even, then saturated to 24 bits
module vec_alu (
    input             clk,
    input             rst,
    input             sub,
    input      [31:0] k,
    input             s_valid,
    input      [47:0] a,
    input      [47:0] b,
    output reg        m_valid,
    output reg [47:0] m_data,
    output reg        sat_pulse
);
    // Returns {saturated, value}.
    function [24:0] rs16(input signed [57:0] v);
        reg signed [57:0] q;
        begin
            q = v >>> 16;
            if (v[15] && (|v[14:0] || v[16])) q = q + 1;
            if      (q >  58'sd8388607) rs16 = {1'b1, 24'h7FFFFF};
            else if (q < -58'sd8388608) rs16 = {1'b1, 24'h800000};
            else                        rs16 = {1'b0, q[23:0]};
        end
    endfunction

    wire signed [32:0] ks = {1'b0, k};
    wire signed [23:0] bi = b[23:0], bq = b[47:24]; // 24 bit cho I, 24 bit cho Q cua b

    reg                v, s;
    reg  signed [56:0] pi, pq;
    reg  signed [39:0] ai, aq;       // a * 65536

    wire [24:0] ri = rs16(s ? ai - pi : ai + pi); // s = 1 thuc hien a - ks x bi
    wire [24:0] rq = rs16(s ? aq - pq : aq + pq);

    always @(posedge clk) begin
        v         <= s_valid && !rst;
        s         <= sub;
        pi        <= ks * bi; // k x bi, cho phan I
        pq        <= ks * bq; // k xbq, cho phan Q
        ai        <= {a[23:0], 16'd0};
        aq        <= {a[47:24], 16'd0};
        m_valid   <= v && !rst;
        m_data    <= {rq[23:0], ri[23:0]};
        sat_pulse <= v && !rst && (ri[24] | rq[24]);
    end
endmodule
