#ifndef AES_H
#define AES_H

#include <stdint.h>

extern const uint8_t sbox[256];
extern const uint8_t inv_sbox[256];
extern const uint8_t rcon[11];
extern const uint8_t nist_key[16];

int addroundkey(uint8_t state[4][4], uint8_t r_key[4][4]);
int subbytes(uint8_t state[4][4], const uint8_t sbox[256]);
int shiftrows(uint8_t state[4][4]);
uint8_t xtime(uint8_t data);
uint8_t mixcolumns(uint8_t state[4][4]);

int invshiftrows(uint8_t state[4][4]);
int invsubbytes(uint8_t state[4][4], const uint8_t inv_sbox[256]);
int invmixcolumns(uint8_t state[4][4]);

void key_expansion(const uint8_t mkey[16], uint8_t w[44][4]);
int aes_encrypt(uint8_t state[4][4]);
int aes_decrypt(uint8_t state[4][4]);

void counter_init(void);
int counter_append(void);
int h_cal(uint8_t h[16]);
int gctr_cal(uint32_t initial_counter, uint32_t len, const uint8_t iv[12],
             const uint8_t *in, uint8_t *out);
int gf128_mul(uint8_t X[16], uint8_t Y[16], uint8_t out[16]);
void ghash_update(uint8_t Y[16], uint8_t H[16], const uint8_t *data,
                  uint32_t len);
int aes_gcm_encrypt(const uint8_t iv[12], const uint8_t *aad, uint32_t aad_len,
                    const uint8_t *pt, uint32_t pt_len, uint8_t *ct,
                    uint8_t tag[16]);
int aes_gcm_decrypt(const uint8_t iv[12], const uint8_t *aad, uint32_t aad_len,
                    const uint8_t *ct, uint32_t ct_len,
                    const uint8_t expected_tag[16], uint8_t *pt);

#endif
