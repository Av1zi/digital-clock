# Digital Clock

A 24-hour clock with six LED digits and one button to set the time. It runs on an AT89C2051 with a 12 MHz crystal.

![Digital Clock PCB render](docs/Board.png)

## Setting the time

The clock starts at `00:00:00` after a reset.

- **Tap S1** to add a minute and reset the seconds to zero.
- **Hold S1 for two seconds** until the hours blink. Tap to add an hour.
- **Hold S1 again for two seconds** to go back to normal.

## Firmware

Flash [clock.hex](firmware/clock.hex) with a programmer that supports the AT89C2051. Verify the flash and put the chip in U2 with the power off. With the displays at the top, the notch faces left.

If you change [clock.c](firmware/clock.c), rebuild from PowerShell with SDCC on your PATH. The HEX here was built with SDCC 4.5.0.

```powershell
.\firmware\build.ps1
```

## PCB

The board is 90 × 65 mm, 1.6 mm thick, with all traces on the bottom. The four 3.2 mm mounting holes are on 84 × 59.5 mm centres.

- [KiCad project](Digital%20Clock.kicad_pro) and [schematic PDF](docs/Schematic.pdf)
- [Parts list](docs/BOM.csv) and [full-size printout](docs/Board%20fit.pdf)
- [Gerbers and drill files](fabrication/Digital-Clock-v1.0.zip)

Print the board sheet at 100% and check the 50 mm scale bar with a ruler. Use the printout to check the display, switch, terminal and battery holder against the parts you plan to use.

Fit L1 (14 mm) and L2 (19 mm). **Leave R1 empty.** It bypasses D7 and can feed current into the backup cell. [Panasonic battery guidance](https://energy.panasonic.com/dam/master/pdf/en/safety/Safety_Precautions_and_Usage_Guidance_Primary-Lithium_EN.pdf)

For the first power-up, leave J2 empty. J1 takes 9 V DC with ground on pin 1 and +9 V on pin 2. Check the regulator output and MCU supply before fitting U2. Check the MCU supply on battery power before relying on time retention.

The firmware has been checked in an 8051 simulator. The board still needs a bench test.

### Display pinout

Use 10-pin common-anode displays with 2.54 mm pin pitch and 10.16 mm between rows. With the digits upright, pin 1 is at the bottom left. Pin 2 is unused. Pins 10 and 5 are the left and right digit anodes.

| Segment | A | B | C | D | E | F | G |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Display pin | 3 | 9 | 8 | 6 | 7 | 4 | 1 |
| AT89C2051 pin | 12 | 13 | 18 | 16 | 17 | 14 | 15 |

From left to right, the digits use P3.0, P3.1, P3.2, P3.4, P3.3 and P3.5. S1 pulls P3.7 low. The separator LEDs are wired to the display supply.
