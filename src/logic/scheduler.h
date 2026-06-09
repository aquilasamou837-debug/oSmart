#pragma once
#include "../config/config.h"

struct PumpSchedule {
    int heure;
    int minute;
    int durationMin; // durée en minutes
    bool active;
};

void scheduler_init(SystemData* d);
void scheduler_tick(SystemData* d);
void scheduler_addSlot(int heure, int minute, int durationMin);
