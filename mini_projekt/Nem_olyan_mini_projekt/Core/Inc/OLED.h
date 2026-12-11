/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    OLED.h
  * @brief   I2C OLED display driver header (SSD1306, 128x64).
  ******************************************************************************
  */
/* USER CODE END Header */
#ifndef __OLED_H__
#define __OLED_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* Display geometry */
#define SSD1306_WIDTH        128U
#define SSD1306_HEIGHT       64U
#define SSD1306_BUFFER_SIZE  (SSD1306_WIDTH * SSD1306_HEIGHT / 8U)

/* Default 7-bit address 0x3C shifted left by 1 for STM32 HAL (0x78).
   Change to (0x3DU << 1) if your OLED module has SA0/ADDR tied HIGH. */
#ifndef SSD1306_I2C_ADDR
#define SSD1306_I2C_ADDR     (0x3CU << 1)
#endif

/* Optional column offset: 0 for SSD1306, 2 for some SH1106 1.3" modules */
#ifndef SSD1306_COLUMN_OFFSET
#define SSD1306_COLUMN_OFFSET 0U
#endif

#define SSD1306_I2C_TIMEOUT  100U

typedef enum {
  SSD1306_COLOR_BLACK = 0x00U, /* Pixel off */
  SSD1306_COLOR_WHITE = 0x01U  /* Pixel on  */
} SSD1306_Color_t;

HAL_StatusTypeDef SSD1306_Init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef SSD1306_UpdateScreen(void);
HAL_StatusTypeDef SSD1306_DisplayOn(uint8_t on);
HAL_StatusTypeDef SSD1306_SetContrast(uint8_t contrast);

void SSD1306_Fill(SSD1306_Color_t color);
void SSD1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_Color_t color);
void SSD1306_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, SSD1306_Color_t color);
void SSD1306_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, SSD1306_Color_t color);
void SSD1306_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, SSD1306_Color_t color);
void SSD1306_DrawHeart(uint8_t x, uint8_t y, uint8_t beating, SSD1306_Color_t color);
void SSD1306_SetCursor(uint8_t x, uint8_t y);
void SSD1306_WriteChar(char ch, SSD1306_Color_t color);
void SSD1306_WriteString(const char *str, SSD1306_Color_t color);
void SSD1306_WriteCharScaled(char ch, uint8_t scale, SSD1306_Color_t color);
void SSD1306_WriteStringScaled(const char *str, uint8_t scale, SSD1306_Color_t color);

#ifdef __cplusplus
}
#endif

#endif /* __OLED_H__ */
