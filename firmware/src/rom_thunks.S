/*
 * Calls from this 32-bit code to 16-bit ROM functions (odd addresses). Only plain
 * MIPS I instructions, which every Lexra/RLX core has.
 */
.set noreorder
.set noat
.section .text.rom_thunks, "ax", @progbits

.macro ROM_CALL address
.globl rom_\address
rom_\address:
    lui   $t9, 0x\address >> 16
    ori   $t9, $t9, 0x\address & 0xFFFF
    jr    $t9
    nop
.endm

/* Half the size and five instructions slower, for calls that aren't made for every packet. */
.macro ROM_CALL_SHORT address
.globl rom_\address
rom_\address:
.if 0x\address < 0x80040000
    j     rom_short_low
.else
    j     rom_short_high
.endif
    ori   $t9, $zero, (0x\address & 0x3FFFF) >> 2
.endm

rom_short_low:
    b     1f
    lui   $at, 0x8000
rom_short_high:
    lui   $at, 0x8004
1:  sll   $t9, $t9, 2
    addu  $t9, $t9, $at
    addiu $t9, $t9, 1
    jr    $t9
    nop

ROM_CALL_SHORT 80009681
ROM_CALL_SHORT 800098d9
ROM_CALL_SHORT 80009a31
ROM_CALL_SHORT 80009a6d
ROM_CALL_SHORT 80009ac9
ROM_CALL_SHORT 80009b1d
ROM_CALL_SHORT 80009b8d
ROM_CALL_SHORT 8000b821
ROM_CALL_SHORT 8000e85d
ROM_CALL_SHORT 8000e98d
ROM_CALL_SHORT 8001136d
ROM_CALL_SHORT 8001139d
ROM_CALL_SHORT 80011511
ROM_CALL_SHORT 80011585
ROM_CALL_SHORT 800115c9
ROM_CALL_SHORT 80011609
ROM_CALL_SHORT 80011b6d
ROM_CALL_SHORT 8001d071
ROM_CALL_SHORT 8001d4a1
ROM_CALL_SHORT 8001da0d
ROM_CALL_SHORT 8001e5d9
ROM_CALL_SHORT 800335f1
ROM_CALL_SHORT 80036df9
ROM_CALL_SHORT 8003894d
ROM_CALL_SHORT 80038f6d
ROM_CALL_SHORT 8003bbf1
ROM_CALL_SHORT 8003bd95
ROM_CALL_SHORT 8003ce51
ROM_CALL_SHORT 80042189
ROM_CALL_SHORT 80042db9
ROM_CALL_SHORT 80044565
ROM_CALL_SHORT 80044589
ROM_CALL_SHORT 8004e2d1
ROM_CALL_SHORT 8004f999
ROM_CALL 800511b9
ROM_CALL_SHORT 80055ddd
ROM_CALL_SHORT 80055e51
ROM_CALL_SHORT 80056609
ROM_CALL_SHORT 80056661
ROM_CALL_SHORT 800572d9
ROM_CALL_SHORT 8005ca01
ROM_CALL_SHORT 8005d26d
ROM_CALL_SHORT 8005e23d
ROM_CALL_SHORT 800642e9
ROM_CALL_SHORT 800645a1
ROM_CALL_SHORT 80077b05
ROM_CALL_SHORT 80078a45

#if RTL_DEBUG_LOG
ROM_CALL 80074fa9
#endif
