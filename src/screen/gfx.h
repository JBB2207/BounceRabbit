#pragma once
#include <stdint.h>

#define COLOR_BLACK  0x0000
#define COLOR_WHITE  0xFFFF

void disp_drawChar(int16_t x, int16_t y, char c, uint16_t fg, uint16_t bg, uint8_t scale);

void disp_drawText(int16_t x, int16_t y, const char *str, uint16_t fg, uint16_t bg, uint8_t scale);

int16_t disp_textWidth(const char *str, uint8_t scale);

void disp_fillScreen(uint16_t color);
void disp_fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
