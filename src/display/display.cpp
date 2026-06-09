#include "display.h"
#include <TFT_eSPI.h>

static TFT_eSPI tft;

void display_init() {
    tft.init();
    tft.setRotation(0);
    tft.fillScreen(TFT_BLACK);
}

void display_clear() {
    tft.fillScreen(TFT_BLACK);
}

void display_drawRect(int x, int y, int w, int h, uint16_t color) {
    tft.drawRect(x, y, w, h, color);
}

void display_fillRect(int x, int y, int w, int h, uint16_t color) {
    tft.fillRect(x, y, w, h, color);
}

void display_drawText(int x, int y, const char* text, uint16_t color, uint8_t size) {
    tft.setTextColor(color, TFT_BLACK);
    tft.setTextSize(size);
    tft.setCursor(x, y);
    tft.print(text);
}

void display_drawNumber(int x, int y, int value, uint16_t color, uint8_t size) {
    tft.setTextColor(color, TFT_BLACK);
    tft.setTextSize(size);
    tft.setCursor(x, y);
    tft.print(value);
}

void display_drawFloat(int x, int y, float value, uint8_t decimals, uint16_t color, uint8_t size) {
    tft.setTextColor(color, TFT_BLACK);
    tft.setTextSize(size);
    tft.setCursor(x, y);
    tft.print(value, decimals);
}

void display_drawProgressBar(int x, int y, int w, int h, int percent, uint16_t colorBar, uint16_t colorBg) {
    percent = constrain(percent, 0, 100);
    tft.fillRect(x, y, w, h, colorBg);
    int filled = (w * percent) / 100;
    if (filled > 0) tft.fillRect(x, y, filled, h, colorBar);
    tft.drawRect(x, y, w, h, TFT_WHITE);
}
