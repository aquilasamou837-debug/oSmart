#include "sim_module.h"
#include <Arduino.h>

static HardwareSerial _sim(2); // UART2 de l'ESP32
static bool _ready = false;

static bool _sendAT(const char* cmd, const char* expected, int timeoutMs = 2000) {
    _sim.println(cmd);
    unsigned long start = millis();
    String response = "";
    while (millis() - start < (unsigned long)timeoutMs) {
        while (_sim.available()) {
            response += (char)_sim.read();
        }
        if (response.indexOf(expected) >= 0) return true;
    }
    return false;
}

void sim_init() {
    _sim.begin(SIM_BAUD, SERIAL_8N1, SIM_RX, SIM_TX);
    delay(1000);

    if (_sendAT("AT", "OK")) {
        _sendAT("AT+CMGF=1", "OK");  // Mode SMS texte
        _sendAT("AT+CSCS=\"GSM\"", "OK");
        _ready = true;
        Serial.println("[SIM] Module OK");
    } else {
        Serial.println("[SIM] Module non détecté");
        _ready = false;
    }
}

bool sim_isReady() { return _ready; }

int sim_getSignal() {
    _sim.println("AT+CSQ");
    delay(500);
    String resp = "";
    while (_sim.available()) resp += (char)_sim.read();
    int idx = resp.indexOf("+CSQ: ");
    if (idx < 0) return 0;
    return resp.substring(idx + 6).toInt();
}

bool sim_sendSMS(const char* number, const char* message) {
    if (!_ready) return false;
    _sim.print("AT+CMGS=\"");
    _sim.print(number);
    _sim.println("\"");
    delay(500);
    _sim.print(message);
    _sim.write(26); // Ctrl+Z = envoyer
    return _sendAT("", "+CMGS:", 10000);
}
