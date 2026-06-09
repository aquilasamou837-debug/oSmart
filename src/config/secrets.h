#pragma once

// ================================================================
//  O-Smart — config/secrets.h
//  !! Ne jamais commiter ce fichier sur GitHub !!
//  Ajouter "secrets.h" dans .gitignore
// ================================================================

#define WIFI_SSID       "TonReseauWiFi"
#define WIFI_PASSWORD   "TonMotDePasse"

#define MQTT_BROKER     "192.168.1.100"   // IP du broker Mosquitto
#define MQTT_USER       "osmart"
#define MQTT_PASS       "osmart2024"

// Numéro SMS pour alertes (module SIM)
// Defini aussi dans config.h, surcharge ici si besoin
// #define ALERT_PHONE  "+22961000000"
