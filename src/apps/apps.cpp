#include "apps.h"
#include "app_registry.h"
#include "../screen/gfx.h"
#include "../screen/display.h"

App appList[MAX_APPS];
int appCount = 0;

static int selected = 0;
static int runningApp = -1;

static void drawItem(int idx) {
    bool     sel = (idx == selected);
    uint16_t bg  = sel ? COLOR_WHITE : COLOR_BLACK;
    uint16_t fg  = sel ? COLOR_BLACK : COLOR_WHITE;
    int16_t  y   = 26 + idx * 22;

    disp_fillRect(0, y, DISP_WIDTH, 22, bg);
    disp_drawText(8, y + 3, appList[idx].name, fg, bg, 2);
}

static void drawMenu() {
    disp_fillScreen(COLOR_BLACK);
    int16_t tw = disp_textWidth("APPS", 2);
    disp_drawText((DISP_WIDTH - tw) / 2, 4, "APPS", COLOR_WHITE, COLOR_BLACK, 2);
    disp_fillRect(0, 22, DISP_WIDTH, 2, COLOR_WHITE);

    if (appCount == 0) {
        disp_drawText((DISP_WIDTH - disp_textWidth("NO APPS", 2)) / 2, 24 + ((DISP_HEIGHT - 24 - 8 * 2) / 2), "NO APPS", COLOR_WHITE, COLOR_BLACK, 2);
        return;
    }

    for (int i = 0; i < appCount; i++) { drawItem(i); }
}

void appsSetup() {
    selected = 0;
    runningApp = -1;
    drawMenu();
}

bool appsUpdate(InputEvent evt) {
    if (runningApp >= 0) {
        if (appList[runningApp].update(evt)) {
            runningApp = -1;
            drawMenu();
        }
        return false;
    }

    switch (evt) {
        case BTN_CLICK_LONG:
        return true;

        case DIR_UP: {
            int prev = selected;
            selected = (selected - 1 + appCount) % appCount;
            drawItem(prev);
            drawItem(selected);
        break;
        }

        case DIR_DOWN: {
            int prev = selected;
            selected = (selected + 1) % appCount;
            drawItem(prev);
            drawItem(selected);
        break;
        }

        case BTN_CLICK_SHORT:
            if (appCount != 0) {
                runningApp = selected;
                appList[runningApp].setup();
            }
        break;

        default: break;
    }

    return false;
}