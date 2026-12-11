// Self-checking testbench for prbs32. Run:
//   iverilog -g2001 -o /tmp/prbs tb/tb_prbs32.v rtl/tx/prbs32.v && vvp -N /tmp/prbs
// Prints PASS, or FAIL and $stop (vvp -N then exits non-zero).
`timescale 1ns/1ps
module tb_prbs32;
    localparam M = 16, N = 8, MN = M * N;

    reg         clk = 0, rst = 1, start = 0, m_ready = 0;
    reg  [31:0] seed = 0;
    wire        busy, done, m_valid, m_sof, m_eof;
    wire [1:0]  m_data;
    wire [6:0]  m_index;

    prbs32 #(.M(M), .N(N)) dut (.clk(clk), .rst(rst), .start(start), .seed(seed), .busy(busy),
        .done(done), .m_valid(m_valid), .m_ready(m_ready), .m_data(m_data), .m_sof(m_sof),
        .m_eof(m_eof), .m_index(m_index));

    always #10 clk = ~clk;
    always @(negedge clk) m_ready = ($random & 3) != 0;     // random stalls
    initial begin #2000000; fail("timeout"); end

    // first 8 pairs from an independent Python run of the spec formula
    reg [1:0] ref_a [0:7];   // seed 0x12345678
    reg [1:0] ref_b [0:7];   // seed 0x00000001
    initial begin
        {ref_a[0],ref_a[1],ref_a[2],ref_a[3],ref_a[4],ref_a[5],ref_a[6],ref_a[7]} = {2'd0,2'd2,2'd0,2'd3,2'd0,2'd3,2'd1,2'd0};
        {ref_b[0],ref_b[1],ref_b[2],ref_b[3],ref_b[4],ref_b[5],ref_b[6],ref_b[7]} = {2'd3,2'd2,2'd1,2'd3,2'd2,2'd1,2'd3,2'd2};
    end

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s (cnt=%0d)", why, cnt); $stop; end
    endtask

    // monitor: samples values just before each clock edge
    integer    cnt = 0;
    reg [31:0] e;
    reg [1:0]  exp_pair;
    reg        use_a = 0, use_b = 0, prev_stall = 0;
    reg [11:0] prev;
    always @(posedge clk) if (!rst) begin
        if (m_valid && m_ready) begin
            exp_pair[0] = e[0]; e = (e >> 1) ^ (e[0] ? 32'h80200003 : 0);
            exp_pair[1] = e[0]; e = (e >> 1) ^ (e[0] ? 32'h80200003 : 0);
            if (m_data !== exp_pair) fail("data");
            if (cnt < 8 && use_a && m_data !== ref_a[cnt]) fail("data vs Python (seed a)");
            if (cnt < 8 && use_b && m_data !== ref_b[cnt]) fail("data vs Python (seed b)");
            if (m_index !== cnt)                 fail("index");
            if (m_sof !== (cnt == 0))            fail("sof");
            if (m_eof !== (cnt == MN - 1))       fail("eof");
            cnt = cnt + 1;
        end
        if (prev_stall && prev !== {m_valid, m_sof, m_eof, m_data, m_index}) fail("output changed while stalled");
        prev_stall <= m_valid && !m_ready;
        prev       <= {m_valid, m_sof, m_eof, m_data, m_index};
        if (done) begin
            if (cnt != MN)            fail("done before MN words");
            if (!busy || m_valid)     fail("done pulse: busy/valid");
        end
        if (m_valid && !busy)         fail("valid without busy");
    end

    task run(input [31:0] sd, input ignore_start, input abort_mid);
        begin
            @(negedge clk); e = sd; cnt = 0; seed = sd; start = 1;
            @(negedge clk); start = 0;
            if (ignore_start) begin
                wait (cnt == 10);
                @(negedge clk); seed = 32'hDEADBEEF; start = 1;     // must be ignored while busy
                @(negedge clk); start = 0;
            end
            if (abort_mid) begin
                wait (cnt == 20);
                @(negedge clk); rst = 1;
                @(negedge clk); rst = 0;
                if (busy || m_valid) fail("reset did not stop it");
            end else begin
                wait (done);
                @(negedge clk);                                     // still inside the done cycle
                if (!busy) fail("busy dropped before done ended");
                @(negedge clk);
                if (busy || done) fail("busy/done not cleared");
            end
        end
    endtask

    initial begin
        repeat (3) @(negedge clk);
        rst = 0;
        use_a = 1; run(32'h12345678, 0, 0); use_a = 0;
        use_b = 1; run(32'h00000001, 1, 0); use_b = 0;     // also tries a start while busy
        run(32'hCAFEF00D, 0, 1);                           // reset in the middle of a frame
        repeat (3) @(negedge clk);
        run(32'h12345678, 0, 0);                           // next frame after reset is complete
        $display("PASS tb_prbs32");
        $finish;
    end
endmodule
