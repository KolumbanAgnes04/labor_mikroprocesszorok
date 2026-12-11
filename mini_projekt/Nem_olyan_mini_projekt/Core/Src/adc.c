/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    adc.c
  * @brief   CMSIS register-level ADC1 configuration and single-channel readout
  *          for PA3 (ADC1_IN3), avoiding missing HAL ADC driver sources.
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "adc.h"

/**
  * @brief  Initialize PA3 (board A0) as analog input and configure ADC1 for
  *         12-bit software-triggered single conversions on Channel 3.
  * @retval None
  */
void MX_ADC1_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Enable GPIOA and ADC1 peripheral clocks */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_ADC1_CLK_ENABLE();

  /* PA3 -> ADC1_IN3 (board A0) analog input */
  GPIO_InitStruct.Pin = Sensor_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(Sensor_GPIO_Port, &GPIO_InitStruct);

  /* Ensure ADC1 is disabled before configuration */
  ADC1->CR2 &= ~ADC_CR2_ADON;

  /* Common prescaler: PCLK2 / 4 (84 MHz / 4 = 21 MHz <= 36 MHz max) */
  ADC->CCR &= ~ADC_CCR_ADCPRE_Msk;
  ADC->CCR |= ADC_CCR_ADCPRE_0;

  /* 12-bit resolution, scan disabled */
  ADC1->CR1 = 0U;

  /* Single conversion, right-aligned, EOC flag set after each conversion */
  ADC1->CR2 = ADC_CR2_EOCS;

  /* Channel 3 sampling time: 84 cycles (SMP3 = 100b) */
  ADC1->SMPR2 &= ~ADC_SMPR2_SMP3_Msk;
  ADC1->SMPR2 |= ADC_SMPR2_SMP3_2;

  /* Regular sequence length = 1 conversion (L = 0), rank 1 = Channel 3 */
  ADC1->SQR1 &= ~ADC_SQR1_L_Msk;
  ADC1->SQR3 = (3U << ADC_SQR3_SQ1_Pos);

  /* Power on ADC1 */
  ADC1->CR2 |= ADC_CR2_ADON;
}

/**
  * @brief  Perform one blocking 12-bit conversion on ADC1 Channel 3 (board A0).
  * @param  value      Pointer where the 12-bit result (0..4095) is stored.
  * @param  timeout_ms Maximum wait time in milliseconds.
  * @retval HAL_OK on success, HAL_ERROR on null pointer, HAL_TIMEOUT on timeout.
  */
HAL_StatusTypeDef ADC1_Read(uint16_t *value, uint32_t timeout_ms)
{
  uint32_t start_tick;

  if (value == NULL)
  {
    return HAL_ERROR;
  }

  /* Clear any leftover status flags before starting */
  ADC1->SR = ~(uint32_t)(ADC_SR_EOC | ADC_SR_OVR | ADC_SR_STRT);

  /* Start software conversion */
  ADC1->CR2 |= ADC_CR2_SWSTART;

  start_tick = HAL_GetTick();
  while ((ADC1->SR & ADC_SR_EOC) == 0U)
  {
    if ((HAL_GetTick() - start_tick) >= timeout_ms)
    {
      return HAL_TIMEOUT;
    }
  }

  *value = (uint16_t)(ADC1->DR & 0x0FFFU);
  return HAL_OK;
}
