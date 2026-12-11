#ifndef BIT_ACCESS_H
#define BIT_ACCESS_H

#include <stdint.h>

uint8_t bit_read(const uint8_t *data, uint16_t bit_idx);

void bit_write(uint8_t* const data, uint16_t bit_idx, uint8_t bit);

uint8_t bit_parity(uint8_t register_value);

#endif
