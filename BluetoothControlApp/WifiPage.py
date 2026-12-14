"""Controller Wi-Fi and MQTT settings over Bluetooth."""

import flet as ft

import Theme
from Protocol import MQTT_DEFAULT_PORT, MQTT_DEFAULT_PREFIX, MQTT_DEVICE_MAX, MQTT_HOST_MAX, MQTT_PREFIX_MAX

STATE_TEXT = {
    "connected": ("Connected", Theme.GOOD),
    "connecting": ("Connecting…", Theme.WARN),
    "failed": ("Could not connect", Theme.BAD),
    "unconfigured": ("Not set up", Theme.NEUTRAL),
}

MQTT_TEXT = {
    "off": ("No server set", Theme.NEUTRAL),
    "waiting_wifi": ("Waiting for Wi-Fi", Theme.WARN),
    "connecting": ("Connecting to server…", Theme.WARN),
    "connected": ("Publishing", Theme.GOOD),
    "failed": ("Connection failed · retrying", Theme.BAD),
}


class MqttCard:
    def __init__(self, page: "WifiPage"):
        self.page = page
        self.settings = None
        self.status = ft.Column(spacing=6)
        self.host = ft.TextField(label="Broker address", hint_text="192.168.1.10 or broker.lan",
                                 width=380, max_length=MQTT_HOST_MAX)
        self.port = ft.TextField(label="Port", value=str(MQTT_DEFAULT_PORT), width=120, max_length=5,
                                 input_filter=ft.NumbersOnlyInputFilter())
        self.prefix = ft.TextField(label="Topic prefix", value=MQTT_DEFAULT_PREFIX, width=250,
                                   max_length=MQTT_PREFIX_MAX)
        self.device = ft.TextField(label="Device name (optional)", hint_text="Automatic from MAC address",
                                   width=250, max_length=MQTT_DEVICE_MAX)
        self.save = ft.FilledButton("Save server", icon=ft.Icons.CLOUD_UPLOAD_ROUNDED,
                                    on_click=lambda e: page.app.run(self._save))
        self.stop = ft.OutlinedButton("Stop publishing", icon=ft.Icons.CLOUD_OFF_ROUNDED,
                                      on_click=lambda e: page.app.run(self._stop))
        self.form = ft.Column([
            ft.Row([self.host, self.port], wrap=True),
            ft.Row([self.prefix, self.device], wrap=True),
            ft.Row([self.save, self.stop], wrap=True),
        ])
        self.control = Theme.card([
            Theme.title("Server (MQTT)", 17),
            Theme.caption("The controller publishes usable readings over Wi-Fi every 10 seconds. "
                          "Use a trusted network. The broker connection has no encryption or login."),
            self.status, self.form,
        ])

    def paint(self, blocked: bool) -> None:
        session = self.page.app.session
        state = session.state or {}
        self.form.visible = state.get("mqtt_supported", False)
        if not self.form.visible:
            self.settings = None
            text = ("MQTT requires controller firmware 0.12.0 or later." if state
                    else "Connect over Bluetooth to see the server settings.")
            self.status.controls = [Theme.caption(text)]
            return

        mqtt = state["mqtt"]
        label, color = MQTT_TEXT[mqtt["state"]]
        rows = [ft.Row([Theme.chip(label, color, ft.Icons.CLOUD_ROUNDED),
                        Theme.caption(f"{mqtt['sent']:,} messages queued since boot")], wrap=True)]
        host, port, topic = mqtt["host"], mqtt["port"], mqtt["topic"]
        waiting = mqtt["state"] != "off" and not host
        if waiting:
            rows.append(Theme.caption("Waiting for the controller’s full server settings…"))
        elif host:
            rows.append(Theme.caption(f"Broker {host}:{port}"))
            if topic:
                rows.append(Theme.caption(f"Topics {topic}/<metric>"))
        self.status.controls = rows

        settings = (state["node"], state["boot"], host, port, topic)
        if settings != self.settings:
            self.settings = settings
            self.host.value = host
            self.port.value = str(port or MQTT_DEFAULT_PORT)
            prefix, _, device = topic.rpartition("/")
            self.prefix.value = prefix or MQTT_DEFAULT_PREFIX
            self.device.value = device
        self.form.disabled = blocked or waiting
        self.stop.disabled = not host

    async def _save(self) -> None:
        host = self.host.value.strip()
        port = self.port.value.strip() or str(MQTT_DEFAULT_PORT)
        if not port.isdecimal():
            self.page.app.notice("Enter a port between 1 and 65535.")
            return
        prefix, device = self.prefix.value.strip(), self.device.value.strip()
        await self.page.run(lambda: self.page.app.session.set_mqtt(host, int(port), prefix, device),
                            "Server saved. Check the publishing status for the connection result.")

    async def _stop(self) -> None:
        await self.page.run(self.page.app.session.forget_mqtt, "Server removed. Wi-Fi settings were kept.")


