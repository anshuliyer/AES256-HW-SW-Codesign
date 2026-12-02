module top (
    input  wire sys_clk,
    input  wire uart_rx,
    output wire uart_tx,
    output wire led
);
    wire [15:0] gpioin;
    wire [15:0] gpioout;
    wire [15:0] gpioouten;
    wire [2:0]  ctrl;
    wire        status;

    assign led    = gpioout[0];
    assign ctrl   = gpioout[3:1];
    assign gpioin = {15'b0, status};

    otp_controller otp1 (
        .ctrl (ctrl),
        .sbit (status)
    );

    Gowin_EMPU_Top mcu (
        .sys_clk   (sys_clk),
        .gpioin    (gpioin),
        .gpioout   (gpioout),
        .gpioouten (gpioouten),
        .uart0_rxd (uart_rx),
        .uart0_txd (uart_tx),
        .reset_n   (1'b1)
    );

endmodule
