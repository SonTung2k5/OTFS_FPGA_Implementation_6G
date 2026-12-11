// Run: iverilog -g2001 -I tb -o build/tb_top_g0.vvp tb/tb_top_g0.v rtl/board/*.v rtl/transport/*.v rtl/common/*.v rtl/tx/*.v rtl/rx/*.v && vvp -N build/tb_top_g0.vvp
`timescale 1ns/1ps
module tb_top_g0;
    reg clk;
    initial clk = 0;
    always #10 clk = ~clk;

    reg uart_line; reg [3:0] key;
    wire uart_mon; wire [8:0] ledg; wire [17:0] ledr;
    localparam BIT = 16;                       // 50 MHz / 3_125_000

    de2_115_top #(.PROFILE_ID(0), .CAPS(8'h00), .BAUD(3_125_000), .TIMEOUT_CYC(2000), .HEARTBEAT_HALF(50)) dut (
        .CLOCK_50(clk), .KEY(key), .UART_RXD(uart_line), .UART_TXD(uart_mon), .LEDG(ledg), .LEDR(ledr));

    `include "uart_bfm.vh"

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    // background receiver on UART_TXD
    reg [7:0] rxq [0:255]; integer rx_n; reg [7:0] rb;
    initial begin rx_n = 0; uart_rx_bit_cycles = BIT; end
    always begin uart_recv_byte(rb); rxq[rx_n] = rb; rx_n = rx_n + 1; end

    integer fd, r, lo, hi, n, j, seed;
    reg [7:0] vec [0:255]; integer vec_n;
    reg [7:0] expv [0:255]; integer exp_n;
    task load(input [8*40-1:0] f);
        begin
            fd = $fopen(f, "r");
            if (fd == 0) fail("vector file");
            r = $fscanf(fd, "%h", lo); r = $fscanf(fd, "%h", hi);
            vec_n = lo + 256 * hi;
            for (j = 0; j < vec_n; j = j + 1) begin r = $fscanf(fd, "%h", lo); vec[j] = lo; end
            $fclose(fd);
        end
    endtask
    task send_vec(input [8*40-1:0] f, input integer limit);
        integer k;
        begin
            load(f);
            for (k = 0; k < vec_n && k < limit; k = k + 1) uart_send_byte(vec[k], BIT, 1'b1);
        end
    endtask
    task load_exp(input [8*40-1:0] f);
        integer k;
        begin load(f); exp_n = vec_n; for (k = 0; k < vec_n; k = k + 1) expv[k] = vec[k]; end
    endtask
    // wait for exp_n bytes, then a quiet gap; the reply must be exactly expv[]
    task expect_reply;
        integer k, t;
        begin
            t = 0;
            while (rx_n < exp_n) begin @(posedge clk); t = t + 1; if (t > 40 * BIT * exp_n) fail("reply timeout"); end
            repeat (30 * BIT) @(posedge clk);
            if (rx_n != exp_n) fail("reply length");
            for (k = 0; k < exp_n; k = k + 1) if (rxq[k] !== expv[k]) fail("reply byte");
            rx_n = 0;
        end
    endtask
    task press_reset;
        begin key[0] = 1'b0; repeat (10) @(posedge clk); key[0] = 1'b1; repeat (5) @(posedge clk); end
    endtask

    integer i, t0, t1, t2;
    initial begin
        seed = 5; key = 4'hF; uart_line = 1'b1;
        @(posedge clk); press_reset;
        if (ledr !== 18'd0 || ledg[8:1] !== 8'd0 || uart_mon !== 1'b1) fail("reset outputs");

        // heartbeat: LEDG[0] toggles every 50 cycles
        @(ledg[0]); t0 = $time; @(ledg[0]); t1 = $time; @(ledg[0]); t2 = $time;
        if (t1 - t0 != 50 * 20 || t2 - t1 != 50 * 20) fail("heartbeat period");

        // hello_e2e
        load_exp("tb/vectors/g0/rsp_hello_p0.hex");
        send_vec("tb/vectors/g0/pkt_hello.hex", 9999); expect_reply;
        // get_status_e2e (before any link error, so link_errors=0)
        load_exp("tb/vectors/g0/rsp_get_status_idle.hex");
        send_vec("tb/vectors/g0/pkt_get_status.hex", 9999); expect_reply;
        if (ledr[0] !== 1'b0 || ledg[3:1] !== 3'd0) fail("leds after good traffic");

        // bad_crc_no_reply
        send_vec("tb/vectors/g0/pkt_bad_crc.hex", 9999);
        repeat (2 * 10 * BIT * 33) @(posedge clk);
        if (rx_n != 0) fail("reply to bad crc");
        if (ledr[0] !== 1'b1) fail("LEDR[0] not set");
        load_exp("tb/vectors/g0/rsp_hello_p0.hex");
        send_vec("tb/vectors/g0/pkt_hello.hex", 9999); expect_reply;

        // line_garbage_then_hello: break, 20 random non-zero bytes, a delimiter, then HELLO
        uart_line = 1'b0; repeat (400) @(posedge clk); uart_line = 1'b1; repeat (2 * BIT) @(posedge clk);
        for (i = 0; i < 20; i = i + 1) uart_send_byte(1 + {$random(seed)} % 255, BIT, 1'b1);
        uart_send_byte(8'h00, BIT, 1'b1);
        repeat (20 * BIT) @(posedge clk);
        if (rx_n != 0) fail("reply to garbage");
        send_vec("tb/vectors/g0/pkt_hello.hex", 9999); expect_reply;

        // reset_mid_packet: half a HELLO, reset, full HELLO
        send_vec("tb/vectors/g0/pkt_hello.hex", 10);
        press_reset;
        if (ledr[0] !== 1'b0) fail("LEDR[0] not cleared by reset");
        send_vec("tb/vectors/g0/pkt_hello.hex", 9999); expect_reply;
        // reset while UART_TXD sends the reply: nothing stray before the next reply
        send_vec("tb/vectors/g0/pkt_hello.hex", 9999);
        while (rx_n < 5) @(posedge clk);
        repeat (7 * BIT) @(posedge clk);       // mid-byte
        press_reset;
        repeat (20 * BIT) @(posedge clk);
        if (uart_mon !== 1'b1) fail("TXD not idle after reset");
        rx_n = 0;
        send_vec("tb/vectors/g0/pkt_hello.hex", 9999); expect_reply;

        $display("PASS tb_top_g0 heartbeat hello_e2e get_status_e2e bad_crc_no_reply line_garbage_then_hello reset_mid_packet");
        $finish;
    end
endmodule
