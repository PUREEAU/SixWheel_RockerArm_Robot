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
#include "stm32g4xx_hal.h"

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
#define M2_2_Encoder_Pin GPIO_PIN_13
#define M2_2_Encoder_GPIO_Port GPIOC
#define M2_2_Encoder_EXTI_IRQn EXTI15_10_IRQn
#define F1_2_Encoder_Pin GPIO_PIN_14
#define F1_2_Encoder_GPIO_Port GPIOC
#define F1_2_Encoder_EXTI_IRQn EXTI15_10_IRQn
#define B_BIN2_Pin GPIO_PIN_15
#define B_BIN2_GPIO_Port GPIOC
#define M1_1_Encoder_Pin GPIO_PIN_5
#define M1_1_Encoder_GPIO_Port GPIOA
#define M1_1_Encoder_EXTI_IRQn EXTI9_5_IRQn
#define M1_2_Encoder_Pin GPIO_PIN_6
#define M1_2_Encoder_GPIO_Port GPIOA
#define M1_2_Encoder_EXTI_IRQn EXTI9_5_IRQn
#define B2_1_Encoder_Pin GPIO_PIN_7
#define B2_1_Encoder_GPIO_Port GPIOA
#define B2_1_Encoder_EXTI_IRQn EXTI9_5_IRQn
#define M2_1_Encoder_Pin GPIO_PIN_4
#define M2_1_Encoder_GPIO_Port GPIOC
#define M2_1_Encoder_EXTI_IRQn EXTI4_IRQn
#define B_BIN1_Pin GPIO_PIN_5
#define B_BIN1_GPIO_Port GPIOC
#define F1_1_Encoder_Pin GPIO_PIN_0
#define F1_1_Encoder_GPIO_Port GPIOB
#define F1_1_Encoder_EXTI_IRQn EXTI0_IRQn
#define B1_1_Encoder_Pin GPIO_PIN_1
#define B1_1_Encoder_GPIO_Port GPIOB
#define B1_1_Encoder_EXTI_IRQn EXTI1_IRQn
#define B_AIN2_Pin GPIO_PIN_2
#define B_AIN2_GPIO_Port GPIOB
#define M_AIN1_Pin GPIO_PIN_12
#define M_AIN1_GPIO_Port GPIOB
#define M_AIN2_Pin GPIO_PIN_13
#define M_AIN2_GPIO_Port GPIOB
#define M_BIN2_Pin GPIO_PIN_14
#define M_BIN2_GPIO_Port GPIOB
#define M_BIN1_Pin GPIO_PIN_15
#define M_BIN1_GPIO_Port GPIOB
#define F_AIN1_Pin GPIO_PIN_6
#define F_AIN1_GPIO_Port GPIOC
#define F_AIN2_Pin GPIO_PIN_7
#define F_AIN2_GPIO_Port GPIOC
#define F_BIN2_Pin GPIO_PIN_8
#define F_BIN2_GPIO_Port GPIOC
#define F_BIN1_Pin GPIO_PIN_9
#define F_BIN1_GPIO_Port GPIOC
#define B2_2_Encoder_Pin GPIO_PIN_10
#define B2_2_Encoder_GPIO_Port GPIOA
#define B2_2_Encoder_EXTI_IRQn EXTI15_10_IRQn
#define F2_1_Encoder_Pin GPIO_PIN_12
#define F2_1_Encoder_GPIO_Port GPIOA
#define F2_1_Encoder_EXTI_IRQn EXTI15_10_IRQn
#define F2_2_Encoder_Pin GPIO_PIN_15
#define F2_2_Encoder_GPIO_Port GPIOA
#define F2_2_Encoder_EXTI_IRQn EXTI15_10_IRQn
#define KEY_Pin GPIO_PIN_12
#define KEY_GPIO_Port GPIOC
#define B_AIN1_Pin GPIO_PIN_2
#define B_AIN1_GPIO_Port GPIOD
#define B1_2_Encoder_Pin GPIO_PIN_9
#define B1_2_Encoder_GPIO_Port GPIOB
#define B1_2_Encoder_EXTI_IRQn EXTI9_5_IRQn

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
