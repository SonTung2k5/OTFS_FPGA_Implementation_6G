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

    de2_115_top #(.BAUD(3_125_000), .TIMEOUT_CYC(2000)) dut (
        .CLOCK_50(clk), .KEY(key), .UART_RXD(uart_line), .UART_TXD(uart_mon),
        .LEDG(ledg), .LEDR(ledr));
    `include "uart_bfm.vh"

    integer fd, value;
    reg [7:0] rx;
    reg [8*256-1:0] dir;
    reg [8*300-1:0] path;
    initial begin
        if (!$value$plusargs("DIR=%s", dir)) $finish;
        uart_rx_bit_cycles = BIT;
        repeat (10) @(negedge clk);
        key[0] = 1;
        repeat (5) @(negedge clk);
        forever begin
            $sformat(path, "%0s/request", dir);
            fd = $fopen(path, "r");
            if (!fd) $finish;
            while ($fscanf(fd, "%h", value) == 1)
                uart_send_byte(value[7:0], BIT, 1'b1);
            $fclose(fd);
            $sformat(path, "%0s/response", dir);
            fd = $fopen(path, "w");
            fork : receive
                begin
                    rx = 1;
                    while (rx != 0) begin
                        uart_recv_byte(rx);
                        $fwrite(fd, "%02x", rx);
                    end
                    repeat (2 * BIT) @(posedge clk);
                    $fclose(fd);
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
