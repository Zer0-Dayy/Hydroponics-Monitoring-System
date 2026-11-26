# Hydroponics Monitoring System PCB

**Revision 2.0** of the ESP32-S3 controller board. Open [PCB Design.kicad_pro](Hardware/PCB%20Design.kicad_pro) in KiCad 10 with the standard KiCad libraries installed.

Start with the [board drawing](Documentation/PCB%20Design.pdf), [schematic](Documentation/Schematic.pdf), or [port and LED map](Documentation/Port%20And%20LED%20Map.pdf).

| Folder | Contents |
| --- | --- |
| [Hardware](Hardware) | Editable KiCad project, schematic, routed board, and local libraries. |
| [Documentation](Documentation) | Top assembly, schematic, front and back copper, back markings, and port and LED map. |
| [BOM](BOM) | Grouped KiCad BOM, per-reference assembly BOM, 61 top-side SMT placements, and coordinates for all 88 board footprints. Placement coordinates are in millimetres. |
| [Fabrication](Fabrication) | Nine Gerber layers and the job file, plated and non-plated Excellon drills, and an IPC-D-356 test netlist. |
| [Validation](Validation) | KiCad rule-check reports, drill maps, and project file hashes. |

## Changes In Rev 2.0

- Changed the rear silkscreen marking to `I-ACT` and the front revision marking to `REV 2.0`.
- Updated the schematic presentation, including the UART0 recovery section.
- Regenerated the documentation, BOM, placement files, and fabrication outputs from the release project.

## KiCad Checks

The release was checked with KiCad **10.0.8**.

| Check | Errors | Warnings |
| --- | ---: | ---: |
| [Schematic ERC](Validation/ERC.json) | 0 | 0 |
| [Board DRC](Validation/DRC.json) | 0 | 0 |
| [Schematic-to-board parity](Validation/DRC.json) | 0 | 0 |

The board check reports zero unconnected items. See [Revision Checks.json](Validation/Revision%20Checks.json) for the project file hashes and export counts.
