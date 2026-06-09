#include "ui_home.h"
#include "display.h"
#include <TFT_eSPI.h>

// Couleurs
#define CLR_BG       0x0000
#define CLR_HEADER   0x0019
#define CLR_CARD     0x000C
#define CLR_BORDER   0x0210
#define CLR_GREEN    0x07E8
#define CLR_CYAN     0x05FF
#define CLR_YELLOW   0xFFE0
#define CLR_RED      0xF800
#define CLR_ORANGE   0xFB40
#define CLR_GRAY     0x4208
#define CLR_WHITE    0xFFFF

// Cache pour rafraichissement partiel
static int   _lastNiveau    = -1;
static float _lastTensionPV = -1;
static float _lastTensionSBEE = -1;
static float _lastTensionGroupe = -1;
static float _lastIntens    = -1;
static float _lastPuissance = -1;
static float _lastConso     = -1;
static int   _lastBat       = -1;
static int   _lastRssi      = -1;
static bool  _lastPompe     = false;
static bool  _lastMode      = true;
static int   _lastH = -1, _lastM = -1, _lastS = -1;
static int   _lastSrc       = -1;

extern TFT_eSPI tft;

// ── Dessine le squelette complet (appelé une seule fois)
void ui_home_draw(SystemData* d) {
    tft.fillScreen(CLR_BG);

    // Header
    tft.fillRect(0, 0, 240, 20, CLR_HEADER);
    tft.setTextColor(CLR_CYAN);  tft.setTextSize(1);
    tft.setCursor(4, 7); tft.print("O-SMART");

    // Labels fixes
    tft.setTextColor(CLR_GRAY); tft.setTextSize(1);
    tft.setCursor(4,  24); tft.print("SOURCES");
    tft.setCursor(4,  82); tft.print("RESERVOIR");
    tft.setCursor(4, 116); tft.print("ELECTRIQUE");
    tft.setCursor(4, 166); tft.print("BATTERIE");
    tft.setCursor(124,166); tft.print("WiFi");
    tft.setCursor(4, 202); tft.print("POMPE");
    tft.setCursor(124,202); tft.print("MODE");

    // Séparateurs
    for (int y : {20, 78, 112, 162, 196, 244, 284}) {
        tft.drawFastHLine(0, y, 240, CLR_BORDER);
    }
    tft.drawFastVLine(120, 162, 34, CLR_BORDER);
    tft.drawFastVLine(120, 196, 48, CLR_BORDER);

    // Status bar bas
    tft.fillRect(0, 304, 240, 16, 0x0842);

    ui_home_update(d);
}

