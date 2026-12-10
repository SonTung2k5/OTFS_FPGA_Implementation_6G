// End-to-end TX test of otfs_core (P0): seed -> 144 iq16 samples, checked against a reference
// computed here with real numbers (bit-exact check comes with model/fixed.py). Run:
//   iverilog -g2001 -o /tmp/core tb/tb_otfs_core.v rtl/common/*.v rtl/tx/*.v && vvp -N /tmp/core
`timescale 1ns/1ps
module tb_otfs_core;
    localparam M = 16, N = 8, LCP = 2, MN = M * N, LDATA = N * (M + LCP);
    localparam TOL = 3;                                   // LSB of iq16

    reg         clk = 0, rst = 1, core_abort = 0, tx_start = 0;
    reg  [31:0] tx_seed = 0;
    reg  [7:0]  txr_addr = 0;
    wire        tx_busy, tx_done;
    wire [15:0] tx_len;
    wire [31:0] txr_rdata, tx_cycles, clip_tx;

    otfs_core #(.M(M), .N(N), .LCP(LCP)) dut (.clk(clk), .rst(rst), .core_abort(core_abort),
        .tx_start(tx_start), .tx_seed(tx_seed), .tx_train(1'b0), .tx_busy(tx_busy),
        .tx_done(tx_done), .tx_len(tx_len), .txr_addr(txr_addr), .txr_rdata(txr_rdata),
        .tx_cycles(tx_cycles), .clip_tx(clip_tx));

    always #10 clk = ~clk;

    integer busy_count = 0, total, t;
    always @(posedge clk) if (tx_busy) busy_count = busy_count + 1;

    reg [1:0] pair [0:MN-1];

    task fail(input [8*48-1:0] why);
        begin $display("FAIL: %0s (seed %h, index %0d)", why, tx_seed, t); $stop; end
    endtask

    task make_bits(input [31:0] seed);
        reg [31:0] s;
        integer i, b;
        begin
            s = seed;
            for (i = 0; i < MN; i = i + 1)
                for (b = 0; b < 2; b = b + 1) begin
                    pair[i][b] = s[0];
                    s = (s >> 1) ^ (s[0] ? 32'h80200003 : 32'h0);
                end
        end
    endtask

    task check_samples;
        integer n, j, m, k, got_r, got_i;
        real    er, ei, a, xr, xi;
        begin
            for (t = 0; t < LDATA; t = t + 1) begin
                n = t / (M + LCP);
                j = t % (M + LCP);
                if (j < LCP) m = M - LCP + j;
                else         m = j - LCP;
                er = 0;
                ei = 0;
                for (k = 0; k < N; k = k + 1) begin       // unitary IDFT of row m, sample n
                    xr = pair[m*N+k][0] ? -8192.0 : 8192.0;
                    xi = pair[m*N+k][1] ? -8192.0 : 8192.0;
                    a  = 2.0 * 3.14159265358979323846 * n * k / N;
                    er = er + xr * $cos(a) - xi * $sin(a);
                    ei = ei + xr * $sin(a) + xi * $cos(a);
                end
                er = er / $sqrt(1.0 * N);
                ei = ei / $sqrt(1.0 * N);
                @(negedge clk); txr_addr = t;
                @(posedge clk); #1;
                got_r = $signed(txr_rdata[15:0]);
                got_i = $signed(txr_rdata[31:16]);
                if (^txr_rdata === 1'bx) fail("sample is undefined");
                if (got_r - er > TOL || er - got_r > TOL || got_i - ei > TOL || ei - got_i > TOL) begin
                    $display("got (%0d,%0d) want (%0.1f,%0.1f)", got_r, got_i, er, ei);
                    fail("wrong TX sample");
                end
            end
        end
    endtask

    task pulse_start(input [31:0] seed);
        begin
            @(negedge clk); tx_seed = seed; tx_start = 1; busy_count = 0;
            @(negedge clk); tx_start = 0;
        end
    endtask

    task frame(input [31:0] seed);
        begin
            make_bits(seed);
            pulse_start(seed);
            wait (tx_done);
            @(negedge clk);
            if (!tx_busy) fail("busy low during done");
            @(negedge clk);
            if (tx_busy || tx_done)          fail("busy/done not cleared");
            if (tx_len !== LDATA)            fail("tx_len");
            if (clip_tx !== 0)               fail("clipping");
            if (tx_cycles !== busy_count)    fail("tx_cycles");
            for (t = 0; t < MN; t = t + 1)
                if (dut.ref_bit_ram.mem[t] !== pair[t]) fail("ref_bit_ram");
            check_samples;
        end
    endtask

    task abort_after(input integer cycles);
        begin
            pulse_start(32'hCAFEF00D);
            repeat (cycles) @(negedge clk);
            if (!tx_busy) fail("abort test: frame already over");
            core_abort = 1;
            @(negedge clk); core_abort = 0;
            repeat (3) @(negedge clk);
            if (tx_busy || tx_done) fail("abort did not stop the core");
        end
    endtask

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        frame(32'h12345678);
        total = tx_cycles;
        frame(32'h00000001);
        abort_after(50);                       // while filling the grid
        frame(32'h12345678);
        abort_after(total / 2);                // during the IFFT
        frame(32'hDEADBEEF);
        abort_after(total - 60);               // while writing tx_ram
        frame(32'h12345678);
        $display("PASS tb_otfs_core: %0d samples per frame, %0d cycles", LDATA, total);
        $finish;
    end

    initial begin #5000000; fail("timeout"); end
endmodule
