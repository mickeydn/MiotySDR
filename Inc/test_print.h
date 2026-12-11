#ifndef TEST_PRINT_H
#define TEST_PRINT_H

#include <stdint.h>
#include "radio_burst.h"

/** @brief Prints each PHY step over UART and checks the result against phy_encode. */
void test_print_phy_steps(const uint8_t *mpdu, uint8_t mpdu_len, uint8_t pattern,
                          const radio_burst_t *sent, uint16_t num_sent);

#endif
