// LMMSE detector by conjugate gradient (spec 8.8). Solves (C^H C + lambda) u = C^H y on the delay-time grid,
// before the RX FFT: y is read from grid_ram, u is written over it. The RX FFT then gives the symbols.
//
//   r = C^H y;  p = r;  u = 0;  rho = rho0 = |r|^2          rho0 = 0: stop, u = 0
//   repeat up to max_iters times:
//     t = C p;  q = C^H t;  q = q + lambda*p
//     alpha = rho / Re(p^H q);  u = u + alpha*p;  r = r - alpha*q;  rho_new = |r|^2
//     stop if rho_new <= rho0 >> 20                         residual below 1/1000
//     beta = rho_new / rho;  p = r + beta*p;  rho = rho_new
//
// Rounding is the one of chan_apply, vec_alu and fixed_div; |.|^2 and p^H q are exact (F36).
// fail = 1 (CG_FAIL) on a division error or any saturation; the loop stops there. iters = completed rounds.
// Inputs stay stable while busy. max_iters >= 1, tap_count 1..4, every delay <= LCP.
module cg_solver #(
    parameter M   = 16,
    parameter N   = 8,
    parameter LCP = 2
) (
    input                        clk,
    input                        rst,
    input                        start,
    output                       busy,
    output                       done,
    input      [15:0]            data_start,   // 0, or 4096 with training
    input      [31:0]            lambda,       // Q16.16
    input      [7:0]             max_iters,
    input      [2:0]             tap_count,
    output     [1:0]             tap_raddr,
    input      [79:0]            tap_rdata,
    output     [$clog2(M*N)-1:0] g_raddr,      // grid_ram, 1-cycle read
    input      [47:0]            g_rdata,
    output                       g_we,
    output     [$clog2(M*N)-1:0] g_waddr,
    output     [47:0]            g_wdata,
    output reg [7:0]             iters,
    output reg                   fail
);
    localparam MN = M*N, GW = $clog2(MN);
    localparam IDLE = 4'd0,
               B    = 4'd1,        // r = C^H y          chan_apply
               INIT = 4'd2,        // p = r, u = 0, rho  vector pass
               RHO0 = 4'd3,
               FWD  = 4'd4,        // t = C p            chan_apply
               ADJ  = 4'd5,        // q = C^H t          chan_apply
               LAM  = 4'd6,        // q = q + lambda*p   vector pass
               DIVA = 4'd7,        // alpha
               UPU  = 4'd8,        // u = u + alpha*p    vector pass
               UPR  = 4'd9,        // r = r - alpha*q    vector pass
               TEST = 4'd10,
               DIVB = 4'd11,       // beta
               UPP  = 4'd12,       // p = r + beta*p     vector pass
               DONE = 4'd13;

    reg [3:0] state;
    reg       go;                                 // first cycle of a state
    reg signed [63:0] rho, rho0, acc;             // acc = last |r|^2 or p^H q

    wire is_chan = state == B || state == FWD || state == ADJ;
    wire is_div  = state == DIVA || state == DIVB;
    wire is_pass = state == INIT || state == LAM || state == UPU || state == UPR || state == UPP;

    assign busy = state != IDLE;
    assign done = state == DONE;

    // ---------------------------------------------------------------- working vectors
    wire [GW-1:0] ch_raddr, ch_waddr;
    wire [47:0]   ch_wdata, r_q, p_q, q_q, t_q, z;
    wire          ch_we, ch_done, ch_sat, z_we, z_sat;
    reg  [GW-1:0] i, o;                           // vector pass: read and write index
    wire [GW-1:0] p_raddr = state == FWD ? ch_raddr : i;

    frame_ram #(.DEPTH(MN), .WIDTH(48)) r_ram (.clk(clk), .a_we(state == B ? ch_we : z_we && state == UPR),
        .a_addr(state == B ? ch_waddr : o), .a_wdata(state == B ? ch_wdata : z), .a_rdata(),
        .b_addr(i), .b_rdata(r_q));
    frame_ram #(.DEPTH(MN), .WIDTH(48)) p_ram (.clk(clk), .a_we(z_we && (state == INIT || state == UPP)),
        .a_addr(o), .a_wdata(z), .a_rdata(), .b_addr(p_raddr), .b_rdata(p_q));
    frame_ram #(.DEPTH(MN), .WIDTH(48)) q_ram (.clk(clk), .a_we(state == ADJ ? ch_we : z_we && state == LAM),
        .a_addr(state == ADJ ? ch_waddr : o), .a_wdata(state == ADJ ? ch_wdata : z), .a_rdata(),
        .b_addr(i), .b_rdata(q_q));
    frame_ram #(.DEPTH(MN), .WIDTH(48)) t_ram (.clk(clk), .a_we(state == FWD && ch_we),
        .a_addr(ch_waddr), .a_wdata(ch_wdata), .a_rdata(), .b_addr(ch_raddr), .b_rdata(t_q));

    assign g_raddr = state == B ? ch_raddr : i;
    assign g_we    = z_we && (state == INIT || state == UPU);
    assign g_waddr = o;
    assign g_wdata = state == INIT ? 48'd0 : z; // khoi tao u = 0

    // ---------------------------------------------------------------- channel
    chan_apply #(.M(M), .N(N), .LCP(LCP)) u_chan (.clk(clk), .rst(rst), .start(go && is_chan), .busy(),
        .done(ch_done), .adj(state != FWD), .data_start(data_start), .tap_count(tap_count),
        .tap_raddr(tap_raddr), .tap_rdata(tap_rdata), .x_raddr(ch_raddr),
        .x_rdata(state == B ? g_rdata : state == FWD ? p_q : t_q),
        .y_we(ch_we), .y_waddr(ch_waddr), .y_wdata(ch_wdata), .sat_pulse(ch_sat));

    // ---------------------------------------------------------------- vector pass: z = a +- k*b and its dot product
    reg         run, v1;
    reg  [47:0] p2, p3;                           // p, lined up with z
    wire        pass_done, div_done, div_err;
    wire [31:0] quot;
    wire signed [63:0] dot;

    vec_alu u_alu (.clk(clk), .rst(rst), .sub(state == UPR), .s_valid(v1), // thuc hien m = a+-kb, sub = 0/1
        .k(state == INIT ? 32'd0 : state == LAM ? lambda : quot),
        .a(state == LAM ? q_q : state == UPU ? g_rdata : r_q),
        .b(state == UPR ? q_q : state == INIT ? r_q : p_q),     // INIT: k = 0, p_ram is still empty
        .m_valid(z_we), .m_data(z), .sat_pulse(z_sat));

    complex_mac u_dot (.clk(clk), .rst(rst), .conj(1'b1), .s_valid(z_we), .s_first(o == 0), .s_last(&o), // thuc hien sigma ab, sigma conj(a)b
        .a(state == LAM ? p3 : z), .b(z), .m_valid(pass_done), .m_re(dot), .m_im());

    fixed_div u_div (.clk(clk), .rst(rst), .start(go && is_div), .busy(), .done(div_done), //  q = num/den = 32 bit
        .num(state == DIVA ? rho : acc), .den(state == DIVA ? acc : rho), .q(quot), .err(div_err));

    // ---------------------------------------------------------------- sequence
    wire step_done = is_chan ? ch_done : is_pass ? pass_done : is_div ? div_done : 1'b1;

    always @(posedge clk) begin
        p2 <= p_q;
        p3 <= p2;
        if (pass_done) acc <= dot;
        if (rst) begin
            state <= IDLE;
            go    <= 1'b0;
            run   <= 1'b0;
            v1    <= 1'b0;
        end else begin
            go <= 1'b0;
            v1 <= run;
            if (go && is_pass) begin
                run <= 1'b1;
                i   <= 0;
                o   <= 0;
            end else begin
                if (run)  begin i <= i + 1'b1; if (&i) run <= 1'b0; end
                if (z_we) o <= o + 1'b1;
            end
            if (ch_sat || z_sat || (is_div && div_done && div_err)) fail <= 1'b1;

            if (state == IDLE) begin
                if (start) begin
                    state <= B;
                    go    <= 1'b1;
                    iters <= 0;
                    fail  <= 1'b0;
                end
            end else if (step_done) begin
                go <= 1'b1;
                case (state)
                    B:    state <= INIT;
                    INIT: state <= RHO0;
                    RHO0: begin
                        rho   <= acc;
                        rho0  <= acc;
                        state <= (acc == 0 || fail) ? DONE : FWD;
                    end
                    FWD:  state <= ADJ;
                    ADJ:  state <= LAM;
                    LAM:  state <= DIVA;
                    DIVA: state <= div_err ? DONE : UPU;
                    UPU:  state <= UPR;
                    UPR: begin
                        iters <= iters + 1'b1;
                        state <= TEST;
                    end
                    TEST: state <= (fail || acc <= (rho0 >>> 20) || iters == max_iters) ? DONE : DIVB;
                    DIVB: begin
                        rho   <= acc;
                        state <= div_err ? DONE : UPP;
                    end
                    UPP:  state <= FWD;
                    default: begin state <= IDLE; go <= 1'b0; end
                endcase
            end
        end
    end
endmodule
