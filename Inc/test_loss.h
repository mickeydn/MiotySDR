/**
 * @file    test_loss.h
 * @brief   TEST ONLY: remove random radio bursts from a frame before it is
 *          transmitted, to emulate bursts lost to noise or collisions.
 *          The receiver should still decode the frame when up to about half
 *          of the bursts are lost (Fraunhofer PHY whitepaper p.17, Fig. 25 p.48).
 */
#ifndef TEST_LOSS_H
#define TEST_LOSS_H

#include <stdint.h>
#include "radio_burst.h"

/**
 * @brief  Remove num_drop randomly chosen bursts from the frame.
 *         The remaining bursts keep their original timing: the T_RB of a
 *         removed burst is added to the burst before it, so the radio is just
 *         silent where the removed burst would have been.
 *         Prints the removed burst numbers (1..num_bursts) to the terminal.
 * @param  bursts      Bursts from phy_encode(), compacted in place
 * @param  num_bursts  Number of bursts in the frame (max one core frame)
 * @param  num_drop    Number of bursts to remove (0 = none)
 * @retval Number of bursts left to transmit. If num_drop is 0 or not smaller
 *         than num_bursts, nothing is removed and num_bursts is returned.
 */
uint16_t test_loss_drop_bursts(radio_burst_t *bursts, uint16_t num_bursts, uint16_t num_drop);

#endif /* TEST_LOSS_H */
