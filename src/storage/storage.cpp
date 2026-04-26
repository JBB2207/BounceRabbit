#include "storage.h"
#include "../screen/gfx.h"
#include "../screen/display.h"

#include <Arduino.h>
#include <USBMSC.h>
#include <FFat.h>
#include <esp_partition.h>
#include <wear_levelling.h>

static USBMSC MSC;
static wl_handle_t wl_handle = WL_INVALID_HANDLE;
static uint32_t wl_sec_sz = 4096;
static uint32_t wl_sec_cnt = 0;
static volatile bool ejected = false;
static volatile uint32_t last_activity_ms = 0;
static bool msc_ready = false;


static int32_t cb_read(uint32_t lba, uint32_t offset, void* buf, uint32_t bufsize) {
    last_activity_ms = millis();
    uint32_t addr = lba * wl_sec_sz + offset;
    return wl_read(wl_handle, addr, buf, bufsize) == ESP_OK ? (int32_t)bufsize : -1;
}

static int32_t cb_write(uint32_t lba, uint32_t offset, uint8_t* buf, uint32_t bufsize) {
    uint32_t done = 0;
    while (done < bufsize) {
        last_activity_ms = millis();
        uint32_t addr = lba * wl_sec_sz + offset + done;
        if (wl_erase_range(wl_handle, addr, wl_sec_sz) != ESP_OK) return -1;
        if (wl_write(wl_handle, addr, buf + done, wl_sec_sz)  != ESP_OK) return -1;
        done += wl_sec_sz;
    }
    return (int32_t)done;
}

static bool cb_start_stop(uint8_t power_condition, bool start, bool load_eject) {
    if (!start && load_eject) ejected = true;
    return true;
}

static bool ensureFormatted() {
    bool ok = FFat.begin(true, "/ffat", 10, "ffat");
    FFat.end();
    return ok;
}

static const esp_partition_t* findPartition() {
    return esp_partition_find_first(
        ESP_PARTITION_TYPE_DATA,
        ESP_PARTITION_SUBTYPE_DATA_FAT,
        "ffat");
}

static void drawRow(int idx, const char* text) {
    int16_t y = 26 + idx * 22;
    disp_fillRect(0, y, DISP_WIDTH, 22, COLOR_BLACK);
    disp_drawText(8, y + 4, text, COLOR_WHITE, COLOR_BLACK, 2);
}

static void storageDraw(bool is_ejected, bool is_busy) {
    disp_fillScreen(COLOR_BLACK);
    int16_t tw = disp_textWidth("STORAGE", 2);
    disp_drawText((DISP_WIDTH - tw) / 2, 4, "STORAGE", COLOR_WHITE, COLOR_BLACK, 2);
    disp_fillRect(0, 22, DISP_WIDTH, 2, COLOR_WHITE);

    drawRow(0, is_ejected ? "USB inactive" : "USB active");
    drawRow(1, is_busy    ? "Status: Busy" : "Status: Idle");
    drawRow(2, "Hold: exit");
}

void storageInit() {
    const esp_partition_t* part = findPartition();
    if (!part) return;
    if (!ensureFormatted()) return;

    wl_handle_t tmp;
    if (wl_mount(part, &tmp) != ESP_OK) return;
    wl_sec_sz  = wl_sector_size(tmp);
    wl_sec_cnt = wl_size(tmp) / wl_sec_sz;
    wl_unmount(tmp);

    MSC.vendorID("LilyGo");
    MSC.productID("T-Track");
    MSC.productRevision("1.0");
    MSC.onStartStop(cb_start_stop);
    MSC.onRead(cb_read);
    MSC.onWrite(cb_write);
    MSC.mediaPresent(false);
    MSC.begin(wl_sec_cnt, wl_sec_sz);

    msc_ready = true;
}

void storageSetup() {
    const esp_partition_t* part = findPartition();
    if (part && wl_handle == WL_INVALID_HANDLE)
        wl_mount(part, &wl_handle);

    ejected = false;
    last_activity_ms = 0;
    if (msc_ready) MSC.mediaPresent(true);
    storageDraw(false, false);
}

bool storageUpdate(InputEvent evt) {
    static bool last_ejected = false;
    static bool last_busy    = false;

    bool cur_ejected = ejected;
    bool cur_busy = (millis() - last_activity_ms) < 2000;

    if (cur_ejected != last_ejected) {
        last_ejected = cur_ejected;
        drawRow(0, cur_ejected ? "USB inactive" : "USB active");
    }
    if (cur_busy != last_busy) {
        last_busy = cur_busy;
        drawRow(1, cur_busy ? "Status: Busy" : "Status: Idle");
    }

    if (evt == BTN_CLICK_LONG) {
        if (msc_ready) MSC.mediaPresent(false);

        if (wl_handle != WL_INVALID_HANDLE) {
            wl_unmount(wl_handle);
            wl_handle = WL_INVALID_HANDLE;
        }

        ejected = false;
        last_ejected = false;
        last_busy = false;
        return true;
    }
    return false;
}