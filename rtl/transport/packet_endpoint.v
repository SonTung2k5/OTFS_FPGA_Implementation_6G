// packet_endpoint, receive path only (response side tied off until Task 9).
// RX bytes -> cobs_dec -> rbuf + crc32 + header shadows. At the 0x00 delimiter (end_valid)
// the frame is checked; good -> req_valid held until req_ack, else one err_pulse.
// Error priority: 1 COBS > 6 overflow > 2 length > 3 CRC > 4 version/reserved. 5 = timeout.
module packet_endpoint #(parameter MAX_PAYLOAD = 520, parameter TIMEOUT_CYC = 500_000) (
    input clk, input rst,
    input s_valid, output s_ready, input [7:0] s_data,
    output m_valid, input m_ready, output [7:0] m_data,
    output req_valid, input req_ack,
    output [7:0] req_opcode, output [15:0] req_seq, output [31:0] req_frame_id, output [15:0] req_len,
    input [9:0] pl_raddr, output reg [7:0] pl_rdata,
    input rsp_start, input [7:0] rsp_opcode, input [15:0] rsp_seq, input [31:0] rsp_frame_id,
    input [15:0] rsp_len,
    input rb_valid, output rb_ready, input [7:0] rb_data, input rb_last,
    output rsp_busy,
    output reg err_pulse, output reg [2:0] err_code
);
    // response side: not implemented in this task
    assign m_valid = 1'b0, m_data = 8'd0, rb_ready = 1'b0, rsp_busy = 1'b0;

    reg        rv, mid, ovf, tmo;
    reg [10:0] k;                 // decoded bytes in current frame (saturates at 1024)
    reg [31:0] tcnt;
    reg [7:0]  ver, opc, rsv_lo, rsv_hi, pl_lo, pl_hi, sq_lo, sq_hi;
    reg [31:0] fid;
    reg [7:0]  rbuf [0:1023];

    wire        dv, dend, derr, dsr;
    wire [7:0]  dd;
    wire [31:0] crc;
    wire        sr = dsr && !rv && !dend && !tmo;   // dend/tmo: hold input while a frame is judged
    wire        take = s_valid && sr;
    wire        wr = dv && !ovf;                    // m_ready is tied to 1, a byte is consumed every dv

    assign s_ready = sr;
    assign req_valid = rv;
    assign req_opcode = opc;
    assign req_seq = {sq_hi, sq_lo};
    assign req_frame_id = fid;
    assign req_len = {pl_hi, pl_lo};

    cobs_dec udec (.clk(clk), .rst(rst || tmo), .s_valid(s_valid && sr), .s_ready(dsr), .s_data(s_data),
                   .m_valid(dv), .m_ready(1'b1), .m_data(dd), .end_valid(dend), .end_err(derr));
    crc32 ucrc (.clk(clk), .rst(rst), .clear(dend || tmo), .en(wr), .data(dd), .crc(crc));

    wire len_bad = (k < 11'd16) || ({pl_hi, pl_lo} != {5'd0, k} - 16'd16) || ({pl_hi, pl_lo} > MAX_PAYLOAD);
    wire crc_bad = (crc != 32'h2144DF1C);
    wire hdr_bad = (ver != 8'd1) || ({rsv_hi, rsv_lo} != 16'd0);

    always @(posedge clk) begin
        pl_rdata <= rbuf[10'd12 + pl_raddr];
        if (wr && !k[10]) rbuf[k[9:0]] <= dd;
    end

    always @(posedge clk) begin
        err_pulse <= 1'b0;
        tmo <= 1'b0;
        if (rst) begin
            rv <= 1'b0; mid <= 1'b0; ovf <= 1'b0; tmo <= 1'b0; k <= 11'd0; tcnt <= 32'd0;
            err_code <= 3'd0;
        end else begin
            if (req_ack) rv <= 1'b0;
            if (take) begin mid <= (s_data != 8'h00); tcnt <= 32'd0; end
            else if (mid && sr) begin
                tcnt <= tcnt + 32'd1;
                if (tcnt == TIMEOUT_CYC - 1) begin
                    tmo <= 1'b1; err_pulse <= 1'b1; err_code <= 3'd5;
                end
            end
            if (tmo) begin mid <= 1'b0; tcnt <= 32'd0; k <= 11'd0; ovf <= 1'b0; end
            if (dv) begin
                if (!ovf && k == 11'd1024) ovf <= 1'b1;
                else if (!ovf) begin
                    k <= k + 11'd1;
                    case (k)
                        11'd0: ver <= dd;
                        11'd1: opc <= dd;
                        11'd2: sq_lo <= dd;   11'd3: sq_hi <= dd;
                        11'd4: fid[7:0] <= dd;   11'd5: fid[15:8] <= dd;
                        11'd6: fid[23:16] <= dd; 11'd7: fid[31:24] <= dd;
                        11'd8: pl_lo <= dd;   11'd9: pl_hi <= dd;
                        11'd10: rsv_lo <= dd; 11'd11: rsv_hi <= dd;
                        default: ;
                    endcase
                end
            end
            if (dend) begin
                k <= 11'd0; ovf <= 1'b0;
                if (derr)         begin err_pulse <= 1'b1; err_code <= 3'd1; end
                else if (ovf)     begin err_pulse <= 1'b1; err_code <= 3'd6; end
                else if (len_bad) begin err_pulse <= 1'b1; err_code <= 3'd2; end
                else if (crc_bad) begin err_pulse <= 1'b1; err_code <= 3'd3; end
                else if (hdr_bad) begin err_pulse <= 1'b1; err_code <= 3'd4; end
                else rv <= 1'b1;
            end
        end
    end
endmodule
