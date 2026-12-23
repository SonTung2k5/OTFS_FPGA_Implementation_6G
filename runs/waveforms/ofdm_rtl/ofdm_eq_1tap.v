// Per-subcarrier 1-tap frequency-domain equalizer for ofdm_core (in-place on grid_ram).
// Inspired by mayankish/5G-NR-OFDM-Transceiver zf_equalizer.v (Y * conj(H)); for QPSK
// (sign decisions), dividing by positive |H|^2 + lambda does not change sign(I) or sign(Q).
module ofdm_eq_1tap #(
    parameter M   = 16,
    parameter N   = 8,
    parameter LCP = 2
) (
    input                        clk,
    input                        rst,
    input                        start,
    output                       busy,
    output                       done,
    input      [2:0]             tap_count,
    output     [1:0]             tap_raddr,
    input      [79:0]            tap_rdata,
    output     [$clog2(M*N)-1:0] g_raddr,
    input      [47:0]            g_rdata,
    output reg                   g_we,
    output reg [$clog2(M*N)-1:0] g_waddr,
    output reg [47:0]            g_wdata
);
    localparam L = $clog2(M);
    localparam IDLE = 3'd0, TAP_RD = 3'd1, NCO_GO = 3'd2, NCO_WAIT = 3'd3,
               ACC = 3'd4, APPLY = 3'd5, DONE = 3'd6;

    reg [2:0]           state;
    reg [$clog2(M)-1:0] row;
    reg [$clog2(N)-1:0] col;
    reg [1:0]           tp;
    reg                 nco_en;
    reg [31:0]          nco_ph;

    reg signed [23:0]   yr, yi;
    reg signed [15:0]   gi, gq;
    reg signed [23:0]   hr, hi;

    wire                nco_valid;
    wire signed [17:0]  nco_cos, nco_sin;

    phase_nco u_nco (
        .clk(clk), .rst(rst), .s_valid(nco_en),
        .phase_inc(nco_ph), .t(16'd1),
        .m_valid(nco_valid), .m_cos(nco_cos), .m_sin(nco_sin)
    );

    assign busy      = (state != IDLE);
    assign done      = (state == DONE);
    assign tap_raddr = tp;
    assign g_raddr   = {row, col};

    wire [15:0]        t_mid    = col * (M + LCP) + LCP + (M >> 1);
    wire [15:0]        t_delay  = tap_rdata[15:0];
    wire signed [31:0] t_pinc   = tap_rdata[47:16];
    wire signed [15:0] t_gi     = tap_rdata[63:48];
    wire signed [15:0] t_gq     = tap_rdata[79:64];
    wire [31:0]        ph_dopp  = t_pinc * $signed({16'd0, t_mid});
    wire [31:0]        ph_del   = (row * t_delay) << (32 - L);

    // Complex products for H accumulation and Y * conj(H)
    wire signed [35:0] h_re_p = gi * nco_cos - gq * nco_sin;
    wire signed [35:0] h_im_p = gi * nco_sin + gq * nco_cos;
    wire signed [47:0] x_re_p = yr * hr + yi * hi;
    wire signed [47:0] x_im_p = yi * hr - yr * hi;

    function signed [23:0] sat24(input signed [47:0] v);
        reg signed [47:0] s;
        begin
            s = v >>> 14;
            if      (s >  48'sd8388607) sat24 = 24'sh7FFFFF;
            else if (s < -48'sd8388608) sat24 = 24'sh800000;
            else                        sat24 = s[23:0];
        end
    endfunction

    always @(posedge clk) begin
        g_we   <= 1'b0;
        nco_en <= 1'b0;
        if (rst) begin
            state <= IDLE;
            row   <= 0;
            col   <= 0;
            tp    <= 0;
        end else case (state)
            IDLE: if (start) begin
                row   <= 0;
                col   <= 0;
                tp    <= 0;
                hr    <= 0;
                hi    <= 0;
                state <= TAP_RD;
            end
            TAP_RD: begin
                // 1-cycle RAM read latency for both grid_ram (on tp==0) and tap_ram
                state <= NCO_GO;
            end
            NCO_GO: begin
                if (tp == 0) begin
                    yr <= g_rdata[23:0];
                    yi <= g_rdata[47:24];
                end
                gi     <= t_gi;
                gq     <= t_gq;
                nco_ph <= ph_dopp - ph_del;
                nco_en <= 1'b1;
                state  <= NCO_WAIT;
            end
            NCO_WAIT: if (nco_valid) begin
                hr    <= hr + (h_re_p >>> 16);
                hi    <= hi + (h_im_p >>> 16);
                state <= ACC;
            end
            ACC: begin
                if (tp + 3'd1 < tap_count) begin
                    tp    <= tp + 2'd1;
                    state <= TAP_RD;
                end else begin
                    state <= APPLY;
                end
            end
            APPLY: begin
                g_we    <= 1'b1;
                g_waddr <= {row, col};
                g_wdata <= {sat24(x_im_p), sat24(x_re_p)};
                tp      <= 0;
                hr      <= 0;
                hi      <= 0;
                if (row == M - 1 && col == N - 1) begin
                    state <= DONE;
                end else begin
                    if (row == M - 1) begin
                        row <= 0;
                        col <= col + 1'b1;
                    end else begin
                        row <= row + 1'b1;
                    end
                    state <= TAP_RD;
                end
            end
            default: state <= IDLE;
        endcase
    end
endmodule
