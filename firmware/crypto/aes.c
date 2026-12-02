
void *memset(void *s, int c, unsigned long n) {
  unsigned char *p = (unsigned char *)s;
  while (n--)
    *p++ = (unsigned char)c;
  return s;
}
#include "aes.h"
uint32_t counter;
uint8_t h[16] = {0};
const uint8_t sbox[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b,
    0xfe, 0xd7, 0xab, 0x76, 0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0,
    0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0, 0xb7, 0xfd, 0x93, 0x26,
    0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2,
    0xeb, 0x27, 0xb2, 0x75, 0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0,
    0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84, 0x53, 0xd1, 0x00, 0xed,
    0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f,
    0x50, 0x3c, 0x9f, 0xa8, 0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5,
    0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2, 0xcd, 0x0c, 0x13, 0xec,
    0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14,
    0xde, 0x5e, 0x0b, 0xdb, 0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c,
    0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79, 0xe7, 0xc8, 0x37, 0x6d,
    0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f,
    0x4b, 0xbd, 0x8b, 0x8a, 0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e,
    0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e, 0xe1, 0xf8, 0x98, 0x11,
    0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f,
    0xb0, 0x54, 0xbb, 0x16,
};

const uint8_t inv_sbox[256] = {
    0x52, 0x09, 0x6a, 0xd5, 0x30, 0x36, 0xa5, 0x38, 0xbf, 0x40, 0xa3, 0x9e,
    0x81, 0xf3, 0xd7, 0xfb, 0x7c, 0xe3, 0x39, 0x82, 0x9b, 0x2f, 0xff, 0x87,
    0x34, 0x8e, 0x43, 0x44, 0xc4, 0xde, 0xe9, 0xcb, 0x54, 0x7b, 0x94, 0x32,
    0xa6, 0xc2, 0x23, 0x3d, 0xee, 0x4c, 0x95, 0x0b, 0x42, 0xfa, 0xc3, 0x4e,
    0x08, 0x2e, 0xa1, 0x66, 0x28, 0xd9, 0x24, 0xb2, 0x76, 0x5b, 0xa2, 0x49,
    0x6d, 0x8b, 0xd1, 0x25, 0x72, 0xf8, 0xf6, 0x64, 0x86, 0x68, 0x98, 0x16,
    0xd4, 0xa4, 0x5c, 0xcc, 0x5d, 0x65, 0xb6, 0x92, 0x6c, 0x70, 0x48, 0x50,
    0xfd, 0xed, 0xb9, 0xda, 0x5e, 0x15, 0x46, 0x57, 0xa7, 0x8d, 0x9d, 0x84,
    0x90, 0xd8, 0xab, 0x00, 0x8c, 0xbc, 0xd3, 0x0a, 0xf7, 0xe4, 0x58, 0x05,
    0xb8, 0xb3, 0x45, 0x06, 0xd0, 0x2c, 0x1e, 0x8f, 0xca, 0x3f, 0x0f, 0x02,
    0xc1, 0xaf, 0xbd, 0x03, 0x01, 0x13, 0x8a, 0x6b, 0x3a, 0x91, 0x11, 0x41,
    0x4f, 0x67, 0xdc, 0xea, 0x97, 0xf2, 0xcf, 0xce, 0xf0, 0xb4, 0xe6, 0x73,
    0x96, 0xac, 0x74, 0x22, 0xe7, 0xad, 0x35, 0x85, 0xe2, 0xf9, 0x37, 0xe8,
    0x1c, 0x75, 0xdf, 0x6e, 0x47, 0xf1, 0x1a, 0x71, 0x1d, 0x29, 0xc5, 0x89,
    0x6f, 0xb7, 0x62, 0x0e, 0xaa, 0x18, 0xbe, 0x1b, 0xfc, 0x56, 0x3e, 0x4b,
    0xc6, 0xd2, 0x79, 0x20, 0x9a, 0xdb, 0xc0, 0xfe, 0x78, 0xcd, 0x5a, 0xf4,
    0x1f, 0xdd, 0xa8, 0x33, 0x88, 0x07, 0xc7, 0x31, 0xb1, 0x12, 0x10, 0x59,
    0x27, 0x80, 0xec, 0x5f, 0x60, 0x51, 0x7f, 0xa9, 0x19, 0xb5, 0x4a, 0x0d,
    0x2d, 0xe5, 0x7a, 0x9f, 0x93, 0xc9, 0x9c, 0xef, 0xa0, 0xe0, 0x3b, 0x4d,
    0xae, 0x2a, 0xf5, 0xb0, 0xc8, 0xeb, 0xbb, 0x3c, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2b, 0x04, 0x7e, 0xba, 0x77, 0xd6, 0x26, 0xe1, 0x69, 0x14, 0x63,
    0x55, 0x21, 0x0c, 0x7d,
};

