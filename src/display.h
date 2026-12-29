#pragma once
#include <lvgl.h>
#include <TFT_eSPI.h>

extern TFT_eSPI tft;

void display_init();
void display_clear();
void display_lvgl_init();
void display_test_quadrants();
void display_test_solid_cycle();
void display_backlight_set(int percent);
