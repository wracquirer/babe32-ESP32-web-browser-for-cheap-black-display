#include "touch.h"
#include "display.h"
#include "dbglog.h"
#include <Arduino.h>

#ifndef TOUCH_RAW_X_MIN
#define TOUCH_RAW_X_MIN 250
#endif
#ifndef TOUCH_RAW_X_MAX
#define TOUCH_RAW_X_MAX 3850
#endif
#ifndef TOUCH_RAW_Y_MIN
#define TOUCH_RAW_Y_MIN 250
#endif
#ifndef TOUCH_RAW_Y_MAX
#define TOUCH_RAW_Y_MAX 3850
#endif
#ifndef TOUCH_SWAP_XY
#define TOUCH_SWAP_XY 0
#endif
#ifndef TOUCH_INVERT_X
#define TOUCH_INVERT_X 0
#endif
#ifndef TOUCH_INVERT_Y
#define TOUCH_INVERT_Y 0
#endif
#ifndef TOUCH_PRESSURE_THRESHOLD
#define TOUCH_PRESSURE_THRESHOLD 250
#endif

static lv_indev_drv_t s_indev_drv;
static bool s_touch_active = false;
static bool s_suppress_touch = false;
static uint32_t s_debug_count = 0;

static int map_clamped(int value, int in_min, int in_max, int out_max) {
    if (in_max <= in_min) return 0;
    long mapped = (long)(value - in_min) * out_max / (in_max - in_min);
    if (mapped < 0) mapped = 0;
    if (mapped > out_max) mapped = out_max;
    return (int)mapped;
}

static void touch_read_cb(lv_indev_drv_t *, lv_indev_data_t *data) {
    const uint16_t pressure = tft.getTouchRawZ();
    if (pressure < TOUCH_PRESSURE_THRESHOLD) {
        data->state = LV_INDEV_STATE_REL;
        s_suppress_touch = false;
        return;
    }

    uint16_t raw_x = 0, raw_y = 0;
    tft.getTouchRaw(&raw_x, &raw_y);
    if (s_suppress_touch) {
        data->state = LV_INDEV_STATE_REL;
        return;
    }

    int x = map_clamped(raw_x, TOUCH_RAW_X_MIN, TOUCH_RAW_X_MAX, 319);
    int y = map_clamped(raw_y, TOUCH_RAW_Y_MIN, TOUCH_RAW_Y_MAX, 239);
#if TOUCH_SWAP_XY
    int tmp = x; x = y; y = tmp;
#endif
#if TOUCH_INVERT_X
    x = 319 - x;
#endif
#if TOUCH_INVERT_Y
    y = 239 - y;
#endif
    data->point.x = x;
    data->point.y = y;
    data->state = LV_INDEV_STATE_PR;
    s_touch_active = true;

    if (s_debug_count++ < 12) {
        dbg("XPT2046 raw(%u,%u) pressure=%u -> (%d,%d)", raw_x, raw_y, pressure, x, y);
    }
}

void touch_init() {
    pinMode(10, OUTPUT);
    digitalWrite(10, HIGH);
    pinMode(5, INPUT_PULLUP);
    dbg("XPT2046 configured: CS=10, IRQ=5");
}

void touch_lvgl_init() {
    lv_indev_drv_init(&s_indev_drv);
    s_indev_drv.type = LV_INDEV_TYPE_POINTER;
    s_indev_drv.read_cb = touch_read_cb;
    lv_indev_drv_register(&s_indev_drv);
    dbg("LVGL XPT2046 pointer registered");
}

bool touch_was_active() {
    if (!s_touch_active) return false;
    s_touch_active = false;
    return true;
}

void touch_suppress_next() { s_suppress_touch = true; }
