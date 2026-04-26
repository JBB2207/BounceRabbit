#include "menu.h"
#include "screen/gfx.h"
#include "screen/display.h"

static const char *items[] = { "Apps", "Storage", "Settings" };
static int selected = 0;

static void drawItem(int idx) {
    bool sel = (idx == selected);
    uint16_t bg = sel ? COLOR_WHITE : COLOR_BLACK;
    uint16_t fg = sel ? COLOR_BLACK : COLOR_WHITE;
    int16_t y = 26 + idx * 22;
    disp_fillRect(0, y, DISP_WIDTH, 22, bg);
    disp_drawText(8, y + 4, items[idx], fg, bg, 2);
}

static void menuDraw() {
    disp_fillScreen(COLOR_BLACK);
    int16_t tw = disp_textWidth("MENU", 2);
    disp_drawText((DISP_WIDTH - tw) / 2, 4, "MENU", COLOR_WHITE, COLOR_BLACK, 2);
    disp_fillRect(0, 22, DISP_WIDTH, 2, COLOR_WHITE);
    for (int i = 0; i < 3; i++) drawItem(i);
}

void menuSetup() {
    selected = 0;
    menuDraw();
}

int menuUpdate(InputEvent evt) {
    if (evt == NONE) return -1;
    int prev = selected;
    switch (evt) {
        case DIR_UP:         selected = (selected - 1 + 3) % 3; break;
        case DIR_DOWN:       selected = (selected + 1) % 3;     break;
        case BTN_CLICK_SHORT: return selected;
        default:             return -1;
    }
    if (prev != selected) { drawItem(prev); drawItem(selected); }
    return -1;
}