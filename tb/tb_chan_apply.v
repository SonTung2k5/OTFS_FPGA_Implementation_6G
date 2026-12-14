// Self-checking testbench for chan_apply, forward and adjoint. Run:
//   iverilog -g2001 -o /tmp/ch tb/tb_chan_apply.v rtl/rx/chan_apply.v rtl/rx/phase_nco.v \
//       rtl/common/complex_mac.v rtl/common/frame_ram.v && vvp -N /tmp/ch
// P2: add -Ptb_chan_apply.M=128 -Ptb_chan_apply.N=32 -Ptb_chan_apply.LCP=16
// The reference works on the whole burst: it adds the prefix, delays every path, and drops the prefix.
// The adjoint reference does those steps backwards. Both are compared bit for bit.
`timescale 1ns/1ps
module tb_chan_apply;
    parameter M = 16, N = 8, LCP = 2;
    localparam MN = M*N, GW = $clog2(MN), COL = M+LCP, LDATA = N*COL;
    localparam real PI = 3.14159265358979323846;

    reg           clk = 0, rst = 1, start = 0, adj = 0, x_we = 0, tap_we = 0;
    reg  [15:0]   data_start = 0;
    reg  [2:0]    tap_count = 1;
    reg  [GW-1:0] x_waddr = 0;
    reg  [47:0]   x_wdata = 0;
    reg  [1:0]    tap_waddr = 0;
    reg  [79:0]   tap_wdata = 0;
    wire          busy, done, y_we, sat_pulse;
    wire [1:0]    tap_raddr;
    wire [79:0]   tap_rdata;
    wire [GW-1:0] x_raddr, y_waddr;
    wire [47:0]   x_rdata, y_wdata;

    chan_apply #(.M(M), .N(N), .LCP(LCP)) dut (.clk(clk), .rst(rst), .start(start), .busy(busy),
        .done(done), .adj(adj), .data_start(data_start), .tap_count(tap_count), .tap_raddr(tap_raddr),
        .tap_rdata(tap_rdata), .x_raddr(x_raddr), .x_rdata(x_rdata), .y_we(y_we), .y_waddr(y_waddr),
        .y_wdata(y_wdata), .sat_pulse(sat_pulse));
    frame_ram #(.DEPTH(MN), .WIDTH(48)) x_ram (.clk(clk), .a_we(x_we), .a_addr(x_waddr),
        .a_wdata(x_wdata), .a_rdata(), .b_addr(x_raddr), .b_rdata(x_rdata));
    frame_ram #(.DEPTH(4), .WIDTH(80)) tap_ram (.clk(clk), .a_we(tap_we), .a_addr(tap_waddr),
        .a_wdata(tap_wdata), .a_rdata(), .b_addr(tap_raddr), .b_rdata(tap_rdata));

    always #10 clk = ~clk;

    reg  [47:0] y [0:MN-1];                         // what the block wrote
    integer     writes, sats, dones, cycles = 0, run = 0;
    always @(posedge clk) begin
        if (y_we) begin y[y_waddr] = y_wdata; writes = writes + 1; end
        if (sat_pulse) sats = sats + 1;
        if (done) dones = dones + 1;
        if (busy) cycles = cycles + 1;
    end

    reg signed [23:0] xi [0:MN-1], xq [0:MN-1];
    reg signed [63:0] bi [0:LDATA-1], bq [0:LDATA-1], oi [0:LDATA-1], oq [0:LDATA-1];
    integer           delay [0:3];
    reg  [31:0]       inc [0:3];
    reg signed [15:0] gi [0:3], gq [0:3];

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (run %0d, adj %0d)", why, run, adj); $stop; end
    endtask

    function integer near(input real x); near = $rtoi($floor(x + 0.5)); endfunction

    function integer nco_cos(input [31:0] ph);      // rule of phase_nco
        integer r, k, f, a, b, v;
        begin
            r = ph[29:14];
            if (ph[30]) r = 65536 - r;
            k = r / 4096;
            f = r % 4096;
            a = near(65536.0 * $cos(PI / 32.0 * k));
            b = (k == 16) ? 0 : near(65536.0 * $cos(PI / 32.0 * (k + 1)));
            v = a - ((a - b) * f + 2048) / 4096;
            nco_cos = (ph[31] ^ ph[30]) ? -v : v;
        end
    endfunction

    // round half-even by division, then saturate
    function signed [63:0] rnd(input signed [63:0] v, input signed [63:0] unit);
        reg signed [63:0] q, r;
        begin
            q = v / unit;
            r = v - q * unit;
            if (r < 0) begin q = q - 1; r = r + unit; end
            if (2 * r > unit || (2 * r == unit && q[0])) q = q + 1;
            if (q >  64'sd8388607) q =  64'sd8388607;
            if (q < -64'sd8388608) q = -64'sd8388608;
            rnd = q;
        end
    endfunction

    task reference;
        integer s, k, m, n, j, from, to;
        reg [31:0] ph;
        reg signed [63:0] c, sn, wi, wq;
        begin
            for (s = 0; s < LDATA; s = s + 1) begin
                n = s / COL; j = s % COL;
                m = (j < LCP) ? M - LCP + j : j - LCP;
                // forward: full burst with prefix. adjoint: zeros where the prefix was.
                bi[s] = (adj && j < LCP) ? 0 : xi[m*N+n];
                bq[s] = (adj && j < LCP) ? 0 : xq[m*N+n];
                oi[s] = 0; oq[s] = 0;
            end
            for (k = 0; k < tap_count; k = k + 1)
                for (s = delay[k]; s < LDATA; s = s + 1) begin
                    ph = inc[k] * (data_start + s);
                    c  = nco_cos(ph);
                    sn = nco_cos(ph - 32'h40000000);
                    wi = rnd(gi[k] * c - gq[k] * sn, 4096);
                    wq = rnd(gi[k] * sn + gq[k] * c, 4096);
                    if (adj) wq = -wq;
                    from = adj ? s : s - delay[k];
                    to   = adj ? s - delay[k] : s;
                    oi[to] = oi[to] + wi * bi[from] - wq * bq[from];
                    oq[to] = oq[to] + wi * bq[from] + wq * bi[from];
                end
            if (adj)                                // the prefix is folded back onto the samples it copied
                for (n = 0; n < N; n = n + 1)
                    for (j = 0; j < LCP; j = j + 1) begin
                        oi[n*COL+M+j] = oi[n*COL+M+j] + oi[n*COL+j];
                        oq[n*COL+M+j] = oq[n*COL+M+j] + oq[n*COL+j];
                    end
        end
    endtask

    task load;
        integer a;
        begin
            for (a = 0; a < MN; a = a + 1) begin
                @(negedge clk); x_we = 1; x_waddr = a; x_wdata = {xq[a], xi[a]};
            end
            for (a = 0; a < 4; a = a + 1) begin
                @(negedge clk); x_we = 0; tap_we = 1; tap_waddr = a;
                tap_wdata = {gq[a], gi[a], inc[a], delay[a][15:0]};
            end
            @(negedge clk); tap_we = 0;
        end
    endtask

    task go;
        begin
            writes = 0; sats = 0; dones = 0; cycles = 0;
            @(negedge clk); start = 1;
            @(negedge clk); start = 0;
            if (!busy) fail("not busy after start");
        end
    endtask

    task check(input want_sat);
        integer m, n, s, a;
        reg signed [63:0] ei, eq;
        begin
            run = run + 1;
            load;
            reference;
            go;
            while (!done) @(negedge clk);
            @(negedge clk); @(negedge clk);
            if (busy || dones != 1) fail("busy/done");
            if (writes != MN) fail("number of writes");
            if ((sats != 0) !== want_sat) fail("sat_pulse");
            for (a = 0; a < MN; a = a + 1) begin
                m = a / N; n = a % N; s = n * COL + LCP + m;
                ei = rnd(oi[s], 262144); eq = rnd(oq[s], 262144);
                if (y[a] !== {eq[23:0], ei[23:0]}) begin
                    $display("cell m=%0d n=%0d got %h want %h", m, n, y[a], {eq[23:0], ei[23:0]});
                    fail("wrong value");
                end
            end
        end
    endtask

    task random_x(input integer shift);             // full 24 bits divided by 2^shift
        integer a;
        for (a = 0; a < MN; a = a + 1) begin
            xi[a] = $random; xi[a] = xi[a] >>> shift;
            xq[a] = $random; xq[a] = xq[a] >>> shift;
        end
    endtask

    task set_tap(input integer k, input integer d, input [31:0] w, input integer re, input integer im);
        begin delay[k] = d; inc[k] = w; gi[k] = re; gq[k] = im; end
    endtask

    integer i, k, a;
    initial begin
        for (k = 0; k < 4; k = k + 1) set_tap(k, 0, 0, 0, 0);
        repeat (3) @(negedge clk);
        rst = 0;
        // one path, gain 1, no delay, no Doppler: output = input
        set_tap(0, 0, 0, 16384, 0);
        random_x(4);
        for (i = 0; i < 2; i = i + 1) begin
            adj = i; check(0);
            for (a = 0; a < MN; a = a + 1) if (y[a] !== {xq[a], xi[a]}) fail("identity channel");
        end
        // the project's channel: 0 / +500 / -1000 Hz at delays 0, 1, 2
        set_tap(0, 0, 0, 13926, 0);
        set_tap(1, 1, 32'd1073742, 4915, -1638);
        set_tap(2, 2, -32'sd2147484, 2949, 1966);
        for (k = 1; k <= 3; k = k + 1)
            for (i = 0; i < 4; i = i + 1) begin
                tap_count = k; adj = i[0]; data_start = i[1] ? 4096 : 0;
                random_x(5); check(0);
            end
        // anything allowed: 1..4 paths, any order of delays up to LCP, any Doppler
        for (i = 0; i < (MN > 1000 ? 8 : 60); i = i + 1) begin
            tap_count = 1 + ({$random} % 4); adj = i[0]; data_start = i[1] ? 4096 : 0;
            for (k = 0; k < 4; k = k + 1)
                set_tap(k, {$random} % (LCP + 1), $random, $random >>> 16, $random >>> 16);
            random_x(4); check(0);
        end
        // overflow must saturate and be reported
        tap_count = 4; data_start = 0;
        for (k = 0; k < 4; k = k + 1) set_tap(k, 0, 0, 32767, 0);
        for (i = 0; i < 2; i = i + 1) begin adj = i; random_x(0); check(1); end
        // reset in the middle, then a normal run
        go;
        repeat (MN) @(negedge clk);
        rst = 1; @(negedge clk); rst = 0; writes = 0;
        repeat (20) @(negedge clk);
        if (busy || writes != 0) fail("reset did not stop the block");
        random_x(5); tap_count = 3; check(0);
        $display("PASS tb_chan_apply M=%0d N=%0d LCP=%0d (%0d runs, 3 taps take %0d cycles)",
                 M, N, LCP, run, cycles);
        $finish;
    end

    initial begin #200000000; fail("timeout"); end
endmodule
