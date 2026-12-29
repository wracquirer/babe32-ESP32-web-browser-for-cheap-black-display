# Acquirer ST7789 / XPT2046 Port

This branch is the hardware-port work area for the WR Acquirer ESP32-S3 N16R8 board.

## Target hardware
- MCU: ESP32-S3, 16 MB flash, 8 MB PSRAM
- LCD: ST7789, physical 240 x 320, used in landscape rotation by the existing working test sketch
- Touch: XPT2046 resistive touch
- Storage: onboard microSD slot

## Confirmed project pin map
| Signal | GPIO |
|---|---:|
| Shared SPI SCK | 12 |
| Shared SPI MOSI | 11 |
| Shared SPI MISO | 13 |
| ST7789 CS | 14 |
| ST7789 DC | 8 |
| ST7789 RST | 6 |
| Backlight PWM | 15 |
| XPT2046 CS | 10 |
| XPT2046 IRQ | 5 |
| SD CS | 9 |

The LCD, touch controller and SD card share the SPI bus. Each device must have its own chip-select, and inactive chip-selects must remain deasserted while another device is accessed.

## Porting notes
The upstream Babe32 firmware is not directly flashable on this board. Its current display implementation is hard-wired to the JC3248W535C AXS15231B QSPI panel (320 x 480 portrait panel, rendered as 480 x 320 landscape), and its touch implementation reads the AXS15231B capacitive controller over I2C. Neither driver is compatible with this target.

The browser logic (network fetch, HTML tokenizer, page renderer, URL/history handling and LVGL UI) should be retained. Only the board-specific display/touch layer and build target should be replaced initially.

## Required implementation sequence
1. Replace the AXS15231B QSPI display driver with an ST7789 SPI driver using the pin map above.
2. Replace the AXS15231B I2C touch reader with an XPT2046 SPI reader.
3. Set LVGL logical resolution to 320 x 240 for landscape use (the physical panel is 240 x 320).
4. Preserve the existing LVGL 8.3 API and PSRAM allocation strategy.
5. Add the SD card as an optional storage/cache backend only after the display and touch port builds and passes a hardware smoke test.
6. Build the new PlatformIO environment and verify the display test, touch calibration, Wi-Fi screen and first HTTP page before enabling optional image fetching.

## Important: touch calibration
The XPT2046 raw-to-screen calibration values must be taken from this exact display/touch assembly. Do not assume generic min/max values. The current port should expose calibration constants in one place and document the calibration procedure.

## Status
This branch records the target pinout and the safe porting plan. It is not yet a flashable port. Do not flash the upstream jc3248w535c environment to the Acquirer board.