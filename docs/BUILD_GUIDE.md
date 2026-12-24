# Build guide

![Exploded view of the case](images/exploded.png)

## 1. Print the parts

Files are in [`../models`](../models). Print one each of `front`, `plate`, `back`, `ring`, and 8 keycaps from `caps` (the STL has 8: six large, two small).

| Part | Orientation | Notes |
|---|---|---|
| front | open side up | |
| back | open side up | |
| plate | flat | |
| caps | head down | one plate with all 8 caps |
| ring | flat, **flange side on the bed** (flip it) | 3 walls, 100% infill: it is thin |
| screw | upright, head down | optional, temporary only; use real M3 x 25 screws |

Layer height 0.16-0.2 mm. No supports needed.

## 2. Test on a breadboard first

1. Install **Arduino IDE 2**.
2. *File > Preferences > Additional boards manager URLs*: add
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. *Boards Manager*: install **esp32 by Espressif Systems**. Select the board **ESP32 Dev Module**.
4. *Library Manager*: install **TFT_eSPI**.
5. Replace `libraries/TFT_eSPI/User_Setup.h` with [`firmware/config/User_Setup.h`](../firmware/config/User_Setup.h).
6. Wire everything as in [WIRING.md](WIRING.md).
7. Test each part before moving on:
   - Display: run the TFT_eSPI example *160 x 128 > TFT_graphicstest_small*.
   - Buttons: a sketch that sets the 8 pins to `INPUT_PULLUP` and prints the pin number when `digitalRead` is LOW.
   - SD card: *File > Examples > SD > SD_Test*, changing `SD.begin()` to `SD.begin(4)`.

![Wiring](images/wiring.svg)

## 3. Prepare the SD card

1. Format it as **FAT32**.
2. Copy your games (`.gb`) to the **root** of the card. Names must be under 32 characters; up to 60 games.
3. Optional covers: put `Name.bmp` in `/covers`, with the same name as the game (`Name.gb`). 24-bit BMP, at most **44 x 40 px**. The firmware converts it to the 4 shades of the current palette.
4. The `/saves` folder is created automatically.

Games must be dumped from cartridges you own: see [ROMS_AND_LEGAL.md](ROMS_AND_LEGAL.md).

![Menu](images/menu-green.jpg)

## 4. Flash the firmware

1. Download `peanut_gb.h` from the [Peanut-GB repository](https://github.com/deltabeard/Peanut-GB) and put it next to `esp_boy.ino`.
2. Open [`firmware/esp_boy/esp_boy.ino`](../firmware/esp_boy/esp_boy.ino). Keep [`partitions.csv`](../firmware/esp_boy/partitions.csv) in the same folder. The Arduino IDE uses it automatically; reopen the sketch if it was added later.
3. Select the board and port, then **Upload**. If it stays on "Connecting...", hold the **BOOT** button on the ESP32 until the upload starts.
4. If the build fails on `VSPI_HOST` (Arduino core 4.0.0), see [TROUBLESHOOTING.md](TROUBLESHOOTING.md).

## 5. Assemble the case

1. **Keycaps.** Push each cap into its front hole **from the outside**. The flat bar on the inside passes through the slot, then turn the cap 90° so the bar locks behind the wall. No glue.
2. **Switch plate.** Solder the 8 switches to the plate with their legs through the small holes, plunger facing up (toward the keycaps). Solder all GND legs to one bare wire, then one wire per GPIO (see [WIRING.md](WIRING.md)). Keep the wires long enough to reach the ESP32.
3. **Plate into front.** Lay the front face-down, open side up. Place the plate on the ledge so each switch is under its keycap.
4. **Ring.** Put the ring on top of the plate. Its 4 circles go around the 4 screw posts and its thin flange sits on the rim of the front. The back presses on the ring, and the ring holds the plate down.
5. **Screen.** Glue the TFT into its frame with a little hot glue. Switch it on and line the picture up with the window **before** the glue sets.
6. **Back.** Lay the ESP32 on its rails with the USB-C port at the large opening, and the SD module on its rails with the card slot at the small opening. Connect the wires. The back fits either way round; in the photos the USB-C port is on the A/B side.
7. **Close** the case with 4 x M3 x 25 screws from the back. Tighten by hand until snug; over-tightening strips the plastic.
8. Turn the case over only after all 4 screws are in.

![Closed case](images/back.jpg)

## 6. Controls

**Menu**

| Button | Action |
|---|---|
| D-pad | Move on the grid |
| A or Start | Play |
| Select | Next palette |

**In game**

| Button | Action |
|---|---|
| D-pad, A, B, Start, Select | Game Boy controls |
| Start + Select | Pause menu |

**Pause menu** (Up/Left and Down/Right move, A selects, Start alone resumes): Resume, Save, Palette, Screen (Top / Center / Bottom / Full), Rotation (Normal / 180), Exit.

![Gameplay](images/gameplay.jpg)

## 7. Customize

- Case dimensions, window position, button positions: edit the variables at the top of `models/esp-boy-case.scad` and export with OpenSCAD (see [models/README.md](../models/README.md)).
- Palettes: the `PALS` table in the sketch.
- Pins: the variables near the top of the sketch (and `applyFlip()` for the rotated mapping).
