# Verdyra controller board

This is **revision 2.0** of Verdyra's printed circuit board (PCB). The two
USB-C sockets look alike, so start by finding **J1 for data** and **J3 for
external 5 V**. The small labels such as J1 let you match each connector
on the board to the same part in the drawings.

Open the [port and LED map](Documentation/Port%20And%20LED%20Map.pdf) to
find a connector and check its pin order. Open the
[schematic](Documentation/Schematic.pdf) to follow the electrical connections.
You can read both PDFs without installing KiCad.

## Connections and power

Disconnect power before wiring. Check each pin against the port map,
including the power and ground pins. Leave the grow lamp disconnected
while you [test the controller for the first time](../Firmware/README.md#bench-bring-up).

| Label | Connection | What to check |
| --- | --- | --- |
| J1 | USB-C data | Use a data cable to upload firmware from your computer. |
| J3 | USB-C power | Connect the external 5 V supply here. |
| J6 | 3S battery input | Check polarity against the schematic before connecting a battery. |
| J13 | Relay interface | The relay needs external 5 V. |
| J15, J16 | Backup connections | J15 carries USB data. J16 accepts external 5 V. |
| J17 | UART0 | Serial recovery and [adapter testing](../Firmware/README.md#bring-up-and-acceptance-images). |
| J18 | Normal power | Check the shunt (jumper) position in the port map and schematic before switching to a service setup. |

### Where does each sensor go?

| Connector | Module | Measurement | Supply |
| --- | --- | --- | --- |
| J2 | BME280 | Air temperature, humidity and pressure | 3.3 V |
| J4 | DS18B20 | Water temperature | 3.3 V |
| J5 | SEN0244 | Total dissolved solids (TDS) | External 5 V |
| J7 | HC-SR04 | Distance to the water surface | External 5 V |
| J8 | DFR0026 | Light level | 3.3 V |
| J11 | SGP30 | Volatile organic compounds and estimated CO₂ equivalent | 3.3 V |
| J14 | pH-4502C | Solution pH | External 5 V |

If water temperature still updates after a power cut but pH disappears,
compare J4 and J14. The backup battery is designed to keep the controller
and the 3.3 V sensors running. The pH board needs the external supply.
Check the [firmware's power settings](../Firmware/README.md#power-and-safety-policy)
before interpreting readings during an outage.

## Board views

Find J2 on the component side, then use the rear labels and the port map
to identify the BME280 pins. When you turn the board over, the pin order
looks reversed.

![Component side showing the ESP32-S3 module, USB-C sockets and sensor connectors](../Documentation/Images/PCB%20Component%20Side.png)

![Rear markings with the I-ACT mark and connector pin labels](../Documentation/Images/PCB%20Rear%20Markings.png)

Before closing the [PCB cover](../3D%20Models/PCB%20Cover/README.md#dry-fit),
check the fit with the USB-C plugs and sensor cables you plan to use.

## Release files

To edit the board, open the [project](Hardware/PCB%20Design.kicad_pro)
in KiCad 10 with the standard KiCad libraries installed.

| Folder | When to use it |
| --- | --- |
| [Hardware](Hardware/) | Edit the schematic or board layout and find the project's symbols and footprints. |
| [Documentation](Documentation/) | Review the schematic, ports, LEDs, copper layers and board markings as PDFs. |
| [BOM](BOM/) | Use the bill of materials (BOM) to count parts or look up a specific component. Placement files give coordinates in millimetres for 61 top-side surface-mount parts and all 88 board footprints. |
| [Fabrication](Fabrication/) | Find the nine Gerber layers and job file, plated and non-plated Excellon drill files and IPC-D-356 test netlist. |
| [Validation](Validation/) | Review design checks, drill maps and file hashes for this release. |

## Revision 2.0 changes

This revision adds USB-C sockets for data and external power, documents
UART0 recovery and updates the manufacturing files. Look for **REV 2.0**
on the front and **I-ACT** on the back to identify the board.

## KiCad checks

The [release record](Validation/Revision%20Checks.json) lists the results
from **KiCad 10.0.8**. These checks cover the design files. You'll still
need to check the assembled board electrically before you power it up.

| Check | What it checks | Errors | Warnings |
| --- | --- | ---: | ---: |
| [Electrical rules (ERC)](Validation/ERC.json) | Connections in the schematic | 0 | 0 |
| [Design rules (DRC)](Validation/DRC.json) | The routed PCB layout | 0 | 0 |
| [Schematic-to-board parity](Validation/DRC.json) | Whether the layout matches the schematic | 0 | 0 |

The board report also lists zero unconnected items.

[Back to Verdyra](../README.md)
