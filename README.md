# Digital Clock

This little 24-hour clock shows hours, minutes and seconds on six red LED digits. You set it with a single button.

![Digital Clock PCB render](docs/Board.png)

So far, the code has only been tested in an 8051 simulator. The board still needs a test run.

## Setting the time

The clock starts at `00:00:00` after a reset.

- **Minutes** — Tap the button (S1) to add a minute. Each tap also sets the seconds back to zero.
- **Hours** — Hold the button for two seconds until the hours blink. Each tap now adds an hour. Hold it for another two seconds when you're done.

## Building one

Start with the [parts list](docs/BOM.csv) and [schematic](docs/Schematic.pdf). If you're ordering a board, you'll need the [Gerber and drill files](fabrication/Digital-Clock-v1.0.zip). You can also open the [project in KiCad](Digital%20Clock.kicad_pro) to make changes.

Before ordering the displays, check the [pinout](#display-pinout) below. To check the fit, print the [board layout](docs/Board%20fit.pdf) at 100%. The scale bar should measure 50 mm. Lay the displays, switch, screw terminal and battery holder on the paper and see if the pins line up.

### Soldering the board

- L1 and L2 are short pieces of insulated wire. The holes are 14 mm apart for L1 and 19 mm apart for L2.
- **Leave R1 empty.** A resistor there would bypass the diode at D7 and let current flow into the backup battery. See [Panasonic's battery safety guidance](https://energy.panasonic.com/dam/master/pdf/en/safety/Safety_Precautions_and_Usage_Guidance_Primary-Lithium_EN.pdf).

### Programming the chip

[clock.hex](firmware/clock.hex) is ready to use. Write it to the AT89C2051 with a compatible programmer, then use the programmer's verify option. Leave the chip out of the board for now.

### Turning it on for the first time

1. Make sure the chip socket (U2) and battery holder (J2) are both empty.
2. Connect 9 V DC to J1, with ground on pin 1 and +9 V on pin 2.
3. Check the voltage at the regulator output and at the U2 socket.
4. Turn off the power before you put the chip in U2. With the displays at the top of the board, the notch on the chip should face left.

If you're using a backup battery, check the voltage at U2 with just the battery connected before you rely on it to keep time.

## Board details

The clock uses an AT89C2051 with a 12 MHz crystal. The board is 90 × 65 mm and 1.6 mm thick, with all the traces on the bottom. The four mounting holes are 3.2 mm in diameter, spaced 84 × 59.5 mm centre to centre.

## Display pinout

Use three 10-pin, dual-digit common-anode displays, with 2.54 mm between pins and 10.16 mm between rows.

With the digits upright, pin 1 is at the bottom left. Pin 10 is the anode for the left digit and pin 5 is the anode for the right. Pin 2 is unused.

| Segment | A | B | C | D | E | F | G |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Display pin | 3 | 9 | 8 | 6 | 7 | 4 | 1 |
| AT89C2051 pin | 12 | 13 | 18 | 16 | 17 | 14 | 15 |

From left to right, the six digits use P3.0, P3.1, P3.2, P3.4, P3.3 and P3.5. Pressing S1 pulls P3.7 low. The separator LEDs are wired to the display supply.

## Changing the code

If you edit [clock.c](firmware/clock.c), you'll need SDCC on your PATH. The included HEX file was built with SDCC 4.5.0. To rebuild it, run this in PowerShell from the project folder.

```powershell
.\firmware\build.ps1
```
