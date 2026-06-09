#pragma once
#include "../config/config.h"
#include <string>
#include <iostream>

void   wifi_init(const char* ssid, const char* password);
bool   wifi_isConnected();
string wifi_getIP();
int    wifi_getRSSI();
void   wifi_reconnectIfNeeded();
