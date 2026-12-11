#ifndef TRX_MRSUBG_H
#define TRX_MRSUBG_H

#include <stdint.h>
#include "radio_burst.h"

#define TSUNBTRX_SYMBOL_RATE        2380
#define TSUNBTRX_FREQ_DEV_HZ        595
#define TSUNBTRX_TX_POWER_DBM       14
#define TSUNBTRX_CHANNEL_BW_HZ      100000
#define TSUNBTRX_DATARATE_M         14336
#define TSUNBTRX_SYMBOL_RATE_MILLI  2380371
#define TSUNBTRX_TIMER_HZ           1000000
#define TSUNBTRX_FRAME_LEAD_US      1000

#define TSUNBTRX_TX_STARTUP_US      1090

void trx_mrsubg_init(void);

/** @brief Sends the bursts one by one, spaced by t_rb symbols. */
uint8_t trx_mrsubg_transmit(const radio_burst_t* const bursts, uint16_t num_bursts);

#endif
