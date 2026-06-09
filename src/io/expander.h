#pragma once
#include "../config/config.h"

void expander_init();
void expander_pinMode(uint8_t pin, uint8_t mode);   // pin 0-15
void expander_digitalWrite(uint8_t pin, bool val);
bool expander_digitalRead(uint8_t pin);
