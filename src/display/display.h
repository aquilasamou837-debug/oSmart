#pragma once
#include "../config/config.h"

void display_init();
void display_clear();
void display_drawRect(int x, int y, int w, int h, uint16_t color);
void display_fillRect(int x, int y, int w, int h, uint16_t color);
void display_drawText(int x, int y, const char* text, uint16_t color, uint8_t size);
void display_drawNumber(int x, int y, int value, uint16_t color, uint8_t size);
void display_drawFloat(int x, int y, float value, uint8_t decimals, uint16_t color, uint8_t size);
void display_drawProgressBar(int x, int y, int w, int h, int percent, uint16_t colorBar, uint16_t colorBg);
