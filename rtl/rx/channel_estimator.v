// Measures the channel from the 16 training pulses and writes up to 4 taps to tap_ram (spec 8.8).
// Same method as estimate() in model/estimator.py. z_k = y[offset + 256k + d], k = 0..15, in iq16 LSB:
//   W = sum of |y[256k + d]|^2 over k = 0..15, d = 64..95 (noise),  thr = max(3*W, 4096)
//   1. delay d in 0..LCP is a path if 16*E(d) > thr, E(d) = sum |z_k|^2. More than 4: keep the strongest.
//   2. c = sum over k = 0..14 of conj(z_k) * z_(k+1). Fail if 256*|c| < 15*thr or c points exactly backwards.
//      phase_inc = round(angle(c) / 256), 2^32 = one turn
//   3. gain = round(sum of z_k * exp(-j * phase_inc * (256k + d)) / 8). Fail if it does not fit iq16.
// Step 1 and the failure rules are exact integers, except |c| which comes from vec_angle (error below 1e-5).
module channel_estimator #(
    parameter LCP = 2
) (
    input             clk,
    input             rst,
    input             start,
    output            busy,
    output            done,
    input      [4:0]  offset,         // 0..16, stable while busy
    // rx_ram read port
    output     [11:0] r_raddr,
    input      [31:0] r_rdata,
    // tap_ram write port
    output            tap_we,
    output     [1:0]  tap_waddr,
    output     [79:0] tap_wdata,      // {Q, I, phase_inc, delay}
    // result, valid from done until the next start
    output reg [2:0]  tap_count,      // 0 when fail = 1
    output reg        truncated,      // more than 4 paths found
    output reg        fail
);
    localparam IDLE = 3'd0, NOISE = 3'd1, ENERGY = 3'd2, CORR = 3'd3, ANGLE = 3'd4, GAIN = 3'd5, WRITE = 3'd6, DONE = 3'd7;

    reg  [2:0]  state;
    reg  [9:0]  cnt;                  // reads issued in this sum
    reg  [4:0]  scan;                 // delay tested in step 1
    reg  [1:0]  tap;
    reg  [42:0] thr;
    reg  [4:0]  path_d [0:3];         // paths found, in order of delay
    reg  [35:0] path_e [0:3];
    reg  [31:0] inc;

    wire       summing = state == NOISE || state == ENERGY || state == CORR || state == GAIN;
    wire [9:0] len     = state == NOISE ? 10'd512 : 10'd16;
    wire       issue   = summing && cnt != len;
    wire [4:0] d       = state == NOISE || state == ENERGY ? scan : path_d[tap];
    wire [7:0] pos     = offset + d;

    assign busy    = state != IDLE;
    assign done    = state == DONE;
    assign r_raddr = {cnt[3:0], state == NOISE ? {3'b010, cnt[8:4]} : pos};

    // ---------------------------------------------------------------- one sum: conj(a) * z, 4 cycles after the read
    reg  [3:0]         v, first, last;
    reg  [31:0]        z2, z3, z4, z5;
    wire signed [17:0] c, s;
    wire               m_valid;
    wire signed [63:0] m_re, m_im;

    function [47:0] wide(input [31:0] w);
        wide = {{8{w[31]}}, w[31:16], {8{w[15]}}, w[15:0]};
    endfunction

    phase_nco u_nco (.clk(clk), .rst(rst), .s_valid(issue), .phase_inc(inc), .t({4'd0, cnt[3:0], 3'd0, d}),
        .m_valid(), .m_cos(c), .m_sin(s));

    complex_mac u_mac (.clk(clk), .rst(rst), .conj(1'b1), .s_valid(v[3]), .s_first(first[3]), .s_last(last[3]),
        .a(state == GAIN ? {{6{s[17]}}, s, {6{c[17]}}, c} : state == CORR ? wide(z5) : wide(z4)),
        .b(wide(z4)), .m_valid(m_valid), .m_re(m_re), .m_im(m_im));

    always @(posedge clk) begin
        v     <= rst ? 4'd0 : {v[2:0], issue};
        first <= {first[2:0], cnt == (state == CORR)};    // step 2 has no pulse before k = 0
        last  <= {last[2:0], cnt == len - 1'b1};
        z2    <= r_rdata;
        z3    <= z2;
        z4    <= z3;
        z5    <= z4;                  // the pulse before
    end

    wire [42:0] w3 = m_re[40:0] * 43'd3;

    // ---------------------------------------------------------------- step 1: up to 4 strongest paths
    wire hit = {m_re[38:0], 4'b0} > thr;

    // weakest of 4, the later one on a tie
    wire [1:0] lo_a = path_e[1] <= path_e[0] ? 2'd1 : 2'd0;
    wire [1:0] lo_b = path_e[3] <= path_e[2] ? 2'd3 : 2'd2;
    wire [1:0] weak = path_e[lo_b] <= path_e[lo_a] ? lo_b : lo_a;

    // ---------------------------------------------------------------- step 2: phase step between pulses
    wire        ang_done;
    wire [31:0] angle;
    wire [38:0] mag;
    reg         back;                 // exactly half a turn per pulse: the sign of the Doppler is unknown

    vec_angle u_ang (.clk(clk), .rst(rst), .start(state == CORR && m_valid), .busy(), .done(ang_done),
        .x(m_re[36:0]), .y(m_im[36:0]), .angle(angle), .mag(mag));

    // mag = 1.646760 * |c|, so 256*|c| < 15*thr is mag * 2^18 < 25294.24 * thr
    wire        weak_c = {mag, 18'd0} < thr * 15'd25294;
    wire [31:0] ang_r  = angle + 32'd128;

    // ---------------------------------------------------------------- step 3: gain, round half to even by 2^19
    wire signed [44:0] gi = m_re[63:19] + (m_re[18] && (m_re[17:0] != 0 || m_re[19]));
    wire signed [44:0] gq = m_im[63:19] + (m_im[18] && (m_im[17:0] != 0 || m_im[19]));
    wire        big = gi != {{29{gi[15]}}, gi[15:0]} || gq != {{29{gq[15]}}, gq[15:0]};
    reg  [31:0] gain;

    assign tap_we    = state == WRITE;
    assign tap_waddr = tap;
    assign tap_wdata = {gain, inc, 11'd0, d};

    integer n;
    always @(posedge clk) begin
        if (m_valid)    cnt <= 0;
        else if (issue) cnt <= cnt + 1'b1;

        if (rst) state <= IDLE;
        else case (state)
            IDLE: if (start) begin
                state     <= NOISE;
                cnt       <= 0;
                scan      <= 0;
                tap       <= 0;
                tap_count <= 0;
                truncated <= 1'b0;
                fail      <= 1'b0;
            end
            NOISE: if (m_valid) begin
                thr   <= w3 > 43'd4096 ? w3 : 43'd4096;
                state <= ENERGY;
            end
            ENERGY: if (m_valid) begin
                if (hit && tap_count != 3'd4) begin
                    path_d[tap_count[1:0]] <= scan;
                    path_e[tap_count[1:0]] <= m_re[35:0];
                    tap_count              <= tap_count + 1'b1;
                end else if (hit) begin
                    truncated <= 1'b1;
                    if (m_re[35:0] > path_e[weak]) begin      // drop the weakest, keep the order of delay
                        for (n = 0; n < 3; n = n + 1)
                            if (n >= weak) begin
                                path_d[n] <= path_d[n+1];
                                path_e[n] <= path_e[n+1];
                            end
                        path_d[3] <= scan;
                        path_e[3] <= m_re[35:0];
                    end
                end
                scan <= scan + 1'b1;
                if (scan == LCP) begin
                    state <= CORR;
                    if (tap_count == 0 && !hit) begin
                        fail  <= 1'b1;
                        state <= DONE;
                    end
                end
            end
            CORR: if (m_valid) begin
                back  <= m_re[63] && m_im == 0;
                state <= ANGLE;
            end
            ANGLE: if (ang_done) begin
                inc   <= {{8{ang_r[31]}}, ang_r[31:8]};
                state <= GAIN;
                if (weak_c || back) begin
                    fail      <= 1'b1;
                    tap_count <= 0;
                    state     <= DONE;
                end
            end
            GAIN: if (m_valid) begin
                gain  <= {gq[15:0], gi[15:0]};
                state <= WRITE;
                if (big) begin
                    fail      <= 1'b1;
                    tap_count <= 0;
                    state     <= DONE;
                end
            end
            WRITE: begin
                tap   <= tap + 1'b1;
                state <= tap + 3'd1 == tap_count ? DONE : CORR;
            end
            default: state <= IDLE;
        endcase
    end
endmodule
