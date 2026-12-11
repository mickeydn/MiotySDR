#ifndef PHY_H
#define PHY_H

#include <stdint.h>
#include "radio_burst.h"
#include "tsunb_defs.h"

#define TSUNBPHY_CRC8_POLY          0x9B

#define TSUNBPHY_CRC8_INIT			0xFF

#define TSUNBPHY_WHITEN_INIT		0x1FF

#define TSUNBPHY_HEADER_CRC_POS		0

#define TSUNBPHY_PAYLOAD_CRC_POS	1
#define TSUNBPHY_PAYLOAD_CRC_BITS	8

#define TSUNBPHY_PAYLOAD_PSI_POS	2
#define TSUNBPHY_PAYLOAD_PSI_BITS	8
#define TSUNBPHY_PAYLOAD_DATA_POS	3

#define TSUNBPHY_MMODE_DUMMY			0

#define TSUNBPHY_HEADER_BITS        24
#define TSUNBPHY_MMODE_BITS         2
#define TSUNBPHY_MIN_PSDU_LENGTH    20
#define TSUNBPHY_MAX_PSDU_LENGTH    255

#define TSUNBPHY_FEC_RATE           3
#define TSUNBPHY_FEC_TAIL_BITS      6
#define TSUNBPHY_FEC_POLY_G1        0x6D
#define TSUNBPHY_FEC_POLY_G2        0x53
#define TSUNBPHY_FEC_POLY_G3        0x5F

#define TSUNBPHY_OVERHEAD           4
#define TSUNBPHY_MAX_FEC_BYTES      777
#define TSUNBPHY_MAX_BURSTS         259

#define TSUNBPHY_ILV_INIT_SHIFT     48

/** @brief MPDU -> radio bursts (CRC, whitening, FEC, interleaving, pilots, TSMA). Returns number of bursts. */
uint16_t phy_encode(radio_burst_t* const bursts, const uint8_t* const mpdu, uint8_t mpdu_len, uint8_t tsma_pattern);

uint16_t phy_build_frame(const uint8_t* const mpdu, uint8_t mpdu_len, uint8_t* const phy_payload);

uint8_t phy_crc8(const uint8_t* const data, uint16_t num_bits);

void phy_whiten_data(uint8_t* const data, uint16_t num_bits);

uint16_t phy_fec_encode(const uint8_t* const input, uint16_t num_bits, uint8_t* const output);

void phy_interleave(const uint8_t* const coded, uint16_t num_bits, radio_burst_t* const bursts);

uint16_t phy_num_bursts(uint8_t mpdu_len);

#endif
