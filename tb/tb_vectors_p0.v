// Run from the repo root with Icarus Verilog (-g2001), then vvp -N.
`timescale 1ns/1ps
module tb_vectors_p0;
    localparam MN = 128, LDATA = 144, LRX = 176;
    reg clk = 0, rst = 1, tx_start = 0, rx_start = 0, rxw_we = 0;
    reg [7:0] txr_addr = 0, rxw_addr = 0;
    reg [15:0] rx_timing = 0;
    reg [31:0] rxw_wdata = 0;
    wire tx_done, rx_done;
    wire [15:0] tx_len, sync_offset;
    wire [31:0] txr_rdata, bits_checked, bit_errors, clip_tx, clip_rx, flags;
    reg [31:0] tx_expected [0:LDATA-1];
    reg [31:0] rx_input [0:LRX-1];
    reg [47:0] rx_expected [0:MN-1];
    integer i;

    otfs_core #(.M(16), .N(8), .LCP(2)) dut (
        .clk(clk), .rst(rst), .core_abort(1'b0),
        .tx_start(tx_start), .tx_seed(32'h12345678), .tx_train(1'b0),
        .tx_busy(), .tx_done(tx_done), .tx_len(tx_len),
        .txr_addr(txr_addr), .txr_rdata(txr_rdata), .tx_cycles(), .clip_tx(clip_tx),
        .rxw_we(rxw_we), .rxw_addr(rxw_addr), .rxw_wdata(rxw_wdata),
        .rx_start(rx_start), .rx_mode(2'b0), .rx_timing(rx_timing), .rx_train(1'b0),
        .rx_max_iters(8'd0), .rx_lambda_q16(32'd0), .rx_busy(), .rx_done(rx_done),
        .csi_we(1'b0), .csi_idx(2'd0), .csi_wdata(80'd0), .csi_count(3'd0),
        .tap_raddr(2'd0), .tap_rdata(), .tap_count(), .bits_checked(bits_checked),
        .bit_errors(bit_errors), .rx_cycles(), .clip_rx(clip_rx),
        .flags(flags), .cg_iters(), .sync_offset(sync_offset), .inject_err(1'b0)
    );
    always #10 clk = ~clk;

    task transmit;
        begin
            @(negedge clk);
            tx_start = 1;
            @(negedge clk); tx_start = 0;
            wait (tx_done);
            repeat (2) @(negedge clk);
        end
    endtask

    task receive;
        input [8*64-1:0] iq_path, grid_path;
        input [15:0] timing;
        input [31:0] errors, clips;
        integer addr;
        begin
            $readmemh(iq_path, rx_input);
            $readmemh(grid_path, rx_expected);
            for (addr = 0; addr < LRX; addr = addr + 1) begin
                @(negedge clk);
                rxw_we = 1;
                rxw_addr = addr;
                rxw_wdata = rx_input[addr];
            end
            @(negedge clk);
            rxw_we = 0;
            rx_timing = timing;
            rx_start = 1;
            @(negedge clk); rx_start = 0;
            wait (rx_done);
            @(negedge clk);
            if (bits_checked !== 32'd256 || bit_errors !== errors || clip_rx !== clips ||
                flags !== 0 || sync_offset !== timing) begin
                $display("FAIL RX %0s: checked=%0d errors=%0d clips=%0d flags=%h offset=%0d",
                         iq_path, bits_checked, bit_errors, clip_rx, flags, sync_offset);
                $stop;
            end
            for (addr = 0; addr < MN; addr = addr + 1)
                if (dut.grid_ram.mem[addr] !== rx_expected[addr]) begin
                    $display("FAIL RX %0s grid[%0d]: got %h expected %h",
                             iq_path, addr, dut.grid_ram.mem[addr], rx_expected[addr]);
                    $stop;
                end
        end
    endtask

    initial begin
        $readmemh("tb/vectors/p0/tx_iq.hex", tx_expected);
        repeat (3) @(negedge clk);
        rst = 0;
        transmit;
        if (tx_len !== 16'd144 || clip_tx !== 32'd0) begin
            $display("FAIL TX length=%0d clips=%0d", tx_len, clip_tx);
            $stop;
        end
        for (i = 0; i < LDATA; i = i + 1) begin
            txr_addr = i;
            @(posedge clk); #1;
            if (txr_rdata !== tx_expected[i]) begin
                $display("FAIL TX sample %0d: got %h expected %h", i, txr_rdata, tx_expected[i]);
                $stop;
            end
            @(negedge clk);
        end
        // Expected error and clipping counts from tb/vectors/p0/manifest.json.
        receive("tb/vectors/p0/rx_identity_s0.hex", "tb/vectors/p0/rx_grid_identity_s0.hex", 0, 0, 0);
        transmit;
        receive("tb/vectors/p0/rx_identity_s5.hex", "tb/vectors/p0/rx_grid_identity_s5.hex", 5, 0, 0);
        transmit;
        receive("tb/vectors/p0/rx_awgn_20_s0.hex", "tb/vectors/p0/rx_grid_awgn_20_s0.hex", 0, 0, 0);
        $display("PASS tb_vectors_p0");
        $finish;
    end

    initial begin
        #2000000;
        $display("FAIL tb_vectors_p0: timeout");
        $stop;
    end
endmodule
