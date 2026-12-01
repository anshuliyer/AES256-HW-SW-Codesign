#ifndef UART_H
#define UART_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define UART0_BASE 0x40004000UL
#define UART0_DATA (*(volatile uint32_t *)(UART0_BASE + 0x00))
#define UART0_STATE (*(volatile uint32_t *)(UART0_BASE + 0x04))
#define UART0_CTRL (*(volatile uint32_t *)(UART0_BASE + 0x08))
#define UART0_INTCLEAR (*(volatile uint32_t *)(UART0_BASE + 0x0C))
#define UART0_BAUDDIV (*(volatile uint32_t *)(UART0_BASE + 0x10))

#define UART_BAUD_115200 234

void uart_init(uint32_t baud_divider);
char uart_read(void);
int uart_write(char in);
int uart_write_to_dest(uint8_t *buff, int buff_sz);
uint8_t uart_rd_byte(void);
int post_string(char *input);

#define rd() uart_read()
#define wr(ch) uart_write(ch)

#ifdef __cplusplus
}
#endif

#endif
