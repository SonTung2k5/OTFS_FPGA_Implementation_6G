// Self-check of fft_row_core against a real-number unitary DFT, with random stalls on both sides.
//   iverilog -g2001 -Ptb_fft_row_core.N=8 -o /tmp/fft tb/tb_fft_row_core.v rtl/common/fft_row_core.v && vvp -N /tmp/fft
// Also run with N=32. Questa: vsim -gN=32.
`timescale 1ns/1ps
module tb_fft_row_core;
    parameter N = 8;
    localparam ROWS = 40;
    localparam TOL = 32;                       // LSB of iq24

    reg clk = 0;
    always #10 clk = ~clk;

    reg         rst = 1, inverse = 0, s_valid = 0, s_sof = 0, s_eof = 0, m_ready = 0;
    reg  [47:0] s_data = 0;
    wire        s_ready, m_valid, m_sof, m_eof, sat_pulse;
    wire [47:0] m_data;

    fft_row_core #(.N(N)) dut (
        .clk(clk), .rst(rst), .inverse(inverse),
        .s_valid(s_valid), .s_ready(s_ready), .s_data(s_data), .s_sof(s_sof), .s_eof(s_eof),
        .m_valid(m_valid), .m_ready(m_ready), .m_data(m_data), .m_sof(m_sof), .m_eof(m_eof),
        .sat_pulse(sat_pulse));

    integer xr [0:N-1];
    integer xi [0:N-1];
    integer row, n, i, sats, cycles;
    reg     inv;

    task fail(input [8*32-1:0] why);
        begin
            $display("FAIL N=%0d row=%0d n=%0d: %0s", N, row, n, why);
            $stop;
        end
    endtask

    always @(posedge clk) if (sat_pulse) sats = sats + 1;

    // A stalled output word must not change.
    reg        stalled = 0;
    reg [50:0] held;
    always @(posedge clk) begin
        if (stalled && held !== {m_valid, m_sof, m_eof, m_data}) fail("output changed while stalled");
        stalled <= m_valid && !m_ready && !rst;
        held    <= {m_valid, m_sof, m_eof, m_data};
    end

    // Inputs change on negedge; a word moves on the posedge where valid && ready.
    task send_row;
        integer j;
        begin
            j = 0;
            while (j < N) begin
                @(negedge clk);
                s_valid = ($random % 3) != 0;
                s_data  = {xi[j][23:0], xr[j][23:0]};
                s_sof   = (j == 0);
                s_eof   = (j == N - 1);
                inverse = (j == 0) ? inv : ~inv;   // only the sof word may count
                if (s_valid && s_ready) j = j + 1;
            end
            @(negedge clk);
            s_valid = 0;
        end
    endtask

    task check_row(input exact_sat);
        integer j, k, got_r, got_i;
        real    er, ei, a;
        begin
            j = 0;
            cycles = 0;
            while (j < N) begin
                @(negedge clk);
                cycles = cycles + 1;
                if (cycles > 5000) fail("timeout");
                m_ready = ($random % 3) != 0;
                if (m_valid && m_ready) begin
                    n = j;
                    if (m_sof !== (j == 0) || m_eof !== (j == N - 1)) fail("sof/eof");
                    got_r = $signed(m_data[23:0]);
                    got_i = $signed(m_data[47:24]);
                    er = 0;
                    ei = 0;
                    for (k = 0; k < N; k = k + 1) begin
                        a  = (inv ? 2.0 : -2.0) * 3.14159265358979323846 * j * k / N;
                        er = er + xr[k] * $cos(a) - xi[k] * $sin(a);
                        ei = ei + xr[k] * $sin(a) + xi[k] * $cos(a);
                    end
                    er = er / $sqrt(1.0 * N);
                    ei = ei / $sqrt(1.0 * N);
                    if (!exact_sat && (got_r - er > TOL || er - got_r > TOL ||
                                       got_i - ei > TOL || ei - got_i > TOL)) begin
                        $display("got (%0d,%0d) want (%0.1f,%0.1f)", got_r, got_i, er, ei);
                        fail("value");
                    end
                    if (exact_sat && j == 0 && got_r !== 8388607) fail("no clamp");
                    j = j + 1;
                end
            end
            @(negedge clk);
            m_ready = 0;
        end
    endtask

    initial begin
        sats = 0;
        repeat (3) @(negedge clk);
        rst = 0;
        for (row = 0; row < ROWS; row = row + 1) begin
            inv = row[0];
            for (i = 0; i < N; i = i + 1) begin
                xr[i] = 0;
                xi[i] = 0;
                case (row / 2)
                    0: if (i == 1) xr[i] = 131072;                       // impulse
                    1: xr[i] = 131072;                                   // DC
                    2: begin                                             // tone, bin 1
                        xr[i] = $rtoi(131072 * $cos(6.283185307 * i / N));
                        xi[i] = $rtoi(131072 * $sin(6.283185307 * i / N));
                    end
                    3: begin xr[i] = -524288; xi[i] = 524272; end        // iq16 full scale
                    default: begin                                       // random iq16 range
                        xr[i] = $random % 524288;
                        xi[i] = $random % 524288;
                    end
                endcase
            end
            send_row;
            check_row(0);
        end
        if (sats != 0) fail("saturated on legal data");

        // reset in the middle of a row, then a row that must clamp
        inv = 0;
        @(negedge clk);
        s_valid = 1; s_sof = 1; s_data = 48'h123456789ABC;
        @(negedge clk);
        s_sof = 0;
        @(negedge clk);
        s_valid = 0; rst = 1;
        @(negedge clk);
        rst = 0;
        for (i = 0; i < N; i = i + 1) begin
            xr[i] = 8388607;
            xi[i] = 0;
        end
        send_row;
        check_row(1);
        if (sats == 0) fail("no sat_pulse");

        $display("PASS tb_fft_row_core N=%0d", N);
        $finish;
    end
endmodule
