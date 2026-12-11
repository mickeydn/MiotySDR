#include "tsma.h"

static const uint8_t tsma_c_rb[TSUNBTSMA_PATTERNS][TSUNBPHY_CORE_FRAME_BURSTS] = {
    { 5, 21, 13,  6, 22, 14,  1, 17,  9,  0, 16,  8,  7, 23, 15,  4, 20, 12,  3, 19, 11,  2, 18, 10},
    { 4, 20, 12,  1, 17,  9,  0, 16,  8,  6, 22, 14,  7, 23, 15,  2, 18, 10,  5, 21, 13,  3, 19, 11},
    { 4, 20, 12,  3, 19, 11,  6, 22, 14,  7, 23, 15,  0, 16,  8,  5, 21, 13,  2, 18, 10,  1, 17,  9},
    { 6, 22, 14,  2, 18, 10,  7, 23, 15,  0, 16,  8,  1, 17,  9,  4, 20, 12,  5, 21, 13,  3, 19, 11},
    { 7, 23, 15,  4, 20, 12,  3, 19, 11,  2, 18, 10,  6, 22, 14,  0, 16,  8,  1, 17,  9,  5, 21, 13},
    { 3, 19, 11,  6, 22, 14,  2, 18, 10,  0, 16,  8,  7, 23, 15,  1, 17,  9,  4, 20, 12,  5, 21, 13},
    { 3, 19, 11,  1, 17,  9,  5, 21, 13,  7, 23, 15,  0, 16,  8,  2, 18, 10,  6, 22, 14,  4, 20, 12},
    { 0, 16,  8,  6, 22, 14,  3, 19, 11,  2, 18, 10,  4, 20, 12,  7, 23, 15,  5, 21, 13,  1, 17,  9},
};

static const uint16_t tsma_t_rb[TSUNBTSMA_PATTERNS][TSUNBPHY_CORE_FRAME_BURSTS - 1] = {
    {330, 387, 388, 330, 387, 354, 330, 387, 356, 330, 387, 432, 330, 387, 352, 330, 387, 467, 330, 387, 620, 330, 387},
    {330, 387, 435, 330, 387, 409, 330, 387, 398, 330, 387, 370, 330, 387, 361, 330, 387, 472, 330, 387, 522, 330, 387},
    {330, 387, 356, 330, 387, 439, 330, 387, 413, 330, 387, 352, 330, 387, 485, 330, 387, 397, 330, 387, 444, 330, 387},
    {330, 387, 352, 330, 387, 382, 330, 387, 381, 330, 387, 365, 330, 387, 595, 330, 387, 604, 330, 387, 352, 330, 387},
    {330, 387, 380, 330, 387, 634, 330, 387, 360, 330, 387, 393, 330, 387, 352, 330, 387, 373, 330, 387, 490, 330, 387},
    {330, 387, 364, 330, 387, 375, 330, 387, 474, 330, 387, 355, 330, 387, 478, 330, 387, 464, 330, 387, 513, 330, 387},
    {330, 387, 472, 330, 387, 546, 330, 387, 501, 330, 387, 356, 330, 387, 359, 330, 387, 359, 330, 387, 364, 330, 387},
    {330, 387, 391, 330, 387, 468, 330, 387, 512, 330, 387, 543, 330, 387, 354, 330, 387, 391, 330, 387, 368, 330, 387},
};

int8_t tsma_carrier_offset(uint8_t payload_crc){
    uint8_t v_co = payload_crc >> 1;

    return (int8_t)(v_co % TSUNBTSMA_N_CO) - (TSUNBTSMA_N_CO / 2);
}

uint32_t tsma_burst_freq(uint8_t c_rb, int8_t c_rf){
    int32_t steps = (int32_t)(c_rb - TSUNBTSMA_CENTER_CARRIER + c_rf);
    int32_t freq_offset_mhz = steps * TSUNBTSMA_B_C0_MILLIHZ;

    int32_t freq_offset_hz = freq_offset_mhz >= 0 ? (freq_offset_mhz + 500) / 1000 : (freq_offset_mhz - 500) / 1000;

    return (int32_t)TSUNBTSMA_FC_HZ + freq_offset_hz;
}

void tsma_apply(radio_burst_t* const bursts, uint16_t num_bursts,
                uint8_t pattern, uint8_t payload_crc){
    if (pattern >= TSUNBTSMA_PATTERNS) {
        return;
    }
    int8_t c_rf = tsma_carrier_offset(payload_crc);

    for (uint8_t s = 0; s < TSUNBPHY_CORE_FRAME_BURSTS; s++) {
        bursts[s].freq_hz = tsma_burst_freq(tsma_c_rb[pattern][s], c_rf);

        if (s < TSUNBPHY_CORE_FRAME_BURSTS - 1) {
            bursts[s].t_rb = tsma_t_rb[pattern][s];
        }
    }

    bursts[num_bursts - 1].t_rb = 0;
}
