<div align="center">

# 🐇 BounceRabbit

**A hackable, open-source mini-OS for embedded devices with trackball input and a small display.**

Built for the [LILYGO T-Track ESP32-S3](https://lilygo.cc/en-us/products/t-track) — like Flipper Zero, but fully yours.

[![PlatformIO](https://img.shields.io/badge/built%20with-PlatformIO-orange?style=flat-square&logo=platformio)](https://platformio.org/)
[![ESP32-S3](https://img.shields.io/badge/MCU-ESP32--S3-blue?style=flat-square)](https://www.espressif.com/en/products/socs/esp32-s3)
[![License: MIT](https://img.shields.io/badge/License-MIT-green?style=flat-square)](LICENSE)

</div>

---

## What is BounceRabbit?

BounceRabbit is a lightweight firmware framework that turns your LILYGO T-Track into a **programmable handheld device**. It boots into a clean, minimal menu with three built-in sections:

| Section | Description |
|---|---|
| 📱 **Apps** | Run your own custom applications |
| 💾 **Storage** | Browse and manage files on the device |
| ⚙️ **Settings** | Configure device preferences |

Navigate with the **trackball**, confirm with a **short click**, go back with a **long press**. Everything else is up to your apps.

---

## Getting Started

### Requirements

- [PlatformIO](https://platformio.org/) — install as a [VS Code extension](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide) or via CLI
- [LILYGO T-Track ESP32-S3](https://lilygo.cc/en-us/products/t-track) board
- USB-C cable

### 1 — Clone the repository

```bash
git clone https://github.com/JBB2207/BounceRabbit.git
cd BounceRabbit
```

### 2 — Put your board into bootloader mode

The T-Track needs to be in **download mode** before the first flash:

1. Hold the **BOOT** button
2. Press and release the **RESET** button
3. Release **BOOT**

The board is now ready to receive firmware.

### 3 — Build and flash

```bash
# Build + upload
pio run --target upload
```

After flashing, press **RESET** once — BounceRabbit will boot into the main menu.

---

## Project Structure

```
BounceRabbit/
├── src/
│   ├── main.cpp              # Entry point & state machine
│   ├── input.h / input.cpp   # Trackball & button input
│   ├── menu.h / menu.cpp     # Main menu renderer
│   ├── screen/
│   │   ├── display.h         # JD9613 display driver
│   │   └── gfx.h             # Drawing primitives
│   ├── apps/
│   │   ├── apps.h / apps.cpp # App list & runner
│   │   ├── app_registry.h    # REGISTER_APP macro, start here
|   |   └── built-in/         # Put yours cutom apps here
│   ├── storage/
│   │   ├── storage.h
│   │   └── storage.cpp
│   └── settings/
│       ├── settings.h
│       └── settings.cpp
├── platformio.ini
└── README.md
```

---

## Writing Your Own App

This is the fun part. Every BounceRabbit app is just **two functions and one macro** — no boilerplate, no registration files to edit.

### The anatomy of an app

```cpp
// 1. setup() — called once when your app is launched
static void mySetup() { }

// 2. update() — called every loop tick with the latest input event
//    return true  → exit back to the main menu
//    return false → stay in the app
static bool myUpdate(InputEvent evt) { return false; }

// 3. Register — this is all it takes
REGISTER_APP("My App", mySetup, myUpdate)
```

---

## Input Reference

Your `update()` receives one `InputEvent` per loop tick:

| Event | Gesture |
|---|---|
| `DIR_UP` | Roll trackball up |
| `DIR_DOWN` | Roll trackball down |
| `DIR_LEFT` | Roll trackball left |
| `DIR_RIGHT` | Roll trackball right |
| `BTN_CLICK_SHORT` | Short press — confirm / select |
| `BTN_CLICK_LONG` | Long press — back / exit |

> **Convention:** always handle `BTN_CLICK_LONG` by returning `true`. It guarantees the user can always escape your app.

---

## Display API

```cpp
// Fill entire screen with a color
disp_fillScreen(COLOR_BLACK);

// Draw a filled rectangle
disp_fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);

// Draw text — size 1 = small, 2 = medium, 3 = large
disp_drawText(int16_t x, int16_t y, const char* text, uint16_t fg, uint16_t bg, uint8_t size);

// Measure text width before drawing (useful for centering)
int16_t disp_textWidth(const char* text, uint8_t size);
```

---

## Architecture

BounceRabbit runs a flat state machine in `loop()`:

```
                ┌────────────────────────────────────┐
                │             MAIN MENU              │
                │   [ Apps ][ Storage ][ Settings ]  │
                └──────┬─────────┬──────────┬────────┘
         short click   │         │          │
                ┌──────▼──┐ ┌────▼────┐ ┌──▼──────┐
                │  APPS   │ │ STORAGE │ │SETTINGS │
                │ setup() │ │ setup() │ │ setup() │
                │ update()│ │ update()│ │ update()│
                └──────┬──┘ └────┬────┘ └──┬──────┘
         long press    │         │          │
                └──────┴─────────┴──────────┘
                           back to menu
```

Each section (and every app inside Apps) exposes the same interface: `setup()` on entry, `update(InputEvent)` every tick. Returning `true` exits back up one level.

---

## Contributing

Pull requests are welcome! Some ideas:

- 🎮 New apps — games, tools, sensor readers
- 🖥️ Display primitives — sprites, scroll, animations
- 🔊 Haptic / audio feedback
- 📡 Wi-Fi or BLE apps

To add a new **top-level section** (alongside Apps / Storage / Settings), add an entry to `states[]` in `main.cpp` and implement the `setup` / `update` pair.

---

<div align="center">

MIT License · Made for makers · Go build something weird 🐇

</div>
