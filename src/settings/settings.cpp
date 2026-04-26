#include "settings.h"
#include "../screen/gfx.h"
#include "../screen/display.h"

void menuDraw() {
    disp_fillScreen(COLOR_BLACK);
    int16_t tw = disp_textWidth("SETTINGS", 2);
    disp_drawText((DISP_WIDTH - tw) / 2, 4, "SETTINGS", COLOR_WHITE, COLOR_BLACK, 2);
    disp_fillRect(0, 22, DISP_WIDTH, 2, COLOR_WHITE);
    disp_drawText(8, 26 + 4, "No settings yet!", COLOR_WHITE, COLOR_BLACK, 2);
}

void settingsSetup() {
    menuDraw();
}

bool settingsUpdate(InputEvent evt) {
    if (evt == BTN_CLICK_LONG) {
        return true;
    }
    return false;
}