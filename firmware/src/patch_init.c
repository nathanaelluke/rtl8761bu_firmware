#include "rtl8761bu.h"

/* 6 bytes each: a ROM pointer at 0x8012xxxx and what to put there. */
typedef struct __attribute__((packed, aligned(2)))
{
    uint16_t slot;
    void (*handler)(void);
} patch_hook_t;

static void install_hooks(const patch_hook_t* hooks, uint32_t count)
{
    volatile uint8_t* ram = base_ptr(0x80120000u);
    /* The CPU has no unaligned loads, so read each pointer in two halves.
     * volatile keeps the compiler from joining them back together. */
    const volatile uint16_t* entry = (const volatile uint16_t*)hooks;

    for (; count != 0u; count--, entry += 3)
    {
        U32(ram, entry[0]) = entry[1] | (uint32_t)entry[2] << 16;
    }
}

/* Stage 1 hooks installed before core_fn_23 */
static const patch_hook_t hooks_stage1[] = {
    { 0x1318, (void (*)(void))core_fn_27 },
    { 0x0844, (void (*)(void))core_fn_28 },
    { 0x0784, (void (*)(void))core_fn_39 },
    { 0x86c0, (void (*)(void))core_fn_43 },
};

/* Stage 2 hooks installed before radio_fn_30 */
static const patch_hook_t hooks_stage2[] = {
    { 0x1100, radio_fn_42 },
    { 0x10f4, radio_fn_40 },
    { 0x05f8, radio_fn_53 },
    { 0x05b0, radio_fn_41 },
    { 0x05a0, radio_fn_34 },
    { 0x05ac, radio_fn_51 },
    { 0x063c, radio_fn_49 },
    { 0x0644, radio_fn_35 },
    { 0x0628, radio_fn_48 },
    { 0x0634, radio_fn_33 },
    { 0x0624, radio_fn_36 },
    { 0x0608, radio_fn_43 },
    { 0x0648, radio_fn_39 },
    { 0x05d0, radio_fn_52 },
    { 0x05d8, radio_fn_47 },
    { 0x05e0, radio_fn_38 },
    { 0x05c4, radio_fn_32 },
    { 0x05fc, radio_fn_50 },
    { 0x0600, radio_fn_44 },
    { 0x06cc, (void (*)(void))hci_fn_07 },
    { 0x06d0, (void (*)(void))hci_fn_08 },
    { 0x088c, (void (*)(void))core_fn_32 },
    { 0x1368, (void (*)(void))core_fn_26 },
    { 0x136c, (void (*)(void))hci_fn_06 },
    { 0x1360, (void (*)(void))hci_fn_24 },
    { 0x1344, (void (*)(void))hci_fn_14 },
    { 0x5550, (void (*)(void))hci_fn_13 },
    { 0x084c, (void (*)(void))core_fn_37 },
    { 0x0c9c, (void (*)(void))radio_fn_02 },
    { 0x0de8, (void (*)(void))hci_fn_34 },
    { 0x0f10, (void (*)(void))hci_fn_30 },
    { 0x0dbc, (void (*)(void))hci_fn_28 },
};

/* Stage 3 hooks installed before radio_fn_10 */
static const patch_hook_t hooks_stage3[] = {
    { 0x0f3c, (void (*)(void))core_fn_05 },
    { 0x0cf8, (void (*)(void))hci_fn_03 },
    { 0x1414, (void (*)(void))core_fn_03 },
    { 0x13dc, (void (*)(void))core_fn_02 },
    { 0x1348, (void (*)(void))core_fn_41 },
    /* also hold_activity_scores(), let_page_scan_in() */
    { 0x0590, (void (*)(void))hci_fn_12 },
    { 0x067c, (void (*)(void))hci_fn_11 },
    { 0x0f4c, (void (*)(void))hci_fn_23 },
    { 0x13e8, (void (*)(void))radio_fn_28 },
    { 0x13c8, (void (*)(void))radio_fn_27 },
    { 0x1458, (void (*)(void))radio_fn_29 },
    { 0x1410, (void (*)(void))core_fn_17 },
    { 0x06fc, (void (*)(void))radio_fn_25 },
    { 0x0a0c, (void (*)(void))radio_fn_24 },
    { 0x0cd4, (void (*)(void))core_fn_04 },
    { 0x0cf4, (void (*)(void))hci_fn_04 },
    { 0x0824, (void (*)(void))hci_fn_05 },
    { 0x0488, radio_fn_04 },
    /* addresses the radio code reads and writes through */
    { 0xb954, (void (*)(void))0x80125978u },
    { 0xb958, (void (*)(void))0x801255dcu },
    { 0xb950, (void (*)(void))0x801258f8u },
    { 0xb95c, (void (*)(void))0x80125630u },
    { 0xb960, (void (*)(void))0x80125988u },
    { 0xb968, (void (*)(void))0x8012383cu },
    { 0xb96c, (void (*)(void))0x8012563au },
    { 0xb964, (void (*)(void))0x80125902u },
    { 0xb970, (void (*)(void))0x80125644u },
    { 0xb974, (void (*)(void))0x8012564eu },
};

