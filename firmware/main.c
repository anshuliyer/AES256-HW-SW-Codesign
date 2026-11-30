#include <stdint.h>
#include "crypto_test.h"
#define GPIO_EN 0x40010010
#define GPIO 0x40010004
#define GPIO_IN ((volatile uint32_t *)0x40010000)
#define CLZ_ACCEL (*(volatile uint32_t *)0x40002400)

void delay(volatile unsigned int count) {
  while (count--) {
    __asm__("nop");
  }
}

int main(void) {
  volatile int *en = (volatile int *)(GPIO_EN);
  volatile int *gpio = (volatile int *)(GPIO);
  *en = (*en) | 1;
  while (1) {
    if (test_crypto() != 0) {
      *gpio = (*gpio) & 0;
    } else {
      *gpio = (*gpio) | 1;
    }
  }
  return 0;
}
