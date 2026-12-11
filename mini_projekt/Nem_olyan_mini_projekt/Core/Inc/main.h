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
#include "stm32f4xx_hal.h"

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
#define HMI_BTN_2_Pin GPIO_PIN_2
#define HMI_BTN_2_GPIO_Port GPIOE
#define HMI_BTN_3_Pin GPIO_PIN_3
#define HMI_BTN_3_GPIO_Port GPIOE
#define HMI_BTN_5_Pin GPIO_PIN_4
#define HMI_BTN_5_GPIO_Port GPIOE
#define HMI_BTN_1_Pin GPIO_PIN_5
#define HMI_BTN_1_GPIO_Port GPIOE
#define HMI_BTN_4_Pin GPIO_PIN_6
#define HMI_BTN_4_GPIO_Port GPIOE
#define USER_Btn_Pin GPIO_PIN_13
#define USER_Btn_GPIO_Port GPIOC
#define USER_Btn_EXTI_IRQn EXTI15_10_IRQn
#define MOTOR_PWM_Pin GPIO_PIN_9
#define MOTOR_PWM_GPIO_Port GPIOF
#define LD1_Pin GPIO_PIN_0
#define LD1_GPIO_Port GPIOB
#define MOTOR_FIN_Pin GPIO_PIN_11
#define MOTOR_FIN_GPIO_Port GPIOF
#define MOTOR_RIN_Pin GPIO_PIN_12
#define MOTOR_RIN_GPIO_Port GPIOF
#define ENC_PHASE_B_Pin GPIO_PIN_0
#define ENC_PHASE_B_GPIO_Port GPIOG
#define ENC_PHASE_B_EXTI_IRQn EXTI0_IRQn
#define MOTOR_DIR_Pin GPIO_PIN_1
#define MOTOR_DIR_GPIO_Port GPIOG
#define LD3_Pin GPIO_PIN_14
#define LD3_GPIO_Port GPIOB
#define ENC_PHASE_A_Pin GPIO_PIN_1
#define ENC_PHASE_A_GPIO_Port GPIOD
#define ENC_PHASE_A_EXTI_IRQn EXTI1_IRQn
#define HMI_LED_4_Pin GPIO_PIN_4
#define HMI_LED_4_GPIO_Port GPIOD
#define HMI_LED_3_Pin GPIO_PIN_5
#define HMI_LED_3_GPIO_Port GPIOD
#define HMI_LED_2_Pin GPIO_PIN_6
#define HMI_LED_2_GPIO_Port GPIOD
#define HMI_LED_1_Pin GPIO_PIN_7
#define HMI_LED_1_GPIO_Port GPIOD
#define LD2_Pin GPIO_PIN_7
#define LD2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

// Pulse sensor analog input: PA3 / ADC1_IN3 (board A0 on this setup)
#define Sensor_Pin GPIO_PIN_3
#define Sensor_GPIO_Port GPIOA

// RGB LED es Buzzer (GPIO Output)
#define Red_Pin GPIO_PIN_0
#define Red_GPIO_Port GPIOC

#define Green_Pin GPIO_PIN_3
#define Green_GPIO_Port GPIOC

#define Blue_Pin GPIO_PIN_3
#define Blue_GPIO_Port GPIOF

#define Buzzer_Pin GPIO_PIN_5
#define Buzzer_GPIO_Port GPIOF

// Matrix billentyuzet - Sorok (Row1 - Row4)
#define Row1_Pin GPIO_PIN_9
#define Row1_GPIO_Port GPIOG

#define Row2_Pin GPIO_PIN_14
#define Row2_GPIO_Port GPIOG

#define Row3_Pin GPIO_PIN_15
#define Row3_GPIO_Port GPIOF

#define Row4_Pin GPIO_PIN_13
#define Row4_GPIO_Port GPIOE

// Matrix billentyuzet - Oszlopok (Col1 - Col4)
#define Col1_Pin GPIO_PIN_14
#define Col1_GPIO_Port GPIOF

#define Col2_Pin GPIO_PIN_11
#define Col2_GPIO_Port GPIOE

#define Col3_Pin GPIO_PIN_9
#define Col3_GPIO_Port GPIOE

#define Col4_Pin GPIO_PIN_13
#define Col4_GPIO_Port GPIOF

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
