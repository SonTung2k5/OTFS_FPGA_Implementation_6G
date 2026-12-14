// Scalar divider for the CG detector (spec 8.8): q = num / den in unsigned Q16.16, the k format of vec_alu.
// num and den have the same scale. num is a sum of squares, so never negative.
// err = 1 (and q = 0) when den <= 0 or the quotient does not fit in 32 bits. q and err hold until the next start.
// One bit per cycle.
//
// Arithmetic that model/fixed.py must copy bit for bit:  q = (num * 65536) // den   (rounded down)
module fixed_div (
    input                    clk,
    input                    rst,
    input                    start,
    output                   busy,
    output                   done,
    input      signed [63:0] num,
    input      signed [63:0] den,
    output reg        [31:0] q,
    output reg               err
);
    localparam IDLE = 2'd0, RUN = 2'd1, DONE = 2'd2;

    reg [1:0]  state;
    reg [4:0]  cnt;
    reg [63:0] rem, d;
    reg [15:0] low;                       // bits of num not used yet, then zeros

    // true for den <= 0 too; otherwise 32 quotient bits are enough
    wire        bad  = (num >>> 16) >= den;
    wire [63:0] next = {rem[62:0], low[15]};      // rem < d < 2^63, so nothing is lost
    wire        fits = next >= d;

    assign busy = state != IDLE;
    assign done = state == DONE;

    always @(posedge clk) begin
        if (rst) state <= IDLE;
        else case (state)
            IDLE: if (start) begin
                err   <= bad;
                state <= bad ? DONE : RUN;
                q     <= 0;
                cnt   <= 0;
                rem   <= num >>> 16;
                low   <= num[15:0];
                d     <= den;
            end
            RUN: begin
                rem <= fits ? next - d : next;
                low <= low << 1;
                q   <= {q[30:0], fits};
                cnt <= cnt + 1'b1;
                if (&cnt) state <= DONE;
            end
            default: state <= IDLE;
        endcase
    end
endmodule
