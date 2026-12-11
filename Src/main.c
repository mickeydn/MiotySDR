#include "main.h"

#include "phy.h"
#include "tsma.h"
#include "test_packets.h"
#include "stm32wl3x_nucleo.h"
#include "trx_mrsubg.h"
#include <stdio.h>
#include "test_print.h"
#include "test_loss.h"

typedef enum {
  APP_MODE_TRIGGER,
  APP_MODE_AUTO
} app_mode_t;

typedef enum {
  PRESS_NONE,
  PRESS_SHORT,
  PRESS_LONG
} press_t;

#define APP_AUTO_INTERVAL_MS   40000
#define APP_LONG_PRESS_MS      1000
#define APP_TSMA_PATTERN       0
#define APP_DROP_BURSTS        0

static radio_burst_t bursts[TSUNBPHY_CORE_FRAME_BURSTS];
static uint16_t num_bursts;

static uint16_t packet_index = 0;

static uint8_t auto_pattern = 0;

void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
static void MX_GPIO_Init(void);

static uint8_t button_pressed(Button_TypeDef b){
    static uint8_t last[BUTTONn];
    uint8_t now = (uint8_t)BSP_PB_GetState(b);
    uint8_t edge = (now == 1 && last[b] == 0);
    last[b] = now;
    return edge;
}

static press_t b1_press_type(void){
    static uint8_t  down;
    static uint8_t  long_reported;
    static uint32_t t_down;
    uint8_t now = (uint8_t)BSP_PB_GetState(B1);
    press_t result = PRESS_NONE;

    if (now && !down){
        down = 1;
        long_reported = 0;
        t_down = HAL_GetTick();
    } else if (now && down && !long_reported &&
               (HAL_GetTick() - t_down) >= APP_LONG_PRESS_MS){
        long_reported = 1;
        result = PRESS_LONG;
    } else if (!now && down){
        down = 0;
        if (!long_reported){
            result = PRESS_SHORT;
        }
    }
    return result;
}

static void send_uplink(uint8_t class_a, uint8_t pattern){
    const uint8_t *mpdu = class_a ? test_packets_class_a[packet_index]
                                  : test_packets_class_z[packet_index];
    packet_index = (uint16_t)((packet_index + 1u) % TEST_PACKETS_COUNT);

    num_bursts = phy_encode(bursts, mpdu, TEST_PACKETS_MPDU_LEN, pattern);
    if (num_bursts == 0){
        return;
    }

    printf("--- packet %u, class %c, pattern %u ---\r\n",
           (unsigned)((packet_index + TEST_PACKETS_COUNT - 1u) % TEST_PACKETS_COUNT),
           class_a ? 'A' : 'Z', pattern + 1u);
    test_print_phy_steps(mpdu, TEST_PACKETS_MPDU_LEN, pattern, bursts, num_bursts);

    num_bursts = test_loss_drop_bursts(bursts, num_bursts, APP_DROP_BURSTS);

    BSP_LED_On(LED_BLUE);
    trx_mrsubg_transmit(bursts, num_bursts);
    BSP_LED_Off(LED_BLUE);
}

int main(void)
{
  HAL_Init();

  SystemClock_Config();

  PeriphCommonClock_Config();

  MX_GPIO_Init();

  trx_mrsubg_init();

  COM_InitTypeDef com = {115200, COM_WORDLENGTH_8B, COM_STOPBITS_1, COM_PARITY_NONE, COM_HWCONTROL_NONE};
  BSP_COM_Init(COM1, &com);
  setvbuf(stdout, NULL, _IONBF, 0);

  BSP_PB_Init(B1, BUTTON_MODE_GPIO);
  BSP_PB_Init(B2, BUTTON_MODE_GPIO);
  BSP_LED_Init(LED_BLUE);
  BSP_LED_Init(LED_GREEN);
  BSP_LED_Init(LED_RED);
  BSP_LED_Off(LED_BLUE);
  BSP_LED_Off(LED_GREEN);
  BSP_LED_On(LED_RED);

  app_mode_t app_mode = APP_MODE_TRIGGER;
  uint32_t last_tx = 0;

  // B2: trigger/auto mode, B1: short = class Z, long = class A
  while (1)
  {
    if (button_pressed(B2)){
      if (app_mode == APP_MODE_TRIGGER){
        app_mode = APP_MODE_AUTO;
        BSP_LED_On(LED_GREEN);
        BSP_LED_Off(LED_RED);
        last_tx = HAL_GetTick() - APP_AUTO_INTERVAL_MS;
      } else {
        app_mode = APP_MODE_TRIGGER;
        BSP_LED_On(LED_RED);
        BSP_LED_Off(LED_GREEN);
      }
    }

    press_t b1 = b1_press_type();
    if (app_mode == APP_MODE_TRIGGER && b1 == PRESS_SHORT) {
        send_uplink(0, APP_TSMA_PATTERN);
    }
    if (app_mode == APP_MODE_TRIGGER && b1 == PRESS_LONG) {
        send_uplink(1, APP_TSMA_PATTERN);
    }
    if (app_mode == APP_MODE_AUTO && (HAL_GetTick() - last_tx) >= APP_AUTO_INTERVAL_MS) {
        last_tx = HAL_GetTick();
        send_uplink(0, auto_pattern);
        auto_pattern = (uint8_t)((auto_pattern + 1u) % TSUNBTSMA_PATTERNS);
    }

    HAL_Delay(10);
  }
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE|RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_RC64MPLL;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_RC64MPLL_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_WAIT_STATES_1) != HAL_OK)
  {
    Error_Handler();
  }
}

void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SMPS;
  PeriphClkInitStruct.SmpsDivSelection = RCC_SMPSCLK_DIV4;
  PeriphClkInitStruct.KRMRateMultiplier = 4;

  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOB_CLK_ENABLE();
}

void Error_Handler(void)
{
  while(1)
  {
  }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
}
#endif
