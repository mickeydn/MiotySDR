/**
 * @file    test_print.h
 * @brief   TEST ONLY: print every PHY processing step to the ST-Link virtual
 *          COM port (115200 8N1), so the output can be pasted into the
 *          analysis scripts and checked against the ETSI test vector.
 */
#ifndef TEST_PRINT_H
#define TEST_PRINT_H

#include <stdint.h>
#include "radio_burst.h"

/**
 * @brief  Run the same steps as phy_encode() one at a time and print the
 *         result after each step. At the end the result is compared with
 *         the bursts phy_encode() produced, to show the printed steps are
 *         the ones that are actually transmitted.
 * @param  mpdu        MPDU to encode
 * @param  mpdu_len    MPDU length in bytes
 * @param  pattern     TSMA pattern index (0..7)
 * @param  sent        Bursts from phy_encode() for the same MPDU and pattern
 * @param  num_sent    Number of bursts in sent
 */
void test_print_phy_steps(const uint8_t *mpdu, uint8_t mpdu_len, uint8_t pattern,
                          const radio_burst_t *sent, uint16_t num_sent);

#endif /* TEST_PRINT_H */
