// Self-checking testbench for phase_nco. Run:
//   iverilog -g2001 -o /tmp/nco tb/tb_phase_nco.v rtl/rx/phase_nco.v && vvp -N /tmp/nco
// Three checks: exact at the 64 table angles, bit-exact against the rule in the header, close to cos/sin.
`timescale 1ns/1ps
module tb_phase_nco;
    localparam LAT = 4, RANDOMS = 20000;
    localparam real PI = 3.14159265358979323846, TOL = 81.0;   // line between points: 65536*(PI/32)^2/8 = 79

    reg         clk = 0, rst = 1, s_valid = 0;
    reg  [31:0] phase_inc = 0;
    reg  [15:0] t = 0;
    wire        m_valid;
    wire signed [17:0] m_cos, m_sin;

    phase_nco dut (.clk(clk), .rst(rst), .s_valid(s_valid), .phase_inc(phase_inc), .t(t),
        .m_valid(m_valid), .m_cos(m_cos), .m_sin(m_sin));

    always #10 clk = ~clk;

    // the phases sent, in order; "knot" marks an angle that must be exact
    reg [31:0] ph_q [0:65535];
    reg        knot_q [0:65535];
    reg [LAT-1:0] vpipe = 0;
    integer    sent = 0, got = 0, i, worst = 0;
    reg [31:0] rnd;

    task fail(input [8*40-1:0] why);
        begin
            $display("FAIL: %0s (word %0d, phase %h, got %0d,%0d)", why, got, ph_q[got], m_cos, m_sin);
            $stop;
        end
    endtask

    function integer near(input real x); near = $rtoi($floor(x + 0.5)); endfunction
    function real angle(input [31:0] ph); angle = 2.0 * PI * ph / 4294967296.0; endfunction

    // the header rule, with the table taken from $cos
    function integer rule(input [31:0] ph);
        integer r, k, f, a, b, v;
        begin
            r = ph[29:14];
            if (ph[30]) r = 65536 - r;
            k = r / 4096;
            f = r % 4096;
            a = near(65536.0 * $cos(PI / 32.0 * k));
            b = (k == 16) ? 0 : near(65536.0 * $cos(PI / 32.0 * (k + 1)));
            v = a - ((a - b) * f + 2048) / 4096;
            rule = (ph[31] ^ ph[30]) ? -v : v;
        end
    endfunction

    task close(input integer v, input real want);
        begin
            if (v - want > TOL || want - v > TOL) fail("too far from cos/sin");
            if (v - want > worst) worst = $rtoi(v - want + 1.0);
            if (want - v > worst) worst = $rtoi(want - v + 1.0);
        end
    endtask

    always @(posedge clk) begin
        vpipe = rst ? 0 : {vpipe[LAT-2:0], s_valid};
        #1;
        if (m_valid !== vpipe[LAT-1]) begin if (!rst) fail("m_valid timing"); end
        else if (m_valid) begin
            if (m_cos !== rule(ph_q[got]) || m_sin !== rule(ph_q[got] - 32'h40000000)) fail("rule");
            close(m_cos, 65536.0 * $cos(angle(ph_q[got])));
            close(m_sin, 65536.0 * $sin(angle(ph_q[got])));
            if (knot_q[got] && (m_cos !== near(65536.0 * $cos(angle(ph_q[got]))) ||
                                m_sin !== near(65536.0 * $sin(angle(ph_q[got]))))) fail("table angle not exact");
            got = got + 1;
        end
    end

    // ph is the phase we expect for inc * n, worked out by the caller
    task send(input [31:0] inc, input [15:0] n, input [31:0] ph, input knot);
        begin
            @(negedge clk); s_valid = 1; phase_inc = inc; t = n;
            ph_q[sent] = ph; knot_q[sent] = knot; sent = sent + 1;
        end
    endtask

    task pause; begin @(negedge clk); s_valid = 0; phase_inc = $random; t = $random; end endtask

    // one tap over a P2 burst: the expected phase is built by repeated addition, like a real NCO
    task burst(input [31:0] inc);
        reg [31:0] acc;
        integer n;
        begin
            acc = 0;
            for (n = 0; n < 8704; n = n + 1) begin       // 4096 training + 4608 data
                if (n >= 8704 - 1500) send(inc, n, acc, inc == 0);
                acc = acc + inc;
            end
        end
    endtask

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        for (i = 0; i < 64; i = i + 1) send(i << 26, 1, i << 26, 1);           // all 64 table angles
        burst(0);                                                             // no Doppler: always 1 + 0j
        burst(32'd1073742);                                                   // +500 Hz at 2 MS/s
        burst(-32'sd2147484);                                                 // -1000 Hz
        send(32'hFFFFFFFF, 16'hFFFF, 32'hFFFF0001, 0);                        // largest t, smallest step back
        for (i = 0; i < RANDOMS; i = i + 1) begin
            while (($random & 3) == 0) pause;
            rnd = $random;
            if (i[0]) send(rnd, 1, rnd, 0);
            else      send(rnd, 3, rnd + rnd + rnd, 0);
        end
        repeat (LAT + 1) pause;
        if (got != sent) fail("number of outputs");
        send(0, 0, 0, 0); sent = sent - 1;                                    // reset drops what is inside
        @(negedge clk); s_valid = 0; rst = 1;
        @(negedge clk); rst = 0;
        repeat (LAT + 2) @(negedge clk);
        if (got != sent) fail("output after reset");
        $display("PASS tb_phase_nco (%0d phases, worst error %0d of 65536)", got, worst);
        $finish;
    end

    initial begin #5000000; fail("timeout"); end
endmodule
