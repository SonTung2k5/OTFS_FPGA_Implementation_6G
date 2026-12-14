// Async-assert, sync-deassert reset synchronizer. rst is active high.
module reset_sync (
    input  clk,
    input  rst_n_async,
    output rst
);
    reg q1, q2;
    always @(posedge clk or negedge rst_n_async)
        if (!rst_n_async) begin q1 <= 1'b0; q2 <= 1'b0; end
        else begin q1 <= 1'b1; q2 <= q1; end
    assign rst = ~q2;
endmodule
