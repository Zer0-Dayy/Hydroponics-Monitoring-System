# Verdyra engineering documentation

If you're building Verdyra today, start with the
[Rev 2.0 board guide](../PCB%20Design/README.md) and the
[firmware setup](../Firmware/README.md#build-and-test). If you're writing
a report or trying to understand a design decision, the references below
show how the project developed.

## Design references

| What are you trying to find out? | Where to look |
| --- | --- |
| What should the system do, and how would we test it? | The [redesign specification](Redesign%20Specification.pdf) lists the Rev 5 requirements, planned work and checks for each goal. |
| How do the parts work together? | The [SysML diagrams](SysML%20Diagrams.pdf) use Systems Modeling Language to connect requirements to components, behavior and test cases. |
| How does the controller read sensors and make decisions? | The [firmware textbook](Hydroponics%20Firmware.pdf) introduces C, FreeRTOS, sensing and control. |
| Why do some sensors keep working on battery power? | Follow the paths from the two power sources in the [power circuit diagram](Power%20Circuit%20Diagram.pdf). |
| How much power did the designers expect each part to use? | The [power tree analysis](Power%20Tree%20Analysis.pdf) breaks down the estimated loads on each supply. |
| How were the ESP32-S3 pins originally assigned? | The [pin layout](Pin%20Layout.pdf) shows the earlier assignments. Check the current schematic before wiring. |

## Current build references

The revision numbers belong to different things. **Rev 5** identifies the
requirements document, **Rev 2.0** identifies the circuit board and
**0.12.0** identifies the firmware in this repository.

Try following a water temperature reading from the DS18B20 sensor to the app.

1. Find **J4** on the [port and LED map](../PCB%20Design/Documentation/Port%20And%20LED%20Map.pdf).
2. Trace its signal in the [schematic](../PCB%20Design/Documentation/Schematic.pdf).
   Compare it with `BOARD_PIN_ONE_WIRE` in the [firmware pin definitions](../Firmware/include/board_profile.h).
3. Read the [DS18B20 driver](../Firmware/src/drivers/ds18b20.c), then find
   `water_temperature` in the [Bluetooth sensor table](../BluetoothControlApp/FirmwareContract.md#sensors).
4. Try the [desktop demo](../BluetoothControlApp/Readme.md#walk-through-the-demo)
   to see how that reading appears when the external 5 V supply goes away.

## Images

The [Images folder](Images/) has front and rear board drawings from KiCad,
plus four views based on the printable parts. Use the
[controller fit drawing](Images/PCB%20Cover%20Assembly.png) to locate the
mounting posts and the [sensor layout](Images/Sensor%20Holder%20Assembly.png)
to match the probes to their holders. The [3D model guides](../3D%20Models/README.md)
show how to check the fit with your own components.

[Back to Verdyra](../README.md)
