#include <Arduino.h>
#include <USB.h>
#include "screen/display.h"
#include "input.h"
#include "menu.h"
#include "apps/apps.h"
#include "storage/storage.h"
#include "settings/settings.h"

#define POWER_ON_PIN 4

struct State {
    void (*setup)();
    bool (*update)(InputEvent);
};

static const State states[] = {
    { appsSetup,      appsUpdate   },
    { storageSetup, storageUpdate  },
    { settingsSetup, settingsUpdate },
};

static int currentState = -1;

static void enterMenu()       { currentState = -1; menuSetup(); }
static void enterState(int i) { currentState = i; states[i].setup(); }

void setup()
{
    delay(1000);

    pinMode(POWER_ON_PIN, OUTPUT);
    pinMode(TFT_BL, INPUT_PULLUP);
    digitalWrite(POWER_ON_PIN, HIGH);

    storageInit();
    USB.begin();

    JD9613_Init();
    inputSetup();
    enterMenu();
}

void loop()
{
    InputEvent event = inputUpdate();

    if (currentState == -1) {
        int selected = menuUpdate(event);
        if (selected >= 0) enterState(selected);
    } else {
        if (states[currentState].update(event)) enterMenu();
    }
}