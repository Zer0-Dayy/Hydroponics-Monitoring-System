# Verdyra project handover archive

This folder contains the original team's notes and code for **ESP1**, the
breadboard prototype that came before Verdyra's ESP32-S3 board. If you're
setting up the current system, start with the [Verdyra guide](../README.md)
and use the
[Rev 2.0 wiring map](../PCB%20Design/README.md#connections-and-power).
The pin assignments and network settings here belong to the prototype.

## Current project

The earlier ESP32 sent readings to an EdgeX server and received relay
commands over MQTT. In Verdyra, the ESP32-S3 controls the lamp directly.
You can [connect a laptop over Bluetooth](../BluetoothControlApp/Readme.md#connect-to-a-controller)
and optionally [publish readings over MQTT](../BluetoothControlApp/Readme.md#publish-readings-to-mqtt).
You can run the current app without setting up EdgeX.

One useful comparison is the pH probe. The prototype could send a pH
reading, but the team still needed to calibrate it. In the current app,
you can [use two buffer solutions](../BluetoothControlApp/Readme.md#calibrate-a-probe)
to match the probe voltage to known pH values and save the result on the
controller.

## Archive contents

| Resource | What you'll find |
| --- | --- |
| [Project handover report](Project%20Handover%20Report.pdf) | What the team built, what worked on the bench and what was left to test. |
| [Technical handover](Source%20Code/HANDOVER.md) | The ESP1 pin map, software dependencies and notes on the original sensors and server. |
| [Source code](Source%20Code/) | The original PlatformIO firmware, device profiles, MQTT simulator and EdgeX scripts. |
| [Gateway user guide](Documentation.pdf) | The gateway documentation the team used for the prototype. |

[Back to Verdyra](../README.md)
