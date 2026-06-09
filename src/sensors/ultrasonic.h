#pragma once
#include "../config/config.h"

void ultrasonic_init();
int  ultrasonic_readLevel();   // Retourne % (0-100)
int  ultrasonic_readCm();      // Retourne distance brute en cm
