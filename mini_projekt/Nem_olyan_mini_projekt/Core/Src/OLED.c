/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    OLED.c
  * @brief   I2C OLED display driver implementation (SSD1306, 128x64).
  ******************************************************************************
  */
/* USER CODE END Header */

#include "OLED.h"
#include <string.h>

static I2C_HandleTypeDef *ssd1306_i2c = NULL;
static uint8_t ssd1306_buffer[SSD1306_BUFFER_SIZE];
static uint8_t ssd1306_dirty_pages = 0xFFU;
static uint8_t ssd1306_cursor_x = 0U;
static uint8_t ssd1306_cursor_y = 0U;

/* 16x14 pixel heart icons: resting (small) and beating (expanded) */
static const uint16_t heart_small[14] = {
  0x0000U, 0x1C38U, 0x3E7CU, 0x7FFEU, 0x7FFEU, 0x7FFEU, 0x3FFCU,
  0x1FF8U, 0x0FF0U, 0x07E0U, 0x03C0U, 0x0180U, 0x0000U, 0x0000U
};

static const uint16_t heart_big[14] = {
  0x3C3CU, 0x7E7EU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0x7FFEU,
  0x3FFCU, 0x1FF8U, 0x0FF0U, 0x07E0U, 0x03C0U, 0x0180U, 0x0000U
};

