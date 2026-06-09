#include "wifi_manager.h"
#include <WiFi.h>

static const char* _ssid;
static const char* _pass;

void wifi_init(const char* ssid, const char* password) {
    _ssid = ssid;
    _pass = password;
    WiFi.mode(WIFI_STA);
    WiFi.begin(_ssid, _pass);
    Serial.print("[WiFi] Connexion");
    int tries = 0;
    while (WiFi.status() != WL_CONNECTED && tries < 20) {
        delay(500);
        Serial.print(".");
        tries++;
    }
    Serial.println(WiFi.status() == WL_CONNECTED ? " OK" : " ECHEC");
}

bool wifi_isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

String wifi_getIP() {
    return WiFi.localIP().toString();
}

int wifi_getRSSI() {
    return WiFi.RSSI();
}

void wifi_reconnectIfNeeded() {
    if (!wifi_isConnected()) {
        WiFi.reconnect();
    }
}
