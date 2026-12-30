/*
 * MIPS16 entry trampoline at 0x8010A000.
 *
 * The RTL8761BU ROM calls 0x8010A001 via `jalr` (bit 0 = 1 -> MIPS16 mode),
 * leaving an odd MIPS16 return address in $ra. This 12-byte stub loads the
 * even 32-bit MIPS I address of patch_init and tail-jumps to it; when
 * patch_init executes `jr $ra`, the CPU switches back to MIPS16 ROM seamlessly.
 */
.section .text.entry, "ax", @progbits
.globl _start
_start:
    .hword 0xb202       /* 0x8010A000: lw  v0, 8(pc)  -> word at 0x8010A008 */
    .hword 0xea00       /* 0x8010A002: jr  v0         -> enter MIPS I patch_init */
    .hword 0x6500       /* 0x8010A004: nop            -> branch delay slot */
    .hword 0x6500       /* 0x8010A006: nop            -> 4-byte align */
    .word  patch_init   /* 0x8010A008: even address of patch_init() */