/* Classic 5x7 ASCII font (0x20 ' ' .. 0x7E '~'), 5 columns per character */
static const uint8_t font5x7[95][5] = {
  {0x00, 0x00, 0x00, 0x00, 0x00}, /* 0x20 ' ' */
  {0x00, 0x00, 0x5F, 0x00, 0x00}, /* 0x21 '!' */
  {0x00, 0x07, 0x00, 0x07, 0x00}, /* 0x22 '"' */
  {0x14, 0x7F, 0x14, 0x7F, 0x14}, /* 0x23 '#' */
  {0x24, 0x2A, 0x7F, 0x2A, 0x12}, /* 0x24 '$' */
  {0x23, 0x13, 0x08, 0x64, 0x62}, /* 0x25 '%' */
  {0x36, 0x49, 0x55, 0x22, 0x50}, /* 0x26 '&' */
  {0x00, 0x05, 0x03, 0x00, 0x00}, /* 0x27 ''' */
  {0x00, 0x1C, 0x22, 0x41, 0x00}, /* 0x28 '(' */
  {0x00, 0x41, 0x22, 0x1C, 0x00}, /* 0x29 ')' */
  {0x14, 0x08, 0x3E, 0x08, 0x14}, /* 0x2A '*' */
  {0x08, 0x08, 0x3E, 0x08, 0x08}, /* 0x2B '+' */
  {0x00, 0x50, 0x30, 0x00, 0x00}, /* 0x2C ',' */
  {0x08, 0x08, 0x08, 0x08, 0x08}, /* 0x2D '-' */
  {0x00, 0x60, 0x60, 0x00, 0x00}, /* 0x2E '.' */
  {0x20, 0x10, 0x08, 0x04, 0x02}, /* 0x2F '/' */
  {0x3E, 0x51, 0x49, 0x45, 0x3E}, /* 0x30 '0' */
  {0x00, 0x42, 0x7F, 0x40, 0x00}, /* 0x31 '1' */
  {0x42, 0x61, 0x51, 0x49, 0x46}, /* 0x32 '2' */
  {0x21, 0x41, 0x45, 0x4B, 0x31}, /* 0x33 '3' */
  {0x18, 0x14, 0x12, 0x7F, 0x10}, /* 0x34 '4' */
  {0x27, 0x45, 0x45, 0x45, 0x39}, /* 0x35 '5' */
  {0x3C, 0x4A, 0x49, 0x49, 0x30}, /* 0x36 '6' */
  {0x01, 0x71, 0x09, 0x05, 0x03}, /* 0x37 '7' */
  {0x36, 0x49, 0x49, 0x49, 0x36}, /* 0x38 '8' */
  {0x06, 0x49, 0x49, 0x29, 0x1E}, /* 0x39 '9' */
  {0x00, 0x36, 0x36, 0x00, 0x00}, /* 0x3A ':' */
  {0x00, 0x56, 0x36, 0x00, 0x00}, /* 0x3B ';' */
  {0x08, 0x14, 0x22, 0x41, 0x00}, /* 0x3C '<' */
  {0x14, 0x14, 0x14, 0x14, 0x14}, /* 0x3D '=' */
  {0x00, 0x41, 0x22, 0x14, 0x08}, /* 0x3E '>' */
  {0x02, 0x01, 0x51, 0x09, 0x06}, /* 0x3F '?' */
  {0x32, 0x49, 0x79, 0x41, 0x3E}, /* 0x40 '@' */
  {0x7E, 0x11, 0x11, 0x11, 0x7E}, /* 0x41 'A' */
  {0x7F, 0x49, 0x49, 0x49, 0x36}, /* 0x42 'B' */
  {0x3E, 0x41, 0x41, 0x41, 0x22}, /* 0x43 'C' */
  {0x7F, 0x41, 0x41, 0x22, 0x1C}, /* 0x44 'D' */
  {0x7F, 0x49, 0x49, 0x49, 0x41}, /* 0x45 'E' */
  {0x7F, 0x09, 0x09, 0x09, 0x01}, /* 0x46 'F' */
  {0x3E, 0x41, 0x49, 0x49, 0x7A}, /* 0x47 'G' */
  {0x7F, 0x08, 0x08, 0x08, 0x7F}, /* 0x48 'H' */
  {0x00, 0x41, 0x7F, 0x41, 0x00}, /* 0x49 'I' */
  {0x20, 0x40, 0x41, 0x3F, 0x01}, /* 0x4A 'J' */
  {0x7F, 0x08, 0x14, 0x22, 0x41}, /* 0x4B 'K' */
  {0x7F, 0x40, 0x40, 0x40, 0x40}, /* 0x4C 'L' */
  {0x7F, 0x02, 0x0C, 0x02, 0x7F}, /* 0x4D 'M' */
  {0x7F, 0x04, 0x08, 0x10, 0x7F}, /* 0x4E 'N' */
  {0x3E, 0x41, 0x41, 0x41, 0x3E}, /* 0x4F 'O' */
  {0x7F, 0x09, 0x09, 0x09, 0x06}, /* 0x50 'P' */
  {0x3E, 0x41, 0x51, 0x21, 0x5E}, /* 0x51 'Q' */
  {0x7F, 0x09, 0x19, 0x29, 0x46}, /* 0x52 'R' */
  {0x46, 0x49, 0x49, 0x49, 0x31}, /* 0x53 'S' */
  {0x01, 0x01, 0x7F, 0x01, 0x01}, /* 0x54 'T' */
  {0x3F, 0x40, 0x40, 0x40, 0x3F}, /* 0x55 'U' */
  {0x1F, 0x20, 0x40, 0x20, 0x1F}, /* 0x56 'V' */
  {0x3F, 0x40, 0x38, 0x40, 0x3F}, /* 0x57 'W' */
  {0x63, 0x14, 0x08, 0x14, 0x63}, /* 0x58 'X' */
  {0x07, 0x08, 0x70, 0x08, 0x07}, /* 0x59 'Y' */
  {0x61, 0x51, 0x49, 0x45, 0x43}, /* 0x5A 'Z' */
  {0x00, 0x7F, 0x41, 0x41, 0x00}, /* 0x5B '[' */
  {0x02, 0x04, 0x08, 0x10, 0x20}, /* 0x5C '\' */
  {0x00, 0x41, 0x41, 0x7F, 0x00}, /* 0x5D ']' */
  {0x04, 0x02, 0x01, 0x02, 0x04}, /* 0x5E '^' */
  {0x40, 0x40, 0x40, 0x40, 0x40}, /* 0x5F '_' */
  {0x00, 0x01, 0x02, 0x04, 0x00}, /* 0x60 '`' */
  {0x20, 0x54, 0x54, 0x54, 0x78}, /* 0x61 'a' */
  {0x7F, 0x48, 0x44, 0x44, 0x38}, /* 0x62 'b' */
  {0x38, 0x44, 0x44, 0x44, 0x20}, /* 0x63 'c' */
  {0x38, 0x44, 0x44, 0x48, 0x7F}, /* 0x64 'd' */
  {0x38, 0x54, 0x54, 0x54, 0x18}, /* 0x65 'e' */
  {0x08, 0x7E, 0x09, 0x01, 0x02}, /* 0x66 'f' */
  {0x0C, 0x52, 0x52, 0x52, 0x3E}, /* 0x67 'g' */
  {0x7F, 0x08, 0x04, 0x04, 0x78}, /* 0x68 'h' */
  {0x00, 0x44, 0x7D, 0x40, 0x00}, /* 0x69 'i' */
  {0x20, 0x40, 0x44, 0x3D, 0x00}, /* 0x6A 'j' */
  {0x7F, 0x10, 0x28, 0x44, 0x00}, /* 0x6B 'k' */
  {0x00, 0x41, 0x7F, 0x40, 0x00}, /* 0x6C 'l' */
  {0x7C, 0x04, 0x18, 0x04, 0x78}, /* 0x6D 'm' */
  {0x7C, 0x08, 0x04, 0x04, 0x78}, /* 0x6E 'n' */
  {0x38, 0x44, 0x44, 0x44, 0x38}, /* 0x6F 'o' */
  {0x7C, 0x14, 0x14, 0x14, 0x08}, /* 0x70 'p' */
  {0x08, 0x14, 0x14, 0x18, 0x7C}, /* 0x71 'q' */
  {0x7C, 0x08, 0x04, 0x04, 0x08}, /* 0x72 'r' */
  {0x48, 0x54, 0x54, 0x54, 0x20}, /* 0x73 's' */
  {0x04, 0x3F, 0x44, 0x40, 0x20}, /* 0x74 't' */
  {0x3C, 0x40, 0x40, 0x20, 0x7C}, /* 0x75 'u' */
  {0x1C, 0x20, 0x40, 0x20, 0x1C}, /* 0x76 'v' */
  {0x3C, 0x40, 0x30, 0x40, 0x3C}, /* 0x77 'w' */
  {0x44, 0x28, 0x10, 0x28, 0x44}, /* 0x78 'x' */
  {0x0C, 0x50, 0x50, 0x50, 0x3C}, /* 0x79 'y' */
  {0x44, 0x64, 0x54, 0x4C, 0x44}, /* 0x7A 'z' */
  {0x00, 0x08, 0x36, 0x41, 0x00}, /* 0x7B '{' */
  {0x00, 0x00, 0x7F, 0x00, 0x00}, /* 0x7C '|' */
  {0x00, 0x41, 0x36, 0x08, 0x00}, /* 0x7D '}' */
  {0x10, 0x08, 0x08, 0x10, 0x08}  /* 0x7E '~' */
};

