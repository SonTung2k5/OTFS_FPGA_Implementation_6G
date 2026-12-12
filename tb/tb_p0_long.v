// P0 RTL simulation only. Hardware acceptance also needs the physical KEY/LED test.
`timescale 1ns/1ps
module tb_p0_long;
    reg clk = 0;
    reg [3:0] key = 4'b1110;
    wire [8:0] ledg;
    wire [17:0] ledr;
    wire tx;
    always #10 clk = ~clk;

    de2_115_top #(.SELFTEST(1), .PROFILE_ID(0)) dut (
        .CLOCK_50(clk), .KEY(key), .UART_RXD(1'b1), .UART_TXD(tx),
        .LEDG(ledg), .LEDR(ledr));

    initial begin
        repeat (5) @(negedge clk);
        key[0] = 1;
        repeat (10) @(negedge clk);
        key[1] = 0;
        repeat (5) @(negedge clk);
        key[1] = 1;
        wait (dut.g_st.lb.frames_done == 4000);
        @(negedge clk);
        if (ledg[5] !== 1 || dut.g_st.lb.bits_total !== 1024000 ||
            dut.g_st.lb.errors_total !== 0) begin
            $display("FAIL: pass=%b bits=%d errors=%d", ledg[5],
                     dut.g_st.lb.bits_total, dut.g_st.lb.errors_total);
            $stop;
        end
        $display("PASS tb_p0_long: 4000 frames, 0/1024000, last TX=%0d RX=%0d cycles",
                 dut.core_tx_cycles, dut.core_rx_cycles);
        $finish;
    end

    initial begin #500000000; $display("FAIL: P0 timeout"); $stop; end
endmodule
