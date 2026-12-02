#include "aes.h"
#include "delay.h"
#include "otp.h"
#include "uart.h"
#include <stdbool.h>
#include <stdint.h>

#define GPIO_EN 0x40010010
#define GPIO 0x40010004
#define GPIO_IN ((volatile uint32_t *)0x40010000)
extern uint8_t _ld_app_begin[];
extern uint8_t _ld_app_end[];
extern uint8_t _app_stage_begin[];
extern uint8_t _app_stage_end[];

int fw_fetch(void) {
  while (uart_rd_byte() != 0x02) {
  }

  uint8_t lo = uart_rd_byte();
  uint8_t hi = uart_rd_byte();
  uint16_t len = (uint16_t)lo | ((uint16_t)hi << 8);

  uint32_t max_len =
      (uint32_t)((uintptr_t)_app_stage_end - (uintptr_t)_app_stage_begin);
  if (len == 0 || len > max_len) {
    return -1;
  }

  for (uint16_t i = 0; i < len; i++) {
    _app_stage_begin[i] = uart_rd_byte();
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

int auth_payload(int len) {
  uint8_t iv[12] = {0};
  if (len < 28) {
    return 1;
  }
  int ct_len = len - 28;
  uint8_t tag[16] = {0};
  uint8_t *ct = _app_stage_begin + 12;
  for (int i = 0; i <= 11; i++) {
    iv[i] = _app_stage_begin[i];
  }
  for (int i = (12 + ct_len); i <= (27 + ct_len); i++) {
    tag[i - 12 - ct_len] = _app_stage_begin[i];
  }
  return (
      aes_gcm_decrypt(iv, (uint8_t *)(0), 0, ct, ct_len, tag, _ld_app_begin));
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
  if (is_secure_boot_enabled()) {
    post_string("decrypting fw via aes128\n\0");
    if (auth_payload(len) != 0) {
      post_string("corrupted fw\n\0");
      while (1) {
        post_string("spinning forever\n\0");
      }
    } else {
      delay(2000000);
      post_string("jumping to fw\n\0");
      delay(2000000);
      jump_to_fw();
    }
  } else {
    post_string("SB NOT Enabled\n\0");
    while (1) {
      post_string(".\n\0");
    }
  }
  while (1) {
    post_string("....\n\0");
    delay(100000);
  }
  return 0;
}
