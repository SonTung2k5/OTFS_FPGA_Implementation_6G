// Run: iverilog -g2001 -I tb -o build/tb_cobs.vvp tb/tb_cobs.v rtl/transport/cobs_codec.v && vvp -N build/tb_cobs.vvp
`timescale 1ns/1ps
module tb_cobs;
    reg clk, rst;
    initial clk = 0;
    always #10 clk = ~clk;

    reg stall_en;
    integer seed;
    // random ready: 1 always unless stall_en
    reg [3:0] rr;
    always @(posedge clk) rr <= stall_en ? $random(seed) : 4'hF;
    wire rdy_e = stall_en ? (rr[1:0] != 2'd0) : 1'b1;
    wire rdy_d = stall_en ? (rr[3:2] != 2'd0) : 1'b1;
    wire rdy_c = stall_en ? (rr[2:1] != 2'd0) : 1'b1;

    // --- standalone encoder
    reg e_sv, e_sl; reg [7:0] e_sd; wire e_sr, e_mv; wire [7:0] e_md;
    cobs_enc ue (.clk(clk), .rst(rst), .s_valid(e_sv), .s_ready(e_sr), .s_data(e_sd), .s_last(e_sl),
                 .m_valid(e_mv), .m_ready(rdy_e), .m_data(e_md));
    // --- standalone decoder
    reg d_sv; reg [7:0] d_sd; wire d_sr, d_mv, d_ev, d_er; wire [7:0] d_md;
    cobs_dec ud (.clk(clk), .rst(rst), .s_valid(d_sv), .s_ready(d_sr), .s_data(d_sd),
                 .m_valid(d_mv), .m_ready(rdy_d), .m_data(d_md), .end_valid(d_ev), .end_err(d_er));
    // --- chain enc -> dec
    reg c_sv, c_sl; reg [7:0] c_sd; wire c_sr, c_mv, c_ev, c_er; wire [7:0] c_md;
    wire x_v, x_r; wire [7:0] x_d;
    cobs_enc ce (.clk(clk), .rst(rst), .s_valid(c_sv), .s_ready(c_sr), .s_data(c_sd), .s_last(c_sl),
                 .m_valid(x_v), .m_ready(x_r), .m_data(x_d));
    cobs_dec cd (.clk(clk), .rst(rst), .s_valid(x_v), .s_ready(x_r), .s_data(x_d),
                 .m_valid(c_mv), .m_ready(rdy_c), .m_data(c_md), .end_valid(c_ev), .end_err(c_er));

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    // --- captures
    reg [7:0] eo [0:1023]; integer eo_n;
    reg [7:0] dout [0:1023]; integer do_n, dev_n, der_n;
    reg [7:0] co [0:1023]; integer co_n, cev_n, cer_n;
    integer exp_d, exp_c;   // expected frame length at end_valid (-1 = unchecked)
    reg [7:0] hold_e, hold_d, hold_c; reg hv_e, hv_d, hv_c;
    always @(posedge clk) if (!rst) begin
        if (e_mv && rdy_e) begin eo[eo_n] <= e_md; eo_n <= eo_n + 1; end
        if (d_mv && rdy_d) begin dout[do_n] <= d_md; do_n <= do_n + 1; end
        if (c_mv && rdy_c) begin co[co_n] <= c_md; co_n <= co_n + 1; end
        if (d_ev) begin dev_n <= dev_n + 1; if (exp_d >= 0 && do_n != exp_d) fail("dec end_valid before all data"); end
        if (d_er) der_n <= der_n + 1;
        if (c_ev) begin cev_n <= cev_n + 1; if (exp_c >= 0 && co_n != exp_c) fail("chain end_valid before all data"); end
        if (c_er) cer_n <= cer_n + 1;
        // stability: valid && !ready must hold valid and data
        if (hv_e && !(e_mv && e_md == hold_e)) fail("enc m_* not held");
        if (hv_d && !(d_mv && d_md == hold_d)) fail("dec m_* not held");
        if (hv_c && !(c_mv && c_md == hold_c)) fail("chain m_* not held");
        hv_e <= e_mv && !rdy_e; hold_e <= e_md;
        hv_d <= d_mv && !rdy_d; hold_d <= d_md;
        hv_c <= c_mv && !rdy_c; hold_c <= c_md;
    end

    // --- vector storage
    reg [7:0] raw [0:1023]; integer raw_n;
    reg [7:0] cod [0:1023]; integer cod_n;   // code bytes, without the final 0x00
    reg [7:0] stim [0:1023]; integer stim_n; // raw input to decoder
    integer i, j, k, t, pk, plen;

    task clear_caps;
        begin eo_n = 0; do_n = 0; dev_n = 0; der_n = 0; co_n = 0; cev_n = 0; cer_n = 0; end
    endtask

    task enc_feed;   // raw[0..raw_n-1] into standalone encoder
        integer q;
        begin
            for (q = 0; q < raw_n; q = q + 1) begin
                e_sv = 1; e_sd = raw[q]; e_sl = (q == raw_n - 1);
                @(posedge clk); while (!e_sr) @(posedge clk);
                #1 e_sv = 0;
                if (stall_en && rr[0]) repeat (rr[3:1]) @(posedge clk);
                #1;
            end
        end
    endtask

    task dec_feed;   // stim[0..stim_n-1] into standalone decoder
        integer q;
        begin
            for (q = 0; q < stim_n; q = q + 1) begin
                d_sv = 1; d_sd = stim[q];
                @(posedge clk); while (!d_sr) @(posedge clk);
                #1 d_sv = 0;
                if (stall_en && rr[0]) repeat (rr[3:1]) @(posedge clk);
                #1;
            end
            repeat (20) @(posedge clk);
            #1;
        end
    endtask

    task chk_enc;    // eo must be cod || 00
        integer q;
        begin
            t = 0;
            while (eo_n < cod_n + 1 && t < 20000) begin @(posedge clk); t = t + 1; end
            repeat (20) @(posedge clk);
            if (eo_n != cod_n + 1) begin $display("eo_n=%0d cod_n=%0d eo0=%h", eo_n, cod_n, eo[0]); fail("enc length"); end
            for (q = 0; q < cod_n; q = q + 1) if (eo[q] != cod[q]) fail("enc byte mismatch");
            if (eo[cod_n] != 8'h00) fail("enc delimiter");
            for (q = 0; q < cod_n; q = q + 1) if (eo[q] == 8'h00) fail("enc stray zero");
        end
    endtask

    task chk_dec;    // dout must be raw, one end_valid, no err
        integer q;
        begin
            if (do_n != raw_n) fail("dec length");
            for (q = 0; q < raw_n; q = q + 1) if (dout[q] != raw[q]) fail("dec byte mismatch");
            if (dev_n != 1) fail("dec end_valid count");
            if (der_n != 0) fail("dec end_err set");
        end
    endtask

    // run current raw/cod through enc (unless skip_enc) and dec, both stall modes
    task vector(input skip_enc);
        integer m, q;
        begin
            for (m = 0; m < 2; m = m + 1) begin
                stall_en = m;
                if (!skip_enc) begin clear_caps; enc_feed; chk_enc; end
                clear_caps;
                for (q = 0; q < cod_n; q = q + 1) stim[q] = cod[q];
                stim[cod_n] = 8'h00; stim_n = cod_n + 1;
                exp_d = raw_n; dec_feed; exp_d = -1; chk_dec;
            end
        end
    endtask

    task set_raw_seq(input integer n);   // 01..n (n<=255)
        integer q;
        begin raw_n = n; for (q = 0; q < n; q = q + 1) raw[q] = q + 1; end
    endtask

    task dec_run(input integer n);       // stim already filled
        begin stall_en = 0; clear_caps; stim_n = n; dec_feed; end
    endtask

    initial begin
        #0;
        seed = 32'h0C0B5; stall_en = 0; rr = 0;
        rst = 1; e_sv = 0; e_sl = 0; e_sd = 0; d_sv = 0; d_sd = 0; c_sv = 0; c_sl = 0; c_sd = 0;
        hv_e = 0; hv_d = 0; hv_c = 0; exp_d = -1; exp_c = -1; clear_caps;
        repeat (4) @(posedge clk);
        #1 rst = 0;
        repeat (2) @(posedge clk);
        #1;

        // [] : dec only (enc cannot present a zero-byte packet)
        raw_n = 0; cod_n = 1; cod[0] = 8'h01; vector(1);
        // [00]
        raw_n = 1; raw[0] = 0; cod_n = 2; cod[0] = 1; cod[1] = 1; vector(0);
        // [11 22 00 33]
        raw_n = 4; raw[0] = 8'h11; raw[1] = 8'h22; raw[2] = 0; raw[3] = 8'h33;
        cod_n = 5; cod[0] = 3; cod[1] = 8'h11; cod[2] = 8'h22; cod[3] = 2; cod[4] = 8'h33; vector(0);
        // 01..FE
        set_raw_seq(254); cod_n = 255; cod[0] = 8'hFF;
        for (i = 0; i < 254; i = i + 1) cod[i+1] = i + 1; vector(0);
        // 01..FF
        set_raw_seq(255); cod_n = 257; cod[0] = 8'hFF;
        for (i = 0; i < 254; i = i + 1) cod[i+1] = i + 1;
        cod[255] = 2; cod[256] = 8'hFF; vector(0);
        // [254 non-zero, 00] -> FF .. 01 01
        set_raw_seq(254); raw[254] = 0; raw_n = 255; cod_n = 257; cod[0] = 8'hFF;
        for (i = 0; i < 254; i = i + 1) cod[i+1] = i + 1;
        cod[255] = 1; cod[256] = 1; vector(0);
        // [00 00 00], [00 11], [11 00]
        raw_n = 3; raw[0] = 0; raw[1] = 0; raw[2] = 0; cod_n = 4; cod[0] = 1; cod[1] = 1; cod[2] = 1; cod[3] = 1; vector(0);
        raw_n = 2; raw[0] = 0; raw[1] = 8'h11; cod_n = 3; cod[0] = 1; cod[1] = 2; cod[2] = 8'h11; vector(0);
        raw_n = 2; raw[0] = 8'h11; raw[1] = 0; cod_n = 3; cod[0] = 2; cod[1] = 8'h11; cod[2] = 1; vector(0);
        // 508 / 509 non-zero (two FF blocks), 254 nz + 00 + X (zero right after an FF block)
        set_raw_seq(254); for (i = 0; i < 254; i = i + 1) raw[254+i] = i + 1;
        raw_n = 508; cod_n = 510; cod[0] = 8'hFF; cod[255] = 8'hFF;
        for (i = 0; i < 254; i = i + 1) begin cod[i+1] = i + 1; cod[i+256] = i + 1; end
        vector(0);
        raw[508] = 8'h07; raw_n = 509; cod_n = 512; cod[510] = 2; cod[511] = 8'h07; vector(0);
        set_raw_seq(254); raw[254] = 0; raw[255] = 8'h33; raw_n = 256; cod_n = 258; cod[0] = 8'hFF;
        for (i = 0; i < 254; i = i + 1) cod[i+1] = i + 1;
        cod[255] = 1; cod[256] = 2; cod[257] = 8'h33; vector(0);
        $display("enc_vectors/dec_vectors ok");

        // dec_extra_01: FF 01..FE 01 00 -> 01..FE
        set_raw_seq(254); stim[0] = 8'hFF;
        for (i = 0; i < 254; i = i + 1) stim[i+1] = i + 1;
        stim[255] = 1; stim[256] = 0;
        exp_d = 254; dec_run(257); exp_d = -1; chk_dec;

        // dec_empty: 00 00
        stim[0] = 0; stim[1] = 0; dec_run(2);
        if (dev_n != 0 || der_n != 0 || do_n != 0) fail("dec_empty");

        // dec_truncated_block: 05 11 22 00, then a good frame resyncs
        stim[0] = 5; stim[1] = 8'h11; stim[2] = 8'h22; stim[3] = 0;
        stim[4] = 2; stim[5] = 8'h33; stim[6] = 0; dec_run(7);
        if (dev_n != 2 || der_n != 1) fail("dec_truncated counts");
        if (do_n != 3 || dout[0] != 8'h11 || dout[1] != 8'h22 || dout[2] != 8'h33) fail("dec_truncated data");
        $display("dec_extra_01/dec_empty/dec_truncated_block ok");

        // roundtrip_random
        stall_en = 1; clear_caps;
        for (pk = 0; pk < 220; pk = pk + 1) begin
            plen = 1 + ({$random(seed)} % 536);
            for (i = 0; i < plen; i = i + 1) begin
                t = {$random(seed)} % 1000;   // first 200 packets ~30% zeros, last 20 ~0.5%
                raw[i] = (t < ((pk < 200) ? 300 : 5)) ? 8'h00 : 1 + ({$random(seed)} % 255);
            end
            raw_n = plen;
            k = cev_n; exp_c = plen;
            for (i = 0; i < plen; i = i + 1) begin
                c_sv = 1; c_sd = raw[i]; c_sl = (i == plen - 1);
                @(posedge clk); while (!c_sr) @(posedge clk);
                #1 c_sv = 0;
                if (rr[0]) repeat (rr[3:1]) @(posedge clk);
                #1;
            end
            t = 0;
            while (cev_n == k && t < 20000) begin @(posedge clk); t = t + 1; end
            if (cev_n != k + 1) fail("roundtrip timeout");
            if (cer_n != 0) fail("roundtrip end_err");
            if (co_n != plen) fail("roundtrip length");
            for (i = 0; i < plen; i = i + 1) if (co[i] != raw[i]) fail("roundtrip mismatch");
            exp_c = -1; co_n = 0;
        end
        $display("PASS tb_cobs (vectors, extra_01, empty, truncated, 220 random roundtrips (20 sparse-zero), 508/509/254+00+X)");
        $finish;
    end

    initial begin #200000000; fail("watchdog"); end
endmodule
