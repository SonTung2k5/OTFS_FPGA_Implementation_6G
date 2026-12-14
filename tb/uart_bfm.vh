// UART bus-functional model, `include inside a TB module that declares
// `reg uart_line` (init 1 in an initial block), `wire uart_mon`, and `clk`.
integer uart_rx_bit_cycles;     // receive bit length in clk cycles; TB sets (default 434)
initial uart_rx_bit_cycles = 434;

task uart_send_byte(input [7:0] b, input integer bit_cycles, input stop_val);
    integer i;
    begin
        uart_line = 1'b0; repeat (bit_cycles) @(posedge clk);
        for (i = 0; i < 8; i = i + 1) begin
            uart_line = b[i]; repeat (bit_cycles) @(posedge clk);
        end
        uart_line = stop_val; repeat (bit_cycles) @(posedge clk);
        uart_line = 1'b1;
    end
endtask

task uart_recv_byte(output [7:0] b);
    integer i;
    begin
        @(negedge uart_mon);
        repeat (uart_rx_bit_cycles / 2) @(posedge clk);
        for (i = 0; i < 8; i = i + 1) begin
            repeat (uart_rx_bit_cycles) @(posedge clk);
            b[i] = uart_mon;
        end
    end
endtask
