#include "aes.h"

const uint8_t payload[] = {
#embed "../../bins/payload.bin"
};
const uint8_t expected[4][4] = {{0x69, 0x6a, 0xd8, 0x70},
                                {0xc4, 0x7b, 0xcd, 0xb4},
                                {0xe0, 0x04, 0xb7, 0xc5},
                                {0xd8, 0x30, 0x80, 0x5a}};
int test_crypto() {
  uint8_t state[4][4] = {0};
  for (int i = 0; i <= 3; i++) {
    for (int j = 0; j <= 3; j++) {
      state[j][i] = payload[4 * i + j];
    }
  }
  aes_encrypt(state);
  for (int i = 0; i <= 3; i++) {
    for (int j = 0; j <= 3; j++) {
      if (expected[i][j] != state[i][j]) {
        return 1;
      }
    }
  }
  return 0;
}