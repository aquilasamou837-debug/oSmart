#include "voltage.h"
#include <Arduino.h>

static float _readADC(int pin, float ratio) {
    int raw = analogRead(pin);
    float volt = (raw / 4095.0) * ADC_REF_VOLTAGE;
    return volt * ratio;
}

void voltage_init() {
    analogReadResolution(12);
    analogSetAttenuation(ADC_11db); // Plage 0-3.3V
    pinMode(PIN_VOLTAGE_PV,     INPUT);
    pinMode(PIN_VOLTAGE_SBEE,   INPUT);
    pinMode(PIN_VOLTAGE_GROUPE, INPUT);
}

float voltage_readPV() {
    return _readADC(PIN_VOLTAGE_PV, VOLTAGE_DIVIDER_RATIO);
}

float voltage_readSBEE() {
    // Pour 220V AC : utiliser un transformateur + redresseur
    // La valeur ADC représente la tension redressée ramenée à 3.3V
    return _readADC(PIN_VOLTAGE_SBEE, VOLTAGE_DIVIDER_RATIO);
}

float voltage_readGroupe() {
    return _readADC(PIN_VOLTAGE_GROUPE, VOLTAGE_DIVIDER_RATIO);
}

float voltage_getActive(SystemData* d) {
    switch (d->sourceActive) {
        case 0: return d->tensionPV;
        case 1: return d->tensionSBEE;
        case 2: return d->tensionGroupe;
        default: return 0.0;
    }
}

int voltage_detectSource(SystemData* d) {
    // Priorité : SBEE > Groupe > PV
    if (d->tensionSBEE   >= TENSION_SBEE_MIN)   return 1;
    if (d->tensionGroupe >= TENSION_GROUPE_MIN)  return 2;
    if (d->tensionPV     >= TENSION_PV_MIN)      return 0;
    return -1; // aucune source
}
