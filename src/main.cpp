// ================================================================
//  O-Smart ESP32 — main.cpp
//  Système de gestion de pompage automatique
//
//  Architecture :
//    display/    — écran TFT ILI9341 2.4"
//    sensors/    — ultrasons, tension, intensité, batterie
//    io/         — relais, boutons, LEDs, MCP23017
//    comm/       — WiFi, MQTT, module SIM, BLE
//    logic/      — machine d'état, alertes, planificateur
//    config/     — pins, seuils, constantes
// ================================================================

// ----------------------------------------------------------------
//  Includes système
// ----------------------------------------------------------------
#include <Arduino.h>

// ----------------------------------------------------------------
//  Config globale (à inclure EN PREMIER)
// ----------------------------------------------------------------
#include "config/config.h"
#include "config/secrets.h"

// ----------------------------------------------------------------
//  Modules display
// ----------------------------------------------------------------
#include "display/display.h"
#include "display/ui_home.h"
#include "display/ui_alerts.h"

// ----------------------------------------------------------------
//  Modules capteurs
// ----------------------------------------------------------------
#include "sensors/ultrasonic.h"
#include "sensors/voltage.h"
#include "sensors/current.h"
#include "sensors/battery.h"

// ----------------------------------------------------------------
//  Modules I/O
// ----------------------------------------------------------------
#include "io/relay.h"
#include "io/buttons.h"
#include "io/leds.h"
#include "io/expander.h"

// ----------------------------------------------------------------
//  Modules communication
// ----------------------------------------------------------------
#include "comm/wifi_manager.h"
#include "comm/mqtt_client.h"
#include "comm/sim_module.h"

// ----------------------------------------------------------------
//  Logique métier
// ----------------------------------------------------------------
#include "logic/state_machine.h"
#include "logic/alerts.h"
#include "logic/scheduler.h"

// ================================================================
//  DONNÉES SYSTÈME PARTAGÉES
//  Structure centrale lue par tous les modules
// ================================================================
SystemData sysData;

// ================================================================
//  TIMERS (millis non-bloquants)
// ================================================================
unsigned long lastSensorRead   = 0;
unsigned long lastDisplayUpdate = 0;
unsigned long lastMqttUpdate   = 0;
unsigned long lastSchedulerCheck = 0;
unsigned long lastAlertCheck   = 0;

