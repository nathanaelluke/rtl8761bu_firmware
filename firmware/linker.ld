OUTPUT_FORMAT("elf32-tradlittlemips")
OUTPUT_ARCH(mips)
ENTRY(_start)

INCLUDE "rom_symbols.ld"

MEMORY
{
    PATCH_RAM (rwx) : ORIGIN = 0x8010A000, LENGTH = 40960
}

SECTIONS
{
    . = 0x8010A000;

    .text.entry : {
        KEEP(*(.text.entry))
    } > PATCH_RAM

    .text : {
        *(.text .text.*)
        *(.text.rom_thunks)
    } > PATCH_RAM

    .rodata : ALIGN(4) {
        *(.rodata .rodata.*)
    } > PATCH_RAM

    .data : ALIGN(4) {
        *(.data .data.*)
        *(.sdata .sdata.*)
    } > PATCH_RAM

    .bss (NOLOAD) : ALIGN(4) {
        *(.bss .bss.*)
        *(.sbss .sbss.*)
        *(COMMON)
    } > PATCH_RAM

    . = ALIGN(4);
    .patch_version : {
        _patch_version = .;
        LONG(0xDFC6D92D);
    } > PATCH_RAM

    _patch_end = .;
    ASSERT((_patch_end - 0x8010A000) <= 40960, "Patch image exceeds 40 KiB RTL8761BU SRAM budget!")

    /DISCARD/ : {
        *(.reginfo)
        *(.MIPS.abiflags)
        *(.MIPS.options)
        *(.comment)
        *(.note.*)
        *(.eh_frame*)
        *(.pdr)
    }
}
