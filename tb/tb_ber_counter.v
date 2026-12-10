// Self-checking testbench for ber_counter with a real ref_bit_ram. Run:
//   iverilog -g2001 -o /tmp/ber tb/tb_ber_counter.v rtl/rx/ber_counter.v rtl/common/frame_ram.v && vvp -N /tmp/ber
`timescale 1ns/1ps
module tb_ber_counter;
    localparam MN = 128;

    reg        clk = 0, rst = 1, clear = 0, s_valid = 0, inject_err = 0, frame_ok = 1;
    reg  [1:0] s_data = 0;
    reg  [6:0] s_index = 0;
    always #10 clk = ~clk;

    wire        s_ready;
    wire [6:0]  ref_raddr;
    wire [1:0]  ref_rdata, unused_a;
    wire [31:0] bits_checked, bit_errors;

    frame_ram #(.DEPTH(MN), .WIDTH(2)) ref_ram (.clk(clk), .a_we(1'b0), .a_addr(7'd0),
        .a_wdata(2'd0), .a_rdata(unused_a), .b_addr(ref_raddr), .b_rdata(ref_rdata));

    ber_counter #(.MN(MN)) dut (.clk(clk), .rst(rst), .clear(clear), .s_valid(s_valid),
        .s_ready(s_ready), .s_data(s_data), .s_index(s_index), .ref_raddr(ref_raddr),
        .ref_rdata(ref_rdata), .inject_err(inject_err), .frame_ok(frame_ok),
        .bits_checked(bits_checked), .bit_errors(bit_errors));

    integer i, test, errors;
    reg [1:0] flip;

    // Send one frame with random gaps. Each bit is wrong with chance 1/rate (0 = never).
    task frame(input integer rate, input inject);
        begin
            @(negedge clk); clear = 1; inject_err = inject;
            @(negedge clk); clear = 0;
            errors = 0;
            i = 0;
            while (i < MN) begin
                @(negedge clk);
                s_valid = ($random & 3) != 0;
                if (s_valid) begin
                    flip = 0;
                    if (rate != 0) begin
                        flip[0] = ({$random} % rate) == 0;
                        flip[1] = ({$random} % rate) == 0;
                    end
                    s_index = i;
                    s_data  = ref_ram.mem[i] ^ flip;
                    // with inject, symbol 0 bI is flipped once more inside the counter
                    if (inject && i == 0) flip[0] = ~flip[0];
                    errors = errors + flip[0] + flip[1];
                    i = i + 1;
                end else begin
                    s_index = $random;            // ignored while s_valid = 0
                    s_data  = $random;
                end
            end
            @(negedge clk); s_valid = 0;
            repeat (3) @(negedge clk);
        end
    endtask

    task expect_counts(input integer bits, input integer errs);
        begin
            if (bits_checked !== bits || bit_errors !== errs) begin
                $display("FAIL: test %0d got (%0d, %0d) want (%0d, %0d)",
                         test, bits_checked, bit_errors, bits, errs);
                $stop;
            end
        end
    endtask

    initial begin
        for (i = 0; i < MN; i = i + 1) ref_ram.mem[i] = $random;
        repeat (3) @(negedge clk);
        rst = 0;
        test = 1; frame(0, 0); expect_counts(256, 0);      // identity
        test = 2; frame(0, 1); expect_counts(256, 1);      // one injected error
        test = 3; frame(1, 0); expect_counts(256, 256);    // every bit wrong
        for (test = 4; test < 24; test = test + 1) begin   // random errors
            frame(8, test[0]);
            expect_counts(256, errors);
        end
        test = 24; frame(4, 0);
        frame_ok = 0; #1; expect_counts(0, 0);             // failed frame reports nothing
        frame_ok = 1; #1; expect_counts(256, errors);
        test = 25;
        @(negedge clk); clear = 1;
        @(negedge clk); clear = 0;
        expect_counts(0, 0);
        $display("PASS tb_ber_counter");
        $finish;
    end

    initial begin #5000000; $display("FAIL: timeout"); $stop; end
endmodule
