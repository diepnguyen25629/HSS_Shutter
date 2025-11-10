/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"

#include "stm32g4xx_ll_adc.h"
#include "stm32g4xx_ll_cordic.h"
#include "stm32g4xx_ll_dma.h"
#include "stm32g4xx_ll_spi.h"
#include "stm32g4xx_ll_tim.h"
#include "stm32g4xx_ll_usart.h"
#include "stm32g4xx_ll_rcc.h"
#include "stm32g4xx_ll_system.h"
#include "stm32g4xx_ll_gpio.h"
#include "stm32g4xx_ll_exti.h"
#include "stm32g4xx_ll_bus.h"
#include "stm32g4xx_ll_cortex.h"
#include "stm32g4xx_ll_utils.h"
#include "stm32g4xx_ll_pwr.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_1_Pin LL_GPIO_PIN_3
#define LED_1_GPIO_Port GPIOF
#define nSLEEP_Pin LL_GPIO_PIN_0
#define nSLEEP_GPIO_Port GPIOC
#define DRVOFF_Pin LL_GPIO_PIN_2
#define DRVOFF_GPIO_Port GPIOC
#define DRV_LED_Pin LL_GPIO_PIN_3
#define DRV_LED_GPIO_Port GPIOC
#define CUR_A_Pin LL_GPIO_PIN_3
#define CUR_A_GPIO_Port GPIOA
#define CUR_B_Pin LL_GPIO_PIN_4
#define CUR_B_GPIO_Port GPIOC
#define INL_A_Pin LL_GPIO_PIN_8
#define INL_A_GPIO_Port GPIOE
#define HALL_A_Pin LL_GPIO_PIN_9
#define HALL_A_GPIO_Port GPIOE
#define INH_B_Pin LL_GPIO_PIN_11
#define INH_B_GPIO_Port GPIOE
#define INH_C_Pin LL_GPIO_PIN_13
#define INH_C_GPIO_Port GPIOE
#define HALL_B_Pin LL_GPIO_PIN_14
#define HALL_B_GPIO_Port GPIOE
#define HALL_C_Pin LL_GPIO_PIN_9
#define HALL_C_GPIO_Port GPIOA
#define INH_A_Pin LL_GPIO_PIN_11
#define INH_A_GPIO_Port GPIOA
#define nFAULT_Pin LL_GPIO_PIN_15
#define nFAULT_GPIO_Port GPIOA
#define nFAULT_EXTI_IRQn EXTI15_10_IRQn
#define LED_3_Pin LL_GPIO_PIN_5
#define LED_3_GPIO_Port GPIOD
#define LED_2_Pin LL_GPIO_PIN_6
#define LED_2_GPIO_Port GPIOD
#define INL_B_Pin LL_GPIO_PIN_7
#define INL_B_GPIO_Port GPIOD
#define DRV_CS_Pin LL_GPIO_PIN_6
#define DRV_CS_GPIO_Port GPIOB
#define INL_C_Pin LL_GPIO_PIN_9
#define INL_C_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
