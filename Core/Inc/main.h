/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "stm32h7xx_hal.h"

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
#define Fatal_ErrorLED_Pin GPIO_PIN_2
#define Fatal_ErrorLED_GPIO_Port GPIOE
#define ChargeLED_Pin GPIO_PIN_3
#define ChargeLED_GPIO_Port GPIOE
#define ocdLED_Pin GPIO_PIN_4
#define ocdLED_GPIO_Port GPIOE
#define AmbientTEMP_Pin GPIO_PIN_1
#define AmbientTEMP_GPIO_Port GPIOC
#define CHARGE_Pin GPIO_PIN_3
#define CHARGE_GPIO_Port GPIOC
#define IMON_PC_Pin GPIO_PIN_0
#define IMON_PC_GPIO_Port GPIOA
#define HUMIDITY_Pin GPIO_PIN_1
#define HUMIDITY_GPIO_Port GPIOA
#define VOUT_PC_Pin GPIO_PIN_2
#define VOUT_PC_GPIO_Port GPIOA
#define NTC6_Pin GPIO_PIN_3
#define NTC6_GPIO_Port GPIOA
#define SPI1_CS_Pin GPIO_PIN_4
#define SPI1_CS_GPIO_Port GPIOA
#define NTC_TDK1_Pin GPIO_PIN_4
#define NTC_TDK1_GPIO_Port GPIOC
#define NTC_TDK2_Pin GPIO_PIN_5
#define NTC_TDK2_GPIO_Port GPIOC
#define Current_Sense1_Pin GPIO_PIN_0
#define Current_Sense1_GPIO_Port GPIOB
#define Current_Sense2_Pin GPIO_PIN_1
#define Current_Sense2_GPIO_Port GPIOB
#define OPEN_DV_Pin GPIO_PIN_9
#define OPEN_DV_GPIO_Port GPIOD
#define OPEN_CFAN_Pin GPIO_PIN_13
#define OPEN_CFAN_GPIO_Port GPIOD
#define ENABLE_TDK2_Pin GPIO_PIN_6
#define ENABLE_TDK2_GPIO_Port GPIOC
#define ENABLE_TDK1_Pin GPIO_PIN_7
#define ENABLE_TDK1_GPIO_Port GPIOC
#define POR_DAC2_Pin GPIO_PIN_0
#define POR_DAC2_GPIO_Port GPIOD
#define POR_DAC1_Pin GPIO_PIN_1
#define POR_DAC1_GPIO_Port GPIOD
#define AMS_OK_Pin GPIO_PIN_7
#define AMS_OK_GPIO_Port GPIOD
#define UndervoltageLED_Pin GPIO_PIN_3
#define UndervoltageLED_GPIO_Port GPIOB
#define OvervoltageLED_Pin GPIO_PIN_4
#define OvervoltageLED_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
