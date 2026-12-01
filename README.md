# Hydroponics Monitoring System

An ESP32-S3 controller monitors a hydroponic reservoir and its surroundings. It
reads seven sensor modules, controls a grow-lamp relay locally, and sends
measurements to a Windows or Linux desktop app over Bluetooth Low Energy
(BLE). The project includes a custom Rev 2.0 PCB and two printable enclosures.

![Product render of the open controller enclosure with the Rev 2.0 PCB seated on its mounting posts](Documentation/Images/PCB%20Cover%20Assembly.png)

*Controller enclosure assembly illustration. The board profile and component
positions follow the Rev 2.0 design. Component bodies are representative.*

## Quick Start

| Goal | Where To Start |
| --- | --- |
| Try the system without hardware | [Install the desktop app](BluetoothControlApp/Readme.md#install-and-run) and [run the simulator](BluetoothControlApp/Readme.md#walk-through-the-demo). |
| Build or flash the controller | [Build with PlatformIO](Firmware/README.md#build-and-test) and follow the [bench bring-up](Firmware/README.md#bench-bring-up). |
| Wire the Rev 2.0 PCB | Use the [connector and power guide](PCB%20Design/README.md#connections-and-power) and the [port and LED map](PCB%20Design/Documentation/Port%20And%20LED%20Map.pdf). |
| Print the enclosures | See the [PCB Cover](3D%20Models/PCB%20Cover/README.md) and [Sensor Holder](3D%20Models/Sensor%20Holder/README.md) parts and dry-fit guides. |
| Commission a controller | [Connect over BLE](BluetoothControlApp/Readme.md#connect-to-a-controller), check sensor health, and [calibrate the probes](BluetoothControlApp/Readme.md#calibrate-a-probe). |

## System Architecture

```mermaid
flowchart LR
    Sensors["Seven Sensor Modules"] --> Acquisition["ESP32-S3 Acquisition"]
    Acquisition --> Snapshot["Measurement Snapshot"]
    Snapshot --> Safety["Local Safety Task"]
    Safety --> Relay["Grow-Lamp Relay"]
    Snapshot --> BLE["BLE v2"]
    BLE <--> App["Hydroponics Control Desktop App"]
    App --> History["Local SQLite History"]
```

The C firmware uses FreeRTOS and the Arduino-ESP32 hardware APIs. An acquisition
task reads I²C, 1-Wire, analog, and ultrasonic inputs and publishes a snapshot
with units, sample age, and health. The Safety task owns the relay output and
applies the light thresholds and interlocks even when the desktop app is
disconnected. The controller saves sensor settings and calibration in
nonvolatile storage. [Firmware architecture](Firmware/README.md#firmware-architecture)

The desktop app receives live state, telemetry, and alarm events over BLE v2.
It also handles commissioning commands, diagnostics, and CSV or JSON exports
from its local SQLite history. The optional Wi-Fi station joins a configured
network. Telemetry in this release uses BLE. The BLE link is open and carries
Wi-Fi credentials unencrypted. [BLE contract](BluetoothControlApp/FirmwareContract.md#bluetooth-le)

## Measurements And Power

| Sensor | Measurements | Supply |
| --- | --- | --- |
| BME280 | Air temperature, relative humidity, and pressure | Retained 3.3 V |
| SGP30 | Total volatile organic compounds and estimated CO₂ equivalent | Retained 3.3 V |
| DS18B20 | Water temperature | Retained 3.3 V |
| DFR0026 | Light signal in mV, or illuminance in lux after reference calibration | Retained 3.3 V |
| HC-SR04 | Distance to the water surface | External 5 V |
| pH-4502C | Reservoir pH | External 5 V |
| SEN0244 | Temperature-compensated total dissolved solids | External 5 V |

The PCB is designed to retain the 3.3 V branch from a 3S battery when external
5 V is lost. The relay interface and 5 V sensors depend on the external
supply. Firmware 0.11.0 reports external power state by default. Automatic
grow-lamp control ships enabled, while example alarm rules and full
power-mode transitions ship disabled. [Power and safety policy](Firmware/README.md#power-and-safety-policy)

## Rev 2.0 PCB

J1 provides USB-C data for flashing and J3 accepts external 5 V. The board
guide links the editable KiCad project, schematic, port map, BOM, fabrication
files, and release checks. [PCB design guide](PCB%20Design/README.md)

![Rev 2.0 component-side PCB drawing showing the ESP32-S3 module, terminals, and USB-C positions](Documentation/Images/PCB%20Component%20Side.png)

*Component-side drawing exported from the KiCad release.*

![Rear markings drawing showing the I-ACT mark and connector pin labels](Documentation/Images/PCB%20Rear%20Markings.png)

*Rear markings exported from the KiCad release.*

## Enclosures

![CAD render of the lower PCB enclosure and the matching upper cover](Documentation/Images/PCB%20Cover%20CAD.png)

*PCB cover rendered from the upper and lower STLs.*

![CAD render of the sensor case body, lid, port inserts, and external probe mounts](Documentation/Images/Sensor%20Holder%20CAD.png)

*Sensor housing rendered from the body, lid, inserts, and mount STLs.*

![Product render of the open sensor housing with interface boards, routed leads, and probes on the exterior mounts](Documentation/Images/Sensor%20Holder%20Assembly.png)

*Sensor housing assembly illustration. Module bodies, placement, and cable
routing are representative. The case and mounts follow the uploaded STLs.*

## Repository Guide

| Folder | Contents |
| --- | --- |
| [3D Models](3D%20Models/README.md) | Printable controller and sensor enclosures with assembly guides. |
| [Bluetooth Control App](BluetoothControlApp/Readme.md) | Desktop setup, simulator, calibration, diagnostics, and history export. |
| [Documentation](Documentation/README.md) | Redesign specification, SysML diagrams, engineering references, and hardware images. |
| [Firmware](Firmware/README.md) | ESP32-S3 source, PlatformIO environments, architecture, and bench records. |
| [PCB Design](PCB%20Design/README.md) | Rev 2.0 KiCad sources, assembly package, and fabrication checks. |
| [Project Handover](Project%20Handover/README.md) | Archive of the earlier ESP32, EdgeX, and MQTT prototype. |

## License

[GNU General Public License v3.0](LICENSE)
