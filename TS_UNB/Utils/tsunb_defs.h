/**
 * @file    tsunb_defs.h
 * @brief   Shared TS-UNB constants (ETSI TS 103 357-2) used by more than one module.
 *
 * Keeping them here lets every module include this file instead of another
 * module's header, so the module dependencies only point downwards:
 * App -> PHY -> TSMA / radio_burst / bit_access, and App -> TRX driver.
 */
#ifndef TSUNB_DEFS_H
#define TSUNB_DEFS_H

/* Radio-burst structure (Table 4-72, p.66): DATA_A(12) | pilot(12) | DATA_B(12) */
#define TSUNBPHY_TOTAL_SYMBOLS_BURST     36
#define TSUNBPHY_SYMBOLS_PER_HALF_BURST  12
#define TSUNBPHY_PILOT_BITS              12
#define TSUNBPHY_DATABITS_BURST          24

/* Core frame (p.66, 83) */
#define TSUNBPHY_CORE_FRAME_BURSTS       24
#define TSUNBPHY_FRAME_FIRST_HALF        288     /* bits in the first half of the frame (24 * 12) */

/* EU1 channel centre frequency, carrier 12 (p.96) */
#define TSUNBTSMA_FC_HZ                  868180000UL

#endif /* TSUNB_DEFS_H */
