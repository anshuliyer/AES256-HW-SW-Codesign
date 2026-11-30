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

#endif
