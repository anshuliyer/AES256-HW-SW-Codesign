#include "uart.h"

void uart_init(uint32_t baud_divider) {
  UART0_BAUDDIV = baud_divider;
  UART0_CTRL = 0x03;
}

char uart_read(void) {
  while ((UART0_STATE & 0x02) == 0) {
  }
  return (char)(UART0_DATA & 0xFF);
}

int uart_write(char in) {
  while ((UART0_STATE & 0x01) == 1) {
  }
  UART0_DATA = (uint32_t)in;
  return 0;
}

int uart_write_to_dest(uint8_t *buff, int buff_sz) {
  for (int i = 0; i < buff_sz; i++) {
    while ((UART0_STATE & 0x02) == 0) {
    }
    *(buff + i) = (uint8_t)(UART0_DATA & 0xFF);
  }
  return 0;
}