// ================================================================
//  SETUP
// ================================================================
void setup() {
  Serial.begin(115200);
  Serial.println("\n=== O-Smart ESP32 démarrage ===");

  // ── 1. Expandeur I2C MCP23017 (en premier : pilote boutons + LEDs)
  Serial.println("[INIT] Expandeur I2C MCP23017...");
  expander_init();

  // ── 2. Relais pompe
  Serial.println("[INIT] Relais...");
  relay_init();

  // ── 3. Boutons physiques
  Serial.println("[INIT] Boutons...");
  buttons_init();

  // ── 4. LEDs indicateurs
  Serial.println("[INIT] LEDs...");
  leds_init();

  // ── 5. Capteurs
  Serial.println("[INIT] Capteur ultrasons...");
  ultrasonic_init();

  Serial.println("[INIT] Capteurs tension...");
  voltage_init();

  Serial.println("[INIT] Capteur intensité...");
  current_init();

  Serial.println("[INIT] Capteur batterie...");
  battery_init();

  // ── 6. Écran TFT
  Serial.println("[INIT] Écran TFT...");
  display_init();
  ui_home_draw(&sysData);      // Dessine l'interface complète
  Serial.println("[INIT] Écran OK");

  // ── 7. WiFi
  Serial.println("[INIT] WiFi...");
  wifi_init(WIFI_SSID, WIFI_PASSWORD);
  if (wifi_isConnected()) {
    Serial.println("[INIT] WiFi OK — " + wifi_getIP());
    sysData.wifiRssi = wifi_getRSSI();

    // ── 8. MQTT (seulement si WiFi connecté)
    Serial.println("[INIT] MQTT...");
    mqtt_init(MQTT_BROKER, MQTT_PORT, MQTT_USER, MQTT_PASS);
    mqtt_connect();
  } else {
    Serial.println("[WARN] WiFi non disponible — mode dégradé");
  }

  // ── 9. Module SIM (GSM / 4G)
  Serial.println("[INIT] Module SIM...");
  sim_init();
  if (sim_isReady()) {
    Serial.println("[INIT] SIM OK — signal: " + String(sim_getSignal()));
  } else {
    Serial.println("[WARN] Module SIM non détecté");
  }

  // ── 10. Machine d'état + planificateur
  Serial.println("[INIT] Machine d'état...");
  stateMachine_init(&sysData);

  Serial.println("[INIT] Planificateur...");
  scheduler_init(&sysData);

  // ── 11. Lecture initiale des capteurs
  sysData.niveauReservoir = ultrasonic_readLevel();
  sysData.tensionPV       = voltage_readPV();
  sysData.tensionSBEE     = voltage_readSBEE();
  sysData.tensionGroupe   = voltage_readGroupe();
  sysData.intensite       = current_read();
  sysData.puissance       = sysData.tensionSBEE * sysData.intensite;
  sysData.batteryLevel    = battery_readLevel();
  sysData.batteryVoltage  = battery_readVoltage();

  // ── 12. LEDs état initial
  leds_setWifi(wifi_isConnected());
  leds_setPompe(sysData.pompeActive);
  leds_setAlerte(false);

  Serial.println("=== O-Smart prêt ===\n");
}

