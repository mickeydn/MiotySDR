/**
 * @file    test_print.c
 * @brief   TEST ONLY: print every PHY processing step (see test_print.h).
 *
 * Output, one line per step (bits as hex, MSB first like bit_read()):
 *   PHY_PAYLOAD 186 <hex>        after phy_build_frame()
 *   WHITENED 186 <hex>           after phy_whiten_data()
 *   FEC 576 <hex>                after phy_fec_encode()
 *   INTERLEAVED 24 <hex>         after phy_interleave(), 5 bytes per burst (36 of 40 bits used)
 *   PILOT 24 <hex>               after radio_burst_add_pilot()
 *   MSK 24 <hex>                 after radio_burst_msk_precode()
 *   TSMA 24 <f>,<t_rb>;...       after tsma_apply(): frequency in Hz and T_RB in symbols per burst
 *   SAME_AS_PHY_ENCODE yes|no    the steps above give exactly what phy_encode() made
 */
#include "test_print.h"
#include <stdio.h>
#include <string.h>
#include "phy.h"
#include "tsma.h"

/* static, so the large buffers do not use the stack */
static uint8_t       phy_payload[TSUNBPHY_MAX_PSDU_LENGTH + TSUNBPHY_OVERHEAD];
static uint8_t       coded[TSUNBPHY_MAX_FEC_BYTES];
static radio_burst_t steps[TSUNBPHY_CORE_FRAME_BURSTS];

static void print_bytes(const char *name, uint16_t count, const uint8_t *data, uint16_t num_bytes){
    printf("%s %u ", name, count);
    for (uint16_t i = 0; i < num_bytes; i++){
        printf("%02x", data[i]);
    }
    printf("\r\n");
}

static void print_bursts(const char *name, const radio_burst_t *b, uint16_t n){
    printf("%s %u ", name, n);
    for (uint16_t s = 0; s < n; s++){
        for (uint8_t i = 0; i < sizeof(b[s].data); i++){
            printf("%02x", b[s].data[i]);
        }
    }
    printf("\r\n");
}

void test_print_phy_steps(const uint8_t *mpdu, uint8_t mpdu_len, uint8_t pattern,
                          const radio_burst_t *sent, uint16_t num_sent){
    uint16_t n = phy_num_bursts(mpdu_len);
    if (n > TSUNBPHY_CORE_FRAME_BURSTS){
        printf("TEST_PRINT only supports the core frame (24 bursts)\r\n");
        return;
    }
    memset(steps, 0, sizeof(steps));      // so the empty pilot field prints as 0

    // 1) build frame
    uint16_t bits = phy_build_frame(mpdu, mpdu_len, phy_payload);
    uint8_t payload_crc = phy_payload[TSUNBPHY_PAYLOAD_CRC_POS];
    print_bytes("PHY_PAYLOAD", bits, phy_payload, (bits + 7u) / 8u);

    // 2) whitening
    phy_whiten_data(phy_payload, bits);
    print_bytes("WHITENED", bits, phy_payload, (bits + 7u) / 8u);

    // 3) FEC
    uint16_t coded_bits = phy_fec_encode(phy_payload, bits, coded);
    print_bytes("FEC", coded_bits, coded, (coded_bits + 7u) / 8u);

    // 4) interleaver
    phy_interleave(coded, coded_bits, steps);
    print_bursts("INTERLEAVED", steps, n);

    // 5) pilot
    for (uint16_t s = 0; s < n; s++){
        radio_burst_add_pilot(&steps[s], s);
    }
    print_bursts("PILOT", steps, n);

    // 6) MSK precoding
    for (uint16_t s = 0; s < n; s++){
        radio_burst_msk_precode(&steps[s]);
    }
    print_bursts("MSK", steps, n);

    // 7) TSMA
    tsma_apply(steps, n, pattern, payload_crc);
    printf("TSMA %u ", n);
    for (uint16_t s = 0; s < n; s++){
        printf("%lu,%u;", (unsigned long)steps[s].freq_hz, steps[s].t_rb);
    }
    printf("\r\n");

    // the printed steps must give exactly what phy_encode() made
    uint8_t same = (num_sent == n);
    for (uint16_t s = 0; same && s < n; s++){
        same = (memcmp(steps[s].data, sent[s].data, sizeof(steps[s].data)) == 0) &&
               (steps[s].freq_hz == sent[s].freq_hz) && (steps[s].t_rb == sent[s].t_rb);
    }
    printf("SAME_AS_PHY_ENCODE %s\r\n", same ? "yes" : "no");
}
