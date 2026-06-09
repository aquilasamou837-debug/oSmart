#pragma once
#include "../config/config.h"

void stateMachine_init(SystemData* d);
void stateMachine_update(SystemData* d);
void stateMachine_toggleMode(SystemData* d);
void stateMachine_togglePompe(SystemData* d);
void stateMachine_setManualPompe(SystemData* d, bool on);
