#include "scheduler.h"
#include <Arduino.h>

#define MAX_SLOTS 5

static PumpSchedule _slots[MAX_SLOTS];
static int _slotCount = 0;
static unsigned long _pumpStartMs = 0;
static bool _schedulerRunning = false;

void scheduler_init(SystemData* d) {
    _slotCount = 0;
    _schedulerRunning = false;

    // Cycles par défaut (à personnaliser)
    scheduler_addSlot(6,  0, 30);  // 06:00 → 30 min
    scheduler_addSlot(12, 30, 20); // 12:30 → 20 min
    scheduler_addSlot(18, 0, 30);  // 18:00 → 30 min
}

void scheduler_addSlot(int heure, int minute, int durationMin) {
    if (_slotCount >= MAX_SLOTS) return;
    _slots[_slotCount++] = { heure, minute, durationMin, true };
}

void scheduler_tick(SystemData* d) {
    if (!d->modeAuto) return; // Planificateur actif seulement en AUTO

    for (int i = 0; i < _slotCount; i++) {
        PumpSchedule& s = _slots[i];
        if (!s.active) continue;

        bool isStartTime = (d->heure == s.heure && d->minute == s.minute && d->seconde == 0);

        if (isStartTime && !_schedulerRunning) {
            _schedulerRunning = true;
            _pumpStartMs = millis();
            d->pompeActive = true;
            Serial.printf("[SCHED] Cycle démarré %02d:%02d durée=%dmin\n",
                          s.heure, s.minute, s.durationMin);
        }
    }

    // Arrêt après la durée programmée
    if (_schedulerRunning) {
        unsigned long elapsed = millis() - _pumpStartMs;
        // Trouver le slot en cours pour sa durée
        for (int i = 0; i < _slotCount; i++) {
            if (_slots[i].active) {
                unsigned long maxMs = (unsigned long)_slots[i].durationMin * 60000UL;
                if (elapsed >= maxMs) {
                    _schedulerRunning = false;
                    d->pompeActive = false;
                    Serial.println("[SCHED] Cycle terminé");
                    break;
                }
            }
        }
    }
}
