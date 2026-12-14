// Angle and length of a complex number (CORDIC, 24 steps): angle = atan2(y, x), 2^32 = one full turn.
// mag = K * sqrt(x^2 + y^2) with K = 1.646760; the user puts K into its own threshold.
// done pulses 25 cycles after start; the outputs hold until the next start. x = y = 0 gives mag 0.
module vec_angle (
    input                    clk,
    input                    rst,
    input                    start,
    output                   busy,
    output reg               done,
    input      signed [36:0] x,
    input      signed [36:0] y,
    output reg [31:0]        angle,      // read as signed: -half turn .. +half turn
    output     [38:0]        mag
);
    // atan(2^-i) in 2^-32 turns
    function [31:0] atan(input [4:0] i);
        case (i)
            5'd0:  atan = 32'd536870912;
            5'd1:  atan = 32'd316933406;
            5'd2:  atan = 32'd167458907;
            5'd3:  atan = 32'd85004756;
            5'd4:  atan = 32'd42667331;
            5'd5:  atan = 32'd21354465;
            5'd6:  atan = 32'd10679838;
            5'd7:  atan = 32'd5340245;
            5'd8:  atan = 32'd2670163;
            5'd9:  atan = 32'd1335087;
            5'd10: atan = 32'd667544;
            5'd11: atan = 32'd333772;
            5'd12: atan = 32'd166886;
            5'd13: atan = 32'd83443;
            5'd14: atan = 32'd41722;
            5'd15: atan = 32'd20861;
            5'd16: atan = 32'd10430;
            5'd17: atan = 32'd5215;
            5'd18: atan = 32'd2608;
            5'd19: atan = 32'd1304;
            5'd20: atan = 32'd652;
            5'd21: atan = 32'd326;
            5'd22: atan = 32'd163;
            default: atan = 32'd81;
        endcase
    endfunction

    reg               run;
    reg        [4:0]  i;
    reg signed [58:0] u, v;              // 20 fraction bits keep short vectors accurate

    wire signed [58:0] x0 = {{2{x[36]}}, x, 20'd0};
    wire signed [58:0] y0 = {{2{y[36]}}, y, 20'd0};
    wire signed [58:0] us = u >>> i;
    wire signed [58:0] vs = v >>> i;

    assign busy = run || done;
    assign mag  = u[58:20];

    always @(posedge clk) begin
        done <= 1'b0;
        if (rst) run <= 1'b0;
        else if (!busy) begin
            if (start) begin             // turn the left half plane by half a turn first
                run   <= 1'b1;
                i     <= 0;
                u     <= x[36] ? -x0 : x0;
                v     <= x[36] ? -y0 : y0;
                angle <= {x[36], 31'd0};
            end
        end else if (run) begin          // rotate until v = 0
            u     <= v[58] ? u - vs : u + vs;
            v     <= v[58] ? v + us : v - us;
            angle <= v[58] ? angle - atan(i) : angle + atan(i);
            i     <= i + 1'b1;
            if (i == 5'd23) begin
                run  <= 1'b0;
                done <= 1'b1;
            end
        end
    end
endmodule
