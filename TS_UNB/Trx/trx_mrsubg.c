#include "trx_mrsubg.h"
#include "tsunb_defs.h"
#include "stm32wl3x_hal.h"

void trx_mrsubg_init(void){
    SMRSubGConfig_t cfg = {0};

    cfg.lFrequencyBase    = TSUNBTSMA_FC_HZ;
    cfg.xModulationSelect = MOD_2GFSK1;
    cfg.lDatarate         = TSUNBTRX_SYMBOL_RATE;
    cfg.lFreqDev          = TSUNBTRX_FREQ_DEV_HZ;
    cfg.lBandwidth        = TSUNBTRX_CHANNEL_BW_HZ;
    cfg.dsssExp           = 0;
    cfg.outputPower       = TSUNBTRX_TX_POWER_DBM;
    cfg.PADrvMode         = PA_DRV_TX_HP;
    HAL_MRSubG_Init(&cfg);

    // HAL only takes integer baud, so set the mantissa for 2380.371 baud directly
    MODIFY_REG_FIELD(MR_SUBG_GLOB_DYNAMIC->MOD0_CONFIG,MR_SUBG_GLOB_DYNAMIC_MOD0_CONFIG_DATARATE_M, TSUNBTRX_DATARATE_M);
    __HAL_MRSUBG_SET_TX_MODE(TX_DIRECT_BUFFERS);
    __HAL_MRSUBG_SET_RFSEQ_IRQ_ENABLE(MR_SUBG_GLOB_DYNAMIC_RFSEQ_IRQ_ENABLE_TX_DONE_E |
                                      MR_SUBG_GLOB_DYNAMIC_RFSEQ_IRQ_ENABLE_SABORT_DONE_E);
}

static uint32_t trx_symbols_to_us(uint32_t symbols){
    uint64_t num = (uint64_t)symbols * 1000000000ULL;
    return (uint32_t)((num + TSUNBTRX_SYMBOL_RATE_MILLI / 2) / TSUNBTRX_SYMBOL_RATE_MILLI);
}

static uint16_t timer_last_cnt;
static uint32_t timer_us;

static void trx_timer_start(void){
    LL_APB0_GRP1_EnableClock(LL_APB0_GRP1_PERIPH_TIM2);

    TIM2->CR1 = 0;
    TIM2->PSC = (SystemCoreClock / TSUNBTRX_TIMER_HZ) - 1;
    TIM2->ARR = 0xFFFF;
    TIM2->EGR = TIM_EGR_UG;
    TIM2->CNT = 0;

    timer_last_cnt = 0;
    timer_us       = 0;

    TIM2->CR1 = TIM_CR1_CEN;
}

static uint32_t trx_timer_now_us(void){
    uint16_t cnt = (uint16_t)TIM2->CNT;
    timer_us      += (uint16_t)(cnt - timer_last_cnt);
    timer_last_cnt = cnt;
    return timer_us;
}

static void trx_wait_until_us(uint32_t t_us){
    while (trx_timer_now_us() < t_us) { }
}

static uint8_t tx_buf[8] __attribute__((aligned(4)));

static void trx_prepare_burst(const radio_burst_t* const burst){
    for (uint8_t i = 0; i < sizeof(burst->data) ; i++) {
        tx_buf[i] = burst->data[i];
    }

    HAL_MRSubG_SetFrequencyBase(burst->freq_hz);

    __HAL_MRSUBG_SET_DATABUFFER0_POINTER((uint32_t)tx_buf);
    __HAL_MRSUBG_SET_DATABUFFER_SIZE(sizeof(burst->data));
    __HAL_MRSUBG_SET_PKT_LEN(sizeof(burst->data));

    __HAL_MRSUBG_CLEAR_RFSEQ_IRQ_FLAG(0xFFFFFFFF);
}

static void trx_start_burst(void){
    uint32_t t0 = trx_timer_now_us();
    __HAL_MRSUBG_STROBE_CMD(CMD_TX);

    trx_wait_until_us(t0 + TSUNBTRX_TX_STARTUP_US + trx_symbols_to_us(TSUNBPHY_TOTAL_SYMBOLS_BURST));
    __HAL_MRSUBG_STROBE_CMD(CMD_SABORT);

    while ((MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_SABORT_DONE_F & __HAL_MRSUBG_GET_RFSEQ_IRQ_STATUS()) == 0) { }

    __HAL_MRSUBG_CLEAR_RFSEQ_IRQ_FLAG(0xFFFFFFFF);
}

uint8_t trx_mrsubg_transmit(const radio_burst_t* const bursts, uint16_t num_bursts){
    uint32_t start_sym = 0;

    trx_timer_start();

    for (uint16_t s = 0; s < num_bursts; s++) {
        trx_prepare_burst(&bursts[s]);

        trx_wait_until_us(TSUNBTRX_FRAME_LEAD_US + trx_symbols_to_us(start_sym));

        trx_start_burst();

        start_sym += bursts[s].t_rb;
    }
    return 0;
}
