// Run: iverilog -g2001 -I tb -o build/tb_dac_playback.vvp tb/tb_dac_playback.v rtl/board/dac_playback.v rtl/common/frame_ram.v && vvp -N build/tb_dac_playback.vvp
// Drives the tx_ram read bus and the rx_ram write bus the way frame_ctrl does, then checks every clock of the DAC output.
`timescale 1ns/1ps
module tb_dac_playback;
    reg clk, rst, sel, rxw_we;
    reg [2:0]  state;
    reg [15:0] tx_len;
    reg [12:0] txr_addr, rxw_addr;
    reg [31:0] txr_rdata, rxw_wdata;
    wire [7:0] dac;
    wire       sync;
    initial clk = 0;
    always #10 clk = ~clk;

    dac_playback #(.LDATA(144), .TXAW(13), .RXAW(13), .STEP(25), .GAP(16)) dut (
        .clk(clk), .rst(rst), .sel_async(sel), .state(state), .tx_len(tx_len),
        .txr_addr(txr_addr), .txr_rdata(txr_rdata),
        .rxw_we(rxw_we), .rxw_addr(rxw_addr), .rxw_wdata(rxw_wdata), .dac(dac), .sync(sync));

    // tx_ram port B
    reg [31:0] txm [0:4239];
    always @(posedge clk) txr_rdata <= txm[txr_addr];

    task fail(input [8*40-1:0] why);
        begin $display("FAIL: %0s at %0t", why, $time); $stop; end
    endtask
    initial begin #40_000_000; fail("timeout"); end

    // distinct data per side, frame and sample; Q carries the inverse, so an I/Q swap fails
    function [15:0] smp(input side, input [1:0] fr, input integer t);
        smp = t == 0 ? 16'h8000 : t == 1 ? 16'h7FFF : t == 2 ? 16'h0000
            : (t * 16'd331) ^ {side, fr, 13'h0A5};
    endfunction
    function [7:0] code(input [15:0] i);
        code = i[15:8] ^ 8'h80;
    endfunction

    integer n;
    task write_rx(input [1:0] fr, input integer base, input integer n_rx);
        for (n = 0; n < n_rx; n = n + 1) begin
            @(negedge clk);
            rxw_we = 1'b1; rxw_addr = n;
            rxw_wdata = n < base ? 32'h0000_2000 : n >= base + 144 ? 32'hFFFF_7F00
                      : {~smp(1'b1, fr, n - base), smp(1'b1, fr, n - base)};
            @(negedge clk); rxw_we = 1'b0;
        end
    endtask
    // one frame: the host reads the TX burst, then writes n_rx RX samples
    task load_frame(input [1:0] fr, input integer base, input integer n_rx);
        begin
            for (n = 0; n < base; n = n + 1) txm[n] = 32'h0000_2000;
            for (n = 0; n < 144; n = n + 1) txm[base + n] = {~smp(1'b0, fr, n), smp(1'b0, fr, n)};
            tx_len = base + 144;
            @(negedge clk); state = 3'd2;
            for (n = 0; n < base + 144; n = n + 1) begin txr_addr = n; @(negedge clk); end
            state = 3'd3;
            write_rx(fr, base, n_rx);
            state = 3'd0;
        end
    endtask

    integer t, c;
    task expect_wave(input side, input [1:0] fr);
        begin
            sel = side;
            @(posedge sync); #1;                     // skip the partial loop after a change
            repeat (4000) @(posedge clk); #1;
            for (t = 0; t < 160; t = t + 1)
                for (c = 0; c < 25; c = c + 1) begin
                    if (sync !== (t < 144)) fail("sync");
                    if (dac !== (t < 144 ? code(smp(side, fr, t)) : 8'd128)) fail("dac code");
                    @(posedge clk); #1;
                end
            if (sync !== 1'b1) fail("loop period");
        end
    endtask
    task expect_ramp;                                // 256 codes, 25 clocks each, sync high for codes 0..127
        begin
            @(posedge sync); #1;
            repeat (6400) @(posedge clk); #1;
            for (t = 0; t < 256; t = t + 1)
                for (c = 0; c < 25; c = c + 1) begin
                    if (dac !== t || sync !== (t < 128)) fail("ramp");
                    @(posedge clk); #1;
                end
        end
    endtask
    task reset;
        begin @(negedge clk); rst = 1'b1; repeat (4) @(negedge clk); rst = 1'b0; end
    endtask

    time t0;
    initial begin
        rst = 1'b1; sel = 1'b0; rxw_we = 1'b0; state = 3'd0; tx_len = 16'd0;
        txr_addr = 0; rxw_addr = 0; rxw_wdata = 0;
        reset; expect_ramp;                                                     // ramp
        load_frame(2'd0, 0, 100); expect_ramp;                                  // partial_rx
        write_rx(2'd0, 0, 176); expect_ramp;                                    // selftest_state: state stays 0
        load_frame(2'd1, 0, 176); expect_wave(1'b0, 2'd1); expect_wave(1'b1, 2'd1);       // before_after
        load_frame(2'd2, 4096, 4272); expect_wave(1'b0, 2'd2); expect_wave(1'b1, 2'd2);   // training
        load_frame(2'd3, 0, 176); expect_wave(1'b0, 2'd3); expect_wave(1'b1, 2'd3);       // second_frame
        @(posedge sync); t0 = $time;                                            // sel_toggle
        repeat (50 * 25) @(posedge clk); sel = ~sel;
        @(posedge sync); if ($time - t0 != 4000 * 20) fail("sync moved with SW0");
        reset; expect_ramp;                                                     // reset_again
        $display("PASS tb_dac_playback ramp partial_rx selftest_state before_after training second_frame sel_toggle reset_again");
        $finish;
    end
endmodule
