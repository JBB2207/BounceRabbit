#pragma once
#include <stdint.h>

#define DISP_WIDTH   294
#define DISP_HEIGHT  126

#define TFT_SCK   5
#define TFT_MOSI  6
#define TFT_DC    7
#define TFT_RES   8
#define TFT_CS    9
#define TFT_BL    10

#define TFT_SPI_FREQ  80000000
#define TFT_SPI_MODE  SPI_MODE0

void JD9613_Init(void);
void lcd_fill(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void lcd_DrawPoint(uint16_t x, uint16_t y, uint16_t color);
void lcd_PushColors(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t *data);
void lcd_PushColors(uint16_t *data, uint32_t len);
void lcd_sleep(void);