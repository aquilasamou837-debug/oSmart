#pragma once
#include "../config/config.h"

void  voltage_init();
float voltage_readPV();
float voltage_readSBEE();
float voltage_readGroupe();
float voltage_getActive(SystemData* d);   // Retourne la tension de la source active
int   voltage_detectSource(SystemData* d); // Retourne 0=PV, 1=SBEE, 2=Groupe, -1=aucune
