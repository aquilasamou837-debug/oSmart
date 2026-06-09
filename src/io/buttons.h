#pragma once
#include "../config/config.h"

void buttons_init();
void buttons_update();             // À appeler dans le loop()
bool buttons_pressedModeToggle();  // true = appui détecté (une seule fois)
bool buttons_pressedPompeToggle();
