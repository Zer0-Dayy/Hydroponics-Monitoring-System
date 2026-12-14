"""Test BLE configuration persistence. Close the desktop app first.

From Firmware, set APP=../BluetoothControlApp and run:
  "$APP/.venv/bin/python" tools/ble_bench.py "$APP" before
  # Reboot the ESP32.
  "$APP/.venv/bin/python" tools/ble_bench.py "$APP" after

Use stream 90 instead of before or after to keep the BLE link active for 90 seconds.
"""
import asyncio
import json
import sys
import time
from pathlib import Path

sys.path.insert(0, sys.argv[1])
from BleLink import BleLink, scan_ble  # noqa: E402
from Protocol import parse_state, parse_telemetry  # noqa: E402

STATE_FILE = Path(__file__).with_name(".ble_bench_state.json")
latest: dict = {}
counts: dict = {}


def on_message(_link, message):
    kind = message.get("type")
    counts[kind] = counts.get(kind, 0) + 1
    if kind == "state":
        latest["state"] = parse_state(message)
    elif kind == "telemetry":
        latest["telemetry"] = {s["metric"]: s for s in parse_telemetry(message)}
        latest["telemetry_cfg_rev"] = message.get("cfg_rev")
    elif kind == "event":
        print("event:", message)


async def connect() -> BleLink:
    for _ in range(3):
        targets = await scan_ble(6.0)
        if targets:
            link = BleLink(on_message, lambda _l, reason: print("disconnected:", reason))
            await link.connect(targets[0])
            await asyncio.sleep(7)  # a State and two Telemetry frames
            return link
    raise SystemExit("controller not found")


def show(label):
    st, tm = latest.get("state", {}), latest.get("telemetry", {})
    tds = tm.get("tds", {})
    print(f"[{label}] fw={st.get('fw')} cfg_rev={st.get('cfg_rev')} telemetry cfg_rev={latest.get('telemetry_cfg_rev')} "
          f"enabled={st.get('enabled')} wifi={st.get('wifi')} sgp30={st.get('sgp30_baseline')} "
          f"tds={{value: {tds.get('value')}, health: {tds.get('health')}}}")


async def call(link, op, data):
    try:
        result = await link.send(op, data)
        print(f"{op} -> ok {result}")
        return result
    except Exception as error:
        print(f"{op} -> {type(error).__name__}: {error}")
        return None


async def before():
    link = await connect()
    show("start")
    await call(link, "set_sensor_enabled", {"sensor": "tds", "enabled": False})
    await asyncio.sleep(7)
    show("tds off")
    await call(link, "set_wifi", {"ssid": "BenchNet", "password": "bench-pass-123"})
    await call(link, "reset_latch", {"rule": 5})  # bad rule -> error
    await call(link, "set_sensor_enabled", {"sensor": "tds", "enabled": False})  # no change -> ok
    await asyncio.sleep(3)
    show("after commands")
    STATE_FILE.write_text(json.dumps({"cfg_rev": latest["state"]["cfg_rev"]}))
    await link.disconnect()


async def after():
    expected = json.loads(STATE_FILE.read_text())
    link = await connect()
    show("after reboot")
    st = latest["state"]
    print("persisted: cfg_rev", st["cfg_rev"] == expected["cfg_rev"], "| tds still off", "tds" not in st["enabled"],
          "| wifi ssid", st["wifi"].get("ssid") == "BenchNet")
    await call(link, "set_sensor_enabled", {"sensor": "tds", "enabled": True})
    await call(link, "forget_wifi", {})
    await asyncio.sleep(8)
    show("restored")
    await link.disconnect()


async def stream(seconds: float):
    link = await connect()
    start = time.monotonic()
    while time.monotonic() - start < seconds:
        await call(link, "get_sensors", {})  # extra command traffic on top of State/Telemetry
        await asyncio.sleep(2)
    print(f"frames received in {seconds:.0f} s: {counts}")
    await link.disconnect()


mode = sys.argv[2]
asyncio.run(before() if mode == "before" else after() if mode == "after" else stream(float(sys.argv[3])))
