#ifndef TEST_LOSS_H
#define TEST_LOSS_H

#include <stdint.h>
#include "radio_burst.h"

/** @brief Removes num_drop random bursts and adds their t_rb to the previous burst. */
uint16_t test_loss_drop_bursts(radio_burst_t *bursts, uint16_t num_bursts, uint16_t num_drop);

#endif
