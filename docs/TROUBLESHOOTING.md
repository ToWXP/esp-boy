# Troubleshooting

| Problem | What to check |
|---|---|
| **"SD fail"** or **"Cannot open"** | `#define TFT_MISO 19` must be in `User_Setup.h` (not `-1`). The sketch starts the SD card on the display's SPI instance (`SD.begin(4, tft.getSPIinstance(), 20000000)`). Check the wiring: CS 4, MISO 19, MOSI 23, CLK 18, 3V3, GND. Use a FAT32 card, and try a lower SPI speed if the card is flaky. |
| **Blank or white screen** | Check VDD, GND, RST, DC, CS, SCL, SDA. BLK must be connected to 3V3. Make sure the `User_Setup.h` from this repo is installed (`ST7735_DRIVER`, 128x160). |
| **Shifted image or colored line at the edge** | Change the tab in `User_Setup.h`: `ST7735_BLACKTAB`, `ST7735_GREENTAB2` or `ST7735_REDTAB`. |
| **Wrong or inverted colors** | Add `#define TFT_INVERSION_ON`, or set `#define TFT_RGB_ORDER TFT_BGR`. |
| **Artifacts or noise on the screen** | Shorten the shared SPI wires, or lower `SPI_FREQUENCY` (for example to 20000000). |
| **Nothing in the Serial Monitor** | Set 115200 baud, press the **EN** button after opening the monitor, check the port and the cable (it must carry data). |
| **Compile error: `VSPI_HOST` was not declared** (Arduino ESP32 core 4.0.0) | In `libraries/TFT_eSPI/Processors/TFT_eSPI_ESP32.c`, around line 40, replace `VSPI_HOST` with `SPI3_HOST`. Or install an older core (3.3.x). |
| **Upload stays on "Connecting..."** | Hold **BOOT** until the upload starts. |
| **"No partition"** | `partitions.csv` is missing from the sketch folder. Put it next to `esp_boy.ino` and reopen the sketch. Changing partitions erases saved settings (palette, view, rotation) once. |
| **"ROM too large"** | The ROM partition is about 2.7 MB. Larger files are not supported. |
| **Game does not start / "gb_init fail"** | Only original Game Boy (DMG) games are supported, not Game Boy Color. Check that the file is not corrupted. |
| **Buttons do nothing** | Each button must go between its GPIO and GND. With 4-pin switches use diagonal pins. Test with `digitalRead` and `INPUT_PULLUP`. |
| **Caps do not reach the switches** | Your switches are shorter than the model expects. For 4.3 mm switches set `sw_body = 2.8` and print the front again, or stick a thin shim under the caps. |
| **Bottom of the menu is hidden** | The TFT sits slightly off in its frame. Shift it before gluing, or adjust `ty` and `win_h` in the SCAD file. |
| **Replaced a game but the old one still starts** | The firmware recognizes a game by file name and size. Rename the file, or start another game once. |
| **Board does not boot while holding A** | GPIO 12 (A) is a strapping pin. Release the button, then press EN. |
| **Wrong buttons after rotating** | Rotation remaps the buttons on purpose. Switch back with *Pause > Rotation*. |
| **No save marker in the menu** | The game must have a battery save. Games without one (like Tetris) never create a `.sav`. Save in the game, then wait 2 seconds or use *Pause > Save*. |
| **Cover does not show** | `/covers/Name.bmp`, same name as the game, 24-bit BMP, at most 44 x 40 px. |
| **Game missing from the menu** | File must be in the card root, end in `.gb`, have a name shorter than 32 characters, and not start with a dot. Maximum 60 games. |
