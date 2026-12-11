// Run: iverilog -g2001 -I tb -o build/tb_top_selftest.vvp tb/tb_top_selftest.v rtl/board/*.v rtl/transport/*.v rtl/common/*.v rtl/tx/*.v rtl/rx/*.v && vvp -N build/tb_top_selftest.vvp
`timescale 1ns/1ps
module tb_top_selftest;
    reg clk;
    initial clk = 0;
    always #10 clk = ~clk;

    reg uart_line; reg [3:0] key, key0;          // key: SELFTEST=1 DUT, key0/uart_line: SELFTEST=0 DUT
    wire txd1, uart_mon; wire [8:0] ledg1, ledg; wire [17:0] ledr1, ledr;
    localparam BIT = 16;                         // 50 MHz / 3_125_000

    de2_115_top #(.PROFILE_ID(0), .BAUD(3_125_000), .HEARTBEAT_HALF(50), .SELFTEST(1), .SELFTEST_FRAMES(3)) st (
        .CLOCK_50(clk), .KEY(key), .UART_RXD(1'b1), .UART_TXD(txd1), .LEDG(ledg1), .LEDR(ledr1));
    de2_115_top #(.PROFILE_ID(0), .CAPS(8'h00), .BAUD(3_125_000), .TIMEOUT_CYC(2000), .HEARTBEAT_HALF(50), .SELFTEST(0)) g0 (
        .CLOCK_50(clk), .KEY(key0), .UART_RXD(uart_line), .UART_TXD(uart_mon), .LEDG(ledg), .LEDR(ledr));

    `include "uart_bfm.vh"

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    reg txd_low, seen_pass, pass_fell;
    always @(posedge clk) begin
        if (txd1 !== 1'b1) txd_low <= 1'b1;
        if (ledg1[5]) seen_pass <= 1'b1;
        else if (seen_pass) pass_fell <= 1'b1;
    end
    integer starts, go_run; reg go_d, busy_seen, g0_busy;
    always @(posedge clk) begin
        if (st.c_tx_start && st.g_st.lb.frames_done == 0) starts <= starts + 1;   // run starts
        go_d <= st.g_st.go;
        if (st.g_st.go && go_d) go_run <= go_run + 1;                             // go wider than 1 cycle
        if (ledg1[4]) busy_seen <= 1'b1;
        if (ledg[4]) g0_busy <= 1'b1;
    end
    task clear_mon; begin @(negedge clk); starts = 0; go_run = 0; busy_seen = 0; txd_low = 0; seen_pass = 0; pass_fell = 0; end endtask

    reg [7:0] rxq [0:255]; integer rx_n; reg [7:0] rb;
    initial begin rx_n = 0; uart_rx_bit_cycles = BIT; end
    always begin uart_recv_byte(rb); rxq[rx_n] = rb; rx_n = rx_n + 1; end

    integer fd, r, lo, hi, n, j, k;
    reg [7:0] vec [0:255]; integer vec_n;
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
    task press_reset;
        begin key[0] = 1'b0; key0[0] = 1'b0; repeat (10) @(posedge clk); key[0] = 1'b1; key0[0] = 1'b1; repeat (5) @(posedge clk); end
    endtask

    initial begin
        starts = 0; go_run = 0; go_d = 0; busy_seen = 0; g0_busy = 0;
        key = 4'hF; key0 = 4'hF; uart_line = 1'b1;
        @(posedge clk); press_reset; clear_mon;
        if (ledg1[5] !== 1'b0 || ledg1[4] !== 1'b0 || txd1 !== 1'b1) fail("selftest reset outputs");

        // key1_starts: KEY[1] held low well past DONE (level must not restart)
        key[1] = 1'b0; repeat (25000) @(posedge clk);
        if (ledg1[5] !== 1'b1) fail("key1_starts: no pass");
        if (pass_fell || starts != 1) fail("key1_starts: held key restarted");
        if (go_run != 0) fail("key1_starts: go wider than 1 cycle");
        if (txd_low) fail("key1_starts: UART_TXD moved");
        if (!busy_seen) fail("key1_starts: LEDG[4] never busy");
        key[1] = 1'b1; repeat (50) @(posedge clk);

        // key1_bounce: 5 bounces in 200 cycles, still one run
        press_reset; clear_mon;
        if (ledg1[5] !== 1'b0) fail("pass not cleared");
        for (k = 0; k < 5; k = k + 1) begin key[1] = 1'b0; repeat (20) @(posedge clk); key[1] = 1'b1; repeat (20) @(posedge clk); end
        key[1] = 1'b0; repeat (1000) @(posedge clk); key[1] = 1'b1;
        repeat (20000) @(posedge clk);
        if (ledg1[5] !== 1'b1) fail("key1_bounce: no pass");
        repeat (2000) @(posedge clk);
        if (pass_fell || starts != 1) fail("key1_bounce: not exactly one run");
        if (go_run != 0) fail("key1_bounce: go wider than 1 cycle");
        if (txd_low) fail("key1_bounce: UART_TXD moved");

        // selftest0_elab: SELFTEST=0 instance still answers HELLO
        load("tb/vectors/g0/rsp_hello_p0.hex");
        n = vec_n; for (k = 0; k < n; k = k + 1) rxq[200 + k] = vec[k]; // park expected after rx buffer
        rx_n = 0;
        load("tb/vectors/g0/pkt_hello.hex");
        for (k = 0; k < vec_n; k = k + 1) uart_send_byte(vec[k], BIT, 1'b1);
        k = 0; while (rx_n < n && k < 40 * BIT * n) begin @(posedge clk); k = k + 1; end
        repeat (30 * BIT) @(posedge clk);
        if (rx_n != n) fail("selftest0 reply length");
        for (k = 0; k < n; k = k + 1) if (rxq[k] !== rxq[200 + k]) fail("selftest0 reply byte");
        if (ledg[5] !== 1'b0) fail("selftest0 LEDG[5]");
        if (g0_busy) fail("selftest0 LEDG[4] busy");

        $display("PASS tb_top_selftest key1_starts key1_bounce selftest0_elab");
        $finish;
    end
endmodule
