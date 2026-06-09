#pragma once
#include "../config/config.h"

void  battery_init();
int   battery_readLevel();    // % (0-100)
float battery_readVoltage();  // V