const uint8_t rcon[11] = {0x00, 0x01, 0x02, 0x04, 0x08, 0x10,
                          0x20, 0x40, 0x80, 0x1b, 0x36};

const uint8_t nist_key[16] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
                              0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};

const uint8_t polynomial = 0x1B;

int addroundkey(uint8_t state[4][4], uint8_t r_key[4][4]) {
  for (int i = 0; i <= 3; i++) {
    for (int j = 0; j <= 3; j++) {
      state[i][j] = state[i][j] ^ r_key[i][j];
    }
  }
  return 0;
}

int subbytes(uint8_t state[4][4], const uint8_t sbox[256]) {
  for (int i = 0; i <= 3; i++) {
    for (int j = 0; j <= 3; j++) {
      state[i][j] = sbox[state[i][j]];
    }
  }
  return 0;
}

int shiftrows(uint8_t state[4][4]) {
  uint8_t temp[4] = {0};
  for (int i = 0; i <= 3; i++) {
    for (int k = 0; k < 4; k++) {
      temp[k] = state[i][k];
    }
    for (int j = 0; j <= 3; j++) {
      state[i][j] = temp[(j + i) % 4];
    }
  }
  return 0;
}

uint8_t xtime(uint8_t data) {
  if ((data & (1 << 7)) == 0) {
    return (data << 1);
  }
  return ((data << 1) ^ polynomial);
}

uint8_t mixcolumns(uint8_t state[4][4]) {
  uint8_t temp[4] = {0};
  for (int i = 0; i <= 3; i++) {
    for (int k = 0; k <= 3; k++) {
      temp[k] = state[k][i];
    }
    for (int j = 0; j <= 3; j++) {
      state[j][i] = xtime(temp[j]) ^
                    (xtime(temp[((j + 1) % 4)]) ^ (temp[((j + 1) % 4)])) ^
                    (temp[(j + 2) % 4]) ^ (temp[(j + 3) % 4]);
    }
  }
  return 0;
}

void key_expansion(const uint8_t mkey[16], uint8_t w[44][4]) {
  uint8_t temp[4];

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      w[i][j] = mkey[4 * i + j];
    }
  }

  for (int i = 4; i < 44; i++) {
    for (int k = 0; k < 4; k++) {
      temp[k] = w[i - 1][k];
    }
    if (i % 4 == 0) {
      uint8_t t0 = temp[0];
      temp[0] = temp[1];
      temp[1] = temp[2];
      temp[2] = temp[3];
      temp[3] = t0;

      for (int k = 0; k < 4; k++) {
        temp[k] = sbox[temp[k]];
      }

      temp[0] ^= rcon[i / 4];
    }

    for (int k = 0; k < 4; k++) {
      w[i][k] = w[i - 4][k] ^ temp[k];
    }
  }
}

int aes_encrypt(uint8_t state[4][4]) {
  uint8_t w[44][4];
  key_expansion(nist_key, w);

  uint8_t r_key[11][4][4];
  for (int k = 0; k <= 10; k++) {
    for (int i = 0; i <= 3; i++) {
      for (int j = 0; j <= 3; j++) {
        r_key[k][i][j] = w[(4 * k) + j][i];
      }
    }
  }

  addroundkey(state, r_key[0]);

  for (int i = 1; i <= 9; i++) {
    subbytes(state, sbox);
    shiftrows(state);
    mixcolumns(state);
    addroundkey(state, r_key[i]);
  }

  subbytes(state, sbox);
  shiftrows(state);
  addroundkey(state, r_key[10]);

  return 0;
}
int invshiftrows(uint8_t state[4][4]) {
  uint8_t temp[4] = {0};
  for (int i = 0; i <= 3; i++) {
    for (int k = 0; k < 4; k++) {
      temp[k] = state[i][k];
    }
    for (int j = 0; j <= 3; j++) {
      state[i][j] = temp[(j - i + 4) % 4];
    }
  }
  return 0;
}

