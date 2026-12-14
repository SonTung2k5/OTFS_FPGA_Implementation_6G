// Channel operator on the delay-time grid, the grid between the TX IFFT and the RX FFT (spec 8.8).
//   adj = 0:  y[m,n] = sum_p      w_p(m,n)      * x[(m-d_p) mod M, n]          (channel H)
//   adj = 1:  y[m,n] = sum_p conj(w_p(m+d_p,n)) * x[(m+d_p) mod M, n]          (its adjoint, replaces chan_adjoint)
//   w_p(m,n) = gain_p * exp(j*phase_inc_p*t),  t = data_start + n*(M+LCP) + LCP + (m mod M)
// The prefix makes every delay wrap inside its own column, so no CP samples are stored. Needs delay <= LCP.
// x and y are separate RAMs with 1-cycle read. Inputs stay stable while busy; tap_count is 1..4.
//
// Arithmetic that model/fixed.py must copy bit for bit (rs = round half-even, then saturate to 24 bits):
//   w = rs(gain * (cos + j*sin), 12)     gain F14, cos/sin F16 from phase_nco, w F18, I and Q separately
//   y = rs(sum of all taps, 18)          the sum is exact, rounded once
module chan_apply #(
    parameter M   = 16,
    parameter N   = 8,
    parameter LCP = 2
) (
    input                        clk,
    input                        rst,
    input                        start,
    output                       busy,
    output                       done,
    input                        adj,
    input      [15:0]            data_start,   // 0, or 4096 with training; never the sync offset
    input      [2:0]             tap_count,
    output     [1:0]             tap_raddr,
    input      [79:0]            tap_rdata,    // {Q, I, phase_inc, delay}
    output     [$clog2(M*N)-1:0] x_raddr,
    input      [47:0]            x_rdata,
    output reg                   y_we,
    output     [$clog2(M*N)-1:0] y_waddr,
    output reg [47:0]            y_wdata,
    output reg                   sat_pulse
);
    localparam MW = $clog2(M), NW = $clog2(N), GW = $clog2(M*N);
    localparam IDLE = 2'd0, RUN = 2'd1, FLUSH = 2'd2, DONE = 2'd3;

    // Returns {saturated, value}.
    function [24:0] rs(input signed [63:0] v, input integer sh);
        reg signed [63:0] q;
        reg               half, rest;
        begin
            q    = v >>> sh;
            half = v[sh-1];
            rest = |(v & ((64'd1 << (sh - 1)) - 64'd1));
            if (half && (rest || q[0])) q = q + 1;
            if      (q >  64'sd8388607) rs = {1'b1, 24'h7FFFFF};
            else if (q < -64'sd8388608) rs = {1'b1, 24'h800000};
            else                        rs = {1'b0, q[23:0]};
        end
    endfunction

    reg  [1:0]    state;
    reg  [GW-1:0] cnt;                        // {n, m}: down one column, then the next
    reg  [1:0]    p;
    reg  [15:0]   col_t;                       // t of row 0 in this column
    reg  [GW-1:0] out;                         // {n, m} of the next result
    wire          last_tap = p == tap_count - 1'b1;

    assign busy      = state != IDLE;
    assign done      = state == DONE;
    assign tap_raddr = p;

    // ---------------------------------------------------------------- pipeline, one tap per cycle
    // 1: tap_ram answers. 2: rows and time. 6: phase. 7: gain * phase. 8: weight and x meet in the MAC.
    reg               v1, f1, l1;
    reg  [GW-1:0]     c1;
    reg  [15:0]       t1;
    wire [MW-1:0]     d  = tap_rdata[MW-1:0];
    wire [MW-1:0]     xm = adj ? c1[MW-1:0] + d : c1[MW-1:0] - d;       // row to read
    wire [MW-1:0]     wm = adj ? xm : c1[MW-1:0];                       // row that sets the time

    reg  [31:0]       inc2;
    reg  [15:0]       t2;
    reg  [8:2]        v, f, l;                                          // valid, first tap, last tap
    reg  [5*GW-1:0]   xa;                                               // x address, stages 2..6
    reg  [5*32-1:0]   g;                                                // gain, stages 2..6

    wire signed [17:0] c6, s6;
    phase_nco u_nco (.clk(clk), .rst(rst), .s_valid(v[2]), .phase_inc(inc2), .t(t2),
        .m_valid(), .m_cos(c6), .m_sin(s6));

    wire signed [15:0] gi = g[4*32 +: 16], gq = g[4*32+16 +: 16];
    reg  signed [33:0] p_ic, p_qs, p_is, p_qc;
    reg  [GW-1:0]      xa7;
    reg  [47:0]        w8;
    reg                wsat8;
    wire [24:0]        wi = rs(p_ic - p_qs, 12);
    wire [24:0]        wq = rs(p_is + p_qc, 12);

    assign x_raddr = xa7;                                               // x_rdata arrives in stage 8

    wire               mac_valid;
    wire signed [63:0] mac_re, mac_im;
    complex_mac u_mac (.clk(clk), .rst(rst), .conj(adj), .s_valid(v[8]), .s_first(f[8]), .s_last(l[8]),
        .a(w8), .b(x_rdata), .m_valid(mac_valid), .m_re(mac_re), .m_im(mac_im));

    wire [24:0] yi = rs(mac_re, 18);
    wire [24:0] yq = rs(mac_im, 18);

    assign y_waddr = {out[MW-1:0], out[GW-1:MW]};                       // m*N + n

    always @(posedge clk) begin
        c1 <= cnt;  t1 <= col_t;  f1 <= p == 0;  l1 <= last_tap;
        inc2 <= tap_rdata[47:16];
        t2   <= t1 + wm;
        xa   <= {xa[4*GW-1:0], xm, c1[GW-1:MW]};
        g    <= {g[4*32-1:0], tap_rdata[79:48]};
        f    <= {f[7:2], f1};
        l    <= {l[7:2], l1};
        // 7
        p_ic <= gi * c6;  p_qs <= gq * s6;  p_is <= gi * s6;  p_qc <= gq * c6;
        xa7  <= xa[4*GW +: GW];
        // 8
        w8    <= {wq[23:0], wi[23:0]};
        wsat8 <= wi[24] | wq[24];
        // result
        y_wdata   <= {yq[23:0], yi[23:0]};
        sat_pulse <= !rst && ((mac_valid && (yi[24] | yq[24])) || (v[8] && wsat8));

        if (rst) begin
            state <= IDLE;
            v1    <= 1'b0;
            v     <= 0;
            y_we  <= 1'b0;
        end else begin
            v1   <= state == RUN;
            v    <= {v[7:2], v1};
            y_we <= mac_valid;
            if (y_we) out <= out + 1'b1;
            case (state)
                IDLE: if (start) begin
                    state <= RUN;
                    cnt  <= 0;
                    out   <= 0;
                    p     <= 0;
                    col_t <= data_start + LCP;
                end
                RUN: begin
                    p <= last_tap ? 2'd0 : p + 1'b1;
                    if (last_tap) begin
                        cnt <= cnt + 1'b1;
                        if (&cnt[MW-1:0]) col_t <= col_t + M + LCP;
                        if (&cnt)         state <= FLUSH;
                    end
                end
                FLUSH: if (y_we && &out) state <= DONE;
                default: state <= IDLE;
            endcase
        end
    end
endmodule