static HAL_StatusTypeDef ssd1306_WriteCommand(uint8_t cmd)
{
  if (ssd1306_i2c == NULL)
  {
    return HAL_ERROR;
  }
  return HAL_I2C_Mem_Write(ssd1306_i2c, SSD1306_I2C_ADDR, 0x00U, I2C_MEMADD_SIZE_8BIT,
                           &cmd, 1U, SSD1306_I2C_TIMEOUT);
}

/**
  * @brief  Initialize the SSD1306 128x64 OLED over I2C and clear the screen.
  * @param  hi2c Pointer to initialized HAL I2C handle (e.g. &hi2c2).
  * @retval HAL status (HAL_ERROR / HAL_TIMEOUT if OLED does not acknowledge).
  */
HAL_StatusTypeDef SSD1306_Init(I2C_HandleTypeDef *hi2c)
{
  static const uint8_t init_cmds[] = {
    0xAEU,       /* Display OFF */
    0x20U, 0x02U,/* Page addressing mode */
    0xB0U,       /* Page 0 start */
    0xC8U,       /* COM output scan direction remapped (top-to-bottom) */
    0x00U,       /* Low column address */
    0x10U,       /* High column address */
    0x40U,       /* Start line 0 */
    0x81U, 0x7FU,/* Contrast control */
    0xA1U,       /* Segment remap (column 127 mapped to SEG0) */
    0xA6U,       /* Normal display (non-inverted) */
    0xA8U, 0x3FU,/* Multiplex ratio: 1/64 */
    0xA4U,       /* Output follows RAM content */
    0xD3U, 0x00U,/* Display offset: 0 */
    0xD5U, 0x80U,/* Display clock divide ratio / oscillator frequency */
    0xD9U, 0xF1U,/* Pre-charge period */
    0xDAU, 0x12U,/* COM pins hardware configuration (128x64) */
    0xDBU, 0x40U,/* VCOMH deselect level */
    0x8DU, 0x14U,/* Enable internal charge pump */
    0xAFU        /* Display ON */
  };

  if (hi2c == NULL)
  {
    return HAL_ERROR;
  }

  ssd1306_i2c = hi2c;

  if (HAL_I2C_IsDeviceReady(ssd1306_i2c, SSD1306_I2C_ADDR, 2U, SSD1306_I2C_TIMEOUT) != HAL_OK)
  {
    return HAL_ERROR;
  }

  for (uint8_t i = 0U; i < (uint8_t)sizeof(init_cmds); i++)
  {
    HAL_StatusTypeDef status = ssd1306_WriteCommand(init_cmds[i]);
    if (status != HAL_OK)
    {
      return status;
    }
  }

  SSD1306_Fill(SSD1306_COLOR_BLACK);
  SSD1306_SetCursor(0U, 0U);
  return SSD1306_UpdateScreen();
}

