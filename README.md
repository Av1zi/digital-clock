# digital clock

hey! i want to build a Nixie tube clock for my bedside table, but that's a pretty ambitious project. so i figured i'd start with a simpler clock and get some soldering practice in first :)

this one's a 24-hour clock with six red LED digits for the hours, minutes and seconds. you set the whole thing with one button.

![KiCad render of the clock board with three pairs of digits](docs/Board.png)

that's a render from KiCad. so far the code has been tested in an 8051 simulator, and the board still needs its first hardware test.

## *how do you set it with one button?*

the clock starts at `00:00:00` after a reset. say you want to set it to `02:03`.

1. tap **S1** three times for the minutes. each tap also resets the seconds to zero.
2. hold **S1** for two seconds. once the hours start blinking, let go and tap it twice.
3. hold it for another two seconds and you're done!

## *how it works*

here's the fun bit. even when the clock reads `12:34:56`, only one digit is actually lit at a time. the chip lights up the 1, switches to the 2 a millisecond later, then the 3, and so on. it gets through all six in 6 milliseconds, so to your eyes they're all on together.

the board was designed in [KiCad](https://www.kicad.org/) and the [code](firmware/clock.c) is written in C for an AT89C2051 running at 12 MHz. the same timer that switches the digits also keeps track of time and checks the button.

## *want to build one?*

grab the [parts list](docs/BOM.csv), [schematic](docs/Schematic.pdf) and [files for ordering the board](fabrication/Digital-Clock-v1.0.zip). if you want to change the layout, open the [project](Digital%20Clock.kicad_pro) in KiCad 10.

before buying the displays, check the [pinout](#display-pinout) below. you can also print the [board layout](docs/Board%20fit.pdf) at 100% and lay the parts on the paper. if the scale bar measures 50 mm, you can see whether the displays, button, screw terminal and battery holder line up with the holes.

**leave R1 empty.** a resistor there would bypass D7 and let current flow into the backup battery. [Panasonic's battery safety guide](https://energy.panasonic.com/dam/master/pdf/en/safety/Safety_Precautions_and_Usage_Guidance_Primary-Lithium_EN.pdf) explains why that's a problem.

L1 and L2 are just pieces of insulated wire. the holes are 14 mm apart for L1 and 19 mm apart for L2.

### getting it running

1. use a programmer that supports the AT89C2051 to write [clock.hex](firmware/clock.hex) to the chip. run the programmer's verify step and set the chip aside.
2. leave the chip socket (U2) and battery holder (J2) empty. connect 9 V DC to J1 with ground on pin 1 and +9 V on pin 2.
3. check the voltage at the regulator output and at the U2 socket.
4. turn off the power, then put the chip in U2. with the displays at the top of the board, the notch on the chip should face left.
5. turn the power back on. you should see the clock start counting from `00:00:00`.

if you're using a backup battery, check the voltage at U2 with just the battery connected before relying on it to keep time.

### changing the code

you can skip this part if you're using the included `clock.hex`. to build your own, install [SDCC](https://sdcc.sourceforge.net/) and make sure `sdcc` is on your PATH. the included file was built with version 4.5.0.

in PowerShell, grab a copy of the project and run the build script.

```powershell
git clone https://github.com/Av1zi/digital-clock.git
cd digital-clock
.\firmware\build.ps1
```

after editing [clock.c](firmware/clock.c), run that last command again to update `firmware/clock.hex`.

## *board measurements and wiring*

the board is 90 × 65 mm and 1.6 mm thick, with all the traces on the bottom. the four mounting holes are 3.2 mm in diameter, spaced 84 × 59.5 mm centre to centre.

### display pinout

use three 10-pin, dual-digit common-anode displays, with 2.54 mm between pins and 10.16 mm between rows.

with the digits upright, pin 1 is at the bottom left. pin 10 is the anode for the left digit and pin 5 is the anode for the right. pin 2 is unused.

| Segment | A | B | C | D | E | F | G |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Display pin | 3 | 9 | 8 | 6 | 7 | 4 | 1 |
| AT89C2051 pin | 12 | 13 | 18 | 16 | 17 | 14 | 15 |

from left to right, the six digits use P3.0, P3.1, P3.2, P3.4, P3.3 and P3.5. pressing S1 pulls P3.7 low. the separator LEDs are wired to the display supply.

## *AI disclosure*

Ai helped me fix typos and rewrite my bad english in the readme as well as in debugging my pcb and in the designing of the pcb 