class WifiPage:
    name = "Wi-Fi"

    def __init__(self, app):
        self.app = app
        self.ssid = ft.TextField(label="Network name (SSID)", width=380, max_length=32)
        self.password = ft.TextField(label="Password", password=True, can_reveal_password=True, width=380,
                                     max_length=63, on_submit=lambda e: self.app.run(self._send))
        self.status = ft.Column(spacing=6)
        self.banner = ft.Column([])
        self.send = ft.FilledButton("Send to controller", icon=ft.Icons.SEND_ROUNDED,
                                    on_click=lambda e: self.app.run(self._send))
        self.forget = ft.OutlinedButton("Forget Wi-Fi", icon=ft.Icons.WIFI_OFF_ROUNDED,
                                        on_click=lambda e: self.app.run(self._forget))
        self.mqtt = MqttCard(self)
        self.busy = False
        self.root = None

    def build(self) -> ft.Control:
        self.root = ft.Column([
            Theme.title("Wi-Fi"),
            self.banner,
            Theme.card([Theme.title("Controller network", 17), self.status]),
            Theme.card([
                Theme.title("Set up Wi-Fi", 17),
                Theme.caption("The password is sent over unencrypted Bluetooth and stored only on the controller."),
                self.ssid, self.password,
                ft.Row([self.send, self.forget], spacing=10, wrap=True),
            ]),
            self.mqtt.control,
        ], spacing=16)
        self.refresh("all")
        return self.root

    def needs_rebuild(self) -> bool:
        return False

    def refresh(self, kind: str) -> list:
        if self.root is None:
            return []
        s = self.app.session
        wifi = (s.state or {}).get("wifi", {})
        label, color = STATE_TEXT.get(wifi.get("state", ""), ("Unknown", Theme.NEUTRAL))
        rows = [ft.Row([Theme.chip(label, color, ft.Icons.WIFI_ROUNDED)], spacing=8)]
        if wifi.get("ssid"):
            rows.append(Theme.caption(f"Network: {wifi['ssid']}"))
        if wifi.get("ip"):
            rssi = f" · signal {wifi['rssi']} dBm" if wifi.get("rssi") is not None else ""
            rows.append(Theme.caption(f"Address: {wifi['ip']}{rssi}"))
        if s.power_mode in ("low_power", "transition_to_low"):
            rows.append(Theme.caption("In low power, automatic Wi-Fi shutdown depends on the firmware configuration."))
        if not s.state:
            rows = [Theme.caption("Connect to a controller to see its network status.")]
        self.status.controls = rows
        blocked = not s.can_command
        self.banner.controls = [Theme.banner("Connect over Bluetooth and wait for a fresh status to change settings.")] \
            if blocked else []
        for control in (self.send, self.forget, self.ssid, self.password):
            control.disabled = blocked or self.busy
        self.forget.disabled = self.forget.disabled or wifi.get("state") == "unconfigured"
        self.mqtt.paint(blocked or self.busy)
        return [self.root]

    async def run(self, action, done: str) -> None:
        if self.busy or not self.app.session.can_command:
            return
        self.busy = True
        self.app.refresh_page()
        try:
            await action()
            self.app.notice(done)
        except Exception as error:
            self.app.notice(self.app.explain(error))
        finally:
            self.busy = False
            self.app.refresh_page()

    async def _send(self) -> None:
        ssid, password = (self.ssid.value or "").strip(), self.password.value or ""
        if not ssid or len(ssid.encode("utf-8")) > 32:
            self.app.notice("Enter a network name of up to 32 bytes.")
            return
        if not 8 <= len(password) <= 63 or not password.isascii() or not password.isprintable():
            self.app.notice("The password must be 8–63 printable ASCII characters.")
            return
        self.password.value = ""
        await self.run(lambda: self.app.session.set_wifi(ssid, password),
                       "Wi-Fi settings saved on the controller. Watch the status above.")

    async def _forget(self) -> None:
        await self.run(self.app.session.forget_wifi, "The controller forgot its Wi-Fi network.")
