#include "uart.h"

void uart_init(uint32_t baud_divider) {
    UART0_BAUDDIV = baud_divider; // Set baud clock divider (234 for 115200 @ 27MHz)
    UART0_CTRL    = 0x03;         // Enable TX (bit 0) and RX (bit 1)
}

char uart_read(void) {
    // Wait while receive buffer is empty (RXBF == 0)
    while ((UART0_STATE & 0x02) == 0) {
    }
    return (char)(UART0_DATA & 0xFF);
}

int uart_write(char in) {
    // Wait while transmit buffer is full (TXBF == 1)
    while ((UART0_STATE & 0x01) == 1) {
    }
    UART0_DATA = (uint32_t)in;
    return 0;
}
