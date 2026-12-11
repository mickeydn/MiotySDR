/**
 * @file    test_loss.c
 * @brief   TEST ONLY: random burst loss, see test_loss.h.
 */
#include "test_loss.h"
#include "tsunb_defs.h"
#include "stm32wl3x_hal.h"
#include <stdio.h>
#include <stdlib.h>

uint16_t test_loss_drop_bursts(radio_burst_t *bursts, uint16_t num_bursts, uint16_t num_drop){
    static uint8_t seeded = 0;
    uint8_t drop[TSUNBPHY_CORE_FRAME_BURSTS] = {0};    // 1 = this burst is removed

    if (num_drop == 0 || num_drop >= num_bursts || num_bursts > TSUNBPHY_CORE_FRAME_BURSTS){
        return num_bursts;
    }

    // seed once with the time of the first uplink (depends on when the button is pressed)
    if (!seeded){
        srand(HAL_GetTick());
        seeded = 1;
    }

    // pick num_drop different bursts at random
    uint16_t picked = 0;
    while (picked < num_drop){
        uint16_t s = (uint16_t)(rand() % num_bursts);
        if (!drop[s]){
            drop[s] = 1;
            picked++;
        }
    }

    // move the kept bursts to the front; the time of a removed burst goes to the burst before it
    uint16_t out = 0;
    printf("LOSS %u:", num_drop);
    for (uint16_t s = 0; s < num_bursts; s++){
        if (drop[s]){
            printf(" %u", s + 1u);
            if (out > 0){
                bursts[out - 1].t_rb += bursts[s].t_rb;
            }
            continue;
        }
        bursts[out++] = bursts[s];
    }
    printf("\r\n");

    bursts[out - 1].t_rb = 0;    // the last burst sent has no next burst
    return out;
}
