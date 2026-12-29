# Acquirer ST7789 / XPT2046 Port

Target: WR Acquirer ESP32-S3 N16R8, ST7789 240x320 TFT, XPT2046 resistive touch and onboard microSD.

## Confirmed pin map

| Signal | GPIO |
|---|---:|
| Shared SPI SCK | 12 |
| Shared SPI MOSI | 11 |
| Shared SPI MISO | 13 |
| ST7789 CS | 14 |
| ST7789 DC | 8 |
| ST7789 RST | 6 |
| Backlight | 15 |
| XPT2046 CS | 10 |
| XPT2046 IRQ | 5 |
| microSD CS | 9 |

The LCD and XPT2046 use the shared SPI bus. SD is not enabled in this first port yet.

## Changes in this branch

- Added PlatformIO environment: `acquirer_st7789_xpt2046`.
- Replaced the original AXS15231B QSPI display path with TFT_eSPI/ST7789.
- Configured landscape output at 320x240.
- Replaced the AXS15231B I2C touch path with TFT_eSPI XPT2046 raw SPI polling.
- Updated LVGL maximum resolution and adjusted the boot menu for the smaller display.
- Removed the original battery-voltage UI because the old code sampled GPIO6, now used as ST7789 reset.

## Touch calibration

The current raw limits (250..3850) are provisional only. XPT2046 panels vary. The touch driver logs raw coordinates and mapped points over Serial for the first 12 presses. If orientation is wrong, adjust `TOUCH_SWAP_XY`, `TOUCH_INVERT_X`, and `TOUCH_INVERT_Y` in the target's build flags. For edge alignment, replace `TOUCH_RAW_X_MIN/MAX` and `TOUCH_RAW_Y_MIN/MAX` with measured values.

## Build

```sh
pio run -e acquirer_st7789_xpt2046
```

Do not upload the original `jc3248w535c` environment to the Acquirer board.

## Validation status

Source port is in progress and has not yet been built or tested on the physical board. The SD card, image cache and calibration workflow remain follow-up tasks. Do not treat this branch as a verified flash-ready release until the GitHub Actions build passes and the screen/touch smoke test succeeds on hardware.
