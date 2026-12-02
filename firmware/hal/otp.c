#include "otp.h"
#define GPIO_BASE 0x40010000UL
#define GPIO_DATA (*(volatile uint32_t *)(GPIO_BASE + 0x00))
#define GPIO_DATAOUT (*(volatile uint32_t *)(GPIO_BASE + 0x04))
#define GPIO_OUTENSET (*(volatile uint32_t *)(GPIO_BASE + 0x10))
#define GPIO_OUTENCLR (*(volatile uint32_t *)(GPIO_BASE + 0x14))
void delayotp(volatile unsigned int count) {
  while (count--) {
    __asm__("nop");
  }
}
typedef enum {
  UART_EN = 0,
  SB_EN = 1,
} OTP;

uint8_t rd_otp(uint8_t ctrl) {
  GPIO_OUTENSET = GPIO_OUTENSET | 0X0E;
  GPIO_DATAOUT = ((ctrl & 0x07) << 1);
  delayotp(100000);
  return GPIO_DATA & 1;
}

uint8_t is_uart_enabled() {
  OTP otp = UART_EN;
  return rd_otp(otp);
}

uint8_t is_secure_boot_enabled() {
  OTP otp = SB_EN;
  return rd_otp(otp);
}