// ================================================================
//  LOOP — tâches non-bloquantes par timers
// ================================================================
void loop() {
  unsigned long now = millis();

  // ─────────────────────────────────────────────────
  //  A. Lecture boutons (toutes les 50 ms)
  // ─────────────────────────────────────────────────
  buttons_update();

  if (buttons_pressedModeToggle()) {
    stateMachine_toggleMode(&sysData);
    Serial.println("[BTN] Mode basculé → " +
                   String(sysData.modeAuto ? "AUTO" : "MANUEL"));
  }

  if (buttons_pressedPompeToggle() && !sysData.modeAuto) {
    stateMachine_togglePompe(&sysData);
    Serial.println("[BTN] Pompe basculée → " +
                   String(sysData.pompeActive ? "ON" : "OFF"));
  }

  // ─────────────────────────────────────────────────
  //  B. Lecture capteurs (toutes les 2 secondes)
  // ─────────────────────────────────────────────────
  if (now - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = now;

    sysData.niveauReservoir = ultrasonic_readLevel();
    sysData.tensionPV       = voltage_readPV();
    sysData.tensionSBEE     = voltage_readSBEE();
    sysData.tensionGroupe   = voltage_readGroupe();
    sysData.intensite       = current_read();
    sysData.puissance       = voltage_getActive(&sysData) * sysData.intensite;
    sysData.consommation   += (sysData.puissance * SENSOR_INTERVAL_MS) / 3600000.0;
    sysData.batteryLevel    = battery_readLevel();
    sysData.batteryVoltage  = battery_readVoltage();
    sysData.wifiRssi        = wifi_getRSSI();

    // Heure RTC ou millis
    sysData.heureMs = now;

    Serial.printf("[SENSOR] Niveau:%d%% PV:%.1fV SBEE:%.1fV I:%.2fA P:%.2fkW Bat:%d%%\n",
      sysData.niveauReservoir,
      sysData.tensionPV,
      sysData.tensionSBEE,
      sysData.intensite,
      sysData.puissance / 1000.0,
      sysData.batteryLevel);
  }

  // ─────────────────────────────────────────────────
  //  C. Machine d'état + planificateur (toutes les secondes)
  // ─────────────────────────────────────────────────
  if (now - lastSchedulerCheck >= SCHEDULER_INTERVAL_MS) {
    lastSchedulerCheck = now;

    // Planificateur (cycles programmés)
    scheduler_tick(&sysData);

    // Machine d'état (décision pompe auto)
    stateMachine_update(&sysData);

    // Commande relais selon décision
    relay_set(sysData.pompeActive);

    // LEDs
    leds_setPompe(sysData.pompeActive);
    leds_setWifi(wifi_isConnected());
  }

  // ─────────────────────────────────────────────────
  //  D. Vérification alertes (toutes les 3 secondes)
  // ─────────────────────────────────────────────────
  if (now - lastAlertCheck >= ALERT_INTERVAL_MS) {
    lastAlertCheck = now;

    alerts_check(&sysData);

    if (sysData.alerteActive) {
      leds_setAlerte(true);
      // Envoi alerte SMS si WiFi indisponible
      if (!wifi_isConnected() && sim_isReady()) {
        sim_sendSMS(ALERT_PHONE, alerts_getMessage(&sysData));
      }
    } else {
      leds_setAlerte(false);
    }
  }

  // ─────────────────────────────────────────────────
  //  E. Mise à jour écran TFT (toutes les secondes)
  // ─────────────────────────────────────────────────
  if (now - lastDisplayUpdate >= DISPLAY_INTERVAL_MS) {
    lastDisplayUpdate = now;

    ui_home_update(&sysData);          // Met à jour les zones qui ont changé

    if (sysData.alerteActive) {
      ui_alerts_show(&sysData);        // Affiche bandeau alerte
    } else {
      ui_alerts_hide();
    }
  }

  // ─────────────────────────────────────────────────
  //  F. Envoi données MQTT vers app Flutter (toutes les 5 secondes)
  // ─────────────────────────────────────────────────
  if (now - lastMqttUpdate >= MQTT_INTERVAL_MS) {
    lastMqttUpdate = now;

    if (wifi_isConnected()) {
      // Reconnexion automatique MQTT si perdu
      if (!mqtt_isConnected()) {
        mqtt_connect();
      }

      if (mqtt_isConnected()) {
        mqtt_publishData(&sysData);    // Envoie tout le sysData en JSON
        Serial.println("[MQTT] Données envoyées");
      }
    }
  }

  // ─────────────────────────────────────────────────
  //  G. Loop MQTT (réception commandes depuis l'app)
  // ─────────────────────────────────────────────────
  if (wifi_isConnected() && mqtt_isConnected()) {
    mqtt_loop();                       // Traite les messages entrants
  }

  // ─────────────────────────────────────────────────
  //  H. Watchdog léger
  // ─────────────────────────────────────────────────
  yield();
}

// ================================================================
//  CALLBACK MQTT — commandes reçues depuis l'app Flutter
//  Appelé par mqtt_loop() quand un message arrive
// ================================================================
void onMqttCommand(const char* topic, const char* payload) {
  Serial.printf("[MQTT] Commande reçue — topic:%s payload:%s\n", topic, payload);

  String t = String(topic);
  String p = String(payload);

  if (t == MQTT_TOPIC_CMD_POMPE) {
    bool demarre = (p == "ON");
    stateMachine_setManualPompe(&sysData, demarre);
    Serial.println("[MQTT] Pompe → " + p);
  }
  else if (t == MQTT_TOPIC_CMD_MODE) {
    sysData.modeAuto = (p == "AUTO");
    Serial.println("[MQTT] Mode → " + p);
  }
  else if (t == MQTT_TOPIC_CMD_RESET_CONSO) {
    sysData.consommation = 0.0;
    Serial.println("[MQTT] Consommation réinitialisée");
  }
  else {
    Serial.println("[MQTT] Commande inconnue ignorée");
  }

  // Mise à jour immédiate de l'écran après une commande
  ui_home_update(&sysData);
}