#ifndef STM32WL3X_HAL_CONF_H
#define STM32WL3X_HAL_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

#define HAL_MODULE_ENABLED
#define HAL_UART_MODULE_ENABLED
#define HAL_MRSUBG_MODULE_ENABLED

#define HAL_CORTEX_MODULE_ENABLED
#define HAL_DMA_MODULE_ENABLED
#define HAL_FLASH_MODULE_ENABLED
#define HAL_GPIO_MODULE_ENABLED
#define HAL_PWR_MODULE_ENABLED
#define HAL_RCC_MODULE_ENABLED

#define USE_HAL_ADC_REGISTER_CALLBACKS       0u
#define USE_HAL_DAC_REGISTER_CALLBACKS       0u
#define USE_HAL_I2C_REGISTER_CALLBACKS       0u
#define USE_HAL_IRDA_REGISTER_CALLBACKS      0u
#define USE_HAL_RNG_REGISTER_CALLBACKS       0u
#define USE_HAL_RTC_REGISTER_CALLBACKS       0u
#define USE_HAL_SMARTCARD_REGISTER_CALLBACKS 0u
#define USE_HAL_SMBUS_REGISTER_CALLBACKS     0u
#define USE_HAL_SPI_REGISTER_CALLBACKS       0u
#define USE_HAL_TIM_REGISTER_CALLBACKS       0u
#define USE_HAL_UART_REGISTER_CALLBACKS      0u
#define USE_HAL_USART_REGISTER_CALLBACKS     0u

#if !defined  (HSE_VALUE)
#define HSE_VALUE    48000000U
#endif

#if !defined  (HSE_STARTUP_TIMEOUT)
#define HSE_STARTUP_TIMEOUT    (100UL)
#endif

#if !defined  (HSI_VALUE)
#define HSI_VALUE    (64000000UL)
#endif

#if !defined  (LSI_VALUE)
#define LSI_VALUE  (32000UL)
#endif
#if !defined  (LSE_VALUE)
#define LSE_VALUE    (32768UL)
#endif

#if !defined (RC64MPLL_VALUE)
#define RC64MPLL_VALUE    (64000000UL)
#endif

#if !defined (LSE_STARTUP_TIMEOUT)
#define LSE_STARTUP_TIMEOUT    (5000UL)
#endif

#if !defined(CFG_HW_RCC_HSE_CAPACITOR_TUNE)
#define CFG_HW_RCC_HSE_CAPACITOR_TUNE 32
#endif

#define  VDD_VALUE                    (3300UL)
#define  TICK_INT_PRIORITY            ((1UL<<__NVIC_PRIO_BITS) - 1UL)
#define  USE_RTOS                     0U

#define USE_SPI_CRC                   0U

#ifdef HAL_DMA_MODULE_ENABLED
#include "stm32wl3x_hal_dma.h"
#endif

#ifdef HAL_ADC_MODULE_ENABLED
#include "stm32wl3x_hal_adc.h"
#endif

#ifdef HAL_COMP_MODULE_ENABLED
#include "stm32wl3x_hal_comp.h"
#endif

#ifdef HAL_CORTEX_MODULE_ENABLED
#include "stm32wl3x_hal_cortex.h"
#endif

#ifdef HAL_CRC_MODULE_ENABLED
#include "stm32wl3x_hal_crc.h"
#endif

#ifdef HAL_CRYP_MODULE_ENABLED
#include "stm32wl3x_hal_cryp.h"
#endif

#ifdef HAL_FLASH_MODULE_ENABLED
#include "stm32wl3x_hal_flash.h"
#endif

#ifdef HAL_GPIO_MODULE_ENABLED
#include "stm32wl3x_hal_gpio.h"
#endif

#ifdef HAL_I2C_MODULE_ENABLED
#include "stm32wl3x_hal_i2c.h"
#endif

#ifdef HAL_I2S_MODULE_ENABLED
#include "stm32wl3x_hal_i2s.h"
#endif

#ifdef HAL_IRDA_MODULE_ENABLED
#include "stm32wl3x_hal_irda.h"
#endif

#ifdef HAL_IWDG_MODULE_ENABLED
#include "stm32wl3x_hal_iwdg.h"
#endif

#ifdef HAL_LCD_MODULE_ENABLED
#include "stm32wl3x_hal_lcd.h"
#endif

#ifdef HAL_PWR_MODULE_ENABLED
#include "stm32wl3x_hal_pwr.h"
#endif

#ifdef HAL_RCC_MODULE_ENABLED
#include "stm32wl3x_hal_rcc.h"
#endif

#ifdef HAL_RNG_MODULE_ENABLED
#include "stm32wl3x_hal_rng.h"
#endif

#ifdef HAL_RTC_MODULE_ENABLED
#include "stm32wl3x_hal_rtc.h"
#endif

#ifdef HAL_SMARTCARD_MODULE_ENABLED
#include "stm32wl3x_hal_smartcard.h"
#endif

#ifdef HAL_SMBUS_MODULE_ENABLED
#include "stm32wl3x_hal_smbus.h"
#endif

#ifdef HAL_SPI_MODULE_ENABLED
#include "stm32wl3x_hal_spi.h"
#endif

#ifdef HAL_TIM_MODULE_ENABLED
#include "stm32wl3x_hal_tim.h"
#endif

#ifdef HAL_UART_MODULE_ENABLED
#include "stm32wl3x_hal_uart.h"
#endif

#ifdef HAL_USART_MODULE_ENABLED
#include "stm32wl3x_hal_usart.h"
#endif

#ifdef HAL_MRSUBG_MODULE_ENABLED
#include "stm32wl3x_hal_mrsubg.h"
#endif

#ifdef HAL_MRSUBG_TIMER_MODULE_ENABLED
#include "stm32wl3x_hal_mrsubg_timer.h"
#endif

#ifdef HAL_LPAWUR_MODULE_ENABLED
#include "stm32wl3x_hal_lpawur.h"
#endif

#ifdef HAL_DAC_MODULE_ENABLED
#include "stm32wl3x_hal_dac.h"
#endif
#ifdef  USE_FULL_ASSERT
#define assert_param(expr) ((expr) ? (void)0U : assert_failed((uint8_t *)__FILE__, __LINE__))
void assert_failed(uint8_t* file, uint32_t line);
#else
#define assert_param(expr) ((void)0U)
#endif

#ifdef __cplusplus
}
#endif

#endif
