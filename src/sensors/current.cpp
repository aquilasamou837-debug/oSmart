#include "current.h"
#include <Arduino.h>

void current_init() {
    analogReadResolution(12);
    pinMode(PIN_CURRENT, INPUT);
}

float current_read() {
    // Moyenne sur 20 lectures pour stabiliser
    long sum = 0;
    for (int i = 0; i < 20; i++) {
        sum += analogRead(PIN_CURRENT);
        delayMicroseconds(100);
    }
    float raw = sum / 20.0;
    float voltage = (raw / 4095.0) * ADC_REF_VOLTAGE;
    float current = (voltage - ACS712_OFFSET) / ACS712_SENSITIVITY;
    if (current < 0) current = 0; // pas de courant négatif en DC
    return current;
}
