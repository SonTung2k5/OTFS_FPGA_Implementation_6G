`timescale 1ns/1ps
module tb_ofdm_compare;
    parameter M=16, N=8, CP=2;
    localparam LDATA=N*(M+CP), LRX=LDATA+32, AW_TX=$clog2(LDATA), AW_RX=$clog2(LRX);
    reg clk=0, rst=1, tx_start=0, rx_start=0, rx_we=0, csi_we=0;
    reg [AW_TX-1:0] tx_addr;
    reg [AW_RX-1:0] rx_addr;
    reg [1:0] idx;
    reg [31:0] samples [0:LRX-1];
    reg [79:0] taps [0:3];
    reg [8*256-1:0] txout_file, rxfile, tapfile, vcdfile;
    integer mode, count, offset, i, seed, fd, phase;
    wire tx_done, rx_done;
    wire [15:0] tx_len;
    wire [31:0] txr_rdata, checked, bit_errors, tx_cyc, rx_cyc, clip_tx, clip_rx;
    always #10 clk = ~clk;

    ofdm_core #(.M(M),.N(N),.LCP(CP)) dut (
        .clk(clk),.rst(rst),.tx_start(tx_start),.tx_seed(seed),
        .tx_busy(),.tx_done(tx_done),.tx_len(tx_len),
        .txr_addr(tx_addr),.txr_rdata(txr_rdata),
        .rxw_we(rx_we),.rxw_addr(rx_addr),.rxw_wdata(samples[rx_addr]),
        .rx_start(rx_start),.rx_mode(mode[1:0]),.rx_timing(offset[15:0]),
        .rx_busy(),.rx_done(rx_done),
        .csi_we(csi_we),.csi_idx(idx),.csi_wdata(taps[idx]),.csi_count(count[2:0]),
        .bits_checked(checked),.bit_errors(bit_errors),
        .tx_cycles(tx_cyc),.rx_cycles(rx_cyc),.clip_tx(clip_tx),.clip_rx(clip_rx)
    );

    initial begin
        if ($value$plusargs("vcd=%s", vcdfile)) begin
            $dumpfile(vcdfile);
            $dumpvars(0, tb_ofdm_compare);
        end
        if (!$value$plusargs("phase=%d", phase) || !$value$plusargs("seed=%h", seed)) $stop;
        repeat(3) @(negedge clk);
        rst = 0;
        tx_start = 1; @(negedge clk); tx_start = 0;
        wait(tx_done);
        repeat(2) @(negedge clk);

        if (phase == 0) begin
            // Phase 0: dump TX samples from tx_ram so Python applies the exact same channel
            if (!$value$plusargs("txout=%s", txout_file)) $stop;
            fd = $fopen(txout_file, "w");
            for (i = 0; i < LDATA; i = i + 1) begin
                tx_addr = i[AW_TX-1:0];
                @(negedge clk);
                $fwrite(fd, "%08x\n", txr_rdata);
            end
            $fclose(fd);
            $display("TX_DONE tx_len=%0d tx_cyc=%0d clip_tx=%0d", tx_len, tx_cyc, clip_tx);
            $finish;
        end else begin
            // Phase 1: load RX samples + true taps, run RX and report BER + cycles
            if (!$value$plusargs("rx=%s", rxfile) || !$value$plusargs("mode=%d", mode) ||
                !$value$plusargs("count=%d", count) || !$value$plusargs("offset=%d", offset)) $stop;
            $readmemh(rxfile, samples, 0, LRX-1);
            if (mode == 1 && $value$plusargs("taps=%s", tapfile))
                $readmemh(tapfile, taps, 0, count-1);
            if (mode == 1) begin
                csi_we = 1;
                for (i = 0; i < count; i = i + 1) begin
                    idx = i[1:0];
                    @(negedge clk);
                end
                csi_we = 0;
            end
            rx_we = 1;
            for (i = 0; i < LRX; i = i + 1) begin
                rx_addr = i[AW_RX-1:0];
                @(negedge clk);
            end
            rx_we = 0; rx_start = 1;
            @(negedge clk); rx_start = 0;
            wait(rx_done);
            @(negedge clk);
            $display("RX_DONE checked=%0d errors=%0d tx_cyc=%0d rx_cyc=%0d clip_tx=%0d clip_rx=%0d",
                     checked, bit_errors, tx_cyc, rx_cyc, clip_tx, clip_rx);
            $finish;
        end
    end
    initial begin #50000000; $display("FAIL timeout"); $stop; end
endmodule
