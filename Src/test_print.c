#include "test_print.h"
#include <stdio.h>
#include <string.h>
#include "phy.h"
#include "tsma.h"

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
    memset(steps, 0, sizeof(steps));

    uint16_t bits = phy_build_frame(mpdu, mpdu_len, phy_payload);
    uint8_t payload_crc = phy_payload[TSUNBPHY_PAYLOAD_CRC_POS];
    print_bytes("PHY_PAYLOAD", bits, phy_payload, (bits + 7u) / 8u);

    phy_whiten_data(phy_payload, bits);
    print_bytes("WHITENED", bits, phy_payload, (bits + 7u) / 8u);

    uint16_t coded_bits = phy_fec_encode(phy_payload, bits, coded);
    print_bytes("FEC", coded_bits, coded, (coded_bits + 7u) / 8u);

    phy_interleave(coded, coded_bits, steps);
    print_bursts("INTERLEAVED", steps, n);

    for (uint16_t s = 0; s < n; s++){
        radio_burst_add_pilot(&steps[s], s);
    }
    print_bursts("PILOT", steps, n);

    for (uint16_t s = 0; s < n; s++){
        radio_burst_msk_precode(&steps[s]);
    }
    print_bursts("MSK", steps, n);

    tsma_apply(steps, n, pattern, payload_crc);
    printf("TSMA %u ", n);
    for (uint16_t s = 0; s < n; s++){
        printf("%lu,%u;", (unsigned long)steps[s].freq_hz, steps[s].t_rb);
    }
    printf("\r\n");

    uint8_t same = (num_sent == n);
    for (uint16_t s = 0; same && s < n; s++){
        same = (memcmp(steps[s].data, sent[s].data, sizeof(steps[s].data)) == 0) &&
               (steps[s].freq_hz == sent[s].freq_hz) && (steps[s].t_rb == sent[s].t_rb);
    }
    printf("SAME_AS_PHY_ENCODE %s\r\n", same ? "yes" : "no");
}
