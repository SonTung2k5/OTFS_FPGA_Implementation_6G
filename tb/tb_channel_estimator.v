// channel_estimator: known paths come back as taps; choice of the 4 strongest; each failure and its limit; reset.
// iverilog -g2001 -s tb_channel_estimator -o /tmp/ce tb/tb_channel_estimator.v rtl/rx/*.v rtl/common/*.v && vvp -N /tmp/ce
`timescale 1ns/1ps
module tb_channel_estimator;
    localparam LCP = 16;
    localparam real PI = 3.14159265358979323846;

    reg         clk = 0, rst = 1, start = 0;
    reg  [4:0]  offset = 0;
    wire        busy, done, tap_we, truncated, fail;
    wire [11:0] r_raddr;
    wire [1:0]  tap_waddr;
    wire [79:0] tap_wdata;
    wire [2:0]  tap_count;
    reg  [31:0] r_rdata, ram [0:4095];
    reg  [79:0] taps [0:3];
    integer     writes = 0, cycles, longest = 0, n, r, k;

    always #10 clk = ~clk;
    always @(posedge clk) begin
        r_rdata <= ram[r_raddr];
        if (tap_we) begin taps[tap_waddr] <= tap_wdata; writes = writes + 1; end
    end

    channel_estimator #(.LCP(LCP)) dut (.clk(clk), .rst(rst), .start(start), .busy(busy), .done(done),
        .offset(offset), .r_raddr(r_raddr), .r_rdata(r_rdata), .tap_we(tap_we), .tap_waddr(tap_waddr),
        .tap_wdata(tap_wdata), .tap_count(tap_count), .truncated(truncated), .fail(fail));

    // the paths put into rx_ram: delay, phase step per sample (2^32 = one turn), gain F14
    integer           pd [0:7], pi [0:7], pq [0:7];
    reg signed [31:0] pw [0:7];

    task err(input [8*40-1:0] why);
        begin
            $display("FAIL: %0s (round %0d: count %0d trunc %b fail %b, tap %h)", why, r, tap_count, truncated, fail, taps[k]);
            $stop;
        end
    endtask

    task clear(input integer noise);                 // same size at every sample, so W = 512 * noise^2
        integer a;
        for (a = 0; a < 4096; a = a + 1) ram[a] = (a % 256 >= 64 && a % 256 < 96) ? noise : 0;
    endtask

    task path(input integer i, input integer dd, input signed [31:0] w, input integer gi, input integer gq);
        integer p, t;
        real    ph, yi, yq;
        reg signed [15:0] oi, oq;
        begin
            pd[i] = dd; pw[i] = w; pi[i] = gi; pq[i] = gq;
            for (p = 0; p < 16; p = p + 1) begin
                t  = 256 * p + dd;
                ph = 2.0 * PI * w * t / 4294967296.0;
                yi = (gi * $cos(ph) - gq * $sin(ph)) / 2.0;          // pulses are 0.5
                yq = (gi * $sin(ph) + gq * $cos(ph)) / 2.0;
                oi = $rtoi($floor(yi + 0.5)); oq = $rtoi($floor(yq + 0.5));
                ram[offset + t] = {oq, oi};
            end
        end
    endtask

    task run;
        begin
            writes = 0;
            @(negedge clk); start = 1;
            @(negedge clk); start = 0;
            cycles = 0;
            while (!done) begin
                @(negedge clk); cycles = cycles + 1;
                if (cycles > 5000) err("no done");
            end
            if (cycles > longest) longest = cycles;
            @(negedge clk);
            if (busy || done) err("still busy");
        end
    endtask

    task want_tap(input integer slot, input integer i);
        integer e;
        begin
            k = slot;
            if (taps[slot][15:0] !== pd[i]) err("delay");
            e = $signed(taps[slot][47:16]) - pw[i];
            if (e > 2000 || e < -2000) err("Doppler");               // about 1 Hz at 2 MHz
            e = $signed(taps[slot][63:48]) - pi[i];
            if (e > 40 || e < -40) err("gain I");
            e = $signed(taps[slot][79:64]) - pq[i];
            if (e > 40 || e < -40) err("gain Q");
        end
    endtask

    task want_fail(input trunc);
        if (!fail || tap_count !== 0 || truncated !== trunc) err("should fail");
    endtask

    task want_ok(input integer count, input trunc);
        if (fail || tap_count !== count || writes !== count || truncated !== trunc) err("status");
    endtask

    // all 16 pulses of delay 0 from a +1/-1 pattern: bit p = 1 means negative
    task pattern(input [15:0] neg, input integer a);
        integer p;
        for (p = 0; p < 16; p = p + 1) ram[offset + 256*p] = neg[p] ? {16'd0, -a[15:0]} : {16'd0, a[15:0]};
    endtask

    initial begin
        r = 0; k = 0;
        repeat (2) @(negedge clk); rst = 0;

        clear(0); run; want_fail(0);                                  // silence

        for (r = 1; r <= 200; r = r + 1) begin                        // 1 to 4 random paths, any offset
            offset = $unsigned($random) % 17;
            clear(0);
            n = 1 + r % 4;
            for (k = 0; k < n; k = k + 1)
                path(k, k * 4 + $unsigned($random) % 4 + (k == 3 && r[4]), $signed($random) % 8000000,
                     2000 + $unsigned($random) % 12000, $signed($random) % 14000);
            run; want_ok(n, 0);
            for (k = 0; k < n; k = k + 1) want_tap(k, k);
        end

        offset = 16; clear(0); path(0, LCP, -32'sd8000000, -12000, 9000);   // last delay, last offset
        run; want_ok(1, 0); want_tap(0, 0);
        clear(0); path(0, LCP + 1, 0, 16000, 0); run; want_fail(0);          // past the CP

        offset = 3; clear(0);                                         // 7 paths: the 4 strongest, by delay
        path(0, 0, 100000, 16000, 0); path(1, 1, 200000, 3000, 0);  path(2, 2, 300000, 0, 9000);
        path(3, 3, 0, 6000, 0);       path(4, 4, -100000, 12000, 0); path(5, 5, 0, 2000, 0);
        path(6, 6, 400000, 0, -8000);
        run; want_ok(4, 1); want_tap(0, 0); want_tap(1, 2); want_tap(2, 4); want_tap(3, 6);
        clear(0);                                                     // equal strength: the first 4 stay
        for (k = 0; k < 6; k = k + 1) path(k, k, 0, 8000, 0);
        run; want_ok(4, 1); for (n = 0; n < 4; n = n + 1) want_tap(n, n);
        clear(0);                                                     // two equally weak: the later one goes
        path(0, 0, 0, 4000, 0); path(1, 1, 0, 9000, 0); path(2, 2, 0, 4000, 0); path(3, 3, 0, 9000, 0);
        path(4, 4, 0, 9000, 0);
        run; want_ok(4, 1); want_tap(0, 0); want_tap(1, 1); want_tap(2, 3); want_tap(3, 4);

        for (r = 250; r < 252; r = r + 1) begin                       // the same inside each half of the list
            clear(0);
            for (k = 0; k < 5; k = k + 1) path(k, k, 0, (r == 250 ? k < 2 : k == 2 || k == 3) ? 4000 : 9000, 0);
            run; want_ok(4, 1);
            for (n = 0; n < 4; n = n + 1) want_tap(n, n + (n >= (r == 250 ? 1 : 3)));
        end

        clear(0); path(0, 0, 0, 9000, 0);                             // E = 256 next to a good path is ignored
        for (n = 0; n < 16; n = n + 1) ram[offset + 256*n + 2] = 32'd4;
        run; want_ok(1, 0);
        clear(1); pattern(0, 4);                                      // 3*W = 2304, still below the floor of 4096
        for (n = 0; n < 4096; n = n + 1) if (n % 256 >= 80 && n % 256 < 96) ram[n] = 32'h00010001;
        run; want_fail(0);

        for (n = 0; n < 3; n = n + 1) begin                           // gain = sum/8, half to even
            clear(0); pattern(0, 100);
            ram[offset] = n == 0 ? 107 : n == 1 ? 104 : 112;          // 200.875, 200.5, 201.5
            run; want_ok(1, 0);
            if (taps[0][47:0] !== 0 || taps[0][79:48] !== (n == 0 ? 201 : n == 1 ? 200 : 202)) err("gain rounding");
        end

        // floor: E must be above 256, then |c| = 15 * 17 = 255 is above 240
        clear(0); pattern(0, 4); run; want_fail(0);
        clear(0); for (n = 0; n < 16; n = n + 1) ram[offset + 256*n] = {16'd1, 16'd4};
        run; want_ok(1, 0);

        // noise 100: W = 5120000, so E > 960000, and |c| must reach 15 * 60000 = 900000
        clear(100); pattern(0, 244); run; want_fail(0);               // E = 952576
        clear(100); pattern(0, 245); run; want_ok(1, 0);              // E = 960400
        // one sign change leaves |c| = 13 * a^2, and the limit is 15 * 60000 = 900000
        clear(100); pattern(16'hFF00, 263); run; want_fail(0);        // 899197
        clear(100); pattern(16'hFF00, 264); run; want_ok(1, 0);       // 906048
        clear(100); pattern(16'h6666, 2000); run; want_fail(0);       // signs cancel: |c| = a^2
        clear(0); pattern(16'hAAAA, 8000); run; want_fail(0);         // half a turn per pulse
        clear(0); pattern(16'hFFFF, 8000); run; want_ok(1, 0);        // negative gain is not half a turn
        clear(0); pattern(0, 16383); run; want_ok(1, 0);              // largest gain that fits iq16
        if (taps[0][63:48] !== 16'd32766) err("largest gain");
        clear(0); pattern(0, 16384); run; want_fail(0);
        clear(0); pattern(16'hFFFF, 16384); run; want_ok(1, 0);
        clear(0); for (n = 0; n < 16; n = n + 1) ram[offset + 256*n] = {16'd16384, 16'd0};
        run; want_fail(0);
        clear(0);                                                     // full scale everywhere: no overflow, no path
        for (n = 0; n < 4096; n = n + 1) ram[n] = 32'h80008000;
        run; want_fail(0);
        clear(0); for (k = 0; k < 5; k = k + 1) path(k, k, 0, 8000, 0);
        for (n = 0; n < 16; n = n + 1) ram[offset + 256*n] = 32'h80008000;    // 5 paths, the first too strong
        run; want_fail(1);

        for (r = 300; r < 300 + 1100; r = r + (r > 800 && r < 860 ? 1 : 37)) begin               // reset anywhere, start at once
            clear(0); path(0, 1, 500000, 7000, -7000); path(1, 3, -700000, -5000, 100);
            @(negedge clk); start = 1;
            @(negedge clk); start = 0;
            repeat (r - 300) @(negedge clk);
            rst = 1;
            @(negedge clk); rst = 0; start = 1; writes = 0;
            if (busy || done) err("reset");
            @(negedge clk); start = 0;
            while (!done) @(negedge clk);
            @(negedge clk); want_ok(2, 0); want_tap(0, 0); want_tap(1, 1);
        end
        clear(100); pattern(0, 244);                                  // just below the noise limit: a sum cut short
        for (r = 505; r < 600; r = r + 1) begin                       // by leftovers of the old run would pass it
            @(negedge clk); start = 1;
            @(negedge clk); start = 0;
            repeat (r) @(negedge clk);
            rst = 1;
            @(negedge clk); rst = 0; start = 1;
            @(negedge clk); start = 0;
            while (!done) @(negedge clk);
            @(negedge clk); want_fail(0);
        end
        $display("PASS tb_channel_estimator LCP=%0d (at most %0d cycles)", LCP, longest);
        $finish;
    end
endmodule
