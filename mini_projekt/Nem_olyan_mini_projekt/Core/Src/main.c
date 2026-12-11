/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "i2c.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "OLED.h"
#include <stdlib.h>

#define PERSON_COUNT 14U

/* Playful original alert: three quick beeps, then two longer beeps (ms). */
static const uint16_t bpm_alert_pattern_ms[] = {
  65U, 55U, 65U, 55U, 65U, 140U, 190U, 70U, 300U, 0U
};

static const char *person_names[PERSON_COUNT] = {
  "Person 0", "Person 1", "Person 2", "Person 3", "Person 4",
  "Person 5", "Person 6", "Person 7", "Person 8", "Person 9",
  "Person A", "Person B", "Person C", "Person D"
};

static int8_t PersonIndexFromKey(int8_t key)
{
  /* Keypad map by physical key label: 1 2 3 A / 4 5 6 B / 7 8 9 C / * 0 # D */
  switch (key)
  {
    case 13: return 0;  /* 0 */
    case 0: return 1;   /* 1 */
    case 1: return 2;   /* 2 */
    case 2: return 3;   /* 3 */
    case 4: return 4;   /* 4 */
    case 5: return 5;   /* 5 */
    case 6: return 6;   /* 6 */
    case 8: return 7;   /* 7 */
    case 9: return 8;   /* 8 */
    case 10: return 9;  /* 9 */
    case 3: return 10;  /* A */
    case 7: return 11;  /* B */
    case 11: return 12; /* C */
    case 15: return 13; /* D */
    default: return -1;
  }
}
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_I2C2_Init();
  MX_TIM10_Init();
  MX_TIM14_Init();
  /* USER CODE BEGIN 2 */
  uint8_t oled_ready = (SSD1306_Init(&hi2c2) == HAL_OK) ? 1U : 0U;
  const uint32_t measure_duration_ms = 10000U;
  const uint32_t sample_period_ms = 10U;
  const uint32_t debounce_ms = 250U;
  uint32_t measure_start = 0U;
  uint32_t last_sample = 0U;
  uint32_t last_display = 0U;
  uint32_t last_key_scan = 0U;
  uint32_t last_beat = 0U;
  uint32_t buzzer_step_start = 0U;
  uint32_t beat_count = 0U;
  uint16_t previous_value = 0U;
  uint8_t have_previous = 0U;
  uint8_t measuring = 0U;
  uint8_t result_ready = 0U;
  uint8_t result_saved = 0U;
  uint8_t heart_big = 0U;
  uint8_t buzzer_step = 0U;
  uint8_t buzzer_alert_active = 0U;
  uint16_t final_bpm = 0U;
  uint16_t saved_bpm[PERSON_COUNT] = {0U};
  uint8_t saved_valid[PERSON_COUNT] = {0U};
  uint8_t selected_person = 0U;
  int8_t previous_key = -1;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    uint32_t now = HAL_GetTick();
    uint16_t sensor_value = 0U;
    int8_t key = -1;

    /* Generate one keypad event per press (not repeatedly while held). */
    if ((now - last_key_scan) >= 20U)
    {
      last_key_scan = now;
      key = Keypad_Scan();
      if ((key >= 0) && (previous_key < 0))
      {
        int8_t person = PersonIndexFromKey(key);
        if (person >= 0)
        {
          selected_person = (uint8_t)person;
          result_saved = 0U;
          if (!measuring) result_ready = 0U;
        }
        else if ((key == 12) && !measuring) /* * starts a fresh measurement */
        {
          measuring = 1U;
          result_ready = 0U;
          result_saved = 0U;
          measure_start = now;
          last_sample = 0U;
          last_beat = 0U;
          beat_count = 0U;
          have_previous = 0U;
        }
        else if ((key == 14) && result_ready) /* # saves to selected person */
        {
          saved_bpm[selected_person] = final_bpm;
          saved_valid[selected_person] = 1U;
          result_saved = 1U;
        }
      }
      previous_key = key;
    }

    if (measuring && ((now - last_sample) >= sample_period_ms))
    {
      last_sample = now;
      if (ADC1_Read(&sensor_value, 10U) == HAL_OK)
      {
        if (have_previous && (abs((int)sensor_value - (int)previous_value) > 50) &&
            ((now - last_beat) >= debounce_ms))
        {
          beat_count++;
          last_beat = now;
          heart_big = 1U;
        }
        previous_value = sensor_value;
        have_previous = 1U;
      }
    }

    if (measuring && ((now - measure_start) >= measure_duration_ms))
    {
      final_bpm = (uint16_t)(beat_count * 6U);
      measuring = 0U;
      result_ready = 1U;
      if ((final_bpm > 100U) || (final_bpm < 40U))
      {
        buzzer_alert_active = 1U;
        buzzer_step = 0U;
        buzzer_step_start = now;
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_SET);
      }
    }

    /* Play the short alert without blocking keypad, display, or ADC updates. */
    if (buzzer_alert_active)
    {
      uint16_t step_duration = bpm_alert_pattern_ms[buzzer_step];
      if (step_duration == 0U)
      {
        buzzer_alert_active = 0U;
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET);
      }
      else if ((now - buzzer_step_start) >= step_duration)
      {
        buzzer_step++;
        buzzer_step_start = now;
        if (buzzer_step < (sizeof(bpm_alert_pattern_ms) / sizeof(bpm_alert_pattern_ms[0])))
        {
          HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin,
                            ((buzzer_step % 2U) == 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
        }
      }
    }

    if ((oled_ready != 0U) && ((now - last_display) >= 100U))
    {
      char line[22];
      last_display = now;
      SSD1306_Fill(SSD1306_COLOR_BLACK);

      if (measuring)
      {
        uint32_t elapsed = now - measure_start;
        uint32_t seconds_left = (measure_duration_ms - elapsed + 999U) / 1000U;
        if ((now - last_beat) > 150U) heart_big = 0U;
        SSD1306_SetCursor(0U, 0U);
        SSD1306_WriteString("Pulse Monitor", SSD1306_COLOR_WHITE);
        SSD1306_DrawLine(0U, 10U, 127U, 10U, SSD1306_COLOR_WHITE);
        SSD1306_DrawHeart(8U, 22U, heart_big, SSD1306_COLOR_WHITE);
        SSD1306_SetCursor(34U, 16U);
        SSD1306_WriteString(person_names[selected_person], SSD1306_COLOR_WHITE);
        SSD1306_SetCursor(34U, 26U);
        SSD1306_WriteString("Measuring", SSD1306_COLOR_WHITE);
        snprintf(line, sizeof(line), "Time left: %lu s", (unsigned long)seconds_left);
        SSD1306_SetCursor(34U, 34U);
        SSD1306_WriteString(line, SSD1306_COLOR_WHITE);
        snprintf(line, sizeof(line), "Beats: %lu", (unsigned long)beat_count);
        SSD1306_SetCursor(34U, 46U);
        SSD1306_WriteString(line, SSD1306_COLOR_WHITE);
      }
      else
      {
        SSD1306_SetCursor(0U, 0U);
        SSD1306_WriteString("Pulse Monitor", SSD1306_COLOR_WHITE);
        SSD1306_DrawLine(0U, 10U, 127U, 10U, SSD1306_COLOR_WHITE);
        SSD1306_DrawHeart(8U, 22U, 1U, SSD1306_COLOR_WHITE);
        SSD1306_SetCursor(34U, 16U);
        SSD1306_WriteString(person_names[selected_person], SSD1306_COLOR_WHITE);
        SSD1306_SetCursor(34U, 27U);
        SSD1306_WriteString("Result", SSD1306_COLOR_WHITE);
        if (result_ready)
        {
          snprintf(line, sizeof(line), "%u BPM", (unsigned int)final_bpm);
        }
        else if (saved_valid[selected_person])
        {
          snprintf(line, sizeof(line), "Saved %u BPM", (unsigned int)saved_bpm[selected_person]);
        }
        else
        {
          snprintf(line, sizeof(line), "No saved result");
        }
        SSD1306_SetCursor(34U, 39U);
        SSD1306_WriteString(line, SSD1306_COLOR_WHITE);
        SSD1306_SetCursor(0U, 54U);
        if (!result_ready)
        {
          SSD1306_WriteString("Press * to start", SSD1306_COLOR_WHITE);
        }
        else if (result_saved)
        {
          SSD1306_WriteString("Saved with #", SSD1306_COLOR_WHITE);
        }
        else
        {
          SSD1306_WriteString("Press # to save", SSD1306_COLOR_WHITE);
        }
      }
      SSD1306_UpdateScreen();
    }
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
