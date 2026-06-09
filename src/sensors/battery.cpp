#include "battery.h"
#include <Arduino.h>


void battery_init() {
    analogReadResolution(12);
    pinMode(PIN_BATTERY, INPUT);
}

float battery_readVoltage() {
    int raw = analogRead(PIN_BATTERY);
    float volt = (raw / 4095.0) * ADC_REF_VOLTAGE;
    return volt * VOLTAGE_DIVIDER_RATIO;
}

int battery_readLevel() {
    float v = battery_readVoltage();
    v = constrain(v, BATTERY_MIN_V, BATTERY_MAX_V);
    return (int)map((long)(v * 100), (long)(BATTERY_MIN_V * 100),
                    (long)(BATTERY_MAX_V * 100), 0, 100);
}
