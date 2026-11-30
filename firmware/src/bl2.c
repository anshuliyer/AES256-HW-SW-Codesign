#include <stdint.h>
#include "crypto_decrypt_test.h"

#define GPIO_EN 0x40010010
#define GPIO 0x40010004
#define GPIO_IN ((volatile uint32_t *)0x40010000)

void delay(volatile unsigned int count) {
  while (count--) {
    __asm__("nop");
  }
}

int bl2(void) {
  volatile int *en = (volatile int *)(GPIO_EN);
  volatile int *gpio = (volatile int *)(GPIO);
  *en = (*en) | 1;
  while (1) {
    if (test_crypto_decrypt()) {
      *gpio = (*gpio) & 0;
    } else {
      *gpio = (*gpio) | 1;
    }
  }
  return 0;
}
