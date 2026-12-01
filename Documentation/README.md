# Engineering Documentation

The redesign specification and SysML package describe the system
requirements, interfaces, and validation plan. The other references explain
the electrical design and firmware at the revisions they document.

## Design References

| Document | Use It To |
| --- | --- |
| [Redesign Specification](Redesign%20Specification.pdf) | Review the Rev 5 requirements, planned work, and verification criteria. |
| [SysML Diagrams](SysML%20Diagrams.pdf) | Trace requirements to system components, interfaces, behavior, and test cases. |
| [Pin Layout](Pin%20Layout.pdf) | Understand the original ESP32-S3 signal assignments. |
| [Power Circuit Diagram](Power%20Circuit%20Diagram.pdf) | Review the redesign's external power and battery backup concept. |
| [Power Tree Analysis](Power%20Tree%20Analysis.pdf) | Review the rail and load estimates that informed the design. |
| [Hydroponics Firmware](Hydroponics%20Firmware.pdf) | Follow the guided firmware textbook on C, FreeRTOS, sensing, and control. |

## Current Build References

For Rev 2.0 wiring and fabrication, use the
[PCB design guide](../PCB%20Design/README.md) and its release schematic and port
map. For the current code and bench procedures, see the
[firmware guide](../Firmware/README.md).

## Images

The [Images folder](Images/) contains the Rev 2.0 KiCad drawing exports and
four technical views based on the enclosure STLs. The controller fit
drawing uses the Rev 2.0 PCB outline and component-side drawing. The
sensor layout marks mounts and compartments from the case design.
[PCB Design Guide](../PCB%20Design/README.md) · [3D Models And Fit Instructions](../3D%20Models/README.md)
