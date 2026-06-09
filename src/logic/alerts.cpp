#include "alerts.h"
#include <string.h>
#include <cstdio>

void alerts_check(SystemData* d) {
    d->alerteActive = false;
    d->alerteCode   = ALERTE_AUCUNE;
    memset(d->alerteMsg, 0, sizeof(d->alerteMsg));

    // Priorité 1 : surcharge intensité
    if (d->intensite > INTENSITE_MAX_A) {
        d->alerteActive = true;
        d->alerteCode   = ALERTE_SURCHARGE;
        snprintf(d->alerteMsg, sizeof(d->alerteMsg),
                 "Surcharge! I=%.1fA (max %.0fA)", d->intensite, INTENSITE_MAX_A);
        return;
    }

    // Priorité 2 : aucune source disponible
    if (d->sourceActive < 0) {
        d->alerteActive = true;
        d->alerteCode   = ALERTE_PAS_SOURCE;
        snprintf(d->alerteMsg, sizeof(d->alerteMsg), "Aucune source d'energie!");
        return;
    }

    // Priorité 3 : niveau réservoir bas
    if (d->niveauReservoir <= RESERVOIR_SEUIL_BAS) {
        d->alerteActive = true;
        d->alerteCode   = ALERTE_NIVEAU_BAS;
        snprintf(d->alerteMsg, sizeof(d->alerteMsg),
                 "Reservoir bas : %d%%", d->niveauReservoir);
        return;
    }

    // Priorité 4 : batterie faible
    if (d->batteryLevel <= BATTERY_SEUIL_BAS) {
        d->alerteActive = true;
        d->alerteCode   = ALERTE_BATTERIE_FAIBLE;
        snprintf(d->alerteMsg, sizeof(d->alerteMsg),
                 "Batterie faible : %d%% (%.1fV)", d->batteryLevel, d->batteryVoltage);
        return;
    }
}

const char* alerts_getMessage(SystemData* d) {
    return d->alerteMsg;
}

void alerts_clear(SystemData* d) {
    d->alerteActive = false;
    d->alerteCode   = ALERTE_AUCUNE;
    memset(d->alerteMsg, 0, sizeof(d->alerteMsg));
}
