#ifndef OTP_H
#define OTP_H

#include <stdint.h>

uint8_t rd_otp(uint8_t ctrl);
uint8_t is_uart_enabled(void);
uint8_t is_secure_boot_enabled(void);

#endif
