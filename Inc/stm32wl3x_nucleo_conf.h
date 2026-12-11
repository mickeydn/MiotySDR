#ifndef STM32WL3X_NUCLEO_CONF_H
#define STM32WL3X_NUCLEO_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32wl3x_hal.h"

#define USE_NUCLEO_64      1U

#define USE_BSP_COM_FEATURE 1U
#define USE_COM_LOG         1U

#define BSP_B1_IT_PRIORITY 0x0FUL
#define BSP_B2_IT_PRIORITY 0x0FUL
#define BSP_B3_IT_PRIORITY 0x0FUL

#ifdef __cplusplus
}
#endif

#endif
