// Run: iverilog -g2001 -I tb -o build/tb_top_g4.vvp tb/tb_top_g4.v rtl/board/*.v rtl/transport/*.v rtl/common/*.v rtl/tx/*.v rtl/rx/*.v && vvp -N build/tb_top_g4.vvp
// Whole P0 frame over UART through de2_115_top. Requests are pre-built by tb/gen_vectors.py g4; responses are
// COBS-decoded and CRC-checked here, without the design's own cobs/crc32 blocks.
`timescale 1ns/1ps
module tb_top_g4;
    reg clk;
    initial clk = 0;
    always #10 clk = ~clk;

    reg uart_line; reg [3:0] key;
    wire uart_mon; wire [8:0] ledg; wire [17:0] ledr;
    reg sw; wire [7:0] dac; wire dac_sync;
    localparam BIT = 16;                       // 50 MHz / 3_125_000

    de2_115_top #(.PROFILE_ID(0), .CAPS(8'h00), .BAUD(3_125_000), .TIMEOUT_CYC(2000), .HEARTBEAT_HALF(50)) dut (
        .CLOCK_50(clk), .KEY(key), .UART_RXD(uart_line), .UART_TXD(uart_mon), .LEDG(ledg), .LEDR(ledr),
        .SW(sw), .DAC(dac), .DAC_SYNC(dac_sync));

    `include "uart_bfm.vh"

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    // background receiver on UART_TXD
    reg [7:0] rxq [0:2047]; integer rx_n; reg [7:0] rb;
    initial begin rx_n = 0; uart_rx_bit_cycles = BIT; end
    always begin uart_recv_byte(rb); rxq[rx_n] = rb; rx_n = rx_n + 1; end

    // vector file -> vec[0..vec_n-1]
    integer fd, r, lo, hi, j;
    reg [7:0] vec [0:2047]; integer vec_n;
    task load(input [8*48-1:0] f);
        begin
            fd = $fopen(f, "r");
            if (fd == 0) fail("vector file");
            r = $fscanf(fd, "%h", lo); r = $fscanf(fd, "%h", hi);
            vec_n = lo + 256 * hi;
            for (j = 0; j < vec_n; j = j + 1) begin r = $fscanf(fd, "%h", lo); vec[j] = lo; end
            $fclose(fd);
        end
    endtask

    // COBS decode src[0..n-1] (no trailing 0x00) into dec[0..dec_n-1]
    reg [7:0] src [0:2047]; reg [7:0] dec [0:2047]; integer dec_n;
    task cobs_dec(input integer n);
        integer i, k, code;
        begin
            i = 0; dec_n = 0;
            while (i < n) begin
                code = src[i]; i = i + 1;
                if (code == 0) fail("0x00 inside COBS body");
                for (k = 1; k < code; k = k + 1) begin dec[dec_n] = src[i]; dec_n = dec_n + 1; i = i + 1; end
                if (code != 255 && i < n) begin dec[dec_n] = 8'h00; dec_n = dec_n + 1; end
            end
        end
    endtask
    // CRC-32/ISO-HDLC of dec[0..n-1]
    function [31:0] crc(input integer n);
        integer i, b;
        begin
            crc = 32'hFFFFFFFF;
            for (i = 0; i < n; i = i + 1) begin
                crc = crc ^ dec[i];
                for (b = 0; b < 8; b = b + 1) crc = crc[0] ? (crc >> 1) ^ 32'hEDB88320 : crc >> 1;
            end
            crc = ~crc;
        end
    endfunction

    // send_req(f, limit): send up to limit bytes of a request; q_* = its header (decoded from the vector)
    reg [7:0] q_op; reg [15:0] q_seq; reg [31:0] q_id;
    task send_req(input [8*48-1:0] f, input integer limit);
        integer k;
        begin
            load(f);
            for (k = 0; k < vec_n - 1; k = k + 1) src[k] = vec[k];
            cobs_dec(vec_n - 1);
            q_op = dec[1]; q_seq = {dec[3], dec[2]}; q_id = {dec[7], dec[6], dec[5], dec[4]};
            for (k = 0; k < vec_n && k < limit; k = k + 1) uart_send_byte(vec[k], BIT, 1'b1);
        end
    endtask
    // get_rsp: one packet up to 0x00, then a quiet gap with nothing more; checks CRC and header vs q_*;
    // payload -> pl[0..pl_n-1] (pl[0] = status)
    reg [7:0] pl [0:1023]; integer pl_n;
    task get_rsp;
        integer k, t, n;
        begin
            t = 0; n = -1; k = 0;
            while (n < 0) begin
                if (k < rx_n) begin if (rxq[k] == 8'h00) n = k; k = k + 1; end
                else begin @(posedge clk); t = t + 1; if (t > 40 * BIT * 600) fail("reply timeout"); end
            end
            repeat (30 * BIT) @(posedge clk);
            if (rx_n != n + 1) fail("bytes after the reply delimiter");
            for (k = 0; k < n; k = k + 1) src[k] = rxq[k];
            cobs_dec(n);
            rx_n = 0;
            if (dec_n < 17) fail("reply too short");
            if (crc(dec_n - 4) !== {dec[dec_n-1], dec[dec_n-2], dec[dec_n-3], dec[dec_n-4]}) fail("reply CRC");
            pl_n = dec_n - 16;
            if (dec[0] !== 8'd1 || dec[1] !== (q_op | 8'h80) || {dec[3], dec[2]} !== q_seq ||
                {dec[7], dec[6], dec[5], dec[4]} !== q_id || {dec[9], dec[8]} !== pl_n || {dec[11], dec[10]} !== 16'd0)
                fail("reply header");
            for (k = 0; k < pl_n; k = k + 1) pl[k] = dec[12 + k];
        end
    endtask
    task xact(input [8*48-1:0] f, input [7:0] st);
        begin send_req(f, 99999); get_rsp; if (pl[0] !== st) fail("status"); end
    endtask
    function [31:0] plw(input integer o);   // u32 LE at pl[o]
        plw = {pl[o+3], pl[o+2], pl[o+1], pl[o]};
    endfunction
    // GET_STATUS -> s_state, s_rxw, s_lerr
    reg [7:0] s_state; reg [31:0] s_rxw, s_lerr;
    task status;
        begin
            xact("tb/vectors/g4/get_status.hex", 8'h00);
            if (pl_n != 18) fail("GET_STATUS length");
            s_state = pl[1]; s_rxw = plw(10); s_lerr = plw(14);
        end
    endtask
    task wait_state(input [7:0] st);
        integer t;
        begin
            t = 0; status;
            while (s_state !== st) begin t = t + 1; if (t > 50) fail("state not reached"); status; end
        end
    endtask

    reg [7:0] txb [0:575];
    integer k, lerr0;
    // one identity frame (id 1); mid = also the bad-request checks; errs = expected bit_errors (errs != 0: inject_err and clip_tx forced)
    task frame(input mid, input [31:0] errs);
        begin
            xact("tb/vectors/g4/start_tx.hex", 8'h00);
            wait_state(8'd2);
            if (mid) begin   // wrong_id_mid_frame
                xact("tb/vectors/g4/read_tx_wrong_id.hex", 8'h03);
                if (pl_n != 1) fail("BAD_FRAME_ID length");
                status; if (s_state !== 8'd2) fail("state after wrong id");
            end
            xact("tb/vectors/g4/read_tx_0.hex", 8'h00);
            if (pl_n != 517 || plw(1) !== 32'd0) fail("READ_TX 0 length/offset");
            for (k = 0; k < 512; k = k + 1) if (pl[5 + k] !== txb[k]) fail("READ_TX 0 data");
            xact("tb/vectors/g4/read_tx_512.hex", 8'h00);
            if (pl_n != 69 || plw(1) !== 32'd512) fail("READ_TX 512 length/offset");
            for (k = 0; k < 64; k = k + 1) if (pl[5 + k] !== txb[512 + k]) fail("READ_TX 512 data");
            xact("tb/vectors/g4/begin_rx.hex", 8'h00);
            // timeout_mid_packet: half a WRITE_RX, silence > TIMEOUT_CYC, then the full WRITE_RX with no 0x00 before it:
            // accepted only if the endpoint resynced on the timeout
            if (mid) begin
                send_req("tb/vectors/g4/write_rx_0.hex", 267);
                repeat (3000) @(posedge clk);
                if (rx_n != 0) fail("reply to a timed-out packet");
            end
            xact("tb/vectors/g4/write_rx_0.hex", 8'h00);
            if (pl_n != 5 || plw(1) !== 32'd512) fail("WRITE_RX 0 next_offset");
            xact("tb/vectors/g4/write_rx_512.hex", 8'h00);
            if (pl_n != 5 || plw(1) !== 32'd704) fail("WRITE_RX 512 next_offset");
            xact("tb/vectors/g4/commit_rx.hex", 8'h00);
            if (errs != 0) begin force dut.u_core.inject_err = 1'b1; force dut.u_core.clip_tx = 32'd5; end
            xact("tb/vectors/g4/start_rx.hex", 8'h00);
            wait_state(8'd7);
            release dut.u_core.inject_err;
            xact("tb/vectors/g4/read_result.hex", 8'h00);
            release dut.u_core.clip_tx;
            if (pl_n != 33 || plw(1) !== 32'd256 || plw(5) !== errs) fail("bits_checked/bit_errors");
            if (ledr[1] !== (errs != 0)) fail("LEDR[1]");
            if (ledr[2] !== ((plw(17) | plw(21)) != 0) || (errs != 0 && plw(17) !== 32'd5)) fail("LEDR[2]");
            xact("tb/vectors/g4/release.hex", 8'h00);
            status; if (s_state !== 8'd0) fail("not IDLE after RELEASE");
        end
    endtask

    // the DAC replays the I bytes of this identity frame: SW0 = 0 the TX samples, SW0 = 1 the RX samples
    task check_dac(input sel);
        integer t;
        begin
            sw = sel;
            @(posedge dac_sync); @(posedge dac_sync); repeat (12) @(posedge clk);
            for (t = 0; t < 144; t = t + 1) begin
                if (dac !== (txb[4*t + 1] ^ 8'h80)) fail("DAC code");
                repeat (25) @(posedge clk);
            end
            if (dac !== 8'd128 || dac_sync !== 1'b0) fail("DAC gap");
        end
    endtask

    initial begin
        key = 4'hF; uart_line = 1'b1; sw = 1'b0;
        load("tb/vectors/g4/tx_bytes.hex");
        if (vec_n != 576) fail("tx_bytes length");
        for (k = 0; k < 576; k = k + 1) txb[k] = vec[k];
        @(posedge clk); key[0] = 1'b0; repeat (10) @(posedge clk); key[0] = 1'b1; repeat (5) @(posedge clk);
        if (ledr !== 18'd0) fail("LEDR after reset");

        // bad_crc_mid_frame: no reply, still IDLE, then a good START_TX runs the frame
        status; lerr0 = s_lerr;
        send_req("tb/vectors/g4/start_tx_bad_crc.hex", 99999);
        repeat (2 * 10 * BIT * 30) @(posedge clk);
        if (rx_n != 0) fail("reply to bad crc");
        status; if (s_state !== 8'd0 || s_lerr !== lerr0 + 1) fail("after bad crc");
        // frame_over_uart with wrong_id_mid_frame and timeout_mid_packet inside
        frame(1'b1, 32'd0);
        check_dac(1'b0);
        check_dac(1'b1);
        // errored frame sets LEDR[1]; the next clean frame clears it; no link error over two frames
        status; lerr0 = s_lerr;
        frame(1'b0, 32'd1);
        frame(1'b0, 32'd0);
        status; if (s_lerr !== lerr0) fail("link_errors changed over clean frames");
        if (ledr[0] !== 1'b1) fail("LEDR[0] after link errors");

        $display("PASS tb_top_g4 frame_over_uart bad_crc_mid_frame wrong_id_mid_frame timeout_mid_packet dac_before_after ledr_ber_clip");
        $finish;
    end
endmodule
