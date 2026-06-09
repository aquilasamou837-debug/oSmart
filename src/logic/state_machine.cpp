#include "state_machine.h"
#include "../sensors/voltage.h"

void stateMachine_init(SystemData* d) {
    d->modeAuto    = true;
    d->pompeActive = false;
    d->sourceActive = -1;
}

void stateMachine_update(SystemData* d) {
    // Détection source active
    d->sourceActive = voltage_detectSource(d);

    if (!d->modeAuto) return; // En manuel : l'utilisateur contrôle

    // En mode AUTO :
    // Démarrer la pompe si le réservoir n'est pas plein et une source dispo
    bool sourceOk  = (d->sourceActive >= 0);
    bool reservoirPlein = (d->niveauReservoir >= 98);
    bool reservoirVide  = (d->niveauReservoir <= RESERVOIR_SEUIL_BAS);

    if (!sourceOk) {
        d->pompeActive = false; // Pas de source → stop
    } else if (reservoirPlein) {
        d->pompeActive = false; // Plein → stop
    } else if (reservoirVide) {
        d->pompeActive = false; // Niveau critique → stop (protection)
    } else {
        d->pompeActive = true;  // Tout OK → pompe ON
    }
}

void stateMachine_toggleMode(SystemData* d) {
    d->modeAuto = !d->modeAuto;
    if (d->modeAuto) d->pompeActive = false; // Sécurité : stop en passant en auto
}

void stateMachine_togglePompe(SystemData* d) {
    if (!d->modeAuto) d->pompeActive = !d->pompeActive;
}

void stateMachine_setManualPompe(SystemData* d, bool on) {
    d->modeAuto    = false;
    d->pompeActive = on;
}
