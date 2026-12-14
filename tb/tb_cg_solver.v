// Self-checking testbench for cg_solver. Run:
//   iverilog -g2001 -o /tmp/cg tb/tb_cg_solver.v rtl/common/*.v rtl/rx/*.v rtl/tx/otfs_tx.v && vvp -N /tmp/cg
// P2: add -Ptb_cg_solver.M=128 -Ptb_cg_solver.N=32 -Ptb_cg_solver.LCP=16
// Every run is compared bit for bit with the same algorithm written here as plain loops. On top of that, the
// known signal that was sent through the channel must come back.
`timescale 1ns/1ps
module tb_cg_solver;
    parameter M = 16, N = 8, LCP = 2;
    localparam MN = M*N, GW = $clog2(MN);
    localparam real PI = 3.14159265358979323846;
    localparam G = 0, R = 1, P = 2, Q = 3, T = 4, U0 = 5;       // vectors of the reference

    reg           clk = 0, rst = 1, start = 0, tb_we = 0, tap_we = 0;
    reg  [15:0]   data_start = 0;
    reg  [31:0]   lambda = 1;
    reg  [7:0]    max_iters = 16;
    reg  [2:0]    tap_count = 1;
    reg  [GW-1:0] tb_addr = 0;
    reg  [47:0]   tb_wdata = 0;
    reg  [1:0]    tap_waddr = 0;
    reg  [79:0]   tap_wdata = 0;
    wire          busy, done, g_we, fail_o;
    wire [1:0]    tap_raddr;
    wire [79:0]   tap_rdata;
    wire [GW-1:0] g_raddr, g_waddr;
    wire [47:0]   g_rdata, g_wdata;
    wire [7:0]    iters;

    cg_solver #(.M(M), .N(N), .LCP(LCP)) dut (.clk(clk), .rst(rst), .start(start), .busy(busy), .done(done),
        .data_start(data_start), .lambda(lambda), .max_iters(max_iters), .tap_count(tap_count),
        .tap_raddr(tap_raddr), .tap_rdata(tap_rdata), .g_raddr(g_raddr), .g_rdata(g_rdata), .g_we(g_we),
        .g_waddr(g_waddr), .g_wdata(g_wdata), .iters(iters), .fail(fail_o));
    frame_ram #(.DEPTH(MN), .WIDTH(48)) grid_ram (.clk(clk), .a_we(busy ? g_we : tb_we),
        .a_addr(busy ? g_waddr : tb_addr), .a_wdata(busy ? g_wdata : tb_wdata), .a_rdata(),
        .b_addr(g_raddr), .b_rdata(g_rdata));
    frame_ram #(.DEPTH(4), .WIDTH(80)) tap_ram (.clk(clk), .a_we(tap_we), .a_addr(tap_waddr),
        .a_wdata(tap_wdata), .a_rdata(), .b_addr(tap_raddr), .b_rdata(tap_rdata));

    always #10 clk = ~clk;

    integer runs = 0, cycles = 0, dones = 0, i, k, a, seen;
    always @(posedge clk) begin
        if (busy) cycles = cycles + 1;
        if (done) dones = dones + 1;
    end

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (run %0d)", why, runs); $stop; end
    endtask

    // ------------------------------------------------------------ reference
    reg signed [63:0] vi [0:6*MN-1], vq [0:6*MN-1];
    integer           delay [0:3];
    reg  [31:0]       inc [0:3];
    reg signed [15:0] gi [0:3], gq [0:3];
    reg               sat, bad;
    integer           used;

    function integer near(input real x); near = $rtoi($floor(x + 0.5)); endfunction

    function integer nco_cos(input [31:0] ph);
        integer r, n, f, c0, c1, v;
        begin
            r = ph[29:14];
            if (ph[30]) r = 65536 - r;
            n  = r / 4096;
            f  = r % 4096;
            c0 = near(65536.0 * $cos(PI / 32.0 * n));
            c1 = (n == 16) ? 0 : near(65536.0 * $cos(PI / 32.0 * (n + 1)));
            v  = c0 - ((c0 - c1) * f + 2048) / 4096;
            nco_cos = (ph[31] ^ ph[30]) ? -v : v;
        end
    endfunction

    // divide by unit, round half-even, saturate to 24 bits; remembers saturation in sat
    task rnd(input signed [63:0] v, input signed [63:0] unit, output signed [63:0] q);
        reg signed [63:0] r;
        begin
            q = v / unit;
            r = v - q * unit;
            if (r < 0) begin q = q - 1; r = r + unit; end
            if (2 * r > unit || (2 * r == unit && q[0])) q = q + 1;
            if (q >  64'sd8388607) begin q =  64'sd8388607; sat = 1; end
            if (q < -64'sd8388608) begin q = -64'sd8388608; sat = 1; end
        end
    endtask

    task chan(input adj, input integer src, input integer dst);
        integer m, n, j, f;
        reg [31:0] ph;
        reg signed [63:0] c, s, wi, wq, si, sq, x, y;
        for (m = 0; m < M; m = m + 1)
            for (n = 0; n < N; n = n + 1) begin
                si = 0; sq = 0;
                for (j = 0; j < tap_count; j = j + 1) begin
                    f  = adj ? (m + delay[j]) % M : (m - delay[j] + M) % M;
                    ph = inc[j] * (data_start + n * (M + LCP) + LCP + (adj ? f : m));
                    c  = nco_cos(ph);
                    s  = nco_cos(ph - 32'h40000000);
                    rnd(gi[j] * c - gq[j] * s, 4096, wi);
                    rnd(gi[j] * s + gq[j] * c, 4096, wq);
                    if (adj) wq = -wq;
                    x  = vi[src*MN + f*N + n];
                    y  = vq[src*MN + f*N + n];
                    si = si + wi * x - wq * y;
                    sq = sq + wi * y + wq * x;
                end
                rnd(si, 262144, vi[dst*MN + m*N + n]);
                rnd(sq, 262144, vq[dst*MN + m*N + n]);
            end
    endtask

    task axpy(input integer dst, input integer x, input integer y, input signed [63:0] kk);
        integer n;
        for (n = 0; n < MN; n = n + 1) begin
            rnd(vi[x*MN+n] * 65536 + kk * vi[y*MN+n], 65536, vi[dst*MN+n]);
            rnd(vq[x*MN+n] * 65536 + kk * vq[y*MN+n], 65536, vq[dst*MN+n]);
        end
    endtask

    task dot(input integer x, input integer y, output signed [63:0] d);
        integer n;
        begin
            d = 0;
            for (n = 0; n < MN; n = n + 1) d = d + vi[x*MN+n] * vi[y*MN+n] + vq[x*MN+n] * vq[y*MN+n];
        end
    endtask

    task divide(input signed [63:0] n, input signed [63:0] d, output signed [63:0] q);
        reg signed [95:0] w;
        begin
            q = 0;
            w = n;
            w = w * 65536;
            if (d <= 0) bad = 1;
            else begin
                w = w / d;
                if (w >= 96'sd4294967296) bad = 1; else q = w;
            end
        end
    endtask

    task solve;                                     // y in vector G, result in vector G
        reg signed [63:0] rho, rho0, rnew, den, al, be;
        reg stop;
        integer n;
        begin
            sat = 0; bad = 0; used = 0;
            chan(1, G, R);
            for (n = 0; n < MN; n = n + 1) begin
                vi[P*MN+n] = vi[R*MN+n]; vq[P*MN+n] = vq[R*MN+n];
                vi[n] = 0; vq[n] = 0;
            end
            dot(R, R, rho);
            rho0 = rho;
            stop = rho == 0 || sat;
            while (!stop) begin
                chan(0, P, T); chan(1, T, Q);
                axpy(Q, Q, P, {32'd0, lambda});
                dot(P, Q, den);
                divide(rho, den, al);
                if (bad) stop = 1;
                else begin
                    axpy(G, G, P, al);
                    axpy(R, R, Q, -al);
                    dot(R, R, rnew);
                    used = used + 1;
                    if (sat || rnew <= rho0 / 1048576 || used == max_iters) stop = 1;
                    else begin
                        divide(rnew, rho, be);
                        if (bad) stop = 1; else axpy(P, R, P, be);
                        rho = rnew;
                    end
                end
            end
        end
    endtask

    // ------------------------------------------------------------ driving the block
    task load;                                      // vector G -> grid_ram, taps -> tap_ram
        integer n;
        begin
            for (n = 0; n < MN; n = n + 1) begin
                @(negedge clk); tb_we = 1; tb_addr = n; tb_wdata = {vq[n][23:0], vi[n][23:0]};
            end
            for (n = 0; n < 4; n = n + 1) begin
                @(negedge clk); tb_we = 0; tap_we = 1; tap_waddr = n;
                tap_wdata = {gq[n], gi[n], inc[n], delay[n][15:0]};
            end
            @(negedge clk); tap_we = 0;
        end
    endtask

    task go;
        begin
            cycles = 0; dones = 0;
            @(negedge clk); start = 1;
            @(negedge clk); start = 0;
            if (!busy) fail("not busy after start");
        end
    endtask

    task check(input want_fail);
        integer n;
        begin
            runs = runs + 1;
            load;
            solve;
            go;
            while (!done) @(negedge clk);
            @(negedge clk); @(negedge clk);
            if (busy || dones != 1) fail("busy/done");
            for (n = 0; n < MN; n = n + 1)
                if (grid_ram.mem[n] !== {vq[n][23:0], vi[n][23:0]}) begin
                    $display("cell %0d got %h want %h", n, grid_ram.mem[n], {vq[n][23:0], vi[n][23:0]});
                    fail("wrong solution");
                end
            if (iters !== used) fail("iters");
            if (fail_o !== (sat || bad)) fail("fail flag against the reference");
            if (fail_o !== want_fail) fail("fail flag");
        end
    endtask

    // a known signal of size about 0.5 is sent through the channel, with optional noise
    task send(input integer noise);
        integer n;
        begin
            for (n = 0; n < MN; n = n + 1) begin
                vi[U0*MN+n] = $random % 131072; vq[U0*MN+n] = $random % 131072;
            end
            chan(0, U0, G);
            if (noise > 0)
                for (n = 0; n < MN; n = n + 1) begin
                    vi[n] = vi[n] + $random % noise; vq[n] = vq[n] + $random % noise;
                end
        end
    endtask

    task came_back(input integer tol);              // tol in LSB of F18
        integer n;
        for (n = 0; n < MN; n = n + 1)
            if (vi[n] - vi[U0*MN+n] > tol || vi[U0*MN+n] - vi[n] > tol ||
                vq[n] - vq[U0*MN+n] > tol || vq[U0*MN+n] - vq[n] > tol) fail("the sent signal did not come back");
    endtask

    task set_tap(input integer n, input integer d, input [31:0] w, input integer re, input integer im);
        begin delay[n] = d; inc[n] = w; gi[n] = re; gq[n] = im; end
    endtask

    task project_taps;                              // doppler_three_tap
        begin
            tap_count = 3;
            set_tap(0, 0, 0, 13926, 0);
            set_tap(1, 1, 32'd1073742, 4915, -1638);
            set_tap(2, 2, -32'sd2147484, 2949, 1966);
        end
    endtask

    initial begin
        for (k = 0; k < 4; k = k + 1) set_tap(k, 0, 0, 0, 0);
        repeat (3) @(negedge clk);
        rst = 0;
        // ideal channel: one round is enough
        set_tap(0, 0, 0, 16384, 0);
        send(0); check(0); came_back(64);
        if (iters != 1) fail("ideal channel should need one round");
        // the project's channels, clean, with and without training offset
        tap_count = 2;
        set_tap(0, 0, 0, 13926, 0);
        set_tap(1, 1, 0, 4915, -1638);
        send(0); check(0); came_back(2600);         // 1 %: the loop stops at residual 1/1000, float misses by as much
        project_taps;
        send(0); check(0); came_back(2600);
        data_start = 4096;
        send(0); check(0); came_back(2600);
        seen = cycles;
        // iteration limit
        for (i = 1; i <= 4; i = i + 1) begin
            max_iters = i; send(8000); check(0);
            if (iters != i) fail("max_iters");
        end
        max_iters = 4;
        // nothing received: answer 0, no rounds, no flag
        for (a = 0; a < MN; a = a + 1) begin vi[a] = 0; vq[a] = 0; end
        check(0);
        if (iters != 0) fail("zero input should need no round");
        // signal so weak that p^H q is 0: division error
        lambda = 0; tap_count = 1; set_tap(0, 0, 0, 1638, 0);
        for (a = 0; a < MN; a = a + 1) begin vi[a] = 8; vq[a] = 0; end
        check(1);
        if (iters != 0) fail("failed before the first round ended");
        // channel too strong for 24 bits: saturation is reported
        lambda = 1; tap_count = 4;
        for (k = 0; k < 4; k = k + 1) set_tap(k, k % (LCP + 1), 0, 32767, 0);
        for (a = 0; a < MN; a = a + 1) begin vi[a] = 500000; vq[a] = -500000; end
        check(1);
        // only the channel step saturates, the vector passes do not
        lambda = 0; tap_count = 3;
        for (k = 0; k < 3; k = k + 1) set_tap(k, k, 0, 16000, 0);
        for (a = 0; a < MN; a = a + 1) begin vi[a] = 400000; vq[a] = -400000; end
        check(1);
        // only a vector pass saturates: huge lambda on an ideal channel
        lambda = 32'h80000000; tap_count = 1; set_tap(0, 0, 0, 16384, 0);
        for (a = 0; a < MN; a = a + 1) begin vi[a] = 26000; vq[a] = -26000; end
        check(1);
        // the flag clears again, and random channels of normal strength agree
        for (i = 0; i < (MN > 1000 ? 2 : 25); i = i + 1) begin
            tap_count = 1 + ({$random} % 4); data_start = $random & 4096; lambda = 1 + ({$random} % 8000);
            max_iters = 1 + ({$random} % 8);
            for (k = 0; k < 4; k = k + 1)
                set_tap(k, {$random} % (LCP + 1), ($random % 4000000), $random % 6000, $random % 6000);
            gi[0] = 12000;
            send(8000); check(0);
        end
        // reset in the middle, then a normal run
        project_taps; max_iters = 4; lambda = 1;
        send(0); load; go;
        repeat (12 * MN) @(negedge clk);
        if (!busy) fail("reset test: already finished");
        rst = 1; @(negedge clk); rst = 0;
        if (busy || done) fail("reset did not stop the block");
        repeat (20) begin @(negedge clk); if (g_we) fail("write after reset"); end
        send(0); check(0);
        $display("PASS tb_cg_solver M=%0d N=%0d LCP=%0d (%0d runs, 3 taps and 4 rounds take %0d cycles)",
                 M, N, LCP, runs, cycles);
        $finish;
    end

    initial begin #2000000000; fail("timeout"); end
endmodule
