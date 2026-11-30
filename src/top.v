module top (
    input  wire        sys_clk,
    inout  wire [15:0] gpio      // top-level external port
);

    // --------------------------------------------------------
    Gowin_EMPU_Top u_mcu (
        .sys_clk         (sys_clk),
        .reset_n         (1'b1),
        .gpio            (gpio)
    );

endmodule