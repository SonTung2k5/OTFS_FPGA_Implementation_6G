// vec_angle against atan2 and sqrt: axes, largest and smallest vectors, random ones, reset.
// iverilog -g2001 -o /tmp/va tb/tb_vec_angle.v rtl/common/vec_angle.v && vvp -N /tmp/va
`timescale 1ns/1ps
module tb_vec_angle;
    localparam real PI = 3.14159265358979323846, K = 1.646760258121;
    reg                clk = 0, rst = 1, start = 0;
    reg  signed [36:0] x = 0, y = 0;
    wire               busy, done;
    wire        [31:0] angle;
    wire        [38:0] mag;
    integer            n, sh, cycles, runs = 0;
    real               err, worst = 0;

    always #10 clk = ~clk;
    vec_angle dut (.clk(clk), .rst(rst), .start(start), .busy(busy), .done(done), .x(x), .y(y), .angle(angle), .mag(mag));

    task fail(input [8*24-1:0] why);
        begin $display("FAIL: %0s x=%0d y=%0d angle=%h mag=%0d", why, x, y, angle, mag); $stop; end
    endtask

    task run(input signed [36:0] xi, input signed [36:0] yi);
        real rx, ry, want;
        begin
            @(negedge clk); x = xi; y = yi; start = 1;
            @(negedge clk); start = 0; x = ~xi; y = ~yi;      // inputs are taken at start only
            cycles = 1;
            while (!done) begin
                @(negedge clk); cycles = cycles + 1;
                if (cycles > 100) fail("no done");
            end
            if (cycles != 25) fail("latency");
            x = xi; y = yi; rx = xi; ry = yi;
            if (xi != 0 || yi != 0) begin
                want = $atan2(ry, rx) / (2.0 * PI) * 4294967296.0;
                err  = $itor($signed(angle)) - want;
                if (err >  2147483648.0) err = err - 4294967296.0;
                if (err < -2147483648.0) err = err + 4294967296.0;
                if (err < 0) err = -err;
                if (err > worst) worst = err;
                if (err > 200.0) fail("angle");               // 2^-23 rad = 81, plus rounding
            end
            want = K * $sqrt(rx * rx + ry * ry);
            err  = 1.0 * mag - want;
            if (err > 2.0 + want * 1.0e-9 || err < -2.0 - want * 1.0e-9) fail("length");
            @(negedge clk);
            if (busy || done) fail("still busy");
            runs = runs + 1;
        end
    endtask

    initial begin
        repeat (2) @(negedge clk); rst = 0;
        run(0, 0);
        run(240, 0);     run(0, 240);     run(-240, 0);     run(0, -240);
        run(-240, 1);    run(-240, -1);   run(240, 1);      run(240, -1);
        run(37'sd34359738368,  37'sd34359738368);             // 2^35 each way
        run(-37'sd34359738368, 37'sd34359738368);
        run(-37'sd34359738368, -37'sd34359738368);
        run(-37'sd34359738368, 37'sd1);
        for (n = 0; n < 3000; n = n + 1) begin
            sh = 1 + $unsigned($random) % 26;
            x = {$random, $random}; y = {$random, $random};
            run(x >>> sh, y >>> sh);
        end
        @(negedge clk); x = 5000; y = 700; start = 1;         // reset in the middle
        @(negedge clk); start = 0;
        repeat (10) @(negedge clk); rst = 1;
        @(negedge clk); rst = 0;
        @(negedge clk); if (busy || done) fail("reset");
        run(-300, 900);
        $display("PASS tb_vec_angle (%0d vectors, worst angle error %0.0f of 2^32)", runs, worst);
        $finish;
    end
endmodule
