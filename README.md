<p align="center"><img src="docs/images/banner.svg" alt="ESP Boy" width="100%"></p>

<p align="center">
  <img src="https://img.shields.io/badge/MCU-ESP32-306230" alt="ESP32">
  <img src="https://img.shields.io/badge/IDE-Arduino-306230" alt="Arduino">
  <img src="https://img.shields.io/badge/emulator-Peanut--GB-306230" alt="Peanut-GB">
  <img src="https://img.shields.io/badge/code-MIT-8bac0f" alt="MIT">
  <img src="https://img.shields.io/badge/models-CC%20BY--SA%204.0-8bac0f" alt="CC BY-SA 4.0">
</p>

ESP Boy is a DIY handheld that runs original monochrome Game Boy (DMG) games on a plain ESP32 and a 1.8" ST7735S screen. No PSRAM, no custom PCB: just two modules, eight push buttons and a 3D-printed case.

<p align="center"><img src="docs/images/gameplay.jpg" alt="ESP Boy running a game" width="85%"></p>

> [!IMPORTANT]
> **No games are included.** This repository contains no ROMs, no BIOS and no Nintendo code. The author's games are dumps of cartridges the author owns; dump your own the same way. See [ROMs and legal notice](docs/ROMS_AND_LEGAL.md).

## Features

- **Game menu:** a 3 x 2 grid with optional cover art
- **Saves:** battery saves go to the SD card automatically
- **Big games:** ROMs up to about 2.7 MB, read straight from flash
- **Six palettes:** green, gray, amber, blue, red and sepia
- **Four screen views:** sharp 1:1 (top, center or bottom) or the full picture scaled to fit
- **180° rotation** of the screen and the buttons

Not there yet: sound and battery power. It runs from USB-C.

## Gallery

| Menu, two palettes | |
|---|---|
| ![Menu in green](docs/images/menu-green.jpg) | ![Menu in a red palette](docs/images/menu-red.jpg) |
| **Back, closed with four M3 screws** | **How the case fits together** |
| ![Back of the case](docs/images/back.jpg) | ![Exploded view of the case](docs/images/exploded.png) |

## Build one

1. [Get the parts](docs/BOM.md)
2. [Wire it on a breadboard](docs/WIRING.md)
3. [Flash the firmware](firmware/README.md)
4. [Print the case](models/README.md)
5. [Put it together](docs/BUILD_GUIDE.md)

Stuck? Try [troubleshooting](docs/TROUBLESHOOTING.md).

## Controls

| Where | Button | Action |
|---|---|---|
| Menu | D-pad | Choose a game |
| Menu | A or Start | Play |
| Menu | Select | Next palette |
| In game | Start + Select | Pause menu: resume, save, palette, screen, rotation, exit |

## Credits

ESP Boy stands on other people's work:

- **[Peanut-GB](https://github.com/deltabeard/Peanut-GB)** by Mahyar Koshkouei (deltabeard) is the emulator itself. Without it there would be no ESP Boy. MIT licensed; parts of it come from [SameBoy](https://github.com/LIJI32/SameBoy) by Lior Halphon.
- **[Engineeroids](https://www.reddit.com/r/esp32/comments/1xnzji4/made_an_esp32_powered_gameboy_from_scratch/)** built and shared an ESP32 + ST7735 Game Boy running Peanut-GB before this one. Go and see the original.
- **[TFT_eSPI](https://github.com/Bodmer/TFT_eSPI)** by Bodmer drives the display.

## License

Code is [MIT](LICENSE). The 3D models, documentation and photos are [CC BY-SA 4.0](models/LICENSE.md). Game artwork visible on the screen in the photos belongs to its owners and is not covered by these licenses.

Game Boy and Nintendo are trademarks of Nintendo. ESP Boy is an independent hobby project, not affiliated with or endorsed by Nintendo. It is also unrelated to ESPboy, the ESP8266 handheld.
