// Run: iverilog -g2001 -I tb -o build/tb_packet_endpoint.vvp tb/tb_packet_endpoint.v rtl/transport/byte_fifo.v rtl/transport/packet_endpoint.v rtl/transport/cobs_codec.v rtl/transport/crc32.v && vvp -N build/tb_packet_endpoint.vvp
`timescale 1ns/1ps
module tb_packet_endpoint;
    reg clk, rst;
    initial clk = 0;
    always #10 clk = ~clk;

    reg f_valid; reg [7:0] f_data; wire f_ready;      // TB byte driver -> byte_fifo
    wire s_valid, s_ready; wire [7:0] s_data;          // byte_fifo -> DUT
    wire f_ovf; wire [10:0] f_level;
    byte_fifo #(.DEPTH(1024)) fifo (
        .clk(clk), .rst(rst), .s_valid(f_valid), .s_ready(f_ready), .s_data(f_data),
        .m_valid(s_valid), .m_ready(s_ready), .m_data(s_data), .overflow(f_ovf), .level(f_level));
    reg req_ack; reg [9:0] pl_raddr; wire [7:0] pl_rdata;
    wire req_valid, err_pulse, m_valid, rb_ready, rsp_busy;
    wire [7:0] req_opcode, m_data; wire [15:0] req_seq, req_len; wire [31:0] req_frame_id; wire [2:0] err_code;

    packet_endpoint #(.MAX_PAYLOAD(520), .TIMEOUT_CYC(1000)) dut (
        .clk(clk), .rst(rst),
        .s_valid(s_valid), .s_ready(s_ready), .s_data(s_data),
        .m_valid(m_valid), .m_ready(1'b1), .m_data(m_data),
        .req_valid(req_valid), .req_ack(req_ack), .req_opcode(req_opcode), .req_seq(req_seq),
        .req_frame_id(req_frame_id), .req_len(req_len), .pl_raddr(pl_raddr), .pl_rdata(pl_rdata),
        .rsp_start(1'b0), .rsp_opcode(8'd0), .rsp_seq(16'd0), .rsp_frame_id(32'd0), .rsp_len(16'd0),
        .rb_valid(1'b0), .rb_ready(rb_ready), .rb_data(8'd0), .rb_last(1'b0), .rsp_busy(rsp_busy),
        .err_pulse(err_pulse), .err_code(err_code));

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    // --- frame_ctrl stand-in: capture request, read payload, ack after 5 cycles
    integer req_n, err_n, i, seed;
    integer ack_delay = 5, gap_max = 21;   // TB knobs; set inside initial before use
    reg busy_fc;
    reg [7:0]  c_op; reg [15:0] c_seq, c_len; reg [31:0] c_fid;
    reg [2:0]  c_err;
    reg [7:0]  pl [0:1023];
    always @(posedge clk) begin
        if (req_valid && s_ready) fail("s_ready while req_valid");
        if (err_pulse) begin err_n = err_n + 1; c_err = err_code; end
    end
    always @(posedge clk) if (req_valid && !req_ack && !busy_fc) begin
        busy_fc = 1;
        c_op = req_opcode; c_seq = req_seq; c_fid = req_frame_id; c_len = req_len;
        for (i = 0; i < c_len; i = i + 1) begin
            pl_raddr <= i; @(posedge clk); #1 pl[i] = pl_rdata;
        end
        repeat (ack_delay) @(posedge clk);
        req_ack <= 1'b1; req_n = req_n + 1;
        @(posedge clk); req_ack <= 1'b0; wait (!req_valid); busy_fc = 0;
    end

    integer n, j, fd, r, lo, hi;
    task send_byte(input [7:0] b);
        begin
            f_data <= b; f_valid <= 1'b1;
            @(posedge clk); while (!f_ready) @(posedge clk);
            f_valid <= 1'b0;
            if (gap_max > 0) repeat ({$random(seed)} % gap_max) @(posedge clk);
        end
    endtask
    task send_vec(input [8*40-1:0] f);
        begin
            fd = $fopen(f, "r");           // $readmemh would warn on short files
            if (fd == 0) fail("vector file");
            r = $fscanf(fd, "%h", lo); r = $fscanf(fd, "%h", hi);
            n = lo + 256 * hi;
            for (j = 0; j < n; j = j + 1) begin r = $fscanf(fd, "%h", lo); send_byte(lo[7:0]); end
            $fclose(fd);
        end
    endtask
    task settle; begin repeat (1500) @(posedge clk); end endtask
    task clr; begin req_n = 0; err_n = 0; end endtask
    task expect_err(input [2:0] code, input [8*40-1:0] why);
        begin
            settle;
            if (err_n != 1 || c_err != code || req_n != 0) fail(why);
            clr;
        end
    endtask
    task expect_hello(input [8*40-1:0] why);
        begin
            send_vec("tb/vectors/g0/pkt_hello.hex"); settle;
            if (req_n != 1 || err_n != 0 || c_op != 8'd1 || c_seq != 16'd7 || c_fid != 0 || c_len != 0) begin $display("%0d %0d %0d %0d %0d %0d", req_n, err_n, c_op, c_seq, c_fid, c_len); fail(why); end
            clr;
        end
    endtask

    initial begin
        seed = 1; busy_fc = 0; clr; c_err = 0;
        rst = 1; f_valid = 0; f_data = 0; ack_delay = 5; gap_max = 21; req_ack = 0; pl_raddr = 0;
        repeat (4) @(posedge clk); rst <= 0; repeat (4) @(posedge clk);

        expect_hello("hello_ok");

        send_vec("tb/vectors/g0/pkt_bad_crc.hex"); expect_err(3, "bad_crc");
        expect_hello("hello after bad_crc");
        send_vec("tb/vectors/g0/pkt_bad_len.hex"); expect_err(2, "bad_len");
        expect_hello("hello after bad_len");
        send_vec("tb/vectors/g0/pkt_bad_ver.hex"); expect_err(4, "bad_ver");
        expect_hello("hello after bad_ver");
        send_vec("tb/vectors/g0/pkt_bad_rsv.hex"); expect_err(4, "bad_rsv");
        expect_hello("hello after bad_rsv");

        // timeout: truncated packet then silence
        send_vec("tb/vectors/g0/pkt_trunc.hex"); repeat (1200) @(posedge clk);
        if (err_n != 1 || c_err != 5 || req_n != 0) fail("timeout");
        clr;
        expect_hello("hello after timeout");

        // length boundaries
        send_vec("tb/vectors/g0/pkt_len536.hex"); settle;
        if (req_n != 1 || err_n != 0 || c_len != 520 || pl[519] !== 8'h00) begin $display("%0d %0d %0d %h", req_n, err_n, c_len, pl[519]); fail("len536"); end
        clr;
        send_vec("tb/vectors/g0/pkt_len537.hex"); expect_err(2, "len537");
        expect_hello("hello after len537");
        // 65 full COBS blocks (1105 bytes), no COBS error, > 1024 decoded
        for (j = 0; j < 1105; j = j + 1) send_byte(8'h11);
        send_byte(8'h00); expect_err(6, "overflow");
        expect_hello("hello after overflow");
        // 1100 bytes leave a truncated block: COBS error outranks overflow
        for (j = 0; j < 1100; j = j + 1) send_byte(8'h11);
        send_byte(8'h00); expect_err(1, "cobs outranks overflow");
        expect_hello("hello after cobs err");

        // payload readback
        send_vec("tb/vectors/g0/pkt_payload16.hex"); settle;
        if (req_n != 1 || err_n != 0 || c_len != 16) fail("payload16 req");
        for (j = 0; j < 16; j = j + 1) if (pl[j] !== j[7:0]) fail("payload16 data");
        clr;

        // two packets back to back; first request is held 3000 cycles, second must wait in the FIFO
        ack_delay = 3000; gap_max = 0;
        send_vec("tb/vectors/g0/pkt_hello.hex");
        send_vec("tb/vectors/g0/pkt_get_status.hex");
        repeat (1500) @(posedge clk);
        if (!req_valid || f_level == 0) fail("second pkt not held");
        ack_delay = 5;                      // first request already latched its 3000
        repeat (2500) @(posedge clk); settle;
        if (req_n != 2 || err_n != 0 || c_op != 8'd3 || c_seq != 16'd8) begin $display("%0d %0d %0d %0d", req_n, err_n, c_op, c_seq); fail("two_back_to_back"); end
        clr; gap_max = 21;

        $display("PASS tb_packet_endpoint req/err/timeout/len/payload/back_to_back");
        $finish;
    end
endmodule
