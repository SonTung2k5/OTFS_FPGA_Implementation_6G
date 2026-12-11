// Run: iverilog -g2001 -I tb -o build/tb_frame_ctrl_g0.vvp tb/tb_frame_ctrl_g0.v rtl/board/frame_ctrl.v && vvp -N build/tb_frame_ctrl_g0.vvp
`timescale 1ns/1ps
module tb_frame_ctrl_g0;
    reg clk, rst;
    initial clk = 0;
    always #10 clk = ~clk;

    // TB plays packet_endpoint. Two DUTs (P0, P2) share every input and must move in lockstep.
    reg req_valid, rsp_busy, rb_ready, link_err_in;
    reg [7:0] req_opcode, pl_rdata; reg [15:0] req_seq, req_len; reg [31:0] req_frame_id;
    wire req_ack, rsp_start, rb_valid, rb_last, req_ack2, rsp_start2, rb_valid2, rb_last2;
    wire [9:0] pl_raddr, pl_raddr2;
    wire [7:0] rsp_opcode, rb_data, rsp_opcode2, rb_data2;
    wire [15:0] rsp_seq, rsp_len, rsp_seq2, rsp_len2;
    wire [31:0] rsp_frame_id, link_errors, rsp_frame_id2, link_errors2;
    wire [2:0] state, state2;

    frame_ctrl #(.PROFILE_ID(0), .CAPS(8'h00), .M(16), .N(8), .LCP(2)) dut (
        .clk(clk), .rst(rst),
        .req_valid(req_valid), .req_ack(req_ack), .req_opcode(req_opcode), .req_seq(req_seq),
        .req_frame_id(req_frame_id), .req_len(req_len), .pl_raddr(pl_raddr), .pl_rdata(pl_rdata),
        .rsp_start(rsp_start), .rsp_opcode(rsp_opcode), .rsp_seq(rsp_seq), .rsp_frame_id(rsp_frame_id),
        .rsp_len(rsp_len), .rb_valid(rb_valid), .rb_ready(rb_ready), .rb_data(rb_data), .rb_last(rb_last),
        .rsp_busy(rsp_busy), .link_err_in(link_err_in), .state(state), .link_errors(link_errors),
        .tx_busy(1'b0), .tx_done(1'b0), .tx_len(16'd0), .txr_rdata(32'd0), .rx_busy(1'b0), .rx_done(1'b0),
        .tap_rdata(80'd0), .tap_count(8'd0), .bits_checked(32'd0), .bit_errors(32'd0), .tx_cycles(32'd0),
        .rx_cycles(32'd0), .clip_tx(32'd0), .clip_rx(32'd0), .flags(32'd0), .cg_iters(8'd0), .sync_offset(16'd0));
    frame_ctrl #(.PROFILE_ID(2), .CAPS(8'h00), .M(128), .N(32), .LCP(16)) dut2 (
        .clk(clk), .rst(rst),
        .req_valid(req_valid), .req_ack(req_ack2), .req_opcode(req_opcode), .req_seq(req_seq),
        .req_frame_id(req_frame_id), .req_len(req_len), .pl_raddr(pl_raddr2), .pl_rdata(pl_rdata),
        .rsp_start(rsp_start2), .rsp_opcode(rsp_opcode2), .rsp_seq(rsp_seq2), .rsp_frame_id(rsp_frame_id2),
        .rsp_len(rsp_len2), .rb_valid(rb_valid2), .rb_ready(rb_ready), .rb_data(rb_data2), .rb_last(rb_last2),
        .rsp_busy(rsp_busy), .link_err_in(link_err_in), .state(state2), .link_errors(link_errors2),
        .tx_busy(1'b0), .tx_done(1'b0), .tx_len(16'd0), .txr_rdata(32'd0), .rx_busy(1'b0), .rx_done(1'b0),
        .tap_rdata(80'd0), .tap_count(8'd0), .bits_checked(32'd0), .bit_errors(32'd0), .tx_cycles(32'd0),
        .rx_cycles(32'd0), .clip_tx(32'd0), .clip_rx(32'd0), .flags(32'd0), .cg_iters(8'd0), .sync_offset(16'd0));

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    always @(posedge clk) pl_rdata <= pl_raddr ^ 8'h5A;   // 1-cycle payload RAM stand-in

    // --- endpoint model: latch rsp_start, collect rb_* with random rb_ready, rsp_busy until done
    integer seed, got_n, rsp_n, ack_n, ack_after_start;
    reg [7:0] got [0:63]; reg [7:0] got2 [0:63];
    reg [7:0] c_op; reg [15:0] c_seq, c_len; reg [31:0] c_fid;
    reg prev_v; reg [7:0] prev_d;
    always @(posedge clk) if (!rst) begin
        if ({req_ack, rsp_start, rb_valid, rb_last, rsp_len} !== {req_ack2, rsp_start2, rb_valid2, rb_last2, rsp_len2})
            fail("P0/P2 not in lockstep");
        if (rsp_start && rsp_busy) fail("rsp_start while rsp_busy");
        if (req_ack && !req_valid) fail("req_ack without req_valid");
        if (req_ack) begin ack_n = ack_n + 1; if (rsp_n == 0 && !rsp_start) ack_after_start = 0; end
        if (prev_v && (!rb_valid || rb_data !== prev_d)) fail("rb_* changed while stalled");
        if (rsp_start) begin
            rsp_n = rsp_n + 1; got_n = 0; rsp_busy <= 1'b1;
            c_op = rsp_opcode; c_seq = rsp_seq; c_fid = rsp_frame_id; c_len = rsp_len;
        end
        if (rb_valid && rb_ready) begin
            if (!rsp_busy) fail("rb byte outside a response");
            if (rb_last !== (got_n == c_len - 1)) fail("rb_last wrong");
            got[got_n] = rb_data; got2[got_n] = rb_data2; got_n = got_n + 1;
            if (got_n == c_len) rsp_busy <= 1'b0;
        end
        prev_v = rb_valid && !rb_ready; prev_d = rb_data;
        rb_ready <= ({$random(seed)} % 3) != 0;
    end

    // request: hold req_valid until req_ack, then wait for the whole response
    task request(input [7:0] op, input [15:0] sq, input [31:0] fid, input [15:0] len);
        integer t;
        begin
            rsp_n = 0; ack_n = 0; ack_after_start = 1;
            req_opcode <= op; req_seq <= sq; req_frame_id <= fid; req_len <= len; req_valid <= 1'b1;
            t = 0;
            @(posedge clk); while (!req_ack) begin @(posedge clk); t = t + 1; if (t > 200) fail("no req_ack"); end
            req_valid <= 1'b0; req_opcode <= 8'hxx; req_seq <= 16'hxxxx; req_frame_id <= 32'hxxxxxxxx; req_len <= 16'hxxxx;
            t = 0;
            @(posedge clk); while (rsp_busy || rsp_n == 0) begin @(posedge clk); t = t + 1; if (t > 500) fail("no response"); end
            repeat (5) @(posedge clk);
            if (rsp_n != 1 || ack_n != 1) fail("not one rsp_start + one req_ack");
            if (!ack_after_start) fail("req_ack before rsp_start");
            if (c_op !== (op | 8'h80) || c_seq !== sq || c_fid !== fid) fail("header echo");
            if (got_n != c_len) fail("byte count");
        end
    endtask
    task expect_bytes(input integer which, input [8*18-1:0] e, input integer n);
        integer k;
        begin
            if (c_len != n) fail("rsp_len");
            for (k = 0; k < n; k = k + 1)
                if ((which ? got2[k] : got[k]) !== e[8*(n-1-k) +: 8]) fail("payload byte");
        end
    endtask
    task expect_status(input [7:0] st);
        begin
            if (c_len != 1 || got[0] !== st || got2[0] !== st) fail("error status");
            if (state !== 3'd0) fail("state changed");
        end
    endtask

    integer i;
    initial begin
        seed = 11; rst = 1; req_valid = 0; rsp_busy = 0; rb_ready = 0; link_err_in = 0; prev_v = 0;
        repeat (5) @(posedge clk); #1 rst = 0;
        if (state !== 3'd0 || link_errors !== 32'd0 || rsp_start || rb_valid || req_ack) fail("reset values");

        // hello
        request(8'h01, 16'd7, 32'd0, 16'd0);
        expect_bytes(0, 104'h00_00_00_10_00_08_00_02_00_80_84_1E_00, 13);
        // hello_p2 (same request, P2 instance)
        expect_bytes(1, 104'h00_02_00_80_00_20_00_10_00_80_84_1E_00, 13);

        // get_status_idle
        request(8'h03, 16'd8, 32'd0, 16'd0);
        expect_bytes(0, 144'h0, 18);

        // link_errors_count: three pulses, one back-to-back pair
        @(posedge clk); link_err_in <= 1; @(posedge clk); link_err_in <= 0;
        repeat (3) @(posedge clk); link_err_in <= 1; repeat (2) @(posedge clk); link_err_in <= 0;
        @(posedge clk); @(posedge clk);
        if (link_errors !== 32'd3) fail("link_errors port");
        request(8'h03, 16'd9, 32'd0, 16'd0);
        expect_bytes(0, 144'h00_00_00000000_00000000_00000000_03000000, 18);

        // hello_bad_id
        request(8'h01, 16'd14, 32'd5, 16'd0);
        expect_status(8'h03);
        // unknown_op_g0: a truly unknown opcode with a valid-looking id
        request(8'h0E, 16'd15, 32'd1, 16'd0);
        expect_status(8'h02);
        // opcodes 5..13 are known and state-checked in IDLE (BAD_STATE, not BAD_ARG): covered by tb_frame_ctrl; the loop starts at the first unknown opcode 14
        for (i = 14; i < 256; i = i + 37) begin
            request(i, 16'd16, 32'd0, 16'd0); expect_status(8'h02);
        end
        // hello_with_payload / get_status_with_payload
        request(8'h01, 16'd17, 32'd0, 16'd1);
        expect_status(8'h02);
        request(8'h03, 16'd18, 32'd0, 16'd4);
        expect_status(8'h02);
        // seq_echo (checked in request) with a non-zero frame_id echoed in the error response
        request(8'h03, 16'hFFFF, 32'hDEADBEEF, 16'd0);
        expect_status(8'h03);
        request(8'h01, 16'hFFFF, 32'd0, 16'd0);
        expect_bytes(0, 104'h00_00_00_10_00_08_00_02_00_80_84_1E_00, 13);

        // link_errors saturates at 0xFFFFFFFF
        force dut.link_errors = 32'hFFFF_FFFE; @(posedge clk); #1 release dut.link_errors;
        @(posedge clk); link_err_in <= 1; repeat (3) @(posedge clk); link_err_in <= 0; @(posedge clk);
        if (dut.link_errors !== 32'hFFFF_FFFF) fail("link_errors not saturated");
        request(8'h03, 16'd19, 32'd0, 16'd0);
        expect_bytes(0, 144'h00_00_00000000_00000000_00000000_FFFFFFFF, 18);

        // response held off by rsp_busy: no rsp_start until it falls
        rsp_busy <= 1'b1; rsp_n = 0;
        req_opcode <= 8'h01; req_seq <= 16'd20; req_frame_id <= 32'd0; req_len <= 16'd0; req_valid <= 1'b1;
        repeat (20) @(posedge clk);
        if (rsp_n != 0 || req_ack) fail("started while rsp_busy");
        req_valid <= 1'b0; rsp_busy <= 1'b0;
        request(8'h01, 16'd20, 32'd0, 16'd0);
        expect_bytes(0, 104'h00_00_00_10_00_08_00_02_00_80_84_1E_00, 13);

        $display("PASS tb_frame_ctrl_g0 hello hello_p2 get_status_idle link_errors_count hello_bad_id unknown_op_g0 hello_with_payload seq_echo link_errors_sat");
        $finish;
    end
endmodule
