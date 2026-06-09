#include "ui_alerts.h"
#include <TFT_eSPI.h>

#define CLR_ALERTBG  0x1000
#define CLR_ORANGE   0xFB40
#define CLR_RED      0xF800
#define CLR_BG       0x0000

extern TFT_eSPI tft;

void ui_alerts_show(SystemData* d) {
    uint16_t clr = (d->alerteCode == ALERTE_NIVEAU_BAS ||
                    d->alerteCode == ALERTE_PAS_SOURCE)
                   ? CLR_RED : CLR_ORANGE;

    tft.fillRect(0, 246, 240, 36, CLR_ALERTBG);
    tft.drawRect(0, 246, 240, 36, clr);
    tft.setTextColor(clr); tft.setTextSize(1);
    tft.setCursor(4, 252);
    tft.print("! ALERTE !");
    tft.setCursor(4, 264);
    tft.print(d->alerteMsg);
}

void ui_alerts_hide() {
    tft.fillRect(0, 246, 240, 36, CLR_BG);
}