// ── Mise à jour partielle (appelée chaque seconde)
void ui_home_update(SystemData* d) {

    // ── Heure
    if (d->heure != _lastH || d->minute != _lastM || d->seconde != _lastS) {
        _lastH = d->heure; _lastM = d->minute; _lastS = d->seconde;
        tft.fillRect(120, 4, 116, 14, CLR_HEADER);
        tft.setTextColor(CLR_YELLOW); tft.setTextSize(1);
        tft.setCursor(124, 7);
        if (d->heure   < 10) tft.print("0"); tft.print(d->heure);   tft.print(":");
        if (d->minute  < 10) tft.print("0"); tft.print(d->minute);  tft.print(":");
        if (d->seconde < 10) tft.print("0"); tft.print(d->seconde);
        // Mode AUTO/MANUEL à droite du header
        tft.setTextColor(d->modeAuto ? CLR_GREEN : CLR_ORANGE);
        tft.setCursor(190, 7);
        tft.print(d->modeAuto ? "AUTO" : "MAN");
    }

    // ── Sources (PV / SBEE / Groupe)
    if (d->tensionPV != _lastTensionPV || d->tensionSBEE != _lastTensionSBEE ||
        d->tensionGroupe != _lastTensionGroupe || d->sourceActive != _lastSrc) {

        _lastTensionPV = d->tensionPV;
        _lastTensionSBEE = d->tensionSBEE;
        _lastTensionGroupe = d->tensionGroupe;
        _lastSrc = d->sourceActive;

        // PV (col 0)
        tft.fillRect(0, 35, 78, 40, CLR_CARD);
        tft.drawRect(0, 35, 78, 40, d->sourceActive == 0 ? CLR_GREEN : CLR_BORDER);
        tft.setTextColor(CLR_GRAY); tft.setTextSize(1);
        tft.setCursor(4, 38); tft.print("PV");
        tft.setTextColor(CLR_YELLOW); tft.setTextSize(2);
        tft.setCursor(4, 50); tft.print(d->tensionPV, 1); tft.setTextSize(1); tft.print("V");

        // SBEE (col 1)
        tft.fillRect(82, 35, 76, 40, CLR_CARD);
        tft.drawRect(82, 35, 76, 40, d->sourceActive == 1 ? CLR_GREEN : CLR_BORDER);
        tft.setTextColor(CLR_GRAY); tft.setTextSize(1);
        tft.setCursor(86, 38); tft.print("SBEE");
        tft.setTextColor(CLR_GREEN); tft.setTextSize(2);
        tft.setCursor(86, 50); tft.print((int)d->tensionSBEE); tft.setTextSize(1); tft.print("V");

        // Groupe (col 2)
        tft.fillRect(162, 35, 78, 40, CLR_CARD);
        tft.drawRect(162, 35, 78, 40, d->sourceActive == 2 ? CLR_GREEN : CLR_BORDER);
        tft.setTextColor(CLR_GRAY); tft.setTextSize(1);
        tft.setCursor(166, 38); tft.print("GROUPE");
        bool grpActif = d->tensionGroupe > 10;
        tft.setTextColor(grpActif ? CLR_GREEN : CLR_GRAY); tft.setTextSize(2);
        tft.setCursor(166, 50);
        if (grpActif) { tft.print((int)d->tensionGroupe); tft.setTextSize(1); tft.print("V"); }
        else          { tft.print("OFF"); }
    }

    // ── Réservoir
    if (d->niveauReservoir != _lastNiveau) {
        _lastNiveau = d->niveauReservoir;
        tft.fillRect(0, 90, 240, 20, CLR_BG);
        // Barre
        uint16_t clrBar = d->niveauReservoir > 30 ? CLR_GREEN : CLR_ORANGE;
        display_drawProgressBar(0, 94, 190, 12, d->niveauReservoir, clrBar, CLR_GRAY);
        // Valeur
        tft.fillRect(195, 88, 45, 18, CLR_BG);
        tft.setTextColor(clrBar); tft.setTextSize(2);
        tft.setCursor(196, 90);
        tft.print(d->niveauReservoir); tft.setTextSize(1); tft.print("%");
    }

    // ── Électrique (puissance / intensité / conso)
    if (d->puissance != _lastPuissance || d->intensite != _lastIntens || d->consommation != _lastConso) {
        _lastPuissance = d->puissance;
        _lastIntens    = d->intensite;
        _lastConso     = d->consommation;

        tft.fillRect(0, 122, 240, 38, CLR_BG);

        // Puissance
        tft.setTextColor(CLR_CYAN); tft.setTextSize(2);
        tft.setCursor(4, 126); tft.print(d->puissance / 1000.0, 1);
        tft.setTextColor(CLR_GRAY); tft.setTextSize(1);
        tft.setCursor(4, 146); tft.print("kW");

        // Intensité
        tft.setTextColor(CLR_YELLOW); tft.setTextSize(2);
        tft.setCursor(84, 126); tft.print(d->intensite, 1);
        tft.setTextColor(CLR_GRAY); tft.setTextSize(1);
        tft.setCursor(84, 146); tft.print("A");

        // Consommation
        tft.setTextColor(0xC39B); tft.setTextSize(2);
        tft.setCursor(164, 126); tft.print(d->consommation, 1);
        tft.setTextColor(CLR_GRAY); tft.setTextSize(1);
        tft.setCursor(164, 146); tft.print("kWh");
    }

    // ── Batterie
    if (d->batteryLevel != _lastBat) {
        _lastBat = d->batteryLevel;
        tft.fillRect(0, 172, 118, 22, CLR_BG);
        uint16_t clrBat = d->batteryLevel > 30 ? CLR_YELLOW : CLR_RED;
        display_drawProgressBar(2, 176, 80, 10, d->batteryLevel, clrBat, CLR_GRAY);
        tft.setTextColor(clrBat); tft.setTextSize(1);
        tft.setCursor(86, 177); tft.print(d->batteryLevel); tft.print("%");
        tft.setTextColor(CLR_GRAY);
        tft.setCursor(2, 188); tft.print(d->batteryVoltage, 1); tft.print("V");
    }

    // ── WiFi
    if (d->wifiRssi != _lastRssi) {
        _lastRssi = d->wifiRssi;
        tft.fillRect(122, 172, 118, 22, CLR_BG);
        bool ok = d->wifiRssi < 0 && d->wifiRssi > -90;
        tft.setTextColor(ok ? CLR_GREEN : CLR_RED); tft.setTextSize(1);
        tft.setCursor(126, 176); tft.print(ok ? "OK  " : "OFF ");
        tft.setTextColor(CLR_GRAY);
        tft.setCursor(126, 188); tft.print(d->wifiRssi); tft.print("dBm");
    }

    // ── Pompe
    if (d->pompeActive != _lastPompe) {
        _lastPompe = d->pompeActive;
        tft.fillRect(0, 208, 118, 34, CLR_BG);
        tft.setTextColor(d->pompeActive ? CLR_GREEN : CLR_RED);
        tft.setTextSize(3);
        tft.setCursor(20, 212);
        tft.print(d->pompeActive ? "ON " : "OFF");
    }

    // ── Mode
    if (d->modeAuto != _lastMode) {
        _lastMode = d->modeAuto;
        tft.fillRect(122, 208, 118, 34, CLR_BG);
        tft.setTextColor(d->modeAuto ? CLR_CYAN : CLR_ORANGE);
        tft.setTextSize(1);
        tft.setCursor(128, 218);
        tft.print(d->modeAuto ? "AUTOMATIQUE" : "MANUEL");
    }

    // ── Status bar
    tft.fillRect(0, 305, 240, 15, 0x0842);
    tft.setTextColor(CLR_GRAY); tft.setTextSize(1);
    tft.setCursor(4, 308);
    tft.print(d->mqttConnecte ? "MQTT:OK" : "MQTT:ERR");
    tft.setCursor(140, 308);
    tft.print("O-Smart v1.0");
}
