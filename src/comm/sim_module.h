#pragma once
#include "../config/config.h"

void   sim_init();
bool   sim_isReady();
int    sim_getSignal();           // Qualité signal 0-31
bool   sim_sendSMS(const char* number, const char* message);