/* Stage 4 hooks installed before chip/efuse config */
static const patch_hook_t hooks_stage4[] = {
    { 0x06dc, (void (*)(void))hci_fn_01 },
    { 0x0990, (void (*)(void))core_fn_33 },
    { 0x1370, (void (*)(void))core_fn_06 },
    { 0x0bfc, (void (*)(void))hci_fn_16 },
};

/* Stage 5 hooks installed at end of patch_init */
static const patch_hook_t hooks_stage5[] = {
    { 0x1020, (void (*)(void))radio_fn_59 },
    { 0x1220, (void (*)(void))core_fn_42 },
    { 0x167c, (void (*)(void))radio_fn_03 },
    { 0x08ec, (void (*)(void))le_before_transmit },
    { 0x5120, (void (*)(void))le_before_close },
    { 0x11f0, (void (*)(void))set_page_scan },
    { 0x10e0, (void (*)(void))page_scan_done },
};

/* Parse optional Realtek config TLV block appended immediately after
 * _patch_end. */
void patch_parse_config(void)
{
    const uint8_t* cfg = _patch_end;
    const uint8_t* sram_limit = (const uint8_t*)0x80114000u;
    uint32_t magic = *(const uint32_t*)cfg;
    if (magic != 0x8723ab55u)
    {
        return;
    }
    uint32_t rem = (uint32_t)cfg[4] | ((uint32_t)cfg[5] << 8);
    const uint8_t* p = cfg + 6;
    while (rem != 0u && (p + 2) < sram_limit)
    {
        uint32_t entry_len = (uint32_t)p[2] + 3u;
        if (rem < entry_len || (p + entry_len) >= sram_limit)
        {
            return;
        }
        uint32_t offset = (uint32_t)p[0] | ((uint32_t)p[1] << 8);
        if (offset < 0x411u)
        {
            rom_8000e85d(
                (uint32_t*)(0x80120070u + offset),
                (uint32_t*)(p + 3),
                (uint32_t)p[2]);
        }
        rem = (rem - entry_len) & 0xffffu;
        p += entry_len;
    }
}

void patch_init(void)
{
    uint32_t ver = _patch_version;
    ram_120062 = (uint16_t)(ver >> 16);
    ram_120060 = (uint16_t)ver;

    core_fn_10();
    ram_120148_u32 &= 0xfffffffeu;
    install_hooks(hooks_stage1, sizeof(hooks_stage1) / sizeof(hooks_stage1[0]));
    core_fn_23();
    install_hooks(hooks_stage2, sizeof(hooks_stage2) / sizeof(hooks_stage2[0]));
    ram_120150 &= ~0x4000u;
    radio_fn_30();
    ram_120198 = 0u;
    install_hooks(hooks_stage3, sizeof(hooks_stage3) / sizeof(hooks_stage3[0]));
    radio_fn_10();
    install_hooks(hooks_stage4, sizeof(hooks_stage4) / sizeof(hooks_stage4[0]));

    (*hook_1205b4)(0x80120264u, 2);
    uint32_t v0 = radio_fn_01();
    ram_12b814 = (uint8_t)v0;
    uint32_t strap = reg_b000a0a6 & 0x1fu;
    ram_12b815 = (int8_t)strap;
    ram_12b816 = 0;
    if (strap == v0)
    {
        int8_t flg = 0;
        if (v0 < 0x10u)
        {
            flg = (int8_t)g_init_flags[v0];
        }
        ram_12b816 = (flg == 1);
    }
    ram_121334 = (uint32_t)(uintptr_t)&hci_fn_02;
    ram_1206c8 = (uint32_t)(uintptr_t)&core_fn_40;
    patch_parse_config();
    rom_8000fd39();
    if (ram_12b815 != 8 && ram_12b815 != 6 && ram_12b815 != 5)
    {
        if (core_fn_18() == 1)
        {
            core_fn_25();
        }
    }
    ram_120cdc = (uint32_t)(uintptr_t)&hci_fn_21;
    hci_fn_10();
    ram_120538 = 4u;
    install_hooks(hooks_stage5, sizeof(hooks_stage5) / sizeof(hooks_stage5[0]));
}
