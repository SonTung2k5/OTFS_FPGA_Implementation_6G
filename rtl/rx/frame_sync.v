// Finds where a burst starts in rx_ram from its 16 training pulses, 256 samples apart (spec 8.5).
// The exact integer form of sync() in model/estimator.py, in iq16 LSB:
//   E(d) = sum over k = 0..15 of |y[256k + d]|^2
//   W    = sum over k = 0..15, d = 64..95 of |y[256k + d]|^2       (noise only)
// offset = first d in 0..16 with 16*E(d) > 3*W and E(d) > 256. No such d: fail.
module frame_sync (
    input             clk,
    input             rst,
    input             start,
    output            busy,
    output reg        done,
    // rx_ram read port
    output     [11:0] r_raddr,
    input      [31:0] r_rdata,
    // result, valid from done until the next start
    output reg [4:0]  offset,
    output reg        fail
);
    reg        run, noise;                 // noise: summing W, before the search
    reg [4:0]  d;                          // offset under test
    reg [9:0]  cnt;                        // reads issued in this sum
    reg        v1, v2;                     // read data, then its square, is valid
    reg [30:0] ii, qq;
    reg [40:0] acc;                        // W <= 512 * 2^31
    reg [42:0] thr;                        // 3 * W

    wire signed [15:0] i = r_rdata[15:0];
    wire signed [15:0] q = r_rdata[31:16];
    wire [9:0] len   = noise ? 10'd512 : 10'd16;
    wire       issue = run && cnt != len;
    wire       summed = run && !issue && !v1 && !v2;
    wire       hit   = {acc, 4'b0} > thr && acc > 256;

    assign busy    = run || done;
    assign r_raddr = {cnt[3:0], noise ? {3'b010, cnt[8:4]} : {3'b000, d}};    // {k, d}

    always @(posedge clk) begin
        done <= 1'b0;
        v1   <= issue;
        v2   <= v1;
        ii   <= i * i;
        qq   <= q * q;
        if (v2)    acc <= acc + ii + qq;
        if (issue) cnt <= cnt + 1'b1;

        if (rst) begin
            run <= 1'b0;
            v1  <= 1'b0;
            v2  <= 1'b0;
        end else if (!busy) begin
            if (start) begin
                run   <= 1'b1;
                noise <= 1'b1;
                cnt   <= 0;
                acc   <= 0;
            end
        end else if (summed) begin
            cnt <= 0;
            acc <= 0;
            if (noise) begin
                thr   <= acc * 3;
                noise <= 1'b0;
                d     <= 0;
            end else if (hit || d == 5'd16) begin
                offset <= d;
                fail   <= !hit;
                run    <= 1'b0;
                done   <= 1'b1;
            end else
                d <= d + 1'b1;
        end
    end
endmodule
