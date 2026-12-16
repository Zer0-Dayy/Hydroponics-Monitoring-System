# Verdyra controller firmware

This is the program that runs on Verdyra's ESP32-S3. It reads seven sensor
modules, saves calibration settings and decides when to switch the grow
lamp. The desktop app can show you those decisions over Bluetooth, but
you can close the app and the controller will keep working.

The current version is **0.12.0**. It targets the **ESP32-S3-WROOM-1-N16R8**
with 16 MB of flash storage and 8 MB of octal PSRAM (extra working memory).

[Build and test](#build-and-test) · [First upload](#bench-bring-up) ·
[Troubleshooting](#diagnostics-from-the-bench) · [Follow a reading through the code](#firmware-architecture)

## Build and test

You can compile the firmware and run the logic tests on your computer
before you have a board. To see the dashboard first, try the
[desktop simulator](../BluetoothControlApp/Readme.md#walk-through-the-demo).

1. Install PlatformIO using the VS Code extension, or run
   `python -m pip install platformio` in an activated Python virtual
   environment. Use a terminal where `pio --version` works.
2. For the native tests, install GCC for your computer and check that
   `gcc --version` works. The first run needs internet access to download
   packages from PlatformIO.
3. From the root of the Verdyra repository, run the following commands.

```sh
cd Firmware
pio test -e native
pio run -e esp32dev
```

**What did you just run?** The `native` tests run C code on your computer.
They check sensor conversions, calibration, alarms, lamp decisions, power
changes, message handling and saved settings. The `esp32dev` command builds
the program for the ESP32-S3. Neither command writes to a board.

A successful build creates `.pio/build/esp32dev/firmware.bin` alongside
the bootloader and partition image. The name `esp32dev` comes from
[platformio.ini](platformio.ini). It selects `esp32-s3-devkitc-1` and sets
the flash size, partitions and QIO/OPI memory mode for the N16R8. The file
also pins versions of the Espressif platform, NimBLE-Arduino and ArduinoJson.

## Bench bring-up

Bringing up a board means testing it one piece at a time. Start with the
BME280 so you can confirm that the board can talk to a sensor before
adding Bluetooth and the rest of the system. Run all commands below
from `Firmware/`.

> **Leave the grow lamp disconnected during the first tests.** The full
> firmware can turn on the relay automatically. For a sensing-only build,
> set `POLICY_LAMP_AUTO_ENABLED` to `0` in [policy_config.h](include/policy_config.h)
> before building and uploading the full firmware.

### 1. Connect the board

Use a compatible ESP32-S3 development board or an electrically checked
Rev 2.0 PCB. With power disconnected, check the
[connector pin order](../PCB%20Design/README.md#connections-and-power)
and connect the BME280 to **J2** on Rev 2.0. Use **J1 for USB-C data**
and **J3 for external 5 V**.

Run `pio device list` to find the serial port. Close other programs using
that port. If you need to enter download mode manually on Rev 2.0, hold
**BOOT**, tap **RST**, then release **BOOT**. This keeps GPIO0 low during
reset. See [Espressif's boot mode guide](https://docs.espressif.com/projects/esptool/en/latest/esp32s3/advanced-topics/boot-mode-selection.html#manual-bootloader).

### 2. Try one sensor

```sh
pio run -e test_bme280 -t upload -t monitor
```

PlatformIO uploads a small test program and opens the serial monitor at
115200 baud. Look for a response (`ACK`), chip ID `0x60`, then temperature,
humidity and pressure readings. The test tries both I²C addresses, `0x76`
and `0x77`. If only `0x77` responds, check the module's address setting
before moving on. The full firmware expects `0x76`.

Press **Ctrl+C** to close the monitor. You can repeat this step with
[other sensor tests](#bring-up-and-acceptance-images). Disconnect power
before changing the wiring.

### 3. Upload the full firmware

```sh
pio run -e esp32dev -t upload -t monitor
```

Use the upload command so PlatformIO puts the bootloader, partitions and
application in the right places. Check the reset reason, Safety startup
and sensor messages. Look for `ble: advertising as Hydro-ESP1`. The
single-sensor programs don't advertise over Bluetooth.

### 4. Check the readings

[Connect the desktop app](../BluetoothControlApp/Readme.md#connect-to-a-controller)
to **Hydro-ESP1**. On **Dashboard**, check the power mode and how recently
each reading arrived. Open **Sensors** to enable the modules you've fitted.
Then [calibrate pH, TDS and light](../BluetoothControlApp/Readme.md#calibrate-a-probe)
against known references.

### MQTT publishing

If another program needs the measurements, follow the
[Wi-Fi and MQTT setup](../BluetoothControlApp/Readme.md#publish-readings-to-mqtt).
The board sends usable readings to a broker every 10 seconds. The default
port is `1883`. Use a trusted network. Bluetooth carries Wi-Fi credentials
unencrypted, and the broker connection has no encryption or login.
See the [MQTT fields and topics](../BluetoothControlApp/FirmwareContract.md#mqtt-publishing).

### Bring-up and acceptance images

An *image* is a program you can upload to the board. Each `test_*` image
uses a [small test program](test/bringup/) in place of `src/main.c`.
Substitute its name for `test_bme280` in step 2. Upload `esp32dev` again
when you're ready to use the app.

| What you want to check | PlatformIO environment |
| --- | --- |
| One digital sensor | `test_bme280`, `test_sgp30`, `test_ds18b20`, `test_hcsr04` |
| One analog input | `test_light`, `test_ph`, `test_tds` |
| Two sensors sharing the I²C bus | `test_climate` |
| How water temperature affects TDS | `test_water` |
| External 5 V detection or a low-voltage relay load | `test_power_sense`, `test_lamp` |
| UART0 serial communication on J17 | `test_uart_calc` |

The `stall_acq`, `stall_safety`, `alarm_latency` and `ble_tear` builds
deliberately cause failures or repeated alarms. Use them only for controlled
bench tests of watchdog recovery, alarm timing and interrupted Bluetooth
messages. The [bench notes](docs/bench-notes.md) record the setups and
hardware revisions used.

For the UART0 test, upload `test_uart_calc`. Check the
[J17 pin order](../PCB%20Design/Documentation/Port%20And%20LED%20Map.pdf)
and connect a 3.3 V USB-to-UART adapter with TX and RX crossed and a shared
ground. Run the checker in a Python environment with `pyserial` installed.
Replace `/dev/ttyUSB0` with your adapter's port.

```sh
python tools/UartCalcCheck.py /dev/ttyUSB0
```

### Diagnostics from the bench

- **D7 flashes in groups.** Each flash represents a monitored task that
  made progress during the previous round. A healthy full build typically
  gives seven flashes followed by a pause.
- **The serial monitor closed.** Reopen it with `pio device monitor -b 115200`.
  For uptime, reset reason, CPU load, memory and storage, you can also
  open **Controller hardware** on the app's **Dashboard**.
- **The reset reason is `BROWNOUT`.** The supply voltage dropped. Check the
  voltage and connections under load. Compare your setup with the
  [power measurements](docs/bench-notes.md#external-power-sense-bring-up-test_power_sense-wp9-gate).
- **You want to check Bluetooth for 90 seconds.** Disconnect the desktop
  app first. The board accepts one Bluetooth client at a time. On Linux,
  use the [app's Python environment](../BluetoothControlApp/Readme.md#linux)
  to run the following command from `Firmware/`.

  ```sh
  ../BluetoothControlApp/.venv/bin/python tools/ble_bench.py ../BluetoothControlApp stream 90
  ```

  The [configuration and Wi-Fi failure tests](tools/) write test settings
  to the board. Use a dedicated test controller for those.

## Power and safety policy

### What happens if external power fails?

With a 3S battery connected, the board is designed to keep the ESP32-S3,
BME280, SGP30, DS18B20 and DFR0026 running on 3.3 V. The HC-SR04, pH and
TDS modules and the relay interface depend on external 5 V. Treat those
three measurements as unavailable during an outage.

By default, `POLICY_POWER_TRANSITIONS_ENABLED` is `0`. The controller
reports a power change from GPIO8 while the regular sensor task and Wi-Fi
stay enabled. Full transitions mark the affected readings invalid, switch
to a task that reads only the 3.3 V sensors and manage Wi-Fi shutdown and
restart. Check GPIO8 and measure the Rev 2.0 supplies before enabling this
option. `BOARD_POWER_SENSE_VERIFIED` refers to
[earlier breadboard tests](docs/bench-notes.md#low-power-mode-wp9-28-oct-2026-written-not-flashed).

### Why use two light thresholds?

With the [default settings](include/policy_config.h), the controller turns
the lamp on when the light sensor reads below 40 mV and off above 120 mV.
At 80 mV the lamp keeps its previous state. This gap, called *hysteresis*,
prevents small changes in light from switching the lamp back and forth.
For normal light changes, the lamp also spends at least 30 seconds in
each state. Calibrating the display in lux leaves these voltage thresholds
unchanged.

The Safety task checks the light reading, timing, power validity and any
conditions that block the relay before driving GPIO15 high. Automatic lamp
control is enabled by default. The example alarms are disabled. Set and
verify the limits for raising and clearing each alarm before enabling it.

## Firmware architecture

Most of the firmware is C. FreeRTOS schedules tasks so sensor readings,
lamp control and communication can run at different speeds. Two C++
adapters connect the C code to NimBLE and Arduino Wi-Fi.

To follow one light reading through the code, start here.

1. The [light driver](src/drivers/light.c) reads a voltage through the
   [hardware abstraction layer](src/hal/), which handles the hardware calls.
2. [Acquisition](src/services/acquisition.c) updates a
   [snapshot](src/services/snapshot_store.c), a copy of the latest readings
   with their units, health and timing. Most sensors update every second.
   The BME280 updates every 250 ms.
3. [Safety](src/services/safety.c) uses the [lamp logic](src/domain/lamp_control.c)
   to decide what to do with the relay. It can read the snapshot without
   waiting for another sensor conversion.
4. The [Bluetooth transport](src/transports/) sends measurements every
   three seconds and controller state every two seconds while subscribed.
   A reading with no usable value travels as JSON `null` with its health
   status. Command results and alarm events share the Result characteristic
   in [BLE contract v2](../BluetoothControlApp/FirmwareContract.md).

### Where to make a change

| Area | What to look for |
| --- | --- |
| [Startup](src/main.c) and [task table](include/app_config.h) | Safe output states, task priorities, timing, stack sizes and CPU cores. Normal acquisition and Safety run on core 1. |
| [Power coordinator](src/services/power_coordinator.c) | Chooses which task reads the sensors. A counter distinguishes samples taken before and after a 5 V supply change. |
| [Configuration](src/services/configuration.c) | Checks commands and saves enabled sensors and calibration in nonvolatile storage (NVS), so they survive a restart. |
| [Domain logic](src/domain/) and [native tests](test/native/) | Calculations and decisions you can test on a computer without the board. |
| [Supervisor](src/services/supervisor.c) | Tracks task progress and memory, checks watchdogs and collects the hardware statistics shown in the app. |

Keep relay writes in Safety, sensor bus access in acquisition and NVS
writes in Configuration. That way, you'll know which
[service](src/services/) to check when something goes wrong.

## Design references and bench records

- For pin assignments, see the [board profile](include/board_profile.h).
  Some comments refer to older breadboard circuits. Use the
  [Rev 2.0 schematic](../PCB%20Design/Hardware/PCB%20Design.kicad_sch)
  for component values and wiring.
- [Firmware architecture, Rev 3](Firmware%20Architecture.pdf) and
  [RTOS architecture](RTOS%20Architecture.pdf) explain earlier design
  decisions. With ReportLab and the Windows Segoe UI and Consolas fonts,
  run `python docs/architecture/build.py` or `python docs/rtos/build.py`
  from `Firmware/` to regenerate them from the
  [architecture sources](docs/architecture/) and [RTOS sources](docs/rtos/).
- [Development and bench notes](docs/bench-notes.md) cover the C migration,
  sensor tests, watchdog recovery, alarms and earlier Bluetooth and power
  experiments. See the [lamp relay test](docs/bench-notes.md#lamp-relay-bring-up-test_lamp-ahead-of-wp7)
  and [calibration record](docs/bench-notes.md#on-device-calibration-wp8-28-oct-2026-written-not-flashed)
  for worked examples.

[Back to Verdyra](../README.md)
