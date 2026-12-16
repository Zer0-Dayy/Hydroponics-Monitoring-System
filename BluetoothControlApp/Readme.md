# Verdyra desktop app

Use the desktop app to watch your reservoir, calibrate sensors and save
readings for later. The window title is **Hydroponics Control** on both
Windows and Linux.

If you're here for the first time, [try the demo](#walk-through-the-demo).
The simulator runs on your computer, so you can experiment without an
ESP32-S3, Bluetooth adapter or Wi-Fi network. If you already have a board,
[connect to the controller](#connect-to-a-controller) after installation.

[Install](#install-and-run) · [Calibrate](#calibrate-a-probe) ·
[Export readings](#review-and-export-history) · [MQTT setup](#publish-readings-to-mqtt) ·
[Troubleshooting](#troubleshooting)

## Install and run

You'll need **Python 3.11 or newer**. Start in the [project folder](../README.md#quick-start)
that contains `BluetoothControlApp` and `Firmware`. Choose the commands for
your operating system. They create a local Python environment (`.venv`),
install the app's libraries there and launch the demo. The first launch
may also download the Flet desktop viewer.

### Windows

Open PowerShell on Windows 10 or 11.

```powershell
cd BluetoothControlApp
py -3 -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r Requirements.txt
.\.venv\Scripts\python.exe Main.py --demo
```

### Linux

Use a graphical desktop session. On Ubuntu 24.04, install the desktop
libraries and BlueZ, the Bluetooth software used for live connections.

```sh
sudo apt install python3-venv bluez libgtk-3-0t64 libgstreamer1.0-0 \
  libgstreamer-plugins-base1.0-0 libsecret-1-0
```

Then run these commands from the project folder.

```sh
cd BluetoothControlApp
python3 -m venv .venv
.venv/bin/python -m pip install -r Requirements.txt
.venv/bin/python Main.py --demo
```

For future sessions, open a terminal in `BluetoothControlApp` and repeat
just the last line for your system. Leave off `--demo` to use a real board.

## Walk through the demo

1. Open **Connection** and select **Scan for controllers**. Click **Connect**
   next to **Hydro-ESP1 (demo)**. The app takes you to **Dashboard**.
2. Watch **Water temperature** and **Solution pH** for a few seconds.
   Measurements arrive about every three seconds. The gas sensor may say
   **Warming up** for the first 15 seconds.
3. Go back to **Connection**. Under **Demo controls**, switch off
   **External 5 V present**. Return to **Dashboard** and wait for the next
   update. The pH, nutrient strength (TDS) and water distance cards should
   say **Unpowered**. Water temperature still updates because its sensor
   uses the [3.3 V supply](../README.md#measurements-and-power).
4. Restore **External 5 V present** and wait for the readings to return.
   [Export a CSV](#review-and-export-history) with **Export usable values only**
   unchecked. Look for `ph` rows with `UNPOWERED` in the `health` column.
   A blank value means there was no measurement. A pH of zero would mean
   something very different.

### Why does the lamp stay off after the temperature drops?

Turn on **Over-temperature** in **Demo controls**. Check the alarm and lamp
on **Dashboard**, then turn the switch back off. Even after the air cools,
the lamp stays off until you press **Reset** on the dashboard. This is a
*latched alarm*. It remembers the problem until someone acknowledges it.

You can also toggle **Controller in Bluetooth range** to try a disconnect
and reconnect. The demo shows full power transitions and an example alarm.
Both are disabled in the [default board firmware](../Firmware/README.md#power-and-safety-policy).

## Connect to a controller

The app talks to the ESP32-S3 over Bluetooth Low Energy (BLE). You need a
BLE adapter and a board running the [full firmware](../Firmware/README.md#bench-bring-up).
Wi-Fi is optional.

> **Before connecting**, choose a trusted lab environment. Firmware 0.11.0
> and later uses an open Bluetooth link. Anyone in range can connect, read
> data or send commands. Wi-Fi passwords travel over this link unencrypted.

1. Power the board and start the app without `--demo`. Open **Connection**,
   select **Scan for controllers** and connect to **Hydro-ESP1**. No passkey
   is needed. The app clears old pairings left by earlier firmware.
2. On **Dashboard**, check the power mode, the age of each reading and any
   status messages. **Controller hardware** updates about every 10 seconds
   while this page is open. It shows uptime, the last reset reason, CPU
   load, memory and storage.
3. Open **Sensors** and enable the modules you have fitted. The board has a
   fixed list of seven. A sensor that an alarm depends on may be locked
   until the alarm clears. Disabling the light sensor keeps the lamp off.
4. [Calibrate pH, TDS and light](#calibrate-a-probe) before using their
   readings to make decisions about your plants.

Only one computer can connect at a time. Choose **Disconnect** before
another student takes over.

## Calibrate a probe

Calibration matches a sensor's raw reading to a known value. For example,
a pH probe produces a voltage. By measuring two liquids with known pH
values, the controller can work out how much the voltage changes for
each unit of pH.

Open **Calibration** with the sensor enabled and a fresh reading on
**Dashboard**. Both pH and total dissolved solids (TDS) need external 5 V.
Enter the reference value for each point, wait for the reading to settle,
then select **Capture** beside that point.

| Sensor | How to take the reading | What the controller learns |
| --- | --- | --- |
| pH-4502C | Use two buffer solutions at least 1 pH unit apart, such as 7.00 and 4.00. Rinse the probe between solutions. Allow about a minute in each and capture both points. | How to convert the probe voltage to pH. |
| SEN0244 TDS | Put the TDS and DS18B20 temperature probes in the same reference solution. Enter its concentration in parts per million (ppm). Capture once both readings settle. | A correction factor for the TDS estimate at 25 °C. |
| DFR0026 light | Place a lux meter beside the sensor under the same light. Enter the meter reading and capture it once. | How to show light in lux. The lamp still switches based on millivolts. |

Select **Save calibration**. The controller checks the result, saves it in
flash memory and uses it from the next sample. Check the new value against
your reference. If the controller rejects it, check power, reference values
and settling time before capturing again. **Reset to factory default**
removes the saved calibration for that sensor.

The colored bands on **Dashboard** are a guide. Use calibrated readings
and the requirements of your particular plants to set operating limits.

## Review and export history

The app records readings on every page while connected. Each controller
has its own history, including **Hydro-ESP1 (demo)**.

1. Open **Metrics**. Select your controller, a time range and the measurements
   you want. **Custom** uses local times in `YYYY-MM-DD HH:MM` format.
2. Choose **Download CSV** for a spreadsheet or **Download JSON** for a
   program, then pick a destination. Check **Export usable values only**
   to skip samples that have no numeric value.
3. Check the `unit` and `health` columns before calculating averages. After
   light calibration, a single export can contain older readings in mV and
   newer readings in lux. Narrow the time range to compare like units.

The charts and summary statistics use the newest usable unit in the chosen
period. Exports keep both units and use UTC timestamps. The app estimates
`sample_utc` by subtracting the reported sample age from `received_utc`.
It counts each combination of controller, boot, metric and sequence number
once. Missing readings appear as an empty CSV value or JSON `null`. JSON
also includes the filters and available firmware, boot and configuration details.

| System | Default SQLite database |
| --- | --- |
| Windows | `%LOCALAPPDATA%\HydroponicsControlApp\Readings.sqlite3` |
| Linux | `~/.local/share/HydroponicsControlApp/Readings.sqlite3`, or under `$XDG_DATA_HOME` if set |

Close the app before copying the database. The Metrics page uses v2 samples.
If you used version 1, your older data stays in the `Readings` table.

## Publish readings to MQTT

Use this optional feature if another program needs readings over Wi-Fi.
An MQTT broker is a server that forwards messages to programs listening
on a particular topic. You can practice in demo mode with made-up network
details and no broker.

**Use a trusted test network.** The controller receives the Wi-Fi password
over unencrypted BLE. Its MQTT connection also has no encryption or login.
The **Server (MQTT)** controls require firmware 0.12.0 or later.

1. While connected over Bluetooth, open **Wi-Fi**. Enter the network name
   (up to 32 UTF-8 bytes) and password (8–63 printable ASCII characters).
   Select **Send to controller**. The app clears the password field and
   the controller saves the settings in flash. Wait for **Connected** to
   confirm that it joined the network.
2. Under **Server (MQTT)**, enter the broker address. The defaults are
   port `1883` and topic prefix `incoming/data`. Leave the device name
   blank for an ID based on the board's MAC address, or enter a name
   such as `bench_1`. Select **Save server**.
3. Look for **Publishing** and a rising message count. Every 10 seconds the
   board sends one message per usable measurement. With the example name,
   pH readings go to `incoming/data/bench_1/ph`.
4. Choose **Stop publishing** to remove the broker settings and keep the
   Wi-Fi settings. The desktop app continues recording over Bluetooth.

See the [message format and topic rules](FirmwareContract.md#mqtt-publishing)
when you connect another program.

## Troubleshooting

| What you see | What to try |
| --- | --- |
| Scan finds no controller | Check Bluetooth, move closer and disconnect other computers. Confirm that the full firmware is advertising. Run `tools/ble_scan.py` with the app's Python environment to check the adapter. |
| A pairing or authentication request | Check the firmware version. Use 0.11.0 or later for the open BLE connection. |
| Repeated reconnects or stale status | Move the devices closer and add `--log link.log` to the launch command to record connection decisions. |
| External 5 V is lost | Check the supply and power mode before trusting pH, TDS or distance. The [default firmware](../Firmware/README.md#power-and-safety-policy) keeps sampling during an outage. |
| TDS calibration is blocked | Enable the DS18B20 and wait for a fresh water temperature reading with both probes in the reference solution. |

## Develop and test

Run the commands for your system from `BluetoothControlApp` after installation.
They install the development tools, run the tests and start a browser preview
at `http://localhost:8551`. Use the desktop window for the file export dialog.

**Linux**

```sh
.venv/bin/python -m pip install -r Requirements-dev.txt
.venv/bin/python -m pytest tests
.venv/bin/python Main.py --demo --web 8551
```

**Windows**

```powershell
.\.venv\Scripts\python.exe -m pip install -r Requirements-dev.txt
.\.venv\Scripts\python.exe -m pytest tests
.\.venv\Scripts\python.exe Main.py --demo --web 8551
```

Tests cover message handling, simulated reconnects, power and alarm changes,
calibration, duplicate readings and exports. Checking a real Bluetooth link
requires a board.

| To see how the app works | Open |
| --- | --- |
| Follow a simulated reading | [DemoController.py](DemoController.py) and [Session.py](Session.py) |
| Find the dashboard and navigation | [DashboardPage.py](DashboardPage.py) and [Main.py](Main.py) (Flet) |
| Trace a live Bluetooth connection | [BleLink.py](BleLink.py) (Bleak) and [OsBond.py](OsBond.py) |
| Decode the controller's messages | [BLE contract v2](FirmwareContract.md), [Protocol.py](Protocol.py) and [Catalog.py](Catalog.py) |
| See how the app saves and exports readings | [Store.py](Store.py) and [Export.py](Export.py) |
| Regenerate the app icons with Pillow | [assets](assets/) and [make_icon.py](tools/make_icon.py) |

## Package the app

To share a standalone build, run the script for the target operating system
from `BluetoothControlApp`. It installs `Requirements-build.txt` and bundles
the app with PyInstaller.

| Platform | Build command | Output |
| --- | --- | --- |
| Linux | `./build_linux.sh` | `dist/HydroponicsControl` |
| Windows | `powershell -ExecutionPolicy Bypass -File .\build_windows.ps1` | `dist\HydroponicsControl.exe` |

Start the executable with `--demo` to check it. The Linux script uses
`.venv-linux`. Run `./build_linux.sh --install` to add the executable and
a menu launcher for your account. Build on the oldest Linux distribution
you plan to support for compatibility with its version of glibc.

[Back to Verdyra](../README.md)
