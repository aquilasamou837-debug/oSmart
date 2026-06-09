#pragma once
#include "../config/config.h"

void mqtt_init(const char* broker, int port, const char* user, const char* pass);
void mqtt_connect();
bool mqtt_isConnected();
void mqtt_loop();
void mqtt_publishData(SystemData* d);
void mqtt_publishAlert(SystemData* d);

// Callback défini dans main.cpp
extern void onMqttCommand(const char* topic, const char* payload);
