#define GPIO_EN 0x40010010
#define GPIO 0x40010004
#define GPIO_IN ((volatile uint32_t *)0x40010000)

void delay(volatile unsigned int count) {
  while (count--) {
    __asm__("nop");
  }
}

int ld_app_main() {
  volatile int *en = (volatile int *)(GPIO_EN);
  volatile int *gpio = (volatile int *)(GPIO);
  *en = (*en) | 1;
  while (1) {
    delay(2000000);
    *gpio = (*gpio) | 1;
    delay(2000000);
    *gpio = (*gpio) ^ 1;
  }
  return 0;
}