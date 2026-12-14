// Phase generator for one channel tap (spec 8.8): cos and sin of phase_inc * t, W18 F16 (65536 = 1.0).
// phase_inc = round(f / Fs * 2^32), negative for negative Doppler; 2^32 is one full turn and wraps.
// t counts from the start of the burst, so taps and samples can come in any order.
// One angle per cycle, no stall, m_valid 4 cycles after s_valid.
//
// Arithmetic that model/fixed.py must copy bit for bit:
//   ph = (phase_inc * t) mod 2^32
//   cos: r = ph[29:14]; if ph[30] then r = 65536 - r; i = r >> 12; f = r & 4095
//        v = T[i] - (((T[i] - T[i+1]) * f + 2048) >> 12), T[i] = round(65536 * cos(pi*i/32)), T[17] = 0
//        cos = -v if ph[31] != ph[30], else v
//   sin(ph) = cos(ph - 2^30)
module phase_nco (
    input                    clk,
    input                    rst,
    input                    s_valid,
    input      [31:0]        phase_inc,
    input      [15:0]        t,
    output                   m_valid,
    output reg signed [17:0] m_cos,
    output reg signed [17:0] m_sin
);
    // a quarter turn of cos in 16 steps
    function [16:0] tab(input [4:0] i);
        case (i)
            5'd0:  tab = 17'd65536;
            5'd1:  tab = 17'd65220;
            5'd2:  tab = 17'd64277;
            5'd3:  tab = 17'd62714;
            5'd4:  tab = 17'd60547;
            5'd5:  tab = 17'd57798;
            5'd6:  tab = 17'd54491;
            5'd7:  tab = 17'd50660;
            5'd8:  tab = 17'd46341;
            5'd9:  tab = 17'd41576;
            5'd10: tab = 17'd36410;
            5'd11: tab = 17'd30893;
            5'd12: tab = 17'd25080;
            5'd13: tab = 17'd19024;
            5'd14: tab = 17'd12785;
            5'd15: tab = 17'd6424;
            default: tab = 17'd0;
        endcase
    endfunction

    // distance from the nearest peak of cos, 0..65536 = 0..quarter turn
    function [16:0] fold(input [31:0] ph);
        fold = ph[30] ? 17'd65536 - ph[29:14] : {1'b0, ph[29:14]};
    endfunction

    reg  [3:0]  v;
    reg  [31:0] ph;
    wire [31:0] phs = ph - 32'h40000000;
    wire [16:0] rc = fold(ph), rs = fold(phs);

    reg  [16:0] c0, c1, s0, s1;       // table value before and after the angle
    reg  [11:0] cf, sf;
    reg  [1:0]  cn, sn;               // negate, per pipeline stage
    reg  [16:0] cb, sb;
    reg  [28:0] cp, sp;

    wire [16:0] cv = cb - ((cp + 29'd2048) >> 12);
    wire [16:0] sv = sb - ((sp + 29'd2048) >> 12);

    assign m_valid = v[3];

    always @(posedge clk) begin
        v  <= rst ? 4'd0 : {v[2:0], s_valid};
        // 1: phase
        ph <= phase_inc * t;
        // 2: table
        c0 <= tab(rc[16:12]);  c1 <= tab(rc[16:12] + 5'd1);  cf <= rc[11:0];
        s0 <= tab(rs[16:12]);  s1 <= tab(rs[16:12] + 5'd1);  sf <= rs[11:0];
        cn <= {cn[0], ph[31] ^ ph[30]};
        sn <= {sn[0], phs[31] ^ phs[30]};
        // 3: slope * fraction
        cb <= c0;  cp <= (c0 - c1) * cf;
        sb <= s0;  sp <= (s0 - s1) * sf;
        // 4: line between the two points, then the sign
        m_cos <= cn[1] ? -$signed({1'b0, cv}) : $signed({1'b0, cv});
        m_sin <= sn[1] ? -$signed({1'b0, sv}) : $signed({1'b0, sv});
    end
endmodule