/**
  * @brief  Flush the local framebuffer to the OLED over I2C (page by page).
  * @retval HAL status.
  */
HAL_StatusTypeDef SSD1306_UpdateScreen(void)
{
  if (ssd1306_i2c == NULL)
  {
    return HAL_ERROR;
  }

  for (uint8_t page = 0U; page < (SSD1306_HEIGHT / 8U); page++)
  {
    HAL_StatusTypeDef status;

    if ((ssd1306_dirty_pages & (1U << page)) == 0U)
    {
      continue;
    }

    status = ssd1306_WriteCommand((uint8_t)(0xB0U + page));
    if (status != HAL_OK)
    {
      return status;
    }
    status = ssd1306_WriteCommand((uint8_t)(0x00U + (SSD1306_COLUMN_OFFSET & 0x0FU)));
    if (status != HAL_OK)
    {
      return status;
    }
    status = ssd1306_WriteCommand((uint8_t)(0x10U + ((SSD1306_COLUMN_OFFSET >> 4U) & 0x0FU)));
    if (status != HAL_OK)
    {
      return status;
    }

    status = HAL_I2C_Mem_Write(ssd1306_i2c, SSD1306_I2C_ADDR, 0x40U, I2C_MEMADD_SIZE_8BIT,
                               &ssd1306_buffer[SSD1306_WIDTH * page],
                               SSD1306_WIDTH, SSD1306_I2C_TIMEOUT);
    if (status != HAL_OK)
    {
      return status;
    }

    ssd1306_dirty_pages &= (uint8_t)~(1U << page);
  }

  return HAL_OK;
}

HAL_StatusTypeDef SSD1306_DisplayOn(uint8_t on)
{
  return ssd1306_WriteCommand(on ? 0xAFU : 0xAEU);
}

HAL_StatusTypeDef SSD1306_SetContrast(uint8_t contrast)
{
  HAL_StatusTypeDef status = ssd1306_WriteCommand(0x81U);
  if (status != HAL_OK)
  {
    return status;
  }
  return ssd1306_WriteCommand(contrast);
}

void SSD1306_Fill(SSD1306_Color_t color)
{
  memset(ssd1306_buffer, (color == SSD1306_COLOR_BLACK) ? 0x00 : 0xFF, sizeof(ssd1306_buffer));
  ssd1306_dirty_pages = 0xFFU;
}

