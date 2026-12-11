#ifndef RADIO_BURST_H
#define RADIO_BURST_H

#include <stdint.h>

typedef struct{
    uint32_t freq_hz;
    uint8_t data[5];
    uint16_t t_rb;
} radio_burst_t;

void radio_burst_msk_precode(radio_burst_t* const burst);

void radio_burst_add_pilot(radio_burst_t* const burst, uint16_t burst_idx);

uint16_t phy_ilv_subpacket(uint16_t bit_idx, uint16_t num_bursts);

uint8_t phy_ilv_position(uint16_t subpacket, uint8_t rank);

#endif
