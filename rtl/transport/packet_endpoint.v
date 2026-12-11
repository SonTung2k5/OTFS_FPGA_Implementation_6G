// packet_endpoint: receive path + response path (header, rb_* payload, crc32_le -> cobs_enc).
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
    // ---- response path: phase 1 header(12) / 2 payload(rsp_len) / 3 crc(4) -> cobs_enc
    reg [1:0]  ph;
    reg        busy;
    reg [15:0] cnt;
    reg [7:0]  r_op; reg [15:0] r_sq, r_len; reg [31:0] r_fid;
    wire       ee_ready, ee_valid, ee_last, tcrc_en;
    wire [7:0] ee_data;
    wire [31:0] tcrc;
    reg  [7:0] hb;
    wire       go = rsp_start && !busy;
    always @* case (cnt[3:0])
        4'd0: hb = 8'd1;        4'd1: hb = r_op;
        4'd2: hb = r_sq[7:0];   4'd3: hb = r_sq[15:8];
        4'd4: hb = r_fid[7:0];  4'd5: hb = r_fid[15:8];
        4'd6: hb = r_fid[23:16]; 4'd7: hb = r_fid[31:24];
        4'd8: hb = r_len[7:0];  4'd9: hb = r_len[15:8];
        default: hb = 8'd0;
    endcase
    assign ee_valid = (ph == 2'd1) || (ph == 2'd3) || (ph == 2'd2 && rb_valid);
    assign ee_data  = (ph == 2'd1) ? hb : (ph == 2'd2) ? rb_data : tcrc[8*cnt[1:0] +: 8];
    assign ee_last  = (ph == 2'd3) && (cnt[1:0] == 2'd3);
    assign rb_ready = (ph == 2'd2) && ee_ready;
    assign tcrc_en  = ee_valid && ee_ready && (ph != 2'd3);
    assign rsp_busy = busy;

    cobs_enc uenc (.clk(clk), .rst(rst), .s_valid(ee_valid), .s_ready(ee_ready), .s_data(ee_data), .s_last(ee_last),
                   .m_valid(m_valid), .m_ready(m_ready), .m_data(m_data));
    crc32 utcrc (.clk(clk), .rst(rst), .clear(go), .en(tcrc_en), .data(ee_data), .crc(tcrc));

    always @(posedge clk) begin
        if (rst) begin ph <= 2'd0; busy <= 1'b0; cnt <= 16'd0; end
        else begin
            if (go) begin
                busy <= 1'b1; ph <= 2'd1; cnt <= 16'd0;
                r_op <= rsp_opcode; r_sq <= rsp_seq; r_fid <= rsp_frame_id; r_len <= rsp_len;
            end
            if (ee_valid && ee_ready) begin
                cnt <= cnt + 16'd1;
                case (ph)
                    2'd1: if (cnt == 16'd11) begin
                              cnt <= 16'd0; ph <= (r_len == 16'd0) ? 2'd3 : 2'd2;
                          end
                    2'd2: if (cnt + 16'd1 == r_len) begin cnt <= 16'd0; ph <= 2'd3; end
                    2'd3: if (cnt[1:0] == 2'd3) ph <= 2'd0;
                    default: ;
                endcase
            end
            if (m_valid && m_ready && m_data == 8'd0) busy <= 1'b0;
        end
    end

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