void SSD1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_Color_t color)
{
  uint16_t idx;
  uint8_t page;
  uint8_t bit;
  uint8_t next_val;

  if ((x >= SSD1306_WIDTH) || (y >= SSD1306_HEIGHT))
  {
    return;
  }

  page = (uint8_t)(y / 8U);
  idx = (uint16_t)x + ((uint16_t)page * SSD1306_WIDTH);
  bit = (uint8_t)(1U << (y % 8U));
  next_val = (color == SSD1306_COLOR_WHITE)
             ? (uint8_t)(ssd1306_buffer[idx] | bit)
             : (uint8_t)(ssd1306_buffer[idx] & (uint8_t)~bit);

  if (next_val != ssd1306_buffer[idx])
  {
    ssd1306_buffer[idx] = next_val;
    ssd1306_dirty_pages |= (uint8_t)(1U << page);
  }
}

void SSD1306_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, SSD1306_Color_t color)
{
  int16_t dx = (x1 >= x0) ? (int16_t)(x1 - x0) : (int16_t)(x0 - x1);
  int16_t dy = (y1 >= y0) ? (int16_t)(y1 - y0) : (int16_t)(y0 - y1);
  int16_t sx = (x0 < x1) ? 1 : -1;
  int16_t sy = (y0 < y1) ? 1 : -1;
  int16_t err = dx - dy;
  int16_t cx = (int16_t)x0;
  int16_t cy = (int16_t)y0;

  while (1)
  {
    if ((cx >= 0) && (cy >= 0))
    {
      SSD1306_DrawPixel((uint8_t)cx, (uint8_t)cy, color);
    }
    if ((cx == (int16_t)x1) && (cy == (int16_t)y1))
    {
      break;
    }
    int16_t e2 = 2 * err;
    if (e2 > -dy)
    {
      err -= dy;
      cx += sx;
    }
    if (e2 < dx)
    {
      err += dx;
      cy += sy;
    }
  }
}

void SSD1306_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, SSD1306_Color_t color)
{
  if ((w == 0U) || (h == 0U))
  {
    return;
  }

  uint8_t x2 = (uint8_t)(x + w - 1U);
  uint8_t y2 = (uint8_t)(y + h - 1U);
  SSD1306_DrawLine(x, y, x2, y, color);
  SSD1306_DrawLine(x, y2, x2, y2, color);
  SSD1306_DrawLine(x, y, x, y2, color);
  SSD1306_DrawLine(x2, y, x2, y2, color);
}

void SSD1306_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, SSD1306_Color_t color)
{
  for (uint8_t dy = 0U; dy < h; dy++)
  {
    for (uint8_t dx = 0U; dx < w; dx++)
    {
      SSD1306_DrawPixel((uint8_t)(x + dx), (uint8_t)(y + dy), color);
    }
  }
}

void SSD1306_DrawHeart(uint8_t x, uint8_t y, uint8_t beating, SSD1306_Color_t color)
{
  SSD1306_Color_t bg = (color == SSD1306_COLOR_WHITE) ? SSD1306_COLOR_BLACK : SSD1306_COLOR_WHITE;
  const uint16_t *bitmap = (beating != 0U) ? heart_big : heart_small;

  for (uint8_t row = 0U; row < 14U; row++)
  {
    uint16_t row_bits = bitmap[row];
    for (uint8_t col = 0U; col < 16U; col++)
    {
      uint8_t on = ((row_bits & (uint16_t)(0x8000U >> col)) != 0U) ? 1U : 0U;
      SSD1306_DrawPixel((uint8_t)(x + col), (uint8_t)(y + row), (on != 0U) ? color : bg);
    }
  }
}

void SSD1306_SetCursor(uint8_t x, uint8_t y)
{
  ssd1306_cursor_x = x;
  ssd1306_cursor_y = y;
}

