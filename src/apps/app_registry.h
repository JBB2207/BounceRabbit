#pragma once
#include "../input.h"

#define MAX_APPS 8

struct App {
    const char *name;
    void (*setup)();
    bool (*update)(InputEvent);
};

extern App appList[];
extern int appCount;

#define REGISTER_APP(appName, setupFn, updateFn) \
    namespace {                                  \
        struct _Reg {                            \
            _Reg() {                             \
                if (appCount < MAX_APPS)         \
                    appList[appCount++] = {appName, setupFn, updateFn}; \
            }                                    \
        } _r;                                    \
    }
