// N-point unitary FFT/IFFT on one row of iq24 samples (spec 8.5). N = 4..32, power of two.
//
// Arithmetic that model/fixed.py must copy bit for bit:
//   1. Load x[n] at address bitreverse(n).
//   2. If log2(N) is odd: every word becomes rs(word * 46341, 16)   (46341 = 1/sqrt(2) in F16).
//   3. log2(N) radix-2 DIT stages s = 0, 1, ...: t = rs(b * W, 16); a' = a + t; b' = a - t.
//      In the first floor(log2(N)/2) stages only: a' = rs(a + t, 1), b' = rs(a - t, 1).
//   rs(v, sh) = v / 2^sh rounded half-even, then saturated to 24 bits (I and Q separately).
//   rs is applied to the whole sum, e.g. t.re = rs(b.re*W.re - b.im*W.im, 16).
//   W = round(65536 * exp(-+j*2*pi*k/(2*half))), half = 2^s; minus = FFT, plus = IFFT.
module fft_row_core #(
    parameter N = 8
) (
    input             clk,
    input             rst,
    input             inverse,
    input             s_valid,
    output            s_ready,
    input      [47:0] s_data,
    input             s_sof,
    input             s_eof,      // unused: a row is always N words
    output            m_valid,
    input             m_ready,
    output     [47:0] m_data,
    output            m_sof,
    output            m_eof,
    output reg        sat_pulse
);
    localparam L = $clog2(N);
    localparam LOAD = 3'd0, RD = 3'd1, MUL = 3'd2, ADD = 3'd3, OUT = 3'd4;

    reg        [2:0]   state;
    reg        [L-1:0] cnt;       // word index (load, scale, out) or butterfly index
    reg        [2:0]   stage;
    reg                scaling;   // the 1/sqrt(2) pass of odd log2(N)
    reg                inv;
    reg        [47:0]  mem [0:N-1];

    function [L-1:0] bitrev(input [L-1:0] x);
        integer i;
        for (i = 0; i < L; i = i + 1) bitrev[i] = x[L-1-i];
    endfunction

    // cos(2*pi*k/32) in F16, k = 0..8
    function signed [17:0] qcos(input [3:0] k);
        case (k)
            4'd0: qcos = 18'sd65536;
            4'd1: qcos = 18'sd64277;
            4'd2: qcos = 18'sd60547;
            4'd3: qcos = 18'sd54491;
            4'd4: qcos = 18'sd46341;
            4'd5: qcos = 18'sd36410;
            4'd6: qcos = 18'sd25080;
            4'd7: qcos = 18'sd12785;
            default: qcos = 18'sd0;
        endcase
    endfunction

    // Returns {saturated, value}.
    function [24:0] rs(input signed [47:0] v, input integer sh);
        reg signed [47:0] q;
        reg               half, rest;
        begin
            q    = v >>> sh;
            half = (sh != 0) && v[sh-1];
            rest = (sh > 1) && |(v & ((48'd1 << (sh - 1)) - 48'd1));
            if (half && (rest || q[0])) q = q + 1;
            if      (q >  48'sd8388607) rs = {1'b1, 24'h7FFFFF};
            else if (q < -48'sd8388608) rs = {1'b1, 24'h800000};
            else                        rs = {1'b0, q[23:0]};
        end
    endfunction

    // Butterfly addresses and twiddle for the current cnt and stage
    wire [L-1:0] half = {{(L-1){1'b0}}, 1'b1} << stage;
    wire [L-1:0] pos  = cnt & (half - 1'b1);
    wire [L-1:0] ia   = scaling ? cnt : (((cnt - pos) << 1) | pos);
    wire [L-1:0] ib   = scaling ? cnt : (ia | half);
    wire [3:0]   k    = pos << (3'd4 - stage);   // index into a 32-point circle, 0..15
    wire signed [17:0] cos_k = (k <= 4'd8) ? qcos(k) : -qcos(4'd0 - k);   // 4'd0 - k = 16 - k
    wire signed [17:0] sin_k = (k <= 4'd8) ? qcos(4'd8 - k) : qcos(k - 4'd8);

    reg signed [23:0] ar, ai, br, bi;
    reg signed [17:0] wr, wi;
    reg signed [41:0] p_rr, p_ii, p_ri, p_ir;

    wire [24:0] tr = rs(p_rr - p_ii, 16);
    wire [24:0] ti = rs(p_ri + p_ir, 16);
    wire signed [23:0] trv = tr[23:0], tiv = ti[23:0];

    wire shift = (stage < L/2);
    wire [24:0] xr = rs(ar + trv, shift);
    wire [24:0] xi = rs(ai + tiv, shift);
    wire [24:0] yr = rs(ar - trv, shift);
    wire [24:0] yi = rs(ai - tiv, shift);

    wire last_word = (cnt == N - 1);
    wire last_bfly = (cnt == N/2 - 1);
    wire [L-1:0] widx = s_sof ? {L{1'b0}} : cnt;

    assign s_ready = (state == LOAD);
    assign m_valid = (state == OUT);
    assign m_data  = mem[cnt];
    assign m_sof   = m_valid && (cnt == 0);
    assign m_eof   = m_valid && last_word;

    always @(posedge clk) begin
        sat_pulse <= 1'b0;
        if (rst) begin
            state <= LOAD;
            cnt   <= 0;
        end else case (state)
            LOAD: if (s_valid) begin
                if (s_sof) inv <= inverse;
                mem[bitrev(widx)] <= s_data;
                cnt <= widx + 1'b1;
                if (widx == N - 1) begin
                    state   <= RD;
                    cnt     <= 0;
                    stage   <= 0;
                    scaling <= L[0];
                end
            end
            RD: begin
                {ai, ar} <= mem[ia];
                {bi, br} <= mem[ib];
                wr <= scaling ? 18'sd46341 : cos_k;
                wi <= scaling ? 18'sd0 : (inv ? sin_k : -sin_k);
                state <= MUL;
            end
            MUL: begin
                p_rr <= br * wr;
                p_ii <= bi * wi;
                p_ri <= br * wi;
                p_ir <= bi * wr;
                state <= ADD;
            end
            ADD: begin
                state <= RD;
                cnt   <= cnt + 1'b1;
                if (scaling) begin
                    mem[ia]   <= {tiv, trv};
                    sat_pulse <= tr[24] | ti[24];
                    if (last_word) begin
                        scaling <= 1'b0;
                        cnt     <= 0;
                    end
                end else begin
                    mem[ia]   <= {xi[23:0], xr[23:0]};
                    mem[ib]   <= {yi[23:0], yr[23:0]};
                    sat_pulse <= tr[24] | ti[24] | xr[24] | xi[24] | yr[24] | yi[24];
                    if (last_bfly) begin
                        cnt   <= 0;
                        stage <= stage + 1'b1;
                        if (stage == L - 1) state <= OUT;
                    end
                end
            end
            OUT: if (m_ready) begin
                cnt <= cnt + 1'b1;
                if (last_word) begin
                    state <= LOAD;
                    cnt   <= 0;
                end
            end
            default: state <= LOAD;
        endcase
    end
endmodule
