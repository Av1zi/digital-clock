# Digital Clock

Av1zi · Six-digit 24-hour clock with an AT89C2051 and a 12 MHz crystal.

![Assembled board layout](docs/Board.png)

## Program and set the clock

Load [clock.hex](firmware/clock.hex) into a programmer that supports the AT89C2051. Verify the flash and insert the chip in U2 with the board powered off. The notch faces left when the displays are at the top.

The display starts at `00:00:00` after reset. Tap S1 to advance the minutes and clear the seconds. Hold S1 for two seconds until the hours blink, then tap to advance the hours. Hold again for two seconds to leave hour setting.

To rebuild from [clock.c](firmware/clock.c), put SDCC on your PATH and run this from the project folder. The checked-in HEX was built with SDCC 4.5.0.

```powershell
.\firmware\build.ps1
```

## Board

Open [Digital Clock.kicad_pro](Digital%20Clock.kicad_pro) in KiCad 10. The board is 90 × 65 mm and 1.6 mm thick, with all traces on the bottom layer. The four 3.2 mm mounting holes are on 84 × 59.5 mm centres.

- [Schematic PDF](docs/Schematic.pdf)
- [Parts list](docs/BOM.csv)
- [Full-size board printout](docs/Board%20fit.pdf)
- [Gerbers and drill files](fabrication/Digital-Clock-v1.0.zip)

Print the board sheet at 100% and measure the 50 mm scale bar. Check the display, switch, terminal and holder leads against the printout before ordering.

Fit both wire links. L1 spans 14 mm and L2 spans 19 mm. **Leave R1 unpopulated.** It can feed charging current into the backup cell. [Panasonic primary lithium battery guidance](https://energy.panasonic.com/dam/master/pdf/en/safety/Safety_Precautions_and_Usage_Guidance_Primary-Lithium_EN.pdf)

For the first power-up, leave J2 empty and feed 9 V DC to J1, with ground on pin 1 and +9 V on pin 2. Check the regulator output and MCU supply before fitting U2. Check the MCU supply again on battery power before relying on time retention.

### Display wiring

Use 10-pin common-anode displays with 2.54 mm pitch and 10.16 mm row spacing. With the digits upright, pin 1 is at lower left. Pin 2 is unused. Pins 10 and 5 are the left and right digit anodes.

| Segment | A | B | C | D | E | F | G |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Display pin | 3 | 9 | 8 | 6 | 7 | 4 | 1 |
| AT89C2051 pin | 12 | 13 | 18 | 16 | 17 | 14 | 15 |

The digit drive order is P3.0, P3.1, P3.2, P3.4, P3.3, P3.5. S1 pulls P3.7 low. The separator LEDs are wired to the display supply.
