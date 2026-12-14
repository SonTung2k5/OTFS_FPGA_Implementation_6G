// Python supplies one complete wire packet at each simulation break.
`timescale 1ns/1ps
module tb_host_uart;
    localparam BIT = 16;
    reg clk = 0, uart_line = 1;
    reg [3:0] key = 4'hE;
    wire uart_mon;
    wire [8:0] ledg;
    wire [17:0] ledr;
    always #10 clk = ~clk;

    de2_115_top #(.TRAIN_EN(1), .CAPS(8'h07), .BAUD(3_125_000), .TIMEOUT_CYC(2000)) dut (
        .CLOCK_50(clk), .KEY(key), .UART_RXD(uart_line), .UART_TXD(uart_mon),
        .LEDG(ledg), .LEDR(ledr));
    `include "uart_bfm.vh"

    integer fd, value;
    reg [7:0] rx;
    // Optional byte interface for the long training bursts. Both FIFOs,
    // COBS, CRC, frame_ctrl and the complete modem are still active.
    reg fast, valid = 0;
    reg [7:0] data;
    reg [8*256-1:0] dir;
    reg [8*300-1:0] path;
    initial begin
        if (!$value$plusargs("DIR=%s", dir)) $finish;
        fast = $test$plusargs("FIFO");
        if (fast) begin
            force dut.g_g0.rx_valid = valid;
            force dut.g_g0.rx_data = data;
            force dut.g_g0.t_ready = 1'b1;
        end
        uart_rx_bit_cycles = BIT;
        repeat (10) @(negedge clk);
        key[0] = 1;
        repeat (5) @(negedge clk);
        forever begin
            $sformat(path, "%0s/request", dir);
            fd = $fopen(path, "r");
            if (!fd) $finish;
            while ($fscanf(fd, "%h", value) == 1) begin
                if (fast) begin
                    @(negedge clk);
                    valid = 1;
                    data = value[7:0];
                end else uart_send_byte(value[7:0], BIT, 1'b1);
            end
            if (fast) begin
                @(negedge clk);
                valid = 0;
            end
            $fclose(fd);
            $sformat(path, "%0s/response", dir);
            fd = $fopen(path, "w");
            fork : receive
                begin
                    rx = 1;
                    while (rx != 0) begin
                        if (fast) begin
                            @(posedge clk);
                            while (!dut.g_g0.t_valid) @(posedge clk);
                            rx = dut.g_g0.t_data;
                        end else uart_recv_byte(rx);
                        $fwrite(fd, "%02x", rx);
                    end
                    repeat (2 * BIT) @(posedge clk);
                    $fclose(fd);
                    // The simulator clock freezes at $stop during file exchange.
                    // In FIFO mode let P0 finish computing before that pause.
                    // The parallel watchdog still bounds a stalled core.
                    if (fast)
                        while (dut.core_tx_busy || dut.core_rx_busy) @(posedge clk);
                    disable receive;
                end
                begin
                    repeat (BIT * 6000) @(posedge clk);
                    $display("FAIL: UART response timeout");
                    $finish;
                end
            join
            $stop;
        end
    end
endmodule
