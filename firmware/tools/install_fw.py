#!/usr/bin/env python3
"""Install or remove the custom RTL8761BU firmware with automatic rollback on boot failure."""

import os
import socket
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

BUILT_FW = Path(__file__).resolve().parent.parent / "build" / "rtl8761bu_fw.bin"
TARGET = Path("/usr/lib/firmware/updates/rtl_bt/rtl8761bu_fw.bin")
USB_ID = ("0bda", "8771")


def adapters(root=Path("/sys/bus/usb/devices")):
    for path in sorted(root.glob("*/idVendor")):
        device = path.parent
        if (path.read_text().strip(), (device / "idProduct").read_text().strip()) == USB_ID:
            yield device


def hci_index(device: Path):
    for path in sorted(device.glob("*/bluetooth/hci*")):
        suffix = path.name.removeprefix("hci")
        if suffix.isdigit():
            return int(suffix)
    return None


def running_version(index):
    with socket.socket(socket.AF_BLUETOOTH, socket.SOCK_RAW, socket.BTPROTO_HCI) as sock:
        sock.setsockopt(
            socket.SOL_HCI, socket.HCI_FILTER, struct.pack("<IIIH2x", 1 << 4, 1 << 0x0E, 0, 0)
        )
        sock.bind((index,))
        sock.settimeout(2)
        sock.send(struct.pack("<BHB", 1, 0x1001, 0))
        while True:
            data = sock.recv(260)
            if struct.unpack_from("<H", data, 4)[0] == 0x1001:
                _, _, revision, _, _, subversion = struct.unpack_from("<BBHBHH", data, 6)
                return revision << 16 | subversion


def reset_adapters():
    devices = list(adapters())
    if not devices:
        raise ValueError("No RTL8761BU adapter (0bda:8771) found.")
    for device in devices:
        idx = hci_index(device)
        if idx is not None:
            subprocess.run(
                ["/usr/bin/btmgmt", "--index", f"hci{idx}", "power", "off"],
                stdin=subprocess.DEVNULL,
                stdout=subprocess.DEVNULL,
                stderr=subprocess.DEVNULL,
                timeout=8,
            )
    for device in devices:
        (device / "authorized").write_text("0")
        time.sleep(1)
        (device / "authorized").write_text("1")


def wait_for(version, seconds=12):
    found = None
    for _ in range(seconds * 2):
        time.sleep(0.5)
        indices = [idx for dev in adapters() if (idx := hci_index(dev)) is not None]
        if not indices:
            continue
        try:
            versions = {idx: running_version(idx) for idx in indices}
        except OSError:
            continue
        found = next(iter(versions.values()))
        if all(v == version for v in versions.values()):
            return indices
    raise ValueError(
        f"Adapter reported {found and hex(found)}, expected {version:#x}. Went back to stock."
    )


def atomic_write(path: Path, data: bytes):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as tmp:
        tmp.write(data)
        os.fchmod(tmp.fileno(), 0o644)
        tmp.flush()
        os.fsync(tmp.fileno())
    os.replace(tmp.name, path)


def install():
    if not BUILT_FW.exists():
        raise ValueError(f"Missing {BUILT_FW}. Run `make firmware` first.")
    image = BUILT_FW.read_bytes()
    if image[:8] != b"Realtech" or image[-4:] != bytes.fromhex("5104fd77"):
        raise ValueError(f"{BUILT_FW} does not have a valid Realtek epatch header/footer.")
    expected_ver = struct.unpack_from("<I", image, 8)[0]

    atomic_write(TARGET, image)
    try:
        reset_adapters()
        indices = wait_for(expected_ver)
    except (OSError, ValueError):
        TARGET.unlink(missing_ok=True)
        reset_adapters()
        raise
    names = ", ".join(f"hci{i}" for i in indices)
    print(f"Firmware {expected_ver:#x} is running on {names}.")


def remove():
    if not TARGET.exists():
        print("No firmware override is installed.")
        return
    TARGET.unlink()
    reset_adapters()
    print("Removed firmware override and reset adapter to stock.")


def main(argv):
    if os.geteuid() != 0:
        raise ValueError("Run with sudo.")
    if len(argv) != 1 or argv[0] not in ("install", "remove"):
        raise ValueError("Usage: install_fw.py install|remove")
    (install if argv[0] == "install" else remove)()


if __name__ == "__main__":
    try:
        main(sys.argv[1:])
    except (OSError, ValueError, subprocess.SubprocessError) as err:
        sys.exit(f"install_fw: {err}")
