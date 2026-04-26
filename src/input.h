#pragma once
#include <Arduino.h>

enum InputEvent {
    NONE,
    BTN_CLICK_SHORT,
    BTN_CLICK_LONG,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
};

void inputSetup();
InputEvent inputUpdate();