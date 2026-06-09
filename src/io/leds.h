#pragma once
#include "../config/config.h"

void leds_init();
void leds_setPompe(bool on);
void leds_setWifi(bool on);
void leds_setAlerte(bool on);
void leds_blink(int pin, int times, int delayMs);
