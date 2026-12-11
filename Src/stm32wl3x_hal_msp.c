#include "main.h"

void HAL_MspInit(void)
{
  __HAL_RCC_SYSCFG_CLK_ENABLE();
}

void HAL_MRSubG_MspInit(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_RTC_WDG_SUBG_LPAWUR_LCD_LCSC;
    PeriphClkInitStruct.RTCWDGSUBGLPAWURLCDLCSCClockSelection = RCC_RTC_WDG_SUBG_LPAWUR_LCD_LCSC_CLKSOURCE_LSE;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    if (__HAL_RCC_MRSUBG_IS_CLK_DISABLED())
    {
      __HAL_RCC_MRSUBG_FORCE_RESET();
      __HAL_RCC_MRSUBG_RELEASE_RESET();

      __HAL_RCC_MRSUBG_CLK_ENABLE();
    }
}

void HAL_MRSubG_MspDeInit(void)
{
    __HAL_RCC_MRSUBG_CLK_DISABLE();
    __HAL_RCC_MRSUBG_FORCE_RESET();
    __HAL_RCC_MRSUBG_RELEASE_RESET();
}
