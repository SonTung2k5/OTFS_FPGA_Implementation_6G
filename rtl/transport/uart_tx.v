// UART 8N1 transmitter. s_ready is high when idle and in the last cycle of the
// stop bit, so a held s_valid gives back-to-back frames with no gap.
module uart_tx #(parameter CLK_HZ = 50_000_000, parameter BAUD = 115200) (
    input            clk,
    input            rst,
    input            s_valid,
    output           s_ready,
    input      [7:0] s_data,
    output reg       txd
);
    localparam DIV = CLK_HZ / BAUD;

    reg        busy;
    reg [3:0]  bitn;            // 0 = start .. 9 = stop
    reg [15:0] cnt;
    reg [9:0]  sh;

    wire last = (cnt == DIV - 1);
    assign s_ready = !busy || (bitn == 4'd9 && last);

    always @(posedge clk) begin
        if (rst) begin
            busy <= 1'b0; bitn <= 4'd0; cnt <= 16'd0; sh <= 10'h3FF; txd <= 1'b1;
        end else if (s_valid && s_ready) begin
            sh <= {1'b1, s_data, 1'b0};
            txd <= 1'b0; busy <= 1'b1; bitn <= 4'd0; cnt <= 16'd0;
        end else if (busy) begin
            if (!last) cnt <= cnt + 16'd1;
            else begin
                cnt <= 16'd0;
                if (bitn == 4'd9) busy <= 1'b0;
                else begin bitn <= bitn + 4'd1; txd <= sh[bitn + 4'd1]; end
            end
        end
    end
endmodule
