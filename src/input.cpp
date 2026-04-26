#include "input.h"

#define POWER_PIN   4
#define BTN         0
#define TB_RIGHT    1
#define TB_UP       2
#define TB_LEFT     3
#define TB_DOWN     10
#define TB_COOLDOWN 500

static bool btnPressed = false;
static bool lastRight, lastUp, lastLeft, lastDown = false;
static unsigned long lastMoveTime = 0;

static bool btnLongFired = false;
static unsigned long btnPressTime = 0;

void inputSetup() {
    pinMode(POWER_PIN, INPUT_PULLUP);
    pinMode(BTN, INPUT_PULLUP);
    pinMode(TB_RIGHT, INPUT_PULLUP);
    pinMode(TB_UP, INPUT_PULLUP);
    pinMode(TB_LEFT, INPUT_PULLUP);
    pinMode(TB_DOWN, INPUT_PULLUP);
}

InputEvent inputUpdate() {
    // BTN logic
    bool btnLow = digitalRead(BTN) == LOW;

    if (btnLow && !btnPressed)
    {
        btnPressed = true;
        btnLongFired = false;
        btnPressTime = millis();
    }

    if (btnLow && btnPressed && !btnLongFired && millis() - btnPressTime > 1000)
    {
        btnLongFired = true;
        return BTN_CLICK_LONG;
    }

    if (!btnLow && btnPressed) {
        btnPressed = false;
        if (!btnLongFired) return BTN_CLICK_SHORT;
    }

    // TrackBall logic
    bool right  = digitalRead(TB_RIGHT);
    bool up     = digitalRead(TB_UP);
    bool left   = digitalRead(TB_LEFT);
    bool down   = digitalRead(TB_DOWN);

    InputEvent event = NONE;

    if (millis() - lastMoveTime > TB_COOLDOWN) {
        if (right && !lastRight) { event = DIR_RIGHT; lastMoveTime = millis(); }
        else if (up    && !lastUp)    { event = DIR_UP;    lastMoveTime = millis(); }
        else if (left  && !lastLeft)  { event = DIR_LEFT;  lastMoveTime = millis(); }
        else if (down  && !lastDown)  { event = DIR_DOWN;  lastMoveTime = millis(); }
    }

    lastRight = right; lastUp = up; lastLeft = left; lastDown = down;
    return event;
}