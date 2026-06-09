#include "ultrasonic.h"
#include <Arduino.h>

void ultrasonic_init() {
    pinMode(ULTRASONIC_TRIG, OUTPUT);
    pinMode(ULTRASONIC_ECHO, INPUT);
    digitalWrite(ULTRASONIC_TRIG, LOW);
}

int ultrasonic_readCm() {
    digitalWrite(ULTRASONIC_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(ULTRASONIC_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(ULTRASONIC_TRIG, LOW);

    long duration = pulseIn(ULTRASONIC_ECHO, HIGH, 30000); // timeout 30ms
    if (duration == 0) return -1; // pas de réponse

    int distance = (int)(duration * 0.034 / 2);
    return distance;
}

int ultrasonic_readLevel() {
    int cm = ultrasonic_readCm();
    if (cm < 0) return -1;

    // Le capteur est en haut du réservoir → plus la distance est petite, plus le niveau est haut
    int niveauCm = RESERVOIR_HEIGHT_CM - cm;
    niveauCm = constrain(niveauCm, 0, RESERVOIR_HEIGHT_CM);
    return map(niveauCm, 0, RESERVOIR_HEIGHT_CM, 0, 100);
}
