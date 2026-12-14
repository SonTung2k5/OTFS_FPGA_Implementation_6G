// Self-checking testbench for uart_tx. Run:
//   iverilog -g2001 -I tb -o build/tb_uart_tx.vvp tb/tb_uart_tx.v rtl/transport/uart_tx.v && vvp -N build/tb_uart_tx.vvp
`timescale 1ns/1ps
module tb_uart_tx;
    localparam DIV = 434;
    reg clk, rst, s_valid;
    reg [7:0] s_data;
    wire s_ready, txd;
    integer cyc, t0, t1, nfall, k;
    reg [9:0] exp;

    uart_tx #(.CLK_HZ(50_000_000), .BAUD(115200)) dut
        (.clk(clk), .rst(rst), .s_valid(s_valid), .s_ready(s_ready), .s_data(s_data), .txd(txd));

    initial clk = 0;
    always #10 clk = ~clk;
    always @(posedge clk) cyc <= cyc + 1;

    // falling-edge log: first two start bits
    always @(negedge txd) begin
        if (nfall == 0) t0 = cyc;
        if (nfall == 1) t1 = cyc;
        nfall = nfall + 1;
    end

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    // wait until bit k (0=start .. 9=stop) of the frame whose start fell at cycle t is
    // stable, check at both ends of the bit (+-1 cycle tolerance) and mid-bit
    task check_bit(input integer t, input integer kk, input b);
        begin
            while (cyc < t + kk*DIV + 2) @(posedge clk);
            #1 if (txd !== b) fail("bit start mismatch");
            while (cyc < t + kk*DIV + DIV/2) @(posedge clk);
            #1 if (txd !== b) fail("bit mid mismatch");
            while (cyc < t + kk*DIV + DIV - 2) @(posedge clk);
            #1 if (txd !== b) fail("bit end mismatch");
        end
    endtask

    initial begin
        cyc = 0; nfall = 0; t0 = 0; t1 = 0; rst = 1; s_valid = 0; s_data = 0;
        repeat (4) @(posedge clk);
        #1 rst = 0;
        #1 if (txd !== 1'b1 || s_ready !== 1'b1) fail("idle_high");
        repeat (5) @(posedge clk);
        #1 if (txd !== 1'b1 || s_ready !== 1'b1) fail("idle_high late");

        // tx_one_byte + hold_when_busy
        s_data = 8'hA5; s_valid = 1;
        @(posedge clk); #1 s_valid = 0;
        exp = {1'b1, 8'hA5, 1'b0};
        while (nfall < 1) @(posedge clk);
        for (k = 0; k < 10; k = k + 1) begin
            #1 if (s_ready !== 1'b0 && k < 9) fail("s_ready high while busy");
            check_bit(t0, k, exp[k]);
        end
        // stop bit lasts DIV cycles then s_ready returns, line stays high
        while (cyc < t0 + 10*DIV + 2) @(posedge clk);
        #1 if (txd !== 1'b1 || s_ready !== 1'b1) fail("not idle after stop");

        // tx_back_to_back: valid held, bytes 00 then FF
        nfall = 0;
        s_data = 8'h00; s_valid = 1;
        @(posedge clk); while (!s_ready) @(posedge clk);   // 1st accepted at this edge
        #1 s_data = 8'hFF;
        @(posedge clk); while (!s_ready) @(posedge clk);   // 2nd accepted
        #1 s_valid = 0;
        repeat (11*DIV) @(posedge clk);
        if (nfall !== 2) fail("expected 2 start bits");
        if (t1 - t0 < 10*DIV - 1 || t1 - t0 > 10*DIV + 1) fail("back_to_back spacing");
        if (txd !== 1'b1) fail("txd not idle at end");

        $display("PASS tb_uart_tx");
        $finish;
    end
endmodule
