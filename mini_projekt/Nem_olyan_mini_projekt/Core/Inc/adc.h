/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    adc.h
  * @brief   This file contains all the function prototypes for
  *          the adc.c file (CMSIS register-level ADC1 driver).
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __ADC_H__
#define __ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Function prototypes -------------------------------------------------------*/
void MX_ADC1_Init(void);
HAL_StatusTypeDef ADC1_Read(uint16_t *value, uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* __ADC_H__ */
