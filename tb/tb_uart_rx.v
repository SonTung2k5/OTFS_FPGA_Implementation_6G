// Run: iverilog -g2001 -I tb -o build/tb_uart_rx.vvp tb/tb_uart_rx.v rtl/transport/uart_rx.v && vvp -N build/tb_uart_rx.vvp
`timescale 1ns/1ps
module tb_uart_rx;
    reg clk = 0, rst = 1;
    reg uart_line;
    wire uart_mon = uart_line;
    wire m_valid, frame_err;
    wire [7:0] m_data;
    always #10 clk = ~clk;

    uart_rx dut (.clk(clk), .rst(rst), .rxd(uart_line), .m_valid(m_valid),
                 .m_data(m_data), .frame_err(frame_err));

    `include "uart_bfm.vh"

    integer n_rx, n_err, i;
    reg [7:0] got [0:15];
    reg [7:0] r;

    always @(posedge clk) begin
        if (m_valid && frame_err) begin $display("FAIL: valid and err together"); $stop; end
        if (m_valid) begin got[n_rx & 15] <= m_data; n_rx <= n_rx + 1; end
        if (frame_err) n_err <= n_err + 1;
    end

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    task idle; begin repeat (1000) @(posedge clk); end endtask

    // send 00 FF 55 AA with given bit length, back-to-back, check results
    task seq4(input integer bc, input [8*40-1:0] name);
        begin
            n_rx = 0; n_err = 0;
            uart_send_byte(8'h00, bc, 1'b1); uart_send_byte(8'hFF, bc, 1'b1);
            uart_send_byte(8'h55, bc, 1'b1); uart_send_byte(8'hAA, bc, 1'b1);
            idle;
            if (n_err != 0) fail(name);
            if (n_rx != 4 || got[0] !== 8'h00 || got[1] !== 8'hFF ||
                got[2] !== 8'h55 || got[3] !== 8'hAA) fail(name);
        end
    endtask

    initial begin
        #0; uart_line = 1'b1; n_rx = 0; n_err = 0;
        repeat (5) @(posedge clk); rst <= 0; idle;

        seq4(434, "nominal / back_to_back");
        seq4(425, "baud_minus2");
        seq4(443, "baud_plus2");

        // bad_stop: one frame_err, no valid, next good byte still received
        n_rx = 0; n_err = 0;
        uart_send_byte(8'h3C, 434, 1'b0); idle;
        if (n_err != 1 || n_rx != 0) fail("bad_stop");
        uart_send_byte(8'h96, 434, 1'b1); idle;
        if (n_err != 1 || n_rx != 1 || got[0] !== 8'h96) fail("bad_stop recovery");

        // glitch: 100-cycle low pulse
        n_rx = 0; n_err = 0;
        uart_line = 1'b0; repeat (100) @(posedge clk); uart_line = 1'b1;
        repeat (5000) @(posedge clk);   // longer than a full phantom frame
        if (n_rx != 0 || n_err != 0) fail("glitch");
        uart_send_byte(8'h5A, 434, 1'b1); idle;
        if (n_rx != 1 || n_err != 0 || got[0] !== 8'h5A) fail("glitch recovery");

        // BFM self-check: uart_recv_byte sees what uart_send_byte sends
        fork
            // Arm the receiver before the falling edge, independent of fork order.
            #1 uart_send_byte(8'hA5, 434, 1'b1);
            uart_recv_byte(r);
        join
        if (r !== 8'hA5) fail("bfm recv");

        $display("PASS tb_uart_rx nominal baud+-2 b2b bad_stop glitch");
        $finish;
    end
endmodule
