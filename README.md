# Digital Clock

**Av1zi** · Revision 1.0 · KiCad 10

A six-digit clock with three dual common-anode displays, two LED separators and a single time-setting button. The AT89C2051 runs at 12 MHz and selects one digit at a time.

![Digital Clock component view](docs/Board.png)

Open [Digital Clock.kicad_pro](Digital%20Clock.kicad_pro) in KiCad. Keep the symbol library, footprint library, 3D shapes and library tables next to the project. The 3D viewer also uses the standard KiCad 10 model library.

| File | Contents |
| --- | --- |
| [Schematic](Digital%20Clock.kicad_sch) · [PDF](docs/Schematic.pdf) | Power, backup, oscillator, controller, segment and digit drivers |
| [PCB](Digital%20Clock.kicad_pcb) | Editable placement, routing, outline and silkscreen |
| [Board fit](docs/Board%20fit.pdf) | A4 actual-size placement and solder-side views |
| [Parts list](docs/BOM.csv) | Quantities, packages, lead spacing, polarity and assembly status |
| [Fabrication archive](fabrication/Digital-Clock-v1.0.zip) | Gerber copper, masks, front legend and outline, plus separate plated and unplated Excellon drills |

## Before ordering

Print the fit sheet at 100% and measure its 50 mm bar. Check the mounting centres, display bodies and leads, switch, terminal, and battery holder against the physical parts. The 3D models illustrate placement. The assembly has not been bench tested.

| Feature | Dimension or specification |
| --- | --- |
| Board | 90.00 × 65.00 mm, 1.60 mm thick |
| Mounting | Four Ø3.20 mm non-plated holes on 84.00 × 59.50 mm centres |
| Hole offsets | 3.00 mm from the left and right edges, 2.75 mm from the top and bottom |
| Copper | Two layers with all tracks on B.Cu, plated through-holes and no vias |
| Routing | 0.30 mm narrowest trace, 0.20 mm minimum clearance rule |
| Displays | 0.36 inch, 10 pins, 2.54 mm pitch, 10.16 mm row spacing |
| Backup holder | 20 mm cell format, 20.00 mm terminal spacing, positive contact nearest the displays |

## Assembly

1. Leave **R1 unpopulated**. Its 10 kΩ path bypasses D7 and can feed charging current into J2. [Primary lithium cells must not be charged](https://energy.panasonic.com/dam/master/pdf/en/safety/Safety_Precautions_and_Usage_Guidance_Primary-Lithium_EN.pdf).
2. Fit L1 and L2 as insulated wire links with 14 and 19 mm spans respectively. L1 carries the minutes tens digit select. L2 completes the LED return.
3. Match the diode bands to the cathode marks and the electrolytic positive leads to the plus signs. Check the TO-92 lead order against the parts in hand. U1 uses OUT, GND, IN and Q1–Q6 use E, B, C in pin order.
4. Fit the DIP socket with its notch to the left, with the displays at the top. Use a programmed AT89C2051. Firmware is not included.
5. Leave J2 empty for initial testing. Connect 9 V DC at J1 with 0 V on pin 1 and positive on pin 2. Check the regulator output and VCC before inserting U2 with power removed. Verify the backup supply and the MCU operating voltage separately before relying on time retention.

## Display wiring

With the displays upright, pin 1 is at lower left. Pin 2 is unused. The common-anode pins are 10 for the left digit and 5 for the right.

| Segment | A | B | C | D | E | F | G |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Display pin | 3 | 9 | 8 | 6 | 7 | 4 | 1 |
| U2 pin | 12 | 13 | 18 | 16 | 17 | 14 | 15 |
| Resistor | R10 | R9 | R4 | R6 | R5 | R8 | R7 |

| Position | Hours tens | Hours units | Minutes tens | Minutes units | Seconds tens | Seconds units |
| --- | --- | --- | --- | --- | --- | --- |
| Driver | Q1 | Q2 | Q3 | Q4 | Q5 | Q6 |
| Select | SEL1 | SEL2 | SEL3 | SEL5 | SEL4 | SEL6 |
| U2 pin | 2 | 3 | 6 | 8 | 7 | 9 |

S1 pulls P3.7 (pin 11) low. The intended control uses a two-second hold to enter or leave hour adjustment and short presses to advance minutes.

## Verification

KiCad 10.0.4 reported zero ERC errors or warnings, zero DRC violations, zero unconnected pads and zero schematic parity issues. The exported perimeter and all 145 plated and 4 non-plated drills match the layout.

Run these commands from the project folder after edits with `kicad-cli` on the path.

```powershell
kicad-cli sch erc --exit-code-violations -o "$env:TEMP\clock-erc.txt" "Digital Clock.kicad_sch"
kicad-cli pcb drc --schematic-parity --all-track-errors --exit-code-violations -o "$env:TEMP\clock-drc.txt" "Digital Clock.kicad_pcb"
```
