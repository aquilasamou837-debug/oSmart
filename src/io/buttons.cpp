#include "buttons.h"
#include <Arduino.h>

struct Button {
    int pin;
    bool lastState;
    bool pressed;
    unsigned long lastDebounce;
};

static Button btnMode  = { PIN_BTN_MODE,  HIGH, false, 0 };
static Button btnPompe = { PIN_BTN_POMPE, HIGH, false, 0 };

static void _update(Button& btn) {
    btn.pressed = false;
    bool reading = digitalRead(btn.pin);
    if (reading != btn.lastState) {
        btn.lastDebounce = millis();
    }
    if ((millis() - btn.lastDebounce) > BTN_DEBOUNCE_MS) {
        if (btn.lastState == HIGH && reading == LOW) {
            btn.pressed = true; // Front descendant = appui
        }
        btn.lastState = reading;
    }
}

void buttons_init() {
    pinMode(PIN_BTN_MODE,  INPUT_PULLUP);
    pinMode(PIN_BTN_POMPE, INPUT_PULLUP);
}

void buttons_update() {
    _update(btnMode);
    _update(btnPompe);
}

bool buttons_pressedModeToggle()  { return btnMode.pressed;  }
bool buttons_pressedPompeToggle() { return btnPompe.pressed; }
