// COBS decoder. Byte stream in (delimiter 0x00 included), de-framed bytes out.
// One output register; input is accepted only while it is empty, so end_valid/end_err
// (pulses on the cycle after the 0x00 is consumed) always follow the frame's last data byte
// being taken downstream. 00 at frame start = empty frame (no pulse).
module cobs_dec (
    input clk, input rst,
    input s_valid, output s_ready, input [7:0] s_data,
    output m_valid, input m_ready, output [7:0] m_data,
    output reg end_valid, output reg end_err
);
    reg       ov;
    reg [7:0] od;
    reg [7:0] cnt;        // data bytes still expected in current block (0 = next byte is a code)
    reg       full;       // current block has code 0xFF (no implied zero after it)
    reg       zero_pend;  // previous block ended with code < 0xFF: a 0x00 is due unless frame ends
    reg       in_frame;   // at least one code seen since the last delimiter

    assign m_valid = ov;
    assign m_data  = od;
    assign s_ready = !ov;
    wire take = s_valid && s_ready;

    always @(posedge clk) begin
        end_valid <= 1'b0;
        end_err   <= 1'b0;
        if (rst) begin
            ov <= 1'b0; cnt <= 8'd0; full <= 1'b0; zero_pend <= 1'b0; in_frame <= 1'b0;
        end else begin
            if (ov && m_ready) ov <= 1'b0;
            if (take) begin
                if (s_data == 8'h00) begin
                    // delimiter: truncated block is an error, empty frame is silent
                    end_valid <= in_frame;
                    end_err   <= in_frame && (cnt != 8'd0);
                    cnt <= 8'd0; zero_pend <= 1'b0; in_frame <= 1'b0;
                end else if (cnt != 8'd0) begin
                    ov <= 1'b1; od <= s_data;
                    cnt <= cnt - 8'd1;
                    if (cnt == 8'd1) zero_pend <= !full;
                end else begin
                    in_frame <= 1'b1;
                    if (zero_pend) begin ov <= 1'b1; od <= 8'h00; end
                    cnt  <= s_data - 8'd1;
                    full <= (s_data == 8'hFF);
                    zero_pend <= (s_data == 8'h01);
                end
            end
        end
    end
endmodule

// COBS encoder. Buffers up to 254 non-zero bytes, then emits code + block.
// s_last marks the final data byte; a single 0x00 delimiter follows it.
module cobs_enc (
    input clk, input rst,
    input s_valid, output s_ready, input [7:0] s_data, input s_last,
    output m_valid, input m_ready, output [7:0] m_data
);
    localparam ACC = 2'd0, CODE = 2'd1, DATA = 2'd2, TAIL = 2'd3;

    reg [7:0] blk_mem [0:253];
    reg [1:0] st;
    reg [7:0] n;          // bytes buffered (ACC)
    reg [7:0] flush_n;    // bytes to emit in current block
    reg [7:0] idx;
    reg       pend_last;  // delimiter owed after this flush
    reg       extra;      // last byte was 0x00: one more empty block (code 01) owed
    reg       ov;
    reg [7:0] od, rdq;

    assign m_valid = ov;
    assign m_data  = od;
    assign s_ready = (st == ACC);
    wire take = s_valid && s_ready;
    wire nz   = (s_data != 8'h00);
    wire push = !ov;

    // registered read (M9K-friendly): address leads the byte pushed by one step
    wire [7:0] ra = (st == CODE) ? 8'd0 : (st == DATA && push) ? idx + 8'd1 : idx;
    always @(posedge clk) begin
        rdq <= blk_mem[ra];
        if (take && nz) blk_mem[n] <= s_data;
    end

    always @(posedge clk) begin
        if (rst) begin
            st <= ACC; n <= 8'd0; ov <= 1'b0; pend_last <= 1'b0; extra <= 1'b0;
        end else begin
            if (ov && m_ready) ov <= 1'b0;
            case (st)
            ACC: if (take) begin
                if (nz && n != 8'd253 && !s_last) n <= n + 8'd1;
                else begin
                    flush_n   <= nz ? n + 8'd1 : n;
                    n         <= 8'd0;
                    pend_last <= s_last;
                    extra     <= s_last && !nz;
                    st        <= CODE;
                end
            end
            CODE: if (push) begin
                od <= flush_n + 8'd1; ov <= 1'b1; idx <= 8'd0;
                st <= (flush_n != 8'd0) ? DATA : TAIL;
            end
            DATA: if (push) begin
                od <= rdq; ov <= 1'b1; idx <= idx + 8'd1;
                if (idx + 8'd1 == flush_n) st <= TAIL;
            end
            TAIL: begin
                if (!pend_last) st <= ACC;
                else if (push) begin
                    ov <= 1'b1;
                    if (extra) begin od <= 8'h01; extra <= 1'b0; end
                    else begin od <= 8'h00; pend_last <= 1'b0; st <= ACC; end
                end
            end
            endcase
        end
    end
endmodule
