// Run: iverilog -g2001 -I tb -o build/tb_crc32.vvp tb/tb_crc32.v rtl/transport/crc32.v && vvp -N build/tb_crc32.vvp
`timescale 1ns/1ps
module tb_crc32;
    reg clk, rst, clear, en;
    reg [7:0] data;
    wire [31:0] crc;
    always #10 clk = ~clk;

    crc32 dut (.clk(clk), .rst(rst), .clear(clear), .en(en), .data(data), .crc(crc));

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s", why); $stop; end
    endtask

    integer i, seed;
    reg [7:0] msg [0:8];

    task do_clear;
        begin clear = 1; @(posedge clk); #1; clear = 0; end
    endtask

    task push(input [7:0] d);
        begin en = 1; data = d; @(posedge clk); #1; en = 0; end
    endtask

    task push_msg;
        begin for (i = 0; i < 9; i = i + 1) push(msg[i]); end
    endtask

    initial begin
        clk = 0; rst = 1; clear = 0; en = 0; data = 0; seed = 3;
        msg[0] = "1"; msg[1] = "2"; msg[2] = "3"; msg[3] = "4"; msg[4] = "5";
        msg[5] = "6"; msg[6] = "7"; msg[7] = "8"; msg[8] = "9";
        repeat (3) @(posedge clk); #1 rst = 0;

        // empty
        do_clear;
        if (crc !== 32'h00000000) fail("empty");

        // check_value
        do_clear; push_msg;
        if (crc !== 32'hCBF43926) fail("check_value");

        // residue
        push(8'h26); push(8'h39); push(8'hF4); push(8'hCB);
        if (crc !== 32'h2144DF1C) fail("residue");

        // en_gaps
        do_clear;
        for (i = 0; i < 9; i = i + 1) begin
            repeat ($random(seed) & 3) begin @(posedge clk); #1; end
            push(msg[i]);
        end
        if (crc !== 32'hCBF43926) fail("en_gaps");

        // clear wins over en
        en = 1; clear = 1; data = 8'hFF; @(posedge clk); #1; en = 0; clear = 0;
        if (crc !== 32'h00000000) fail("clear_wins");

        // rst resets state
        push(8'h55); rst = 1; @(posedge clk); #1; rst = 0;
        if (crc !== 32'h00000000) fail("rst");

        $display("PASS tb_crc32");
        $finish;
    end
endmodule