int invsubbytes(uint8_t state[4][4], const uint8_t invsbox[256]) {
  for (int i = 0; i <= 3; i++) {
    for (int j = 0; j <= 3; j++) {
      state[i][j] = invsbox[state[i][j]];
    }
  }
  return 0;
}

static inline uint8_t gfm(uint8_t x, uint8_t c) {
  uint8_t x2 = xtime(x);
  uint8_t x4 = xtime(x2);
  uint8_t x8 = xtime(x4);
  uint8_t res = 0;
  if (c & 1)
    res ^= x;
  if (c & 2)
    res ^= x2;
  if (c & 4)
    res ^= x4;
  if (c & 8)
    res ^= x8;
  return res;
}

int invmixcolumns(uint8_t state[4][4]) {
  for (int c = 0; c < 4; c++) {
    uint8_t a = state[0][c];
    uint8_t b = state[1][c];
    uint8_t d = state[2][c];
    uint8_t e = state[3][c];

    state[0][c] = gfm(a, 0x0e) ^ gfm(b, 0x0b) ^ gfm(d, 0x0d) ^ gfm(e, 0x09);
    state[1][c] = gfm(a, 0x09) ^ gfm(b, 0x0e) ^ gfm(d, 0x0b) ^ gfm(e, 0x0d);
    state[2][c] = gfm(a, 0x0d) ^ gfm(b, 0x09) ^ gfm(d, 0x0e) ^ gfm(e, 0x0b);
    state[3][c] = gfm(a, 0x0b) ^ gfm(b, 0x0d) ^ gfm(d, 0x09) ^ gfm(e, 0x0e);
  }
  return 0;
}

int aes_decrypt(uint8_t state[4][4]) {
  uint8_t w[44][4];
  key_expansion(nist_key, w);
  uint8_t r_key[11][4][4];
  for (int k = 0; k <= 10; k++) {
    for (int i = 0; i <= 3; i++) {
      for (int j = 0; j <= 3; j++) {
        r_key[k][i][j] = w[(4 * k) + j][i];
      }
    }
  }

  addroundkey(state, r_key[10]);

  for (int i = 9; i >= 1; i--) {
    invshiftrows(state);
    invsubbytes(state, inv_sbox);
    addroundkey(state, r_key[i]);
    invmixcolumns(state);
  }

  invshiftrows(state);
  invsubbytes(state, inv_sbox);
  addroundkey(state, r_key[0]);

  return 0;
}

void counter_init(void) { counter = 1; }

int counter_append(void) {
  if (counter != 0xFFFFFFFF) {
    counter = counter + 1;
    return 0;
  } else {
    return 1;
  }
}

int h_cal(uint8_t h[16]) {
  uint8_t h_int[4][4] = {0};
  aes_encrypt(h_int);
  for (int i = 0; i <= 3; i++) {
    for (int j = 0; j <= 3; j++) {
      h[4 * i + j] = h_int[j][i];
    }
  }
  return 0;
}

int gctr_cal(uint32_t initial_counter, uint32_t len, const uint8_t iv[12],
             const uint8_t *in, uint8_t *out) {
  uint32_t ctr = initial_counter;
  uint32_t offset = 0;
  uint8_t cb[16];
  uint8_t state[4][4];
  uint8_t ks[16];
  for (int i = 0; i <= 11; i++) {
    cb[i] = iv[i];
  }
  while (offset < len) {
    for (int i = 12; i <= 15; i++) {
      cb[i] = (uint8_t)((ctr >> (8 * (15 - i))) & 0xFF);
    }
    for (int i = 0; i <= 3; i++) {
      for (int j = 0; j <= 3; j++) {
        state[i][j] = cb[4 * j + i];
      }
    }
    aes_encrypt(state);
    for (int i = 0; i <= 3; i++) {
      for (int j = 0; j <= 3; j++) {
        ks[4 * j + i] = state[i][j];
      }
    }
    uint32_t chunk = (16 > (len - offset)) ? (len - offset) : 16;
    for (uint32_t k = 0; k < chunk; k++) {
      out[offset + k] = in[offset + k] ^ ks[k];
    }
    offset = offset + chunk;
    ctr = ctr + 1;
  }
  return 0;
}

