#include "mqtt_client.h"
#include <PubSubClient.h>
#include <WiFi.h>
#include <ArduinoJson.h>

static WiFiClient   _wifiClient;
static PubSubClient _mqtt(_wifiClient);

static const char* _user;
static const char* _pass;

static void _onMessage(char* topic, byte* payload, unsigned int length) {
    char msg[128] = {0};
    memcpy(msg, payload, min(length, (unsigned int)127));
    onMqttCommand(topic, msg);
}

void mqtt_init(const char* broker, int port, const char* user, const char* pass) {
    _user = user;
    _pass = pass;
    _mqtt.setServer(broker, port);
    _mqtt.setCallback(_onMessage);
    _mqtt.setKeepAlive(30);
}

void mqtt_connect() {
    if (_mqtt.connect("OSmart-ESP32", _user, _pass)) {
        Serial.println("[MQTT] Connecté");
        // Abonnement aux topics de commande
        _mqtt.subscribe(MQTT_TOPIC_CMD_POMPE);
        _mqtt.subscribe(MQTT_TOPIC_CMD_MODE);
        _mqtt.subscribe(MQTT_TOPIC_CMD_RESET_CONSO);
    } else {
        Serial.printf("[MQTT] Echec connexion (code %d)\n", _mqtt.state());
    }
}

bool mqtt_isConnected() {
    return _mqtt.connected();
}

void mqtt_loop() {
    _mqtt.loop();
}

void mqtt_publishData(SystemData* d) {
    StaticJsonDocument<512> doc;
    doc["niveau"]      = d->niveauReservoir;
    doc["tensionPV"]   = d->tensionPV;
    doc["tensionSBEE"] = d->tensionSBEE;
    doc["tensionGroupe"] = d->tensionGroupe;
    doc["sourceActive"]= d->sourceActive;
    doc["intensite"]   = d->intensite;
    doc["puissance"]   = d->puissance;
    doc["conso"]       = d->consommation;
    doc["batLevel"]    = d->batteryLevel;
    doc["batVolt"]     = d->batteryVoltage;
    doc["pompe"]       = d->pompeActive;
    doc["modeAuto"]    = d->modeAuto;
    doc["alerte"]      = d->alerteActive;
    doc["alerteCode"]  = d->alerteCode;
    doc["rssi"]        = d->wifiRssi;

    char buf[512];
    serializeJson(doc, buf);
    _mqtt.publish(MQTT_TOPIC_DATA, buf, true); // retain=true
    d->mqttConnecte = true;
}

void mqtt_publishAlert(SystemData* d) {
    if (!_mqtt.connected()) return;
    StaticJsonDocument<128> doc;
    doc["code"]    = d->alerteCode;
    doc["message"] = d->alerteMsg;
    char buf[128];
    serializeJson(doc, buf);
    _mqtt.publish(MQTT_TOPIC_ALERT, buf);
}
