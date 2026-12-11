// frame_ctrl (spec 8.4). Per request: LOAD (first 6 payload bytes into pb, little-endian),
// EVAL (status in SPEC 8.4 rule order; a rejected request writes nothing), ACCEPT (one cycle:
// writes registers and pulses tx_start/core_abort if OK), RESPOND (rsp_start + req_ack together),
// then rsp_len bytes on rb_*. Response byte i comes from a mux on opcode and i.
// Done: HELLO, GET_STATUS, START_TX, READ_TX, BEGIN_RX, WRITE_RX (P_WRITE phase), COMMIT_RX, START_RX, READ_RESULT,
// READ_TAPS (P_TAPS phase fetches up to 4 taps), SET_CSI (P_CSI phase streams taps to the core), RELEASE, ABORT.
module frame_ctrl #(parameter PROFILE_ID = 0, parameter CAPS = 8'h00, parameter M = 16, parameter N = 8,
                    parameter LCP = 2, parameter TRAIN_EN = 0,
                    parameter TX_AW = $clog2(TRAIN_EN * 4096 + N * (M + LCP)), parameter RX_AW = $clog2(TRAIN_EN * 4096 + N * (M + LCP) + 32)) (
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
    output reg [31:0] link_errors,
    // otfs_core control (SPEC 8.5, reverse direction)
    output core_abort,
    output tx_start, output [31:0] tx_seed, output tx_train,
    input tx_busy, input tx_done, input [15:0] tx_len,
    output [TX_AW-1:0] txr_addr, input [31:0] txr_rdata,
    output rxw_we, output [RX_AW-1:0] rxw_addr, output [31:0] rxw_wdata,
    output rx_start, output [1:0] rx_mode, output [15:0] rx_timing, output rx_train,
    output [7:0] rx_max_iters, output [31:0] rx_lambda_q16,
    input rx_busy, input rx_done,
    output csi_we, output [1:0] csi_idx, output [79:0] csi_wdata, output [2:0] csi_count,
    output [1:0] tap_raddr, input [79:0] tap_rdata, input [7:0] tap_count,
    input [31:0] bits_checked, input [31:0] bit_errors, input [31:0] tx_cycles, input [31:0] rx_cycles,
    input [31:0] clip_tx, input [31:0] clip_rx, input [31:0] flags, input [7:0] cg_iters,
    input [15:0] sync_offset,
    output inject_err
);
    localparam OP_HELLO = 8'h01, OP_START_TX = 8'h02, OP_GET_STATUS = 8'h03, OP_READ_TX = 8'h04, OP_BEGIN_RX = 8'h05, OP_WRITE_RX = 8'h06,
               OP_COMMIT_RX = 8'h07, OP_SET_CSI = 8'h08, OP_START_RX = 8'h09, OP_READ_RESULT = 8'h0A, OP_READ_TAPS = 8'h0D, OP_RELEASE = 8'h0B,
               OP_ABORT = 8'h0C, OP_LAST = 8'h0D;
    localparam ST_OK = 8'd0, ST_BAD_STATE = 8'd1, ST_BAD_ARG = 8'd2, ST_BAD_FRAME_ID = 8'd3, ST_BAD_OFFSET = 8'd4, ST_BUSY = 8'd5;
    localparam S_IDLE = 3'd0, S_MAKE_TX = 3'd1, S_TX_READY = 3'd2, S_LOAD_RX = 3'd3, S_RX_READY = 3'd4,
               S_RUN_RX = 3'd5, S_DONE = 3'd7;
    localparam P_IDLE = 4'd0, P_LOAD = 4'd1, P_EVAL = 4'd2, P_ACCEPT = 4'd3, P_RESPOND = 4'd4, P_STREAM = 4'd5, P_WRITE = 4'd6, P_TAPS = 4'd7, P_CSI = 4'd8;
    localparam [31:0] FS = 32'd2_000_000;

    reg [3:0]  ph;
    reg [2:0]  fsm_state;
    reg [7:0]  st, op;
    reg [15:0] sq, len, i;
    reg [31:0] fid;
    reg [47:0] pb;                                 // request payload bytes 0..5, byte 0 in pb[7:0]
    reg [31:0] wd;                                 // READ_TX: current tx_ram word
    reg [31:0] ww;                                 // WRITE_RX: word being assembled
    reg [RX_AW-1:0] wa;                            // WRITE_RX: rx_ram word address
    reg [TX_AW-1:0] wi;                            // READ_TX: tx_ram word address
    reg [135:0] snap;                              // GET_STATUS fields, taken at ACCEPT
    reg [31:0] active_frame_id, tx_bytes, rx_count, rx_written;
    reg [15:0] timing;
    reg        train, csi_loaded;
    reg [1:0]  rmode;  reg [7:0] riters;  reg [31:0] rlam;   // START_RX parameters, held for the run
    reg [2:0]  ccnt;  reg [1:0] ki;  reg [3:0] bc;   // SET_CSI: tap count (held for the core), tap index, byte-in-tap
    reg [95:0] csh;                                // SET_CSI: tap bytes shifted in, byte 0 first
    reg [1:0] tk;  reg [3:0] tb;                   // READ_TAPS response: tap index, byte-in-tap (counters, no divide/modulo)
    reg [319:0] tpr;                               // READ_TAPS: taps 0..3 fetched from tap_rdata

    // EVAL, in SPEC 8.4 order: opcode, frame_id, state, parameters
    wire core_run = (fsm_state == S_MAKE_TX) || (fsm_state == S_RUN_RX);
    reg id_ok, state_ok, arg_ok;
    // READ_TX range: offset, length multiples of 4, 4 <= length <= 512, offset + length <= tx_bytes
    wire [32:0] rd_end = {1'b0, pb[31:0]} + {17'd0, pb[47:32]};
    wire off_ok = (pb[1:0] == 2'd0) && (pb[33:32] == 2'd0) && (pb[47:32] >= 16'd4) && (pb[47:32] <= 16'd512) &&
                  (rd_end <= {1'b0, tx_bytes});
    // BEGIN_RX: sample_count == tx_len + 32, timing <= 16 or 0xFFFF with train and CAPS[0]
    wire brx_ok = (pb[31:0] == {2'd0, tx_bytes[31:2]} + 32'd32) &&
                  (pb[47:32] <= 16'd16 || (pb[47:32] == 16'hFFFF && train && CAPS[0]));
    // WRITE_RX: in-order offset, data length 4..512 multiple of 4, inside 4 * sample_count
    wire [15:0] wr_dl = req_len - 16'd4;
    wire [32:0] wr_end = {1'b0, rx_written} + {17'd0, wr_dl};
    wire wr_ok = (pb[31:0] == rx_written) && (wr_dl >= 16'd4) && (wr_dl <= 16'd512) && (wr_dl[1:0] == 2'd0) &&
                 (wr_end <= {1'b0, rx_count[29:0], 2'b00});
    // SET_CSI: CAPS[2], count 1..4, req_len = 1 + 12 * count
    wire csi_ok = CAPS[2] && (pb[7:0] >= 8'd1) && (pb[7:0] <= 8'd4) && (req_len == 16'd1 + 16'd12 * pb[2:0]);
    // START_RX: mode 0 always; mode 1 needs CAPS[2] (CG) + csi_loaded; mode 2 needs CAPS[1] (estimator) + train; mode>=1 needs lambda>0, iters 1..16
    wire srx_ok = (req_len == 16'd6) && (pb[7:0] <= 8'd2) &&
                  (pb[7:0] == 8'd0 ||
                   ((pb[7:0] == 8'd1 ? (CAPS[2] && csi_loaded) : (CAPS[1] && train)) &&
                    pb[47:16] != 32'd0 && pb[15:8] >= 8'd1 && pb[15:8] <= 8'd16));
    wire [2:0] tcnt = (tap_count > 8'd4) ? 3'd4 : tap_count[2:0];
    reg [7:0] ev_st;
    always @* begin
        case (req_opcode)
            OP_HELLO, OP_GET_STATUS, OP_ABORT: id_ok = (req_frame_id == 32'd0);
            OP_START_TX:                       id_ok = (req_frame_id != 32'd0);
            default:                           id_ok = (req_frame_id == active_frame_id);
        endcase
        case (req_opcode)
            OP_HELLO, OP_GET_STATUS, OP_ABORT: state_ok = 1'b1;
            OP_START_TX:                       state_ok = (fsm_state == S_IDLE);
            OP_READ_TX:                        state_ok = (fsm_state == S_TX_READY);
            OP_BEGIN_RX:                       state_ok = (fsm_state == S_TX_READY);
            OP_WRITE_RX:                       state_ok = (fsm_state == S_LOAD_RX);
            OP_COMMIT_RX:                      state_ok = (fsm_state == S_LOAD_RX) && (rx_written == {rx_count[29:0], 2'b00});
            OP_RELEASE, OP_READ_RESULT, OP_READ_TAPS: state_ok = (fsm_state == S_DONE);
            OP_SET_CSI, OP_START_RX:           state_ok = (fsm_state == S_RX_READY);
            default:                           state_ok = !core_run;
        endcase
        case (req_opcode)
            OP_HELLO, OP_GET_STATUS, OP_RELEASE, OP_ABORT, OP_COMMIT_RX, OP_READ_RESULT, OP_READ_TAPS: arg_ok = (req_len == 16'd0);
            OP_START_TX: arg_ok = (req_len == 16'd5) && (pb[31:0] != 32'd0) && (pb[39:33] == 7'd0) &&
                                  (!pb[32] || TRAIN_EN != 0);
            OP_READ_TX:  arg_ok = (req_len == 16'd6);
            OP_BEGIN_RX: arg_ok = (req_len == 16'd6) && brx_ok;
            OP_START_RX: arg_ok = srx_ok;
            OP_SET_CSI:  arg_ok = csi_ok;
            OP_WRITE_RX: arg_ok = (req_len >= 16'd4) && (req_len <= 16'd520);
            default:     arg_ok = 1'b0;
        endcase
        if (req_opcode == 8'd0 || req_opcode > OP_LAST) ev_st = ST_BAD_ARG;
        else if (!id_ok)                                ev_st = ST_BAD_FRAME_ID;
        else if (!state_ok)                             ev_st = core_run ? ST_BUSY : ST_BAD_STATE;
        else if (!arg_ok)                               ev_st = ST_BAD_ARG;
        else if (req_opcode == OP_READ_TX && !off_ok)   ev_st = ST_BAD_OFFSET;
        else if (req_opcode == OP_WRITE_RX && !wr_ok)   ev_st = ST_BAD_OFFSET;
        else                                            ev_st = ST_OK;
    end

    wire accept_ok = (ph == P_ACCEPT) && (st == ST_OK);

    assign state        = fsm_state;
    assign pl_raddr     = i[9:0];
    assign rsp_start    = (ph == P_RESPOND);       // P_IDLE only leaves when rsp_busy = 0
    assign req_ack      = (ph == P_RESPOND);
    assign rsp_opcode   = op | 8'h80;
    assign rsp_seq      = sq;
    assign rsp_frame_id = fid;
    assign rsp_len      = len;
    assign rb_valid     = (ph == P_STREAM);
    assign rb_last      = (ph == P_STREAM) && (i == len - 16'd1);

    assign core_abort    = accept_ok && (op == OP_ABORT);
    assign tx_start      = accept_ok && (op == OP_START_TX);
    assign tx_seed       = pb[31:0];               // sampled by the core only with tx_start
    assign tx_train      = pb[32];
    assign txr_addr      = wi;
    // WRITE_RX: byte b arrives at i = b + 1 (1-cycle pl_rdata); the 4th byte of each word at i = 8, 12, ...
    assign rxw_we        = (ph == P_WRITE) && (i >= 16'd8) && (i[1:0] == 2'd0);
    assign rxw_addr      = wa;
    assign rxw_wdata     = {pl_rdata, ww[31:8]};
    assign rx_start      = accept_ok && (op == OP_START_RX);
    assign rx_mode       = rx_start ? pb[1:0] : rmode;   // core samples these with rx_start; held for the run
    assign rx_timing     = timing;
    assign rx_train      = train;
    assign rx_max_iters  = rx_start ? pb[15:8] : riters;
    assign rx_lambda_q16 = rx_start ? pb[47:16] : rlam;
    // SET_CSI: payload byte n arrives at i = n + 1; the 12th byte of tap k (bc == 11) completes {Q, I, phase_inc, delay}
    wire [95:0] cw       = {pl_rdata, csh[95:8]};
    assign csi_we        = (ph == P_CSI) && (i >= 16'd2) && (bc == 4'd11);
    assign csi_idx       = ki;
    assign csi_wdata     = {cw[95:80], cw[79:64], cw[63:32], cw[15:0]};
    assign csi_count     = ccnt;
    assign tap_raddr     = i[1:0];                 // P_TAPS: address i, data captured one cycle later
    assign inject_err    = 1'b0;

    wire [1:0] bsel = i[1:0] - 2'd1;               // data byte j = i-5, j mod 4
    wire rd_beat = (ph == P_STREAM) && rb_ready && (op == OP_READ_TX) && (i >= 16'd5);
    wire [15:0] m16 = M, n16 = N, lcp16 = LCP;
    wire [255:0] res = {sync_offset, tap_count, cg_iters, flags, clip_rx, clip_tx, rx_cycles, tx_cycles, bit_errors, bits_checked};
    wire [79:0] tw = tpr[80*tk +: 80];             // READ_TAPS byte tb of tap tk
    always @* begin
        rb_data = 8'd0;
        if (i == 16'd0) rb_data = st;
        else if (op == OP_READ_TX) begin               // offset echo, then tx_ram bytes
            if (i <= 16'd4) rb_data = pb[8*(i-1) +: 8];
            else rb_data = wd[8*bsel +: 8];
        end
        else if (op == OP_HELLO) case (i)
            16'd1: rb_data = PROFILE_ID;   16'd2: rb_data = CAPS;
            16'd3: rb_data = m16[7:0];     16'd4: rb_data = m16[15:8];
            16'd5: rb_data = n16[7:0];     16'd6: rb_data = n16[15:8];
            16'd7: rb_data = lcp16[7:0];   16'd8: rb_data = lcp16[15:8];
            16'd9: rb_data = FS[7:0];      16'd10: rb_data = FS[15:8];
            16'd11: rb_data = FS[23:16];   16'd12: rb_data = FS[31:24];
            default: ;
        endcase
        else if (op == OP_READ_RESULT) rb_data = res[8*(i-1) +: 8];
        else if (op == OP_READ_TAPS) begin
            if (i == 16'd1) rb_data = {5'd0, tcnt};
            else if (tb < 16'd2) rb_data = tw[8*tb +: 8];
            else if (tb >= 16'd4) rb_data = tw[8*(tb-2) +: 8];   // bytes 2,3 are the reserved zeros
        end
        else if (op == OP_WRITE_RX) rb_data = rx_written[8*(i-1) +: 8];   // next_offset
        // GET_STATUS: state, active_frame_id, tx_bytes, rx_written, link_errors
        else if (i <= 16'd17) rb_data = snap[8*(i-1) +: 8];
    end

    always @(posedge clk) begin
        if (rst) begin
            ph <= P_IDLE; fsm_state <= S_IDLE; link_errors <= 32'd0; i <= 16'd0;
            st <= 8'd0; op <= 8'd0; sq <= 16'd0; len <= 16'd0; fid <= 32'd0; pb <= 48'd0; snap <= 136'd0;
            active_frame_id <= 32'd0; tx_bytes <= 32'd0; rx_count <= 32'd0; rx_written <= 32'd0;
            timing <= 16'd0; train <= 1'b0; csi_loaded <= 1'b0; rmode <= 2'd0; riters <= 8'd0; rlam <= 32'd0; tpr <= 320'd0; tk <= 2'd0; tb <= 4'd0; ccnt <= 3'd0; ki <= 2'd0; bc <= 4'd0; csh <= 96'd0; wd <= 32'd0; wi <= {TX_AW{1'b0}}; ww <= 32'd0; wa <= {RX_AW{1'b0}};
        end else begin
            if (link_err_in && link_errors != 32'hFFFF_FFFF) link_errors <= link_errors + 32'd1;
            if (tx_done && fsm_state == S_MAKE_TX) begin
                fsm_state <= S_TX_READY; tx_bytes <= {14'd0, tx_len, 2'b00};
            end
            if (rx_done && fsm_state == S_RUN_RX) fsm_state <= S_DONE;
            case (ph)
                P_IDLE: if (req_valid && !rsp_busy) begin i <= 16'd0; ph <= P_LOAD; end
                P_LOAD: begin                      // pl_raddr = i, pl_rdata is byte i-1
                    if (i != 16'd0) pb <= {pl_rdata, pb[47:8]};
                    i <= i + 16'd1;
                    if (i == 16'd6) ph <= P_EVAL;
                end
                P_EVAL: begin
                    st <= ev_st; op <= req_opcode; sq <= req_seq; fid <= req_frame_id;
                    len <= (ev_st != ST_OK) ? 16'd1 : (req_opcode == OP_HELLO) ? 16'd13 :
                           (req_opcode == OP_GET_STATUS) ? 16'd18 :
                           (req_opcode == OP_READ_TX) ? pb[47:32] + 16'd5 :
                           (req_opcode == OP_WRITE_RX) ? 16'd5 : (req_opcode == OP_READ_RESULT) ? 16'd33 :
                           (req_opcode == OP_READ_TAPS) ? 16'd2 + 16'd12 * tcnt : 16'd1;
                    ph <= P_ACCEPT;
                end
                P_ACCEPT: begin
                    snap <= {link_errors, rx_written, tx_bytes, active_frame_id, 5'd0, fsm_state};
                    if (st == ST_OK) case (op)
                        OP_READ_TX: wi <= pb[TX_AW+1:2];
                        OP_BEGIN_RX: begin
                            rx_count <= pb[31:0]; timing <= pb[47:32]; rx_written <= 32'd0; fsm_state <= S_LOAD_RX;
                        end
                        OP_WRITE_RX: begin wa <= pb[RX_AW+1:2]; i <= 16'd4; end
                        OP_COMMIT_RX: fsm_state <= S_RX_READY;
                        OP_START_RX: begin rmode <= pb[1:0]; riters <= pb[15:8]; rlam <= pb[47:16]; fsm_state <= S_RUN_RX; end
                        OP_READ_TAPS: i <= 16'd0;
                        OP_SET_CSI: begin ccnt <= pb[2:0]; ki <= 2'd0; bc <= 4'd0; i <= 16'd0; end
                        OP_START_TX: begin
                            active_frame_id <= fid; train <= pb[32]; csi_loaded <= 1'b0; fsm_state <= S_MAKE_TX;
                        end
                        OP_RELEASE, OP_ABORT: begin      // block spec: tx_bytes = 0 before the next frame's TX_READY (START_TX keeps it)
                            active_frame_id <= 32'd0; train <= 1'b0; tx_bytes <= 32'd0; rx_count <= 32'd0;
                            rx_written <= 32'd0; timing <= 16'd0; csi_loaded <= 1'b0; fsm_state <= S_IDLE;
                        end
                        default: ;
                    endcase
                    ph <= (st != ST_OK) ? P_RESPOND : (op == OP_WRITE_RX) ? P_WRITE : (op == OP_READ_TAPS) ? P_TAPS : (op == OP_SET_CSI) ? P_CSI : P_RESPOND;
                end
                P_WRITE: begin                     // pl_raddr = i; words are written by rxw_we above
                    ww <= {pl_rdata, ww[31:8]};
                    i <= i + 16'd1;
                    if (rxw_we) wa <= wa + 1'b1;
                    if (i == req_len) begin rx_written <= rx_written + req_len - 32'd4; ph <= P_RESPOND; end
                end
                P_TAPS: begin                      // tap_rdata: 1-cycle read latency [ASSUMPTION, to confirm with Khoi, SPEC_board_uart_ctrl_Thanh_v0.1.md sec 6]; tap_raddr = i; tap_rdata is tap i-1 one cycle later
                    if (i != 16'd0) tpr[80*(i[2:0]-3'd1) +: 80] <= tap_rdata;
                    i <= i + 16'd1;
                    if (i == 16'd4) ph <= P_RESPOND;
                end
                P_CSI: begin                       // pl_raddr = i; csi_we above fires on the last byte of each tap
                    csh <= cw;
                    i <= i + 16'd1;
                    if (i >= 16'd2) bc <= (bc == 4'd11) ? 4'd0 : bc + 4'd1;
                    if (csi_we) begin
                        ki <= ki + 2'd1;
                        if (ki + 3'd1 == ccnt) begin csi_loaded <= 1'b1; ph <= P_RESPOND; end
                    end
                end
                P_RESPOND: begin i <= 16'd0; tk <= 2'd0; tb <= 4'd0; ph <= P_STREAM; end
                P_STREAM: begin
                    // 1-cycle RAM: wd follows wi until the data starts; wi runs one word ahead of wd
                    if (i < 16'd5 || (rd_beat && bsel == 2'd3)) wd <= txr_rdata;
                    if (rd_beat && bsel == 2'd0) wi <= wi + 1'b1;
                    if (rb_ready) begin
                    i <= i + 16'd1;
                    if (op == OP_READ_TAPS && i >= 16'd2) begin   // tap byte accepted
                        tb <= (tb == 4'd11) ? 4'd0 : tb + 4'd1;
                        if (tb == 4'd11) tk <= tk + 2'd1;
                    end
                    if (rb_last) ph <= P_IDLE;
                    end
                end
                default: ph <= P_IDLE;
            endcase
        end
    end
endmodule