int gf128_mul(uint8_t X[16], uint8_t Y[16], uint8_t out[16]) {
  uint8_t Z[16] = {0};
  uint8_t V[16];
  int lsb = 0;
  unsigned int byte_idx;
  unsigned int bit_idx;
  uint8_t tiny_lsb;
  uint8_t temp_byte;
  for (int i = 0; i <= 15; i++) {
    V[i] = Y[i];
  }
  for (int d = 0; d <= 127; d++) {
    byte_idx = d / 8;
    bit_idx = 7 - (d % 8);
    if (X[byte_idx] & (1 << bit_idx)) {
      for (int j = 0; j <= 15; j++) {
        Z[j] = Z[j] ^ V[j];
      }
    }
    lsb = V[15] & 1;
    tiny_lsb = 0;
    temp_byte = 0;
    for (int i = 0; i <= 15; i++) {
      temp_byte = V[i];
      V[i] = (V[i] >> 1) | (tiny_lsb << 7);
      if ((temp_byte & 0x01) == 1) {
        tiny_lsb = 1;
      } else {
        tiny_lsb = 0;
      }
    }
    if (lsb == 1) {
      V[0] = V[0] ^ (0xE1);
    }
  }
  for (int i = 0; i <= 15; i++) {
    out[i] = Z[i];
  }
  return 0;
}

void ghash_update(uint8_t Y[16], uint8_t H[16], const uint8_t *data,
                  uint32_t len) {
  uint32_t offset = 0;
  while (offset < len) {
    uint32_t chunk = (16 > (len - offset)) ? (len - offset) : 16;
    for (uint32_t k = 0; k < chunk; k++) {
      Y[k] ^= data[offset + k];
    }
    gf128_mul(Y, H, Y);
    offset += chunk;
  }
}

static void pack_be32(uint8_t out[4], uint32_t val) {
  out[0] = (uint8_t)((val >> 24) & 0xFF);
  out[1] = (uint8_t)((val >> 16) & 0xFF);
  out[2] = (uint8_t)((val >> 8) & 0xFF);
  out[3] = (uint8_t)(val & 0xFF);
}

static void ghash_finalize(uint8_t Y[16], uint8_t H[16], const uint8_t *aad,
                           uint32_t aad_len, const uint8_t *ct,
                           uint32_t ct_len) {
  for (int i = 0; i < 16; i++) {
    Y[i] = 0;
  }
  ghash_update(Y, H, aad, aad_len);
  ghash_update(Y, H, ct, ct_len);

  uint8_t len_block[16];
  pack_be32(&len_block[0], aad_len >> 29);
  pack_be32(&len_block[4], aad_len << 3);
  pack_be32(&len_block[8], ct_len >> 29);
  pack_be32(&len_block[12], ct_len << 3);
  ghash_update(Y, H, len_block, 16);
}

int aes_gcm_encrypt(const uint8_t iv[12], const uint8_t *aad, uint32_t aad_len,
                    const uint8_t *pt, uint32_t pt_len, uint8_t *ct,
                    uint8_t tag[16]) {
  uint8_t H[16];
  uint8_t Y[16];

  h_cal(H);
  gctr_cal(2, pt_len, iv, pt, ct);
  ghash_finalize(Y, H, aad, aad_len, ct, pt_len);
  gctr_cal(1, 16, iv, Y, tag);
  return 0;
}

int aes_gcm_decrypt(const uint8_t iv[12], const uint8_t *aad, uint32_t aad_len,
                    const uint8_t *ct, uint32_t ct_len,
                    const uint8_t expected_tag[16], uint8_t *pt) {
  uint8_t H[16];
  uint8_t Y[16];
  uint8_t computed_tag[16];

  h_cal(H);
  ghash_finalize(Y, H, aad, aad_len, ct, ct_len);
  gctr_cal(1, 16, iv, Y, computed_tag);

  uint8_t diff = 0;
  for (int i = 0; i < 16; i++) {
    diff |= computed_tag[i] ^ expected_tag[i];
  }
  if (diff != 0) {
    return 1;
  }

  gctr_cal(2, ct_len, iv, ct, pt);
  return 0;
}
