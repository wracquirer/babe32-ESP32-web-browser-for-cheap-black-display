#include "display.h"
#include <Arduino.h>
#include <esp_heap_caps.h>
#include <assert.h>

#define LCD_BL 15
#define LCD_WIDTH 320
#define LCD_HEIGHT 240

TFT_eSPI tft = TFT_eSPI();

static lv_color_t *s_framebuffer = nullptr;
static lv_disp_draw_buf_t s_draw_buf;
static lv_disp_drv_t s_disp_drv;

void display_backlight_set(int percent) {
    percent = constrain(percent, 0, 100);
    analogWrite(LCD_BL, (percent * 255) / 100);
}

static void lvgl_flush_cb(lv_disp_drv_t *drv, const lv_area_t *area,
                          lv_color_t *color_map) {
    const uint32_t w = (uint32_t)(area->x2 - area->x1 + 1);
    const uint32_t h = (uint32_t)(area->y2 - area->y1 + 1);
    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors(reinterpret_cast<uint16_t *>(color_map), w * h, true);
    tft.endWrite();
    lv_disp_flush_ready(drv);
}

void display_init() {
    pinMode(LCD_BL, OUTPUT);
    digitalWrite(LCD_BL, HIGH);
    // Keep the onboard SD device deselected until its driver is enabled.
    pinMode(9, OUTPUT);
    digitalWrite(9, HIGH);
    tft.begin();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);
    display_backlight_set(100);
    Serial.printf("Display initialised: ST7789, %dx%d landscape\n",
                  tft.width(), tft.height());
}

void display_lvgl_init() {
    const size_t pixels = LCD_WIDTH * LCD_HEIGHT;
    s_framebuffer = static_cast<lv_color_t *>(
        heap_caps_malloc(pixels * sizeof(lv_color_t),
                         MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
    assert(s_framebuffer != nullptr);

    lv_disp_draw_buf_init(&s_draw_buf, s_framebuffer, nullptr, pixels);
    lv_disp_drv_init(&s_disp_drv);
    s_disp_drv.hor_res = LCD_WIDTH;
    s_disp_drv.ver_res = LCD_HEIGHT;
    s_disp_drv.flush_cb = lvgl_flush_cb;
    s_disp_drv.draw_buf = &s_draw_buf;
    s_disp_drv.full_refresh = 1;
    lv_disp_drv_register(&s_disp_drv);
    Serial.println("LVGL display registered: 320x240");
}

void display_clear() { tft.fillScreen(TFT_BLACK); }

void display_test_solid_cycle() {
    const uint16_t colours[] = {TFT_RED, TFT_GREEN, TFT_BLUE, TFT_WHITE, TFT_CYAN, TFT_MAGENTA};
    const char *names[] = {"Red", "Green", "Blue", "White", "Cyan", "Magenta"};
    for (size_t i = 0;; i = (i + 1) % 6) {
        Serial.printf("Display test: %s\n", names[i]);
        tft.fillScreen(colours[i]);
        delay(1500);
    }
}

void display_test_quadrants() {
    const int w = tft.width() / 2, h = tft.height() / 2;
    tft.fillScreen(TFT_BLACK);
    tft.fillRect(0, 0, w, h, TFT_RED);
    tft.fillRect(w, 0, w, h, TFT_GREEN);
    tft.fillRect(0, h, w, h, TFT_BLUE);
    tft.fillRect(w, h, w, h, TFT_WHITE);
    Serial.println("ST7789 quadrant test drawn");
}
