# Verdyra

Verdyra monitors a hydroponic garden and controls its grow lamp. In
hydroponics, plant roots get their nutrients from a solution of water and
dissolved minerals. How warm is that solution? How acidic is it? Has the
water level dropped since yesterday?

Seven sensor modules connect to an ESP32-S3 controller. You can watch their
readings on a Windows or Linux computer and export them for a lab report.
The controller uses the light sensor to switch the lamp on and off, even
when your computer is disconnected.

## Quick start

**You can try Verdyra without a board or a Bluetooth adapter.** On GitHub,
choose **Code → Download ZIP** and extract the files, or clone the repository
with Git.

```sh
git clone https://github.com/Zer0-Dayy/Verdyra.git
cd Verdyra
```

Follow the [desktop app setup](BluetoothControlApp/Readme.md#install-and-run) and
[connect to the simulator](BluetoothControlApp/Readme.md#walk-through-the-demo).
The app window is called **Hydroponics Control**. Look for **Hydro-ESP1 (demo)**
when you scan.

For a first experiment, watch **Water temperature** and **Solution pH** on
the dashboard. Under **Connection**, switch off **External 5 V present**.
Why does the temperature keep updating while the pH disappears? Look for
the two sensors in the [power table](#measurements-and-power), then switch
the supply back on.

### If you have the hardware

1. Find the connectors on the [Rev 2.0 board](PCB%20Design/README.md#connections-and-power)
   using the [port and LED map](PCB%20Design/Documentation/Port%20And%20LED%20Map.pdf).
   The two USB-C sockets look alike. **J1 carries data** and **J3 accepts external 5 V**.
2. [Build the firmware](Firmware/README.md#build-and-test) and
   [test one sensor](Firmware/README.md#bench-bring-up). Leave the grow lamp
   disconnected during the first tests. Automatic lamp control is enabled by default.
3. [Connect to Hydro-ESP1](BluetoothControlApp/Readme.md#connect-to-a-controller),
   check which sensors are responding, and [calibrate the probes](BluetoothControlApp/Readme.md#calibrate-a-probe).
4. [Try the printed parts together](3D%20Models/README.md) before fastening
   the board and routing the cables.

![Rev 2.0 controller in the lower shell with the USB-C data port, 5 V input and a mounting hole marked](Documentation/Images/PCB%20Cover%20Assembly.png)

## Measurements and power

Seven modules give you ten measurements because the BME280 provides three
readings and the SGP30 provides two.

| Sensor | What you can learn | Power supply |
| --- | --- | --- |
| BME280 | Air temperature, relative humidity and air pressure | 3.3 V with backup |
| SGP30 | Total volatile organic compounds (TVOC) and estimated CO₂ equivalent | 3.3 V with backup |
| DS18B20 | Water temperature | 3.3 V with backup |
| DFR0026 | Light level in millivolts (mV), or in lux after calibration | 3.3 V with backup |
| HC-SR04 | Distance from the sensor to the water surface | External 5 V |
| pH-4502C | How acidic or alkaline the solution is | External 5 V |
| SEN0244 | Estimated total dissolved solids (TDS), adjusted for water temperature | External 5 V |

The HC-SR04 measures the gap above the water. If the sensor stays in place
and reads 180 mm on Monday and 200 mm on Tuesday, the water surface has
**fallen by 20 mm**.

With a backup battery fitted, the board is designed to keep the controller
and the 3.3 V sensors running when external power fails. The relay and the
three 5 V sensors lose power. On real hardware, treat those three readings
as unavailable during an outage. The [default firmware](Firmware/README.md#power-and-safety-policy)
reports the power change. The simulator also lets you try a full switch to
low-power operation and an over-temperature alarm. Both features are
disabled by default on the board.

## System architecture

```mermaid
flowchart LR
    Sensors["Seven sensor modules"] --> ESP["ESP32-S3 controller"]
    ESP --> Safety["Local lamp control"]
    Safety --> Relay["Grow-lamp relay"]
    ESP <-->|Bluetooth| App["Desktop app"]
    App --> History["Local history"]
    ESP -->|Wi-Fi| Broker["Optional MQTT broker"]
```

The [firmware](Firmware/README.md#firmware-architecture) is the program that
runs on the ESP32-S3. It keeps a copy of each sensor's latest reading along
with its unit, age and health. The app gets updates over
[Bluetooth Low Energy (BLE)](BluetoothControlApp/FirmwareContract.md)
and saves them in a local SQLite database. You can
[export the history](BluetoothControlApp/Readme.md#review-and-export-history)
as CSV for a spreadsheet or JSON for a program.

Wi-Fi is optional. The controller can [send readings to an MQTT broker](BluetoothControlApp/Readme.md#publish-readings-to-mqtt),
a server that passes messages to other programs. The Bluetooth link is open.
Anyone in range can connect and send commands, and Wi-Fi passwords travel
over it unencrypted. Use a trusted lab environment.

## Rev 2.0 PCB

Use the [printed circuit board (PCB) guide](PCB%20Design/README.md) to
match the connectors on the front to the pin labels on the back.

![Component side of the Rev 2.0 board showing the ESP32-S3, sensor terminals and USB-C sockets](Documentation/Images/PCB%20Component%20Side.png)

![Back of the board showing the I-ACT mark and connector pin labels](Documentation/Images/PCB%20Rear%20Markings.png)

## Enclosures

The [PCB cover](3D%20Models/PCB%20Cover/README.md) holds the controller.
Check that you can reach both USB-C ports with the lid in place.

![Lower shell and upper cover of the controller enclosure](Documentation/Images/PCB%20Cover%20CAD.png)

The [sensor holder](3D%20Models/Sensor%20Holder/README.md) has compartments
for the small circuit boards and separate mounts for the probes. Use the
numbered drawing to plan where the cables will go.

![Sensor case body, lid, cable plates and probe mounts](Documentation/Images/Sensor%20Holder%20CAD.png)

![Numbered guide to the sensor compartments, board supports, cable plates and probe mounts](Documentation/Images/Sensor%20Holder%20Assembly.png)

## Repository guide

| What would you like to do? | Where to start |
| --- | --- |
| Run a demo or collect data | [Bluetooth desktop app](BluetoothControlApp/Readme.md) |
| Follow a reading through the code | [Firmware](Firmware/README.md) |
| Read the schematic or build the board | [PCB design](PCB%20Design/README.md) |
| Choose parts to print | [3D models](3D%20Models/README.md) |
| Study the design decisions and diagrams | [Engineering documentation](Documentation/README.md) |
| Compare Verdyra with the earlier ESP1 prototype | [Project handover archive](Project%20Handover/README.md) |

## License

[GNU General Public License v3.0](LICENSE)
