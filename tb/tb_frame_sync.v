// frame_sync: offset found, offset limit, noise threshold and floor edges, full scale, reset.
`timescale 1ns/1ps
module tb_frame_sync;
    reg         clk = 0, rst = 1, start = 0;
    wire        busy, done, fail;
    wire [11:0] r_raddr;
    wire [4:0]  offset;
    reg  [31:0] r_rdata;
    reg  [31:0] ram [0:4095];

    always #10 clk = !clk;
    always @(posedge clk) r_rdata <= ram[r_raddr];

    frame_sync dut (.clk(clk), .rst(rst), .start(start), .busy(busy), .done(done),
        .r_raddr(r_raddr), .r_rdata(r_rdata), .offset(offset), .fail(fail));

    task clear;
        integer a;
        for (a = 0; a < 4096; a = a + 1) ram[a] = 0;
    endtask

    task comb(input integer d, input integer i, input integer q);    // the same sample in all 16 periods
        integer k;
        for (k = 0; k < 16; k = k + 1) ram[256*k + d] = {q[15:0], i[15:0]};
    endtask

    task noise_floor(input integer a);                              // W = 512 * a^2
        integer d;
        for (d = 64; d < 96; d = d + 1) comb(d, a, 0);
    endtask

    task mixed_floor;                                               // W = 3 * 16*16*32*32
        integer d;
        for (d = 64; d < 96; d = d + 1) comb(d, 32, d < 80 ? 32 : 0);
    endtask

    task run(input integer want);                                   // want < 0: fail
        integer cycles;
        begin
            @(negedge clk); start = 1;
            @(negedge clk); start = 0;
            cycles = 0;
            while (!done) begin
                @(negedge clk); cycles = cycles + 1;
                if (cycles > 1000) begin $display("FAIL: no done"); $stop; end
            end
            if (want < 0 ? !fail : fail || offset != want) begin
                $display("FAIL: got offset=%0d fail=%0d, want %0d", offset, fail, want); $stop;
            end
            @(negedge clk);
            if (busy || done) begin $display("FAIL: still busy"); $stop; end
        end
    endtask

    integer d;
    initial begin
        clear;
        repeat (2) @(negedge clk); rst = 0;

        run(-1);                                                    // silence
        for (d = 0; d <= 16; d = d + 1) begin
            clear; comb(d, 8192, 0); run(d);
        end
        clear; comb(17, 8192, 0); run(-1);                          // past the limit
        clear; comb(3, 8192, 0); comb(5, 16000, 0); run(3);         // first path, not strongest
        clear; comb(16, 0, -8192); run(16);                         // Q only

        clear; comb(2, 4, 0); run(-1);                              // E = 256: not above the floor
        clear; comb(2, 4, 1); run(2);                               // E = 272

        clear; noise_floor(100); comb(1, 100, 300); comb(4, 1000, 0); run(1);
        clear; mixed_floor; comb(1, 96, 0); comb(4, 100, 0); run(4);
        // 16*E(1) = 3*W exactly, so d = 1 is not a hit
        clear; mixed_floor; comb(1, 96, 0); run(-1);
        clear; mixed_floor; comb(1, 96, 1); run(1);

        clear; noise_floor(-32768); comb(0, -32768, -32768); run(-1);   // full scale, no overflow
        for (d = 64; d < 96; d = d + 1) comb(d, -32768, -32768);
        run(-1);
        clear; noise_floor(10000); comb(7, -32768, -32768); run(7);

        clear; comb(9, 8192, 0);                                    // reset in the middle, then again
        @(negedge clk); start = 1;
        @(negedge clk); start = 0;
        repeat (300) @(negedge clk);
        rst = 1;
        @(negedge clk); rst = 0;
        repeat (3) @(negedge clk);
        if (busy || done) begin $display("FAIL: reset"); $stop; end
        run(9);
        run(9);

        clear; mixed_floor; comb(1, 96, 1);                         // start again right after a reset:
        @(negedge clk); start = 1;                                  // nothing left over may be summed
        @(negedge clk); start = 0;
        repeat (100) @(negedge clk);
        rst = 1;
        @(negedge clk); rst = 0; start = 1;
        @(negedge clk); start = 0;
        while (!done) @(negedge clk);
        if (fail || offset !== 1) begin $display("FAIL: restart after reset"); $stop; end

        $display("PASS: tb_frame_sync");
        $finish;
    end
endmodule
