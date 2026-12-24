// UART 8N1 receiver. Start bit is re-checked at mid-bit (glitch filter), then
// 8 data bits and the stop bit are sampled every DIV cycles. stop=1 -> m_valid,
// stop=0 -> frame_err (one cycle each).
module uart_rx #(parameter CLK_HZ = 50_000_000, parameter BAUD = 115200) (
    input            clk,
    input            rst,
    input            rxd,
    output reg       m_valid,
    output reg [7:0] m_data,
    output reg       frame_err
);
    localparam DIV  = CLK_HZ / BAUD;
    localparam HALF = DIV / 2;

    reg        s1, s2;          // 2-FF synchronizer
    reg        busy;
    reg [3:0]  bitn;            // 0 = start check, 1..8 = data, 9 = stop
    reg [15:0] cnt;

    always @(posedge clk) begin
        // Defaults: synchronizer shifts, output strobes last one cycle
        s1        <= rxd;
        s2        <= s1;
        m_valid   <= 1'b0;
        frame_err <= 1'b0;

        if (rst) begin
            s1     <= 1'b1;
            s2     <= 1'b1;
            busy   <= 1'b0;
            bitn   <= 4'd0;
            cnt    <= 16'd0;
            m_data <= 8'd0;
        end

        // Idle: wait for the falling edge of a start bit
        else if (!busy) begin
            if (!s2) begin
                busy <= 1'b1;
                bitn <= 4'd0;
                cnt  <= 16'd1;
            end
        end

        // Start bit: count HALF cycles, then re-check the line at mid-bit
        else if (bitn == 4'd0) begin
            if (cnt != HALF) begin
                cnt <= cnt + 16'd1;
            end else begin
                cnt <= 16'd1;
                if (s2)
                    busy <= 1'b0;       // glitch, not a start bit
                else
                    bitn <= 4'd1;
            end
        end

        // Data and stop bits: count DIV cycles between mid-bit samples
        else if (cnt != DIV) begin
            cnt <= cnt + 16'd1;
        end

        // Mid-bit sample point
        else begin
            cnt <= 16'd1;
            if (bitn == 4'd9) begin     // stop bit
                busy <= 1'b0;
                if (s2)
                    m_valid   <= 1'b1;
                else
                    frame_err <= 1'b1;
            end else begin              // data bits 1..8, LSB first
                m_data <= {s2, m_data[7:1]};
                bitn   <= bitn + 4'd1;
            end
        end
    end
endmodule
