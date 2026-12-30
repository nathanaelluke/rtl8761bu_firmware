#!/usr/bin/env python3
"""Pack a compiled RTL8761BU chip-ID 2 RAM patch into a Realtek epatch firmware image."""

import argparse
import struct
from pathlib import Path

EPATCH_SIG = b"Realtech"
# Realtek extension footer parsed backwards by Linux btrtl.c:
#   0xff (end), 0x0e (project_id=14 = RTL8761B), 0x01 (len=1), 0x00 (opcode=project_id),
#   0x51 0x04 0xfd 0x77 (extension signature).
EXTENSION_FOOTER = bytes.fromhex("ff0e01005104fd77")
DEFAULT_VERSION = 0xDFC6D92D
CHIP_ID = 2
MAX_PATCH_BYTES = 40960  # 0x8010A000 .. 0x80114000


def pack_epatch(patch_bytes: bytes, version: int = DEFAULT_VERSION) -> bytes:
    if len(patch_bytes) < 16:
        raise ValueError(f"Patch image too small ({len(patch_bytes)} bytes).")
    if len(patch_bytes) > MAX_PATCH_BYTES:
        raise ValueError(
            f"Patch image is {len(patch_bytes)} bytes, exceeding the {MAX_PATCH_BYTES}-byte SRAM limit."
        )
    if len(patch_bytes) % 4 != 0:
        raise ValueError(f"Patch image length ({len(patch_bytes)}) must be 4-byte aligned.")

    payload = bytearray(patch_bytes)
    # Place the firmware version into the trailing 4 bytes (_patch_version)
    payload[-4:] = struct.pack("<I", version)

    # Realtek epatch header with 1 project entry (chip_id = 2, RTL8761BU B-cut):
    #   [0..8)   "Realtech"
    #   [8..12)  fw_version (uint32 LE)
    #   [12..14) num_patches = 1 (uint16 LE)
    #   [14..16) chip_id[0] = 2 (uint16 LE)
    #   [16..18) length[0] = len(payload) (uint16 LE)
    #   [18..22) offset[0] = 0x20 (uint32 LE)
    #   [22..32) zero padding
    patch_offset = 0x20
    header = bytearray(patch_offset)
    header[0:8] = EPATCH_SIG
    struct.pack_into("<IH", header, 8, version, 1)
    struct.pack_into("<HHI", header, 14, CHIP_ID, len(payload), patch_offset)
    return bytes(header) + bytes(payload) + EXTENSION_FOOTER


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("input", type=Path, help="Compiled raw patch binary (loaded at 0x8010A000)")
    ap.add_argument("output", type=Path, help="Output rtl8761bu_fw.bin path")
    ap.add_argument(
        "--version",
        type=lambda s: int(s, 0),
        default=DEFAULT_VERSION,
        help="32-bit firmware version (default: 0xDFC6D92D)",
    )
    args = ap.parse_args()
    raw = args.input.read_bytes()
    fw = pack_epatch(raw, args.version)
    args.output.write_bytes(fw)
    print(
        f"Packed {args.output}: {len(fw)} bytes total "
        f"(patch payload {len(raw)} / {MAX_PATCH_BYTES} bytes, version {args.version:#x})"
    )


if __name__ == "__main__":
    main()