void SSD1306_WriteChar(char ch, SSD1306_Color_t color)
{
  SSD1306_Color_t bg = (color == SSD1306_COLOR_WHITE) ? SSD1306_COLOR_BLACK : SSD1306_COLOR_WHITE;
  const uint8_t *glyph;

  if (ch == '\r')
  {
    ssd1306_cursor_x = 0U;
    return;
  }
  if (ch == '\n')
  {
    ssd1306_cursor_x = 0U;
    ssd1306_cursor_y = (uint8_t)(ssd1306_cursor_y + 8U);
    return;
  }

  if ((ch < ' ') || (ch > '~'))
  {
    ch = ' ';
  }

  if ((ssd1306_cursor_x + 6U) > SSD1306_WIDTH)
  {
    ssd1306_cursor_x = 0U;
    ssd1306_cursor_y = (uint8_t)(ssd1306_cursor_y + 8U);
  }
  if ((ssd1306_cursor_y + 8U) > SSD1306_HEIGHT)
  {
    return;
  }

  glyph = font5x7[(uint8_t)(ch - ' ')];

  for (uint8_t col = 0U; col < 5U; col++)
  {
    uint8_t bits = glyph[col];
    for (uint8_t row = 0U; row < 7U; row++)
    {
      SSD1306_DrawPixel((uint8_t)(ssd1306_cursor_x + col),
                        (uint8_t)(ssd1306_cursor_y + row),
                        ((bits & (1U << row)) != 0U) ? color : bg);
    }
    /* Bottom 1px row of the 8px line height */
    SSD1306_DrawPixel((uint8_t)(ssd1306_cursor_x + col),
                      (uint8_t)(ssd1306_cursor_y + 7U), bg);
  }

  /* 1px horizontal gap between characters */
  for (uint8_t row = 0U; row < 8U; row++)
  {
    SSD1306_DrawPixel((uint8_t)(ssd1306_cursor_x + 5U),
                      (uint8_t)(ssd1306_cursor_y + row), bg);
  }

  ssd1306_cursor_x = (uint8_t)(ssd1306_cursor_x + 6U);
}

void SSD1306_WriteString(const char *str, SSD1306_Color_t color)
{
  if (str == NULL)
  {
    return;
  }

  while (*str != '\0')
  {
    SSD1306_WriteChar(*str++, color);
  }
}

void SSD1306_WriteCharScaled(char ch, uint8_t scale, SSD1306_Color_t color)
{
  SSD1306_Color_t bg = (color == SSD1306_COLOR_WHITE) ? SSD1306_COLOR_BLACK : SSD1306_COLOR_WHITE;
  const uint8_t *glyph;
  uint8_t char_w;
  uint8_t char_h;

  if (scale <= 1U)
  {
    SSD1306_WriteChar(ch, color);
    return;
  }

  char_w = (uint8_t)(6U * scale);
  char_h = (uint8_t)(8U * scale);

  if (ch == '\r')
  {
    ssd1306_cursor_x = 0U;
    return;
  }
  if (ch == '\n')
  {
    ssd1306_cursor_x = 0U;
    ssd1306_cursor_y = (uint8_t)(ssd1306_cursor_y + char_h);
    return;
  }

  if ((ch < ' ') || (ch > '~'))
  {
    ch = ' ';
  }

  if ((ssd1306_cursor_x + char_w) > SSD1306_WIDTH)
  {
    ssd1306_cursor_x = 0U;
    ssd1306_cursor_y = (uint8_t)(ssd1306_cursor_y + char_h);
  }
  if ((ssd1306_cursor_y + char_h) > SSD1306_HEIGHT)
  {
    return;
  }

  glyph = font5x7[(uint8_t)(ch - ' ')];

  for (uint8_t col = 0U; col < 5U; col++)
  {
    uint8_t bits = glyph[col];
    for (uint8_t row = 0U; row < 7U; row++)
    {
      SSD1306_FillRect((uint8_t)(ssd1306_cursor_x + (col * scale)),
                       (uint8_t)(ssd1306_cursor_y + (row * scale)),
                       scale, scale,
                       ((bits & (1U << row)) != 0U) ? color : bg);
    }
    SSD1306_FillRect((uint8_t)(ssd1306_cursor_x + (col * scale)),
                     (uint8_t)(ssd1306_cursor_y + (7U * scale)),
                     scale, scale, bg);
  }

  SSD1306_FillRect((uint8_t)(ssd1306_cursor_x + (5U * scale)),
                   ssd1306_cursor_y, scale, char_h, bg);

  ssd1306_cursor_x = (uint8_t)(ssd1306_cursor_x + char_w);
}

void SSD1306_WriteStringScaled(const char *str, uint8_t scale, SSD1306_Color_t color)
{
  if (str == NULL)
  {
    return;
  }

  while (*str != '\0')
  {
    SSD1306_WriteCharScaled(*str++, scale, color);
  }
}
