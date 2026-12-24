# ESP Boy – 3D models

Small 3D-printed case for the ESP Boy: 1.8" TFT, ESP32 dev board, micro SD module, 8 tactile buttons with printed caps.
Outer size: 136 × 66 mm, about 33 mm deep when closed. Everything is generated from `esp-boy-case.scad` (OpenSCAD), so you can adapt it to your parts.

![Exploded view](../docs/images/exploded.png)

## Parts

| File | Qty | Size (mm) | Print orientation |
|---|---|---|---|
| `esp-boy-front.stl` | 1 | 136 × 66 × 12.0 | Open side up |
| `esp-boy-plate.stl` | 1 | 130.7 × 60.7 × 1.6 | Flat |
| `esp-boy-back.stl` | 1 | 136 × 66 × 20.0 | Open side up |
| `esp-boy-caps.stl` | 1 set (6 large + 2 small caps) | 69 × 22.3 × 6.6 | Head down, as exported |
| `esp-boy-ring.stl` | 1 | 134.4 × 64.4 × 2.4 | Wide flange on the bed (flip it) |
| `esp-boy-screw.stl` | 4 (optional) | Ø6 × 29 | Head down |

`esp-boy-screw.stl` is a temporary printed M3 screw for testing. Use real M3 × 25 mm screws for the final build.

## Suggested print settings

- PLA, 0.2 mm layers.
- 3 wall loops everywhere.
- Ring: 100 % infill, rectilinear pattern (Bambu Studio switches from grid automatically). It is thin, so handle it gently until the case is closed.
- Printed screws: 0.12–0.16 mm layers.
- No supports needed for any part.

## Hardware

- 4 × M3 × 25 mm screws (pan head, e.g. cross-drive). They go from the back into the 2.6 mm blind holes of the front posts. They are not self-tapping, so they cut their own thread in the plastic: screw in by hand and stop when it gets snug. Do not overtighten. If it is too tight, open the hole slightly with a 2.8 mm drill.
- 8 × 6 × 6 mm tactile switches. Default `sw_body = 3.5` fits 6 × 6 × 5 mm switches. For 6 × 6 × 4.3 mm switches set `sw_body = 2.8` and re-export.
- Hot glue or double-sided tape for the TFT (no screw posts for it yet).

## Button layout (8 buttons)

Seen from the front: **A and B on the left, D-pad on the right**, Select and Start at the bottom center. This is the reverse of an original Game Boy. The coordinates in the SCAD file are the inside view, so X is mirrored.

## Assumed module sizes

| Module | Size (mm) |
|---|---|
| TFT PCB (1.8", ST7735S) | 55 long (5 mm pin strip, 38 mm glass, about 10 mm tail) |
| ESP32 dev board (HW-394, USB-C) | 53 × 28 |
| Micro SD module | 27 × 18 (including the card slot) |

Measure yours with calipers before printing.

## Customizing

Open `esp-boy-case.scad` and edit the variables at the top:

- `W`, `H`, `R`, `T`: outer size, corner radius, wall thickness
- `sw_body`, `sw_act`: switch body and actuator height
- `tft_w`, `tft_h`, `ty`: TFT PCB size and Y position
- `win_w`, `win_h`, `win_dx`: visible window size and horizontal offset
- `esp_w`, `esp_h`, `sd_w`, `sd_h`: module sizes
- `btns`: button positions

Export one part:

```
openscad -D 'part="front"' -o esp-boy-front.stl esp-boy-case.scad
```

Valid parts: `front`, `plate`, `back`, `caps`, `ring`, `screw`, `screws`, `all`.

## Assembly order

1. Print all parts.
2. Insert each cap from the front through its hole. The cap has a bayonet flange: pass it through the slot and **rotate 90 degrees** so it cannot come out.
3. Solder the 6 × 6 switches onto the button plate (legs through the small holes), each opposite the matching cap. Solder the wires to the switch legs and a common GND wire.
4. Place the plate in the front on its ledge, with the switch actuators facing the caps.
5. Put the ring on top of the plate. Its four circles go around the four screw posts and its flange sits on the rim of the front.
6. Glue the TFT into its frame behind the window.
7. Place the ESP32 (USB-C at the large opening) and the SD module (card slot at the small opening) on their rails in the back.
8. Close the case with the 4 screws from the back. The back fits either way round; in the photos the USB-C port is on the A/B side. Keep the front face down while closing so nothing falls out.

## License

Models: CC BY-SA 4.0 (see `LICENSE.md`).
