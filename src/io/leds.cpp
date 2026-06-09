#include "leds.h"
#include <Arduino.h>

void leds_init() {
    pinMode(PIN_LED_POMPE,  OUTPUT);
    pinMode(PIN_LED_WIFI,   OUTPUT);
    pinMode(PIN_LED_ALERTE, OUTPUT);
    digitalWrite(PIN_LED_POMPE,  LOW);
    digitalWrite(PIN_LED_WIFI,   LOW);
    digitalWrite(PIN_LED_ALERTE, LOW);
}

void leds_setPompe(bool on)  { digitalWrite(PIN_LED_POMPE,  on ? HIGH : LOW); }
void leds_setWifi(bool on)   { digitalWrite(PIN_LED_WIFI,   on ? HIGH : LOW); }
void leds_setAlerte(bool on) { digitalWrite(PIN_LED_ALERTE, on ? HIGH : LOW); }

void leds_blink(int pin, int times, int delayMs) {
    for (int i = 0; i < times; i++) {
        digitalWrite(pin, HIGH);
        delay(delayMs);
        digitalWrite(pin, LOW);
        delay(delayMs);
    }
}
