/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stm32h7rsxx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
typedef struct {
	uint8_t Status;
	uint8_t Number;
}Touch_t;
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
extern volatile uint8_t CTP_InterruptPending;
#define CTP_ERROR_NONE              0U
#define CTP_ERROR_INIT_READ         1U
#define CTP_ERROR_INVALID_RESOLUTION 2U
#define CTP_ERROR_STATUS_READ       3U
#define CTP_ERROR_COORDINATE_READ   4U
#define CTP_ERROR_STATUS_WRITE      5U
extern volatile uint8_t CTP_ErrorCode;
extern volatile uint32_t CTP_LastI2CError;

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define RENDER_TIME_Pin GPIO_PIN_3
#define RENDER_TIME_GPIO_Port GPIOF
#define VSYNC_FREQ_Pin GPIO_PIN_2
#define VSYNC_FREQ_GPIO_Port GPIOF
#define FRAME_RATE_Pin GPIO_PIN_4
#define FRAME_RATE_GPIO_Port GPIOF
#define TFT_EN_Pin GPIO_PIN_15
#define TFT_EN_GPIO_Port GPIOE
#define TFT_SETB_Pin GPIO_PIN_3
#define TFT_SETB_GPIO_Port GPIOE
#define BL_EN_Pin GPIO_PIN_15
#define BL_EN_GPIO_Port GPIOG
#define BL_PWM_Pin GPIO_PIN_8
#define BL_PWM_GPIO_Port GPIOF
#define MCU_ACTIVE_Pin GPIO_PIN_6
#define MCU_ACTIVE_GPIO_Port GPIOF
#define TFT_LR_Pin GPIO_PIN_7
#define TFT_LR_GPIO_Port GPION
#define OSC_IN_Pin GPIO_PIN_0
#define OSC_IN_GPIO_Port GPIOH
#define OSC_OUT_Pin GPIO_PIN_1
#define OSC_OUT_GPIO_Port GPIOH
#define TFT_NRST_Pin GPIO_PIN_7
#define TFT_NRST_GPIO_Port GPIOE
#define CTP_RST_Pin GPIO_PIN_9
#define CTP_RST_GPIO_Port GPIOE
#define CTP_INT_Pin GPIO_PIN_8
#define CTP_INT_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
