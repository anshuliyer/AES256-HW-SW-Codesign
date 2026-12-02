#include "uart.h"
#include "aes.h"
#include "crypto_decrypt_test.h"

static const uint8_t expected[4][4] = {{0x00, 0x44, 0x88, 0xcc},
                                       {0x11, 0x55, 0x99, 0xdd},
                                       {0x22, 0x66, 0xaa, 0xee},
                                       {0x33, 0x77, 0xbb, 0xff}};

int test_crypto_decrypt(void) {
  uint8_t payload[16];
  uart_init(234);
  uart_write_to_dest(payload, 16);
  uint8_t state[4][4] = {0};
  for (int i = 0; i <= 3; i++) {
    for (int j = 0; j <= 3; j++) {
      state[j][i] = payload[4 * i + j];
    }
  }
  aes_decrypt(state);
  for (int i = 0; i <= 3; i++) {
    for (int j = 0; j <= 3; j++) {
      if (expected[i][j] != state[i][j]) {
        return 1;
      }
    }
  }
  return 0;
}
