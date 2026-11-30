module top (
    input  wire        sys_clk,
    inout  wire [15:0] gpio,
    input  wire        uart_rx,
    output wire        uart_tx
);

    Gowin_EMPU_Top u_mcu (
        .sys_clk   (sys_clk),
        .reset_n   (1'b1),
        .gpio      (gpio),
        .uart0_rxd (uart_rx),
        .uart0_txd (uart_tx)
    );

endmodule