// CRC-32/ISO-HDLC (reflected, poly 0xEDB88320, init/xorout 0xFFFFFFFF), one byte per en cycle.
// rst and clear both set state to 0xFFFFFFFF; clear wins over en in the same cycle.
module crc32 (input clk, input rst, input clear, input en, input [7:0] data, output [31:0] crc);
    reg [31:0] state;
    reg [31:0] nxt;
    integer k;

    always @* begin
        nxt = state ^ {24'd0, data};
        for (k = 0; k < 8; k = k + 1)
            nxt = nxt[0] ? (nxt >> 1) ^ 32'hEDB88320 : (nxt >> 1);
    end

    always @(posedge clk)
        if (rst || clear) state <= 32'hFFFFFFFF;
        else if (en)      state <= nxt;

    assign crc = ~state;
endmodule
