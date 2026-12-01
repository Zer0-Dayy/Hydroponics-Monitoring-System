# PCB Design

Revision **2.0** of the ESP32-S3 controller board. Open the
[KiCad project](Hardware/PCB%20Design.kicad_pro) in KiCad 10 with the standard
KiCad libraries installed. Start a design review with the
[schematic](Documentation/Schematic.pdf) and
[port and LED map](Documentation/Port%20And%20LED%20Map.pdf).

## Board Views

![Component-side PCB drawing with Rev 2.0 silkscreen and connector locations](../Documentation/Images/PCB%20Component%20Side.png)

*Component-side drawing exported from the Rev 2.0 KiCad release.*

![Rear markings drawing with the I-ACT mark and terminal labels](../Documentation/Images/PCB%20Rear%20Markings.png)

*Rear markings exported from the Rev 2.0 KiCad release.*

## Connections And Power

Use the port map for connector pin order, shunt positions, and LED
identification before wiring the board.

| Reference | Function |
| --- | --- |
| J1 | USB-C data for normal firmware upload. |
| J3 | USB-C external 5 V input. |
| J2, J4, J8, J11 | BME280, DS18B20, DFR0026, and SGP30 on retained 3.3 V. |
| J5, J7, J14 | SEN0244 TDS, HC-SR04 distance, and pH-4502C on external 5 V. |
| J6 | 3S battery input. Check polarity against the schematic. |
| J13 | External 5 V relay interface. |
| J15, J16 | Backup USB data and external 5 V connections, respectively. |
| J17 | UART0 recovery header. |
| J18 | Normal-power shunt. See the port map and schematic for the service configuration. |

The board is designed to maintain the controller and retained 3.3 V sensors
from backup power. Follow the [firmware bench bring-up](../Firmware/README.md#bench-bring-up)
for the first flash and the [power policy](../Firmware/README.md#power-and-safety-policy)
for the shipped behavior. Use the [PCB Cover guide](../3D%20Models/PCB%20Cover/README.md)
to check board, USB-C plug, and wiring clearance before fitting the case.

## Release Files

| Folder | Contents |
| --- | --- |
| [Hardware](Hardware/) | Editable KiCad project, schematic, routed board, and local symbol and footprint libraries. |
| [Documentation](Documentation/) | Component-side drawing, schematic, front and back copper, rear markings, and port and LED map. |
| [BOM](BOM/) | Grouped BOM, per-reference assembly BOM, 61 top-side SMT placements, and coordinates for all 88 footprints. Coordinates are in millimetres. |
| [Fabrication](Fabrication/) | Nine Gerber layers and job file, plated and non-plated Excellon drills, and IPC-D-356 test netlist. |
| [Validation](Validation/) | Electrical and board rule-check reports, drill maps, and release file hashes. |

## Revision 2.0 Changes

Rev 2.0 uses USB-C receptacles for data and external power. The release
documents UART0 recovery, adds the I-ACT rear marking and REV 2.0 front
marking, and includes regenerated documentation and manufacturing outputs.

## KiCad Checks

The release was checked with **KiCad 10.0.8**.

| Check | Errors | Warnings |
| --- | ---: | ---: |
| [Schematic ERC](Validation/ERC.json) | 0 | 0 |
| [Board DRC](Validation/DRC.json) | 0 | 0 |
| [Schematic-To-Board Parity](Validation/DRC.json) | 0 | 0 |

The board check reports zero unconnected items.
[Release hashes and counts](Validation/Revision%20Checks.json)
