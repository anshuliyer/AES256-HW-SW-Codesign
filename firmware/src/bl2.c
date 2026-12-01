#include "../include/aes.h"
#include "../include/uart.h"
#include <stdbool.h>
#include <stdint.h>

#define GPIO_EN 0x40010010
#define GPIO 0x40010004
#define GPIO_IN ((volatile uint32_t *)0x40010000)
extern uint8_t _ld_app_begin[];
extern uint8_t _ld_app_end[];
void delay(volatile unsigned int count) {
  while (count--) {
    __asm__("nop");
  }
}

int fw_fetch(void) {
  while (uart_rd_byte() != 0x02) {
  }

  uint8_t lo = uart_rd_byte();
  uint8_t hi = uart_rd_byte();
  uint16_t len = (uint16_t)lo | ((uint16_t)hi << 8);

  uint32_t max_len =
      (uint32_t)((uintptr_t)_ld_app_end - (uintptr_t)_ld_app_begin);
  if (len == 0 || len > max_len) {
    return -1;
  }

  for (uint16_t i = 0; i < len; i++) {
    _ld_app_begin[i] = uart_rd_byte();
  }

  if (uart_rd_byte() != 0x03) {
    return -2;
  }

  return (int)len;
}
int jump_to_fw() {
  uint32_t *vtable = (uint32_t *)(_ld_app_begin);
  uint32_t app_msp = vtable[0];
  uint32_t app_rst = vtable[1];
  __asm__ volatile("cpsid i" ::: "memory");
  (*(volatile uint32_t *)0xE000ED08) = (uint32_t)(_ld_app_begin);
  __asm__ volatile("dsb 0xF" ::: "memory");
  __asm__ volatile("isb 0xF" ::: "memory");
  __asm__ volatile("msr msp, %0 \n\t"
                   "cpsie i     \n\t"
                   "bx %1       \n\t"
                   :
                   : "r"(app_msp), "r"(app_rst)
                   : "memory");

  while (1) {
  }

  return 0;
}
int decrypt_fw(int len) {
  int block_sz = (len / 16);
  uint8_t state[4][4] = {0};
  uint8_t payload[16] = {0};
  for (int i = 0; i < block_sz; i++) {
    for (int t = 0; t < 16; t++) {
      payload[t] = _ld_app_begin[16 * i + t];
    }
    for (int j = 0; j <= 3; j++) {
      for (int k = 0; k <= 3; k++) {
        state[k][j] = payload[4 * j + k];
      }
    }
    aes_decrypt(state);
    for (int j = 0; j <= 3; j++) {
      for (int k = 0; k <= 3; k++) {
        _ld_app_begin[16 * i + 4 * j + k] = state[k][j];
      }
    }
  }
  return 0;
}
int bl2(void) {
  uart_init(234);
  delay(2000000);
  post_string("Bl2 with aes encryption\n\0");
  delay(2000000);
  delay(2000000);
  post_string("Send Away\n\0");
  int len = fw_fetch();
  post_string("Loaded App recieved\n\0");
  delay(2000000);
  post_string("decrypting fw via aes128\n\0");
  decrypt_fw(len);
  post_string("firmware decrypted\n\0");
  delay(2000000);
  post_string("jumping to fw\n\0");
  delay(2000000);
  jump_to_fw();
  while (1) {
    post_string("....\n\0");
    delay(100000);
  }
  return 0;
}
