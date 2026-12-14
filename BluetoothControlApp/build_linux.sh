#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

VENV=.venv-linux
if [ ! -x "$VENV/bin/python" ]; then
    python3 -m venv "$VENV" || python3 -m venv --without-pip "$VENV"
fi
if "$VENV/bin/python" -m pip --version >/dev/null 2>&1; then
    PIP=("$VENV/bin/python" -m pip)
else
    PIP=(python3 -m pip --python "$VENV/bin/python")
fi
"${PIP[@]}" install --quiet -r Requirements-build.txt

"$VENV/bin/flet" pack Main.py \
    --name HydroponicsControl \
    --icon assets/AppIcon.png \
    --add-data "assets:assets" \
    --hidden-import BleLink DemoController OsBond dbus_fast.aio dbus_fast.service \
    --bundle-id com.appveyor.flet \
    --product-name "Hydroponics Control" \
    --product-version 0.12.0 \
    --distpath dist -y
echo "Built dist/HydroponicsControl"

if [ "${1:-}" = "--install" ]; then
    "$VENV/bin/python" InstallDesktop.py
fi
