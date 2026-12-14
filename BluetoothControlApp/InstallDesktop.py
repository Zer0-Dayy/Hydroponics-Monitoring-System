"""Manage the current user's Linux installation."""

import argparse
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path


# GNOME matches windows to the shared Flet viewer ID.
VIEWER_APP_ID = "com.appveyor.flet"


def is_app_launcher(path: Path, executable: Path) -> bool:
    if not path.is_file():
        return False
    lines = path.read_text(encoding="utf-8").splitlines()
    return "Name=Hydroponics Control" in lines and f'Exec="{executable}"' in lines


def install_file(source: Path, destination: Path, executable: bool = False) -> None:
    """Replace files atomically, including when the old executable is running."""
    handle, temporary_name = tempfile.mkstemp(prefix=".hydro-install-", dir=destination.parent)
    os.close(handle)
    temporary = Path(temporary_name)
    try:
        shutil.copy2(source, temporary)
        if executable:
            temporary.chmod(temporary.stat().st_mode | 0o111)
        temporary.replace(destination)
    finally:
        temporary.unlink(missing_ok=True)


def main() -> None:
    parser = argparse.ArgumentParser(description="Install Hydroponics Control for this user (Linux)")
    parser.add_argument("--uninstall", action="store_true", help="Remove the app and keep local readings")
    args = parser.parse_args()
    if not sys.platform.startswith("linux"):
        parser.error("This installer is for Linux desktops. On Windows, run the built HydroponicsControl.exe "
                     "(see Readme.md).")

    data_home = Path(os.environ.get("XDG_DATA_HOME") or Path.home() / ".local" / "share")
    install_dir = data_home / "HydroponicsControl"
    applications_dir = data_home / "applications"
    installed_executable = install_dir / "HydroponicsControl"
    installed_icon = install_dir / "AppIcon.png"
    launcher_names = (f"{VIEWER_APP_ID}.desktop", "HydroponicsControl.desktop")
    launcher = None

    if args.uninstall:
        installed_executable.unlink(missing_ok=True)
        installed_icon.unlink(missing_ok=True)
        if install_dir.is_dir() and not any(install_dir.iterdir()):
            install_dir.rmdir()
        print("Hydroponics Control removed. Local readings and settings were kept.")
    else:
        source = Path(__file__).resolve().parent
        executable = source / "dist" / "HydroponicsControl"
        icon = source / "assets" / "AppIcon-256.png"
        if not executable.is_file() or not icon.is_file():
            parser.error("Build first with: ./build_linux.sh")

        for name in launcher_names:
            candidate = applications_dir / name
            if not candidate.exists() or is_app_launcher(candidate, installed_executable):
                launcher = candidate
                break
        if launcher is None:
            parser.error("Both launcher names are already in use by other applications.")

        install_dir.mkdir(parents=True, exist_ok=True)
        applications_dir.mkdir(parents=True, exist_ok=True)
        install_file(executable, installed_executable, executable=True)
        install_file(icon, installed_icon)
        install_launcher(launcher, installed_executable, installed_icon)
        print(f"Application launcher installed: {launcher}")

    for directory in (applications_dir, Path.home() / "Desktop"):
        for name in launcher_names:
            path = directory / name
            if path != launcher and is_app_launcher(path, installed_executable):
                path.unlink()
    if applications_dir.is_dir() and shutil.which("update-desktop-database"):
        subprocess.run(["update-desktop-database", str(applications_dir)], check=False)


def install_launcher(launcher: Path, installed_executable: Path, installed_icon: Path) -> None:
    launcher.write_text(
        "[Desktop Entry]\n"
        "Type=Application\n"
        "Name=Hydroponics Control\n"
        "Comment=Monitor and configure your hydroponics controller\n"
        f'Exec="{installed_executable}"\n'
        f"Icon={installed_icon}\n"
        "Terminal=false\n"
        "Categories=Utility;\n"
        f"StartupWMClass={VIEWER_APP_ID}\n",
        encoding="utf-8",
    )
    launcher.chmod(0o755)


if __name__ == "__main__":
    main()
