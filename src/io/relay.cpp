#include "relay.h"
#include <Arduino.h>

static bool _state = false;

void relay_init() {
    pinMode(PIN_RELAY_POMPE, OUTPUT);
    relay_set(false); // Éteint au démarrage
}

void relay_set(bool active) {
    _state = active;
    // Relais actif LOW : ON → LOW, OFF → HIGH
    digitalWrite(PIN_RELAY_POMPE, RELAY_ACTIVE_LOW ? !active : active);
}

bool relay_getState() {
    return _state;
}
