# Bill of materials

## Electronics

| Qty | Part | Notes |
|---|---|---|
| 1 | ESP32-32D N4 dev board | HW-394, 30 pins, USB-C. 4 MB flash. **No PSRAM needed.** |
| 1 | 1.8" 128x160 SPI TFT, ST7735S | 8 pins: GND VDD SCL SDA RST DC CS BLK |
| 1 | microSD SPI module | 6 pins: 3V3 CS MOSI CLK MISO GND. 3.3 V logic. |
| 1 | microSD card | Formatted as FAT32. A 128 GB card worked in testing. |
| 8 | 6x6 mm tactile switches | 4.3 mm or 5 mm tall (see `sw_body` in the SCAD file). Used for D-pad, A, B, Start, Select. |
| - | Hookup wire, perfboard | Thin flexible wire is easiest inside the case. |

## Hardware and printing

| Qty | Part | Notes |
|---|---|---|
| 4 | M3 x 25 mm screws | Pan/round head. They cut their own thread in the printed posts. Do not use the nuts that come in some sets. |
| 1 | 3D printer filament | PLA is fine. |
| - | Solder, hot glue | Hot glue holds the TFT in its frame. |

## Optional / future

| Qty | Part | Notes |
|---|---|---|
| 1 | 8 ohm speaker (0.5-1 W, 28-40 mm) | Sound is **not implemented yet**. |
| 1 | PAM8403 amplifier module with volume pot | For the future sound feature. |
| 1 | 18650 power shield with IP5306 and 2 identical cells | Battery power. Use the 5 V output into VIN. The current case has no room for it. |

## Tools

- Soldering iron
- Small Phillips screwdriver
- Calipers (to check your parts against the case dimensions)
- Side cutters and wire strippers
- Multimeter (for checking button continuity)
- 3D printer
