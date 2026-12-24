# Wiring

![Wiring diagram](images/wiring.svg)

All pins are GPIO numbers on the ESP32 (silk screen `D18`, `D23`, ...).

## Display (ST7735S)

| TFT pin | ESP32 |
|---|---|
| GND | GND |
| VDD | 3V3 |
| SCL (clock) | GPIO 18 |
| SDA (data) | GPIO 23 |
| RST | GPIO 22 |
| DC | GPIO 21 |
| CS | GPIO 5 |
| BLK (backlight) | 3V3 |

SCL and SDA are SPI (SCK and MOSI) with different names, not I2C.

## SD card module

| SD pin | ESP32 |
|---|---|
| 3V3 | 3V3 |
| GND | GND |
| CLK | GPIO 18 (shared with TFT SCL) |
| MOSI | GPIO 23 (shared with TFT SDA) |
| MISO | GPIO 19 |
| CS | GPIO 4 |

The display and the SD card share one SPI bus. Their CS pins (5 and 4) select which one listens. Keep the shared wires short; long wires cause artifacts on the screen. MISO is only used by the SD card.

## Buttons

Each button connects **one GPIO to GND**. No resistors: the firmware uses `INPUT_PULLUP`, so a pressed button reads LOW.

| Button | GPIO |
|---|---|
| Up | 26 |
| Down | 33 |
| Left | 25 |
| Right | 32 |
| A | 12 |
| B | 13 |
| Start | 27 |
| Select | 14 |

With 4-pin tactile switches, the pins on the same side are connected internally. Use two pins from **diagonally opposite corners**: one to the GPIO, one to GND. All button GND legs can share one bare wire (a GND bus) with a single wire to an ESP32 GND pin.

## Notes

- **GPIO 12 is a strapping pin.** Do not hold button A while the board powers on or resets; it can stop the ESP32 from booting. Release it and press EN.
- **180° rotation** swaps the screen orientation and remaps the buttons in software, so the same wiring works in both orientations.
- `#define TFT_MISO 19` in `firmware/config/User_Setup.h` is required. Without it the SD card cannot be read after `tft.init()`.
- GPIO 25 and 26 are the ESP32's two DAC pins, and they are used by the Left and Up buttons. When sound is added, it will need a different output method (for example I2S or a PWM pin) or a button remap.
