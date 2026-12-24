# Firmware

Arduino sketch by ToWXP, built on the [Peanut-GB](https://github.com/deltabeard/Peanut-GB) emulator by Mahyar Koshkouei (deltabeard). For **ESP32 Dev Module** (ESP32-32D N4, 4 MB flash, no PSRAM).

## Requirements

| Item | Notes |
|---|---|
| Arduino IDE 2 | with the Espressif `esp32` board package (board: **ESP32 Dev Module**) |
| TFT_eSPI | install from the Library Manager |
| `peanut_gb.h` | download from <https://github.com/deltabeard/Peanut-GB> and put it **next to `esp_boy.ino`**. It is not bundled in this repo. |

## Setup

1. Copy `config/User_Setup.h` over `libraries/TFT_eSPI/User_Setup.h` (in your sketchbook folder).
2. Keep `partitions.csv` in the same folder as `esp_boy.ino` (Arduino IDE uses it automatically; re-open the sketch after adding it). It reserves a 2.7 MB `rom` partition used to map ROMs from flash.
3. If you use **esp32 core 4.0.0**, TFT_eSPI needs a one-line patch. In `libraries/TFT_eSPI/Processors/TFT_eSPI_ESP32.c`, line 40, change `VSPI_HOST` to `SPI3_HOST`.
4. Put `peanut_gb.h` next to `esp_boy.ino`.
5. Select the board and port, then click **Upload**. If it hangs on "Connecting...", hold the **BOOT** button until the transfer starts.

## SD card

FAT32. Put your own `.gb` files in the root. `saves/` is created automatically. Optional covers: `covers/Name.bmp` (24-bit BMP, max 44x40 px).

## Pinout

| Part | GPIO |
|---|---|
| TFT SCL / SDA | 18 / 23 |
| TFT CS / DC / RST | 5 / 21 / 22 |
| SD CS / MISO (SCK and MOSI shared with TFT) | 4 / 19 |
| Up / Down / Left / Right | 26 / 33 / 25 / 32 |
| A / B / Start / Select | 12 / 13 / 27 / 14 |

Buttons go between the GPIO and GND (internal pull-ups). With **Rotation: 180** the button roles are swapped in software (see `applyFlip()`).

## Controls

- Menu: D-pad to move, **A** or **Start** to play, **Select** to change the palette.
- In game: **Start + Select** opens the pause menu (Resume, Save, Palette, Screen, Rotation, Exit).

## Known limitations

- **No sound.** `ENABLE_SOUND` is 0. GPIO 25 and 26 are the ESP32 DAC pins, but the final pinout uses them for Left and Up, so sound needs a different approach later (for example I2S or PWM on another pin).
- **GPIO 12 (button A) is a strapping pin.** Do not hold A while powering on or resetting, or the ESP32 may fail to boot.
- Original monochrome Game Boy (DMG) games only, not Game Boy Color.
- ROM size limit is about 2.7 MB (size of the `rom` partition).
