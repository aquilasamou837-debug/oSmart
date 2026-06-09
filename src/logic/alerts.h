#pragma once
#include "../config/config.h"

void        alerts_check(SystemData* d);
const char* alerts_getMessage(SystemData* d);
void        alerts_clear(SystemData* d);
