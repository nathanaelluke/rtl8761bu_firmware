# rtl8761bu_firmware

Custom firmware for the Realtek RTL8761BU Bluetooth 5.0 USB adapter.

I wrote this to fix two DualSense controllers stuttering when both were connected to the same adapter. The ROM tracks an 8-bit activity counter per connection and adds 2 on every packet without saturating, so after 128 packets it wraps to `0` and the scheduler treats the controller as idle for ~25 ms.

## Changes from stock

- [`hold_scores.c`](firmware/src/hold_scores.c): Clamps high activity counters when two or more links are active so they don't wrap to `0` and cause the ~25 ms stutter.
- [`page_scan.c`](firmware/src/page_scan.c): Raises page scan priority and temporarily pauses fast polling when a scan is due so a streaming controller doesn't block a second one from connecting, at a small cost to single-controller throughput while scanning. When no Classic device is connected, it also shortens the page scan interval from 1.28 s to ~0.3 s (~0.6 s with a BLE device connected) and enables interlaced scanning so paired devices reconnect faster.
- [`le_priority.c`](firmware/src/le_priority.c): Lowers BLE radio priority on connection events a peripheral is allowed to skip, so an idle BLE device like a keyboard stops taking airtime from Classic links.
- [`le_packets.c`](firmware/src/le_packets.c): Works around a ROM split-packet bug that can corrupt the transmit list or double-free a buffer on link close or packet length change, allowing the firmware to report its real 251-byte LE buffer size instead of 27 bytes for higher host-to-device LE throughput.

## Build

Cross-compiles for the adapter's 32-bit Lexra MIPS core using `clang`, `lld`, `llvm`, `make`, and Python 3:

```sh
make
```

## Install

Requires `btmgmt` from BlueZ. Both commands reset the RTL8761BU USB device:

```sh
sudo /usr/bin/python3 -I firmware/tools/install_fw.py install
sudo /usr/bin/python3 -I firmware/tools/install_fw.py remove
```

`install` writes the image to `/usr/lib/firmware/updates/rtl_bt/rtl8761bu_fw.bin` and verifies the running firmware version over HCI. If the adapter doesn't come back with the expected version, it rolls back to stock automatically.

## License

Fixes, build scripts, and documentation are under the [MIT License](LICENSE).
