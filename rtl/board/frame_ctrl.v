// frame_ctrl (spec 8.4), G0 subset: HELLO and GET_STATUS; every other opcode -> BAD_ARG.
// Per request: EVAL (status from req_* only), ACCEPT (one cycle, writes registers if OK;
// nothing to write at G0), RESPOND (rsp_start + req_ack together, then rsp_len bytes on rb_*).
// Response byte i comes from a mux on opcode and i; all fields little-endian.
module frame_ctrl #(parameter PROFILE_ID = 0, parameter CAPS = 8'h00, parameter M = 16, parameter N = 8,
                    parameter LCP = 2) (
    input clk, input rst,
    input req_valid, output req_ack,
    input [7:0] req_opcode, input [15:0] req_seq, input [31:0] req_frame_id, input [15:0] req_len,
    output [9:0] pl_raddr, input [7:0] pl_rdata,
    output rsp_start, output [7:0] rsp_opcode, output [15:0] rsp_seq, output [31:0] rsp_frame_id,
    output [15:0] rsp_len,
    output rb_valid, input rb_ready, output reg [7:0] rb_data, output rb_last,
    input rsp_busy,
    input link_err_in,
    output [2:0] state,
    output reg [31:0] link_errors
);
    localparam OP_HELLO = 8'h01, OP_GET_STATUS = 8'h03;
    localparam ST_OK = 8'd0, ST_BAD_ARG = 8'd2, ST_BAD_FRAME_ID = 8'd3;
    localparam P_IDLE = 2'd0, P_ACCEPT = 2'd1, P_RESPOND = 2'd2, P_STREAM = 2'd3;
    localparam [31:0] FS = 32'd2_000_000;

    // EVAL, in SPEC 8.4 order: opcode, frame_id, state (any for both), parameters
    reg [7:0] ev_st;
    always @* begin
        if (req_opcode != OP_HELLO && req_opcode != OP_GET_STATUS) ev_st = ST_BAD_ARG;
        else if (req_frame_id != 32'd0)                            ev_st = ST_BAD_FRAME_ID;
        else if (req_len != 16'd0)                                 ev_st = ST_BAD_ARG;
        else                                                       ev_st = ST_OK;
    end

    reg [1:0]  ph;
    reg [7:0]  st, op;
    reg [15:0] sq, len, i;
    reg [31:0] fid, le_snap;
    reg [2:0]  fsm_state;                          // wire state; stays IDLE at G0

    assign state        = fsm_state;
    assign pl_raddr     = 10'd0;                   // no request payload is read at G0
    assign rsp_start    = (ph == P_RESPOND);       // P_IDLE only leaves when rsp_busy = 0
    assign req_ack      = (ph == P_RESPOND);
    assign rsp_opcode   = op | 8'h80;
    assign rsp_seq      = sq;
    assign rsp_frame_id = fid;
    assign rsp_len      = len;
    assign rb_valid     = (ph == P_STREAM);
    assign rb_last      = (ph == P_STREAM) && (i == len - 16'd1);

    wire [15:0] m16 = M, n16 = N, lcp16 = LCP;
    always @* begin
        rb_data = 8'd0;
        if (i == 16'd0) rb_data = st;
        else if (op == OP_HELLO) case (i)
            16'd1: rb_data = PROFILE_ID;   16'd2: rb_data = CAPS;
            16'd3: rb_data = m16[7:0];     16'd4: rb_data = m16[15:8];
            16'd5: rb_data = n16[7:0];     16'd6: rb_data = n16[15:8];
            16'd7: rb_data = lcp16[7:0];   16'd8: rb_data = lcp16[15:8];
            16'd9: rb_data = FS[7:0];      16'd10: rb_data = FS[15:8];
            16'd11: rb_data = FS[23:16];   16'd12: rb_data = FS[31:24];
            default: ;
        endcase
        // GET_STATUS: state, active_frame_id, tx_bytes, rx_written (all 0 at G0), link_errors
        else case (i)
            16'd1: rb_data = {5'd0, fsm_state};
            16'd14: rb_data = le_snap[7:0];   16'd15: rb_data = le_snap[15:8];
            16'd16: rb_data = le_snap[23:16]; 16'd17: rb_data = le_snap[31:24];
            default: ;
        endcase
    end

    always @(posedge clk) begin
        if (rst) begin
            ph <= P_IDLE; fsm_state <= 3'd0; link_errors <= 32'd0; i <= 16'd0;
            st <= 8'd0; op <= 8'd0; sq <= 16'd0; len <= 16'd0; fid <= 32'd0; le_snap <= 32'd0;
        end else begin
            if (link_err_in && link_errors != 32'hFFFF_FFFF) link_errors <= link_errors + 32'd1;
            case (ph)
                P_IDLE: if (req_valid && !rsp_busy) begin
                    st <= ev_st; op <= req_opcode; sq <= req_seq; fid <= req_frame_id;
                    len <= (ev_st != ST_OK) ? 16'd1 : (req_opcode == OP_HELLO) ? 16'd13 : 16'd18;
                    ph <= P_ACCEPT;
                end
                P_ACCEPT: begin le_snap <= link_errors; ph <= P_RESPOND; end
                P_RESPOND: begin i <= 16'd0; ph <= P_STREAM; end
                P_STREAM: if (rb_ready) begin
                    i <= i + 16'd1;
                    if (rb_last) ph <= P_IDLE;
                end
            endcase
        end
    end
endmodule
