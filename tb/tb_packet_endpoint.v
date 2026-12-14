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
    reg mrdy, rsp_start, rb_valid, rb_last; reg [7:0] rsp_opcode, rb_data; reg [15:0] rsp_seq, rsp_len; reg [31:0] rsp_frame_id;
    wire [7:0] req_opcode, m_data; wire [15:0] req_seq, req_len; wire [31:0] req_frame_id; wire [2:0] err_code;

    packet_endpoint #(.MAX_PAYLOAD(520), .TIMEOUT_CYC(1000)) dut (
        .clk(clk), .rst(rst),
        .s_valid(s_valid), .s_ready(s_ready), .s_data(s_data),
        .m_valid(m_valid), .m_ready(mrdy), .m_data(m_data),
        .req_valid(req_valid), .req_ack(req_ack), .req_opcode(req_opcode), .req_seq(req_seq),
        .req_frame_id(req_frame_id), .req_len(req_len), .pl_raddr(pl_raddr), .pl_rdata(pl_rdata),
        .rsp_start(rsp_start), .rsp_opcode(rsp_opcode), .rsp_seq(rsp_seq), .rsp_frame_id(rsp_frame_id), .rsp_len(rsp_len),
        .rb_valid(rb_valid), .rb_ready(rb_ready), .rb_data(rb_data), .rb_last(rb_last), .rsp_busy(rsp_busy),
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

    // --- response side: capture m_*, check rsp_busy edges, drive rb_* with random gaps
    reg [7:0] cap [0:1023]; integer cap_n, stall_en;
    reg [7:0] exp [0:1023]; integer exp_n;
    reg [7:0] txp [0:1023];
    reg zero_prev;
    always @(posedge clk) begin
        if (rst) begin cap_n = 0; zero_prev = 0; end
        else begin
            if (zero_prev && rsp_busy) fail("busy not low after 0x00");
            zero_prev = 0;
            if (m_valid && mrdy) begin
                if (cap_n < 1024) cap[cap_n] = m_data;
                cap_n = cap_n + 1;
                if (m_data == 8'h00) begin zero_prev = 1; if (!rsp_busy) fail("0x00 while !busy"); end
            end
            if (stall_en) mrdy <= ({$random(seed)} % 4) != 0;
        end
    end
    task load_exp(input [8*40-1:0] f);
        begin
            fd = $fopen(f, "r");
            if (fd == 0) fail("vector file");
            r = $fscanf(fd, "%h", lo); r = $fscanf(fd, "%h", hi);
            exp_n = lo + 256 * hi;
            for (j = 0; j < exp_n; j = j + 1) begin r = $fscanf(fd, "%h", lo); exp[j] = lo[7:0]; end
            $fclose(fd);
        end
    endtask
    task rb_send(input integer len);   // stream txp[0:len-1] with random gaps; rb_last on the final byte
        integer q;
        begin
            for (q = 0; q < len; q = q + 1) begin
                rb_data <= txp[q]; rb_last <= (q == len - 1); rb_valid <= 1'b1;
                @(posedge clk); while (!rb_ready) @(posedge clk);
                rb_valid <= 1'b0; rb_last <= 1'b0;
                repeat ({$random(seed)} % 5) @(posedge clk);
            end
        end
    endtask
    task rsp_run(input [7:0] op, input [15:0] sq, input [31:0] fid, input [15:0] len, input dbl);
        begin
            if (rsp_busy) fail("busy before start");
            cap_n = 0;
            rsp_opcode <= op; rsp_seq <= sq; rsp_frame_id <= fid; rsp_len <= len; rsp_start <= 1'b1;
            @(posedge clk); rsp_start <= 1'b0;
            #1 if (!rsp_busy) fail("busy not up after start");
            @(posedge clk); #1 if (!rsp_busy) fail("busy dropped");
            if (dbl) begin   // second start while busy must be ignored
                rsp_opcode <= 8'hEE; rsp_seq <= 16'hEEEE; rsp_frame_id <= 32'hEEEEEEEE; rsp_len <= 16'd3; rsp_start <= 1'b1;
                @(posedge clk); rsp_start <= 1'b0;
            end
            rb_send(len);
            while (rsp_busy) @(posedge clk);
            repeat (20) @(posedge clk);
            if (cap_n != exp_n) begin $display("cap_n %0d exp_n %0d", cap_n, exp_n); fail("rsp length"); end
            for (j = 0; j < exp_n; j = j + 1) if (cap[j] !== exp[j]) begin $display("byte %0d: %h vs %h", j, cap[j], exp[j]); fail("rsp bytes"); end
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
        seed = 1; busy_fc = 0; mrdy = 1; stall_en = 0; rsp_start = 0; rb_valid = 0; rb_last = 0; rb_data = 0;
        rsp_opcode = 0; rsp_seq = 0; rsp_frame_id = 0; rsp_len = 0; cap_n = 0; exp_n = 0; zero_prev = 0;
        clr; c_err = 0;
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

        // response path: random m_ready stalls and rb_valid gaps
        stall_en = 1;
        load_exp("tb/vectors/g0/rsp_hello_p0.hex");
        txp[0]=8'h00; txp[1]=8'h00; txp[2]=8'h00; txp[3]=8'h10; txp[4]=8'h00; txp[5]=8'h08; txp[6]=8'h00;
        txp[7]=8'h02; txp[8]=8'h00; txp[9]=8'h80; txp[10]=8'h84; txp[11]=8'h1E; txp[12]=8'h00;
        rsp_run(8'h81, 7, 0, 13, 0);                       // rsp_hello
        load_exp("tb/vectors/g0/rsp_bad_frame_id.hex");
        txp[0] = 8'h03;
        rsp_run(8'h81, 14, 5, 1, 0);                       // rsp_status_only
        load_exp("tb/vectors/g0/rsp_hello_p0.hex");
        txp[0]=8'h00; txp[1]=8'h00; txp[2]=8'h00; txp[3]=8'h10; txp[4]=8'h00; txp[5]=8'h08; txp[6]=8'h00;
        txp[7]=8'h02; txp[8]=8'h00; txp[9]=8'h80; txp[10]=8'h84; txp[11]=8'h1E; txp[12]=8'h00;
        rsp_run(8'h81, 7, 0, 13, 1);                       // rsp_busy_window: 2nd start ignored
        // rsp_len = 0: packet(0x81, 9, 2, b"") from gen_vectors.py
        exp_n = 18;
        exp[0]=4; exp[1]=1; exp[2]=129; exp[3]=9; exp[4]=2; exp[5]=2; exp[6]=1; exp[7]=1; exp[8]=1;
        exp[9]=1; exp[10]=1; exp[11]=1; exp[12]=5; exp[13]=232; exp[14]=76; exp[15]=47; exp[16]=232; exp[17]=0;
        rsp_run(8'h81, 9, 2, 0, 0);
        stall_en = 0; mrdy = 1;

        $display("PASS tb_packet_endpoint req/err/timeout/len/payload/back_to_back/rsp");
        $finish;
    end
endmodule
