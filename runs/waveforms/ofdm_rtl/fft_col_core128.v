// N-point unitary FFT/IFFT up to N = 128 (mirrors rtl/common/fft_row_core.v with 128-pt qcos).
module fft_col_core128 #(
    parameter N = 128
) (
    input             clk,
    input             rst,
    input             inverse,
    input             s_valid,
    output            s_ready,
    input      [47:0] s_data,
    input             s_sof,
    input             s_eof,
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
    reg        [L-1:0] cnt;
    reg        [3:0]   stage;
    reg                scaling;
    reg                inv;
    reg        [47:0]  mem [0:N-1];

    function [L-1:0] bitrev(input [L-1:0] x);
        integer i;
        for (i = 0; i < L; i = i + 1) bitrev[i] = x[L-1-i];
    endfunction

    // cos(2*pi*k/128) in F16, k = 0..32
    function signed [17:0] qcos(input [5:0] k);
        case (k)
            6'd0: qcos = 18'sd65536;
            6'd1: qcos = 18'sd65457;
            6'd2: qcos = 18'sd65220;
            6'd3: qcos = 18'sd64827;
            6'd4: qcos = 18'sd64277;
            6'd5: qcos = 18'sd63572;
            6'd6: qcos = 18'sd62714;
            6'd7: qcos = 18'sd61705;
            6'd8: qcos = 18'sd60547;
            6'd9: qcos = 18'sd59244;
            6'd10: qcos = 18'sd57798;
            6'd11: qcos = 18'sd56212;
            6'd12: qcos = 18'sd54491;
            6'd13: qcos = 18'sd52639;
            6'd14: qcos = 18'sd50660;
            6'd15: qcos = 18'sd48559;
            6'd16: qcos = 18'sd46341;
            6'd17: qcos = 18'sd44011;
            6'd18: qcos = 18'sd41576;
            6'd19: qcos = 18'sd39040;
            6'd20: qcos = 18'sd36410;
            6'd21: qcos = 18'sd33692;
            6'd22: qcos = 18'sd30893;
            6'd23: qcos = 18'sd28020;
            6'd24: qcos = 18'sd25080;
            6'd25: qcos = 18'sd22078;
            6'd26: qcos = 18'sd19024;
            6'd27: qcos = 18'sd15924;
            6'd28: qcos = 18'sd12785;
            6'd29: qcos = 18'sd9616;
            6'd30: qcos = 18'sd6424;
            6'd31: qcos = 18'sd3216;
            default: qcos = 18'sd0;
        endcase
    endfunction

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

    wire [L-1:0] half = {{(L-1){1'b0}}, 1'b1} << stage;
    wire [L-1:0] pos  = cnt & (half - 1'b1);
    wire [L-1:0] ia   = scaling ? cnt : (((cnt - pos) << 1) | pos);
    wire [L-1:0] ib   = scaling ? cnt : (ia | half);
    wire [5:0]   k    = pos << (4'd6 - stage);   // index into 128-point circle, 0..63
    wire signed [17:0] cos_k = (k <= 6'd32) ? qcos(k) : -qcos(6'd0 - k);
    wire signed [17:0] sin_k = (k <= 6'd32) ? qcos(6'd32 - k) : qcos(k - 6'd32);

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
