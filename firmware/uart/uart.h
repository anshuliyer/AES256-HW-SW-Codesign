#ifndef UART_H
#define UART_H

#ifdef __cplusplus
extern "C" {
#endif

/* Bare-metal fixed-width integer types */
#ifndef _UINT32_T_DECLARED
typedef unsigned int       uint32_t;
typedef unsigned short     uint16_t;
typedef unsigned char      uint8_t;
typedef signed int         int32_t;
#define _UINT32_T_DECLARED
#endif

/* Gowin EMPU (Cortex-M3) UART0 Register Map */
#define UART0_BASE         0x40004000UL
#define UART0_DATA         (*(volatile uint32_t *)(UART0_BASE + 0x00))
#define UART0_STATE        (*(volatile uint32_t *)(UART0_BASE + 0x04))
#define UART0_CTRL         (*(volatile uint32_t *)(UART0_BASE + 0x08))
#define UART0_INTCLEAR     (*(volatile uint32_t *)(UART0_BASE + 0x0C))
#define UART0_BAUDDIV      (*(volatile uint32_t *)(UART0_BASE + 0x10))

/* Default Baud Rate Divisor: 27MHz / 115200 = 234 */
#define UART_BAUD_115200   234

/* Driver API */
void uart_init(uint32_t baud_divider);
char uart_read(void);
int  uart_write(char in);

/* Aliases matching rd() and wr() */
#define rd()               uart_read()
#define wr(ch)             uart_write(ch)

#ifdef __cplusplus
}
#endif

#endif /* UART_H */
