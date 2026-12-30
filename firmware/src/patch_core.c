#include "rtl8761bu.h"

void core_fn_01(void)
{
    uint8_t v0;
    uint8_t v1;
    uint16_t tmp0;
    uint16_t v2;

    if (ram_125b5a_s8 != 0)
    {
        v2 = reg_b600011c;
        v1 = (uint8_t)(v2 >> 8);
        if (ram_12b794_s8 == 0)
        {
            v0 = (uint8_t)v2 | 0x40;
            v1 = v1 | 2;
        }
        else
        {
            v0 = (uint8_t)v2 & 0xbf;
            v1 = v1 & 0xfd;
        }
        tmp0 = PACK_U16(v1, v0);
        (*hook_12048c)(0x11c, tmp0);
    }
}

uint32_t core_fn_02(void)
{
    ram_12b803_u8 = 0;
    return 0;
}

uint32_t core_fn_03(uint8_t* arg0, uint32_t arg1, uint8_t* arg2)
{
    if ((((*(char*)((uint32_t)*arg0 * entry_size(0x2b8) + 0x8012dd02u) ==
              0x0f) &&
             (*(char*)((uint32_t)*arg0 * entry_size(0x2b8) + 0x8012dd11u) ==
                 0)) &&
            (ram_125b5d == 0)) &&
        (((1 < ram_125b5a_u8 && (ram_12b794_s8 != 0)) && (ram_12b803_s8 == 0))))
    {
        *arg2 = 0;
        return 1;
    }
    return 0;
}

uint32_t core_fn_04(uint32_t* arg0)
{
    if ((((ram_120ccd == 0) || ((ram_122fc4 & 0x80) == 0)) &&
            ((ram_12194e & 8) != 0)) &&
        ((*arg0 >> 0x10 & 2) != 0))
    {
        ram_120ccd = 0x01;
    }
    return 0;
}

uint32_t core_fn_05(void)
{
    (void)reg_b60010c2; /* the read itself matters to the hardware */
    reg_b6001080 = 0x80;
    return 0;
}

void core_fn_06(short* arg0, uint32_t arg1)
{
    if (*(short*)((arg1 & 0xff) * entry_size(0x1ac) + 0x80123a46u) != 0)
    {
        *arg0 = *arg0 + (uint16_t)ram_12081b;
    }
}

uint64_t core_fn_07(short arg0, char arg1)
{
    reg_b000a030 = reg_b000a030 & 0x80000000 | 0x40;
    if (arg1 == 0)
    {
        (*hook_12048c)(0x1fe, arg0);
    }
    else
    {
        (*hook_12048c)(0x1fe, 0x24);
        reg_b60010ce = arg0 << 8 | reg_b60010ce & 0xff;
    }
    return PACK_U64(reg_b000a028, reg_b000a028);
}

uint32_t core_fn_08(void)
{
    return 0;
}

void core_fn_09(void)
{
    int v0;
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    v3 = 0;
    do
    {
        v0 = v3 * entry_size(0x2b8);
        if (*(char*)(v0 + 0x8012dd1fu) == 0x01)
        {
            v1 = rom_80042db9(
                (uint32_t)*(uint8_t*)(v0 + 0x8012dd27u),
                (uint32_t)*(uint8_t*)(v0 + 0x8012dd1cu));
            v2 = rom_80009104();
            *(uint8_t*)(v1 + 0x80120fa8) = 0;
            *(uint8_t*)(v1 + 0x80120fb4) = 0;
            rom_80009120(v2);
        }
        v3 = v3 + 1 & 0xff;
    } while (v3 < 10);
}

void core_fn_10(void)
{
    rom_8000e98d((uint32_t*)0x80109c00, 0, 0x400);
}

void core_fn_11(int arg0, uint32_t* arg1, uint32_t* arg2)
{
    uint8_t v0;
    uint8_t v1;
    uint32_t v2;
    uint32_t* p0;
    uint32_t* tmp0;

    v2 = *(uint8_t*)(arg0 + 2) & 0x3f;
    if ((*(uint8_t*)(arg0 + 2) & 0x3f) == 0)
    {
        *arg1 = v2;
        arg1[1] = v2;
        arg1[2] = v2;
        arg1[3] = v2;
        arg1[4] = v2;
        arg1[5] = v2;
        arg1[6] = v2;
    }
    else
    {
        tmp0 = (uint32_t*)(arg0 + 4);
        v0 = *(uint8_t*)(arg0 + 3);
        v2 = 0;
        do
        {
            if (((int)(uint32_t)v0 >> (v2 & 0x1f) & 1U) == 0)
            {
                arg1[v2] = 0;
            }
            else
            {
                switch (v2)
                {
                    case 0:
                        p0 = arg2;
                        break;
                    case 1:
                        p0 = (uint32_t*)((int)arg2 + 6);
                        break;
                    case 2:
                        p0 = arg2 + 3;
                        break;
                    case 3:
                        p0 = (uint32_t*)((int)arg2 + 0xe);
                        break;
                    case 4:
                        p0 = arg2 + 4;
                        break;
                    case 5:
                        p0 = (uint32_t*)((int)arg2 + 0x13);
                        break;
                    case 6:
                        p0 = (uint32_t*)((int)arg2 + 0x25);
                        break;
                    default:
                        goto L0;
                }
                if (p0 != (uint32_t*)0x0)
                {
                    v1 = rom_data_8007abd8[v2];
                    rom_8000e85d(p0, tmp0, (uint32_t)v1);
                    arg1[v2] = (uint32_t)p0;
                    tmp0 = (uint32_t*)((int)tmp0 + (uint32_t)v1);
                }
            }
        L0:
            v2 = v2 + 1 & 0xff;
        } while (v2 < 7);
    }
}

void core_fn_12(void)
{
    int v0;
    uint16_t v1;
    int v2;
    char* p0;
    uint8_t buf0[2];
    uint16_t tmp0;
    uint8_t bdaddr[6];
    uint8_t hci_evt[11];
    int tmp1;
    uint32_t tmp2;
    uint32_t tmp3;
    uint32_t tmp4;
    uint32_t tmp5;
    uint32_t tmp6;

    if (ram_12b943_s8 != 0x01)
    {
        p0 = &ram_12b83c_u8;
        goto L0;
    }
    tmp1 = rom_80060dd9(buf0, &tmp0);
    if (tmp1 == 0)
    {
        v0 = (uint32_t)tmp0 * entry_size(0x2b8);
        rom_8000e85d((uint32_t*)bdaddr, (uint32_t*)0x8012b843, 6);
        rom_80074fa9(
            4,
            0xfa,
            0x4fde,
            0xcea,
            9,
            &g_patch_flags,
            bdaddr[0],
            bdaddr[1],
            bdaddr[2],
            bdaddr[3],
            bdaddr[4],
            bdaddr[5],
            buf0[0],
            tmp0,
            *(uint8_t*)(v0 + 0x8012dd1cu));
        tmp2 = (uint32_t)ram_12b84c;
        tmp4 = (uint32_t)read_u16_unaligned(0x8012b849u);
        tmp3 = (uint32_t)ram_12b84b;
        tmp6 = (uint32_t)ram_12b84f;
        tmp5 = (uint32_t)PACK_U16(ram_12b84e, ram_12b84d);
        rom_8000e85d((uint32_t*)(v0 + 0x8012dd21u), (uint32_t*)bdaddr, 6);
        *(short*)(v0 + 0x8012dea4u) = (short)tmp4;
        *(uint8_t*)(v0 + 0x8012dd2eu) = (uint8_t)tmp3;
        *(uint8_t*)(v0 + 0x8012dd30u) = (uint8_t)tmp2;
        *(uint8_t*)(v0 + 0x8012dd31u) = (uint8_t)tmp6;
        *(uint8_t*)(v0 + 0x8012dd27u) = buf0[0];
        *(uint8_t*)(v0 + 0x8012dea6u) = 1;
        rom_80036421(tmp0);
        *(uint8_t*)(v0 + 0x8012dd50u) = (uint8_t)tmp1;
        if (tmp5 >> 0xf == 0)
        {
            v1 = (uint16_t)tmp1;
        }
        else
        {
            v1 = (uint16_t)tmp5 & 0x7fff;
        }
        *(uint16_t*)(v0 + 0x8012dcc8u) = v1;
        v2 = rom_80036df9((uint16_t*)0x8012b840);
        if (v2 != 0)
        {
            rom_80060d0d(
                (uint32_t)buf0[0],
                (uint32_t)*(uint8_t*)(v0 + 0x8012dd1cu));
            rom_80060cfd(bdaddr);
            goto L1;
        }
        rom_80071b85((uint32_t)tmp0, 1);
        ram_1259f0_u32 = 1;
        ram_120dd4_u8 = 1;
        ram_12b83c_u8 = 2;
    }
    else
    {
    L1:
        hci_evt[0] = 2;
        hci_evt[1] = 0;
        hci_evt[2] = 0;
        rom_8000e85d((uint32_t*)(hci_evt + 3), (uint32_t*)0x8012b843, 6);
        hci_evt[9] = 1;
        hci_evt[10] = 0;
        rom_8001d071(0x03, (uint32_t*)hci_evt, 0xb);
        ram_12b83c_u8 = 0;
    }
    rom_8000e98d((uint32_t*)0x8012b840, 0, 0x102);
    p0 = &ram_12b943_s8;
L0:
    *p0 = 0;
}

void core_fn_13(void)
{
    int v0;
    uint8_t* p0;

    if (ram_12b942_s8 == 0x01)
    {
        v0 = rom_80036df9((uint16_t*)0x8012b840);
        ram_126372 = ram_12b847;
        if (v0 != 0)
        {
            rom_8001da0d(0xc);
        }
        else
        {
            ram_1259f0_u32 = 3;
            ram_120dd4_u8 = 1;
        }
        ram_12b83c_u8 = v0 == 0;
        rom_8000e98d((uint32_t*)0x8012b840, 0, 0x102);
        p0 = (uint8_t*)0x8012b942;
    }
    else
    {
        p0 = (uint8_t*)0x8012b83c;
    }
    *p0 = 0;
}

void core_fn_14(void)
{
    ram_12b834 = ram_125a04;
    ram_12b836 = ram_125a06;
    ram_12b838 = ram_125a08;
    ram_12b83a = ram_125a0a;
    ram_125a04 = 0x200;
    ram_125a06 = 0x12;
    ram_125a08 = 0x400;
    ram_125a0a = 0x100;
    ram_125b68 = 1;
    rom_8003ce51(ram_125b56);
}

void core_fn_15(uint32_t arg0, char arg1)
{
    ram_125a04 = ram_12b834;
    ram_125a06 = ram_12b836;
    ram_125a08 = ram_12b838;
    ram_125a0a = ram_12b83a;
    ram_125b68 = 0;
    if (ram_1259f0_s32 == 0)
    {
        rom_8003ce51(ram_125b56);
    }
    if (arg1 == 0)
    {
        rom_8001da0d(0);
    }
}

void core_fn_16(int arg0, char arg1, uint32_t arg2)
{
    uint8_t* p0;

    if ((arg1 == 9) && ((ram_1239fc & 0x40) != 0))
    {
        rom_8005e0b1(arg0, 9, arg2 & 0xff);
    }
    else
    {
        p0 = (uint8_t*)rom_8005e7fd(0x14);
        rom_8005d26d(p0, arg2 & 0xff);
    }
}

uint32_t core_fn_17(uint8_t* arg0)
{
    uint32_t* p0;
    bool v0;
    int v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t v4;
    uint32_t v5;
    uint32_t v6;

    p0 = ptr_12b95c;
    v5 = (uint32_t)*arg0;
    if ((ram_125dd5 & 8) == 0)
    {
        return 1;
    }
    v1 = v5 * entry_size(0x2b8);
    if (*(char*)(v1 + 0x8012dd20u) == 0)
    {
        rom_80063225(ptr_12b95c, v5);
        return 1;
    }
    if ((ram_1259e8 == 0) || (ram_125dc4 != v5))
    {
        if (*(int*)(v1 + 0x8012dca0u) == -1)
        {
            if (*(char*)(v1 + 0x8012de69u) != 0x01)
            {
            L0:
                *(uint16_t*)((v5 + 0x14) * 2 + 0x8012b952u) = 0;
                rom_80074fa9(5, 0xfa, 0x4b61, 0x1b94, 2, &g_patch_flags, v5, 0);
                rom_8000e85d((uint32_t*)(v1 + 0x8012de74u), p0, 10);
                radio_fn_23(0x01, v5, 0);
                return 1;
            }
            if (*(char*)(v1 + 0x8012de65u) == 0x01)
            {
                v6 = 1;
                v2 = 2;
                v3 = 0x4b40;
                v4 = 0x17a2;
            }
            else
            {
                v0 = radio_fn_21(v1 + 0x8012de6au, (int)ptr_12b95c, 10);
                if (((uint32_t)(uint8_t)(v0)) != 0)
                {
                    goto L0;
                }
                v1 = (v5 + 0x14) * 2;
                *(short*)(v1 + 0x8012b952u) = *(short*)(v1 + 0x8012b952u) + 1;
                v6 = 2;
                v2 = 5;
                v3 = 0x4b6f;
                v4 = 0x1b92;
            }
        }
        else
        {
            v6 = 0;
            v5 = 0;
            v2 = 6;
            v3 = 0x4b38;
            v4 = 0x673;
        }
    }
    else
    {
        v6 = 1;
        v2 = 6;
        v3 = 0x4b30;
        v4 = 0x672;
    }
    rom_80074fa9(v2, 0xfa, v3, v4, v6, &g_patch_flags, v5);
    return 1;
}

uint32_t core_fn_18(void)
{
    uint32_t v0;
    uint32_t v1;
    uint32_t v2;

    v0 = rom_80011511(0x120, 2);
    v1 = rom_80011511(0x124, 2);
    v2 = 1;
    if (((v0 & 0x1fe000) == 0xfe000) && (v2 = 0, (v1 >> 8 & 0xff) != 0x7f))
    {
        v2 = 1;
    }
    return v2;
}

uint32_t core_fn_19(void)
{
    uint32_t v0;

    v0 = rom_80011511(0x104, 2);
    return (v0 & 0x80000000) >> 0x1c | (v0 & 0xe00) >> 9;
}

void core_fn_20(void)
{
    uint32_t v0;

    v0 = rom_80011511(0x34, 2);
    rom_80011609(0x34, v0 & 0x7fffffff, 2);
}

uint32_t core_fn_21(uint32_t arg0, uint8_t* arg1)
{
    uint32_t v0;
    int v1;
    uint16_t v2;
    uint32_t v3;

    v0 = rom_80011511(0x30, 2);
    rom_80011609(0x30, (arg0 & 0x3ff) << 8 | v0 & 0x7ffc00ff, 2);
    v2 = 0;
    v0 = rom_80009104();
    do
    {
        v1 = rom_80011511(0x30, 2);
        if (v1 < 0)
        {
            *arg1 = (char)v1;
            v3 = 0;
            goto L0;
        }
        if (v2 == 100)
        {
            rom_80074fa9(5, 0xfa, 0x393d, 15000, 0, &g_patch_flags, 0);
        }
        v2 = v2 + 1;
    } while (v2 < 100);
    v3 = 3;
L0:
    rom_80009120(v0);
    return v3;
}

int core_fn_22(uint32_t arg0, uint32_t arg1, int arg2, uint32_t arg3)
{
    uint32_t v0;
    int v1;
    uint32_t v2;

    v0 = rom_80011511(0x34, 2);
    rom_80011609(0x34, (arg0 & 3) << 8 | v0 & 0xfffffcff, 2);
    v0 = 0;
    do
    {
        v2 = arg1 & 0xffff;
        if ((arg3 & 0xff) <= v0)
        {
            v1 = 0;
        L0:
            v0 = rom_80011511(0x34, 2);
            rom_80011609(0x34, v0 & 0xfffffcff, 2);
            return v1;
        }
        if (((arg0 & 0xff) != 2) || (0xf < (v2 - 0x20 & 0xffff)))
        {
            v1 = 0xc;
            goto L0;
        }
        v1 = core_fn_21(v2, (uint8_t*)(arg2 + v0));
        if (v1 == 3)
        {
            goto L0;
        }
        arg1 = v2 + 1;
        v0 = v0 + 1 & 0xff;
    } while (true);
}

void core_fn_23(void)
{
    uint32_t v0;

    v0 = rom_80011511(0x108, 2);
    rom_80011609(0x108, v0 & 0xffffffbf, 2);
}

void core_fn_24(void)
{
    uint32_t v0;
    uint32_t v1;
    uint16_t v2;

    v0 = rom_80011511(0x34, 2);
    rom_80011609(0x34, v0 & 0xfffffcff, 2);
    v0 = rom_80011511(0x30, 2);
    v2 = 0;
    rom_80011609(0x30, v0 & 0x7ffc00ff | 0x7100, 2);
    v0 = rom_80009104();
    do
    {
        v1 = rom_80011511(0x30, 2);
        if ((int)v1 < 0)
        {
            break;
        }
        if (v2 == 100)
        {
            rom_80074fa9(5, 0xfa, 0x2dac, 15000, 0, &g_patch_flags, 0);
        }
        v2 = v2 + 1;
    } while (v2 < 100);
    rom_80009120(v0);
    if ((v1 & 0xff) != 0xff)
    {
        v0 = rom_80011511(0x100, 2);
        rom_80011609(0x100, (v1 & 0xf) << 6 | v0 & 0xfffffc3f, 2);
    }
}

void core_fn_25(void)
{
    uint32_t v0;

    v0 = rom_80011511(0x114, 2);
    rom_80011609(0x114, v0 | 3, 2);
    v0 = rom_80011511(0x154, 2);
    rom_80011609(0x154, v0 & 0xbfffffff | 0x80000000, 2);
}

uint32_t core_fn_26(uint16_t* arg0)
{
    uint16_t v0;
    uint8_t v1;
    uint32_t v2;
    uint16_t* p0;

    v1 = *(uint8_t*)((int)arg0 + 1) >> 2;
    if ((*arg0 & 0x380) == 0x200)
    {
        p0 = (uint16_t*)((uint32_t)v1 * 2 + 0xb6001214u);
        v0 = *p0;
        v2 = rom_80056609((uint16_t)v1 * 0x14 & 0xff);
        if (((v2 & 0xf) == 3) && ((v0 >> 8 & 0xffc0) != 0))
        {
            *p0 = v0 & 0x3fff;
        }
    }
    return 0;
}

bool core_fn_27(uint8_t* arg0, char arg1)
{
    uint16_t v0;
    uint32_t v1;

    if (arg1 == 0)
    {
        v1 = rom_80056661(((short)*arg0 + 0xf8) * 0x1e + 1U & 0xff);
    }
    else
    {
        v0 = (short)*arg0 * 0x14;
        v1 = rom_80056609(v0 + 1 & 0xff);
        rom_80056609(v0 & 0xff);
    }
    return v1 >> 0x10 == 0;
}

void core_fn_28(
    uint8_t* arg0,
    uint32_t arg1,
    uint32_t arg2,
    uint32_t arg3,
    uint8_t arg4,
    uint8_t arg5)
{
    if (read_u16_unaligned((uintptr_t)(arg0 + 0x1c)) < 0x65)
    {
        arg0[0x1c] = 100;
        arg0[0x1d] = 0;
    }
    rom_8004cb49(arg0, arg1 & 0xffff, arg2, arg3, arg4, arg5);
}

void core_fn_29(uint8_t arg0)
{
    uint32_t v0;
    char v1;
    int v2;
    int v3;
    uint32_t v4;
    uint32_t v5;
    uint32_t tmp0;
    uint32_t tmp1 = 0;
    uint32_t tmp2 = 0;
    uint32_t tmp3 = 0;
    uint32_t tmp4;

    v0 = (uint32_t)arg0;
    if (((ram_1250d0_u16 & 1) == 0) || (ram_1250d8 == 0))
    {
        v1 = 0;
        tmp4 = 0;
    }
    else
    {
        v2 = rom_8004f999(ram_1250d8);
        tmp4 = (uint32_t)*(uint8_t*)(v2 + 0x10);
        v1 = 0x01;
    }
    rom_8005c961(arg0, 5);
    v2 = ram_1250d8;
    ram_123a00 = ram_123a00 + 0x01;
    ram_1239fc = ram_1239fc | 1;
    if ((ram_1250d0_u16 & 1) != 0)
    {
        if (ram_1250d8 != 0)
        {
            v3 = rom_8004f999(ram_1250d8);
            v5 = (uint32_t)(*(uint8_t*)(v2 + 8) >> 5);
            v4 = *(uint8_t*)(v2 + 10) & 1;
            ram_1250d0_u16 = ram_1250d0_u16 & 0xf807 | 4 |
                (uint16_t)*(uint8_t*)(v3 + 0x10) << 3;
            goto L0;
        }
        rom_80074fa9(2, 0xfa, 0x4935, 0xd38, 0, &g_patch_flags, 0);
    }
    v4 = 0xf;
    v5 = 0;
L0:
    rom_8005b9d9(0, v0, 0, v5, v4);
    if ((*(uint8_t*)(v0 * entry_size(0x1ac) + 0x80123a23u) & 2) != 0)
    {
        if ((ram_123831 & 2) == 0)
        {
            (*(uint16_t*)&(tmp0)) = 0;
        }
        else
        {
            (*(uint16_t*)&(tmp0)) = 6;
        }
        tmp0 = PACK_U32_22(
            (short)(tmp4 << 3),
            (uint16_t)tmp0 | (uint16_t)((v0 & 0xf) << 5));
        tmp0 =
            PACK_U32_13((uint8_t)((tmp4 << 3) >> 8) | v1 << 3, (uint32_t)tmp0);
        tmp2 = PACK_U32_22((((uint16_t*)&(tmp2))[1]), 0x26f);
        rom_800098d9(ram_1255bc, tmp0, tmp1, tmp2, tmp3);
        rom_8004ca7d(v0, 0);
    }
}

void core_fn_30(uint8_t arg0, char arg1)
{
    rom_fn_t p0;

    p0 = (rom_fn_t)core_fn_29;
    if (arg1 != 0)
    {
        p0 = (rom_fn_t)rom_800066fd;
    }
    (*p0)(arg0, (uint8_t)arg1);
}

void core_fn_31(void)
{
    uint8_t v0;
    uint32_t v1;

    v1 = (uint32_t)reg_b600124a;
    v0 = 0;
    reg_b600124a = v1 & 0x8fff;
    while (true)
    {
        if ((v1 & 8) != 0)
        {
            core_fn_30(v0 + 8, (uint8_t)v1 & 7);
        }
        v0 = v0 + 1;
        if (2 < v0)
        {
            break;
        }
        v1 = v1 >> 4;
    }
}

uint32_t core_fn_32(uint32_t arg0)
{
    int v0;
    short v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t v4;
    uint32_t v5;
    uint32_t v6;
    uint32_t v7;

    v5 = arg0 & 0xff;
    v2 = rom_80009104();
    if (v5 < 8)
    {
        v3 = rom_80056609(((short)v5 * 5 + 1) * 4);
        v3 = v3 >> 0x10;
    }
    else
    {
        v0 = v5 * entry_size(0x1ac);
        v6 = v5 - 8 & 0xff;
        v7 = v6 * 0x1e;
        v1 = (short)v7;
        v4 = rom_80056661(v1 + 0x16);
        v3 = rom_80056661(v1 + 4);
        v3 = v3 >> 0x10;
        v6 = (*hook_1208a0)(v6);
        if (((v0 != 0x7fedc5e0) &&
                (v5 !=
                    *(uint8_t*)((*(uint8_t*)(v0 + 0x80123a23u) >> 3 & 3) +
                        0x80123a06))) &&
            (v5 = rom_80056291(v4 & 0x3ffff, v6), (v5 & 0x20000) == 0))
        {
            v6 = (uint32_t)*(uint16_t*)(v0 + 0x80123a42u);
            v4 = 0;
            if (v6 != 0)
            {
                if (v6 == 0)
                {
                    trap(7);
                }
                else
                {
                    v7 = (v5 >> 1) / v6;
                }
                v4 = v7 & 0xffff;
            }
            v3 = v3 - v4 & 0xffff;
        }
    }
    rom_80009120(v2);
    return v3;
}

void core_fn_33(int arg0, uint32_t arg1, uint32_t arg2)
{
    int v0;
    uint8_t v1;
    uint8_t* p0;
    uint16_t* p1;
    uint32_t v2;

    v2 = arg2 & 0xff;
    v0 = v2 * entry_size(0x1ac);
    p1 = (uint16_t*)(v0 + 0x80123a20u);
    *(uint8_t*)(v0 + 0x80123a5cu) = *(uint8_t*)(arg0 + 1);
    *(uint16_t*)(v0 + 0x80123a5eu) = read_u16_unaligned((uintptr_t)(arg0 + 2));
    *(uint16_t*)(v0 + 0x80123a60u) = read_u16_unaligned((uintptr_t)(arg0 + 4));
    *(uint8_t*)(v0 + 0x80123ab0u) = *(uint8_t*)(v0 + 0x80123ab0u) | 2;
    if ((*(uint16_t*)(v0 + 0x80123a80u) & 2) != 0)
    {
        rom_8001d4a1(0, (uint32_t)*p1, v2 + 10);
        *(uint16_t*)(v0 + 0x80123a80u) =
            *(uint16_t*)(v0 + 0x80123a80u) & 0xfffd;
    }
    if ((*(uint8_t*)(v0 + 0x80123ab0u) & 1) == 0)
    {
        if ((*(int*)(v0 + 0x80123a9cu) == 0) &&
            (*(int*)(v0 + 0x80123a98u) == 0))
        {
            *(uint32_t*)(v0 + 0x80123a9cu) = 0x20;
            (*hook_12082c)(v2, 6);
            *(uint8_t*)(v0 + 0x80123ab0u) = *(uint8_t*)(v0 + 0x80123ab0u) | 1;
            p0 = (uint8_t*)rom_8005e23d();
            rom_8005d26d(p0, v2);
            rom_8005ca01((int)p1, 0xc, 2);
            if ((*(uint8_t*)(v0 + 0x80123aafu) & 0x10) == 0)
            {
                return;
            }
            v1 = *(uint8_t*)(v0 + 0x80123aafu) & 0xef;
        }
        else
        {
            v1 = *(uint8_t*)(v0 + 0x80123aafu) | 0x10;
        }
        *(uint8_t*)(v0 + 0x80123aafu) = v1;
    }
    else
    {
        (*hook_120958)(p1, 0x20, 1);
    }
}

uint32_t core_fn_34(int arg0)
{
    uint8_t v0;
    uint8_t* p0;

    v0 = *(uint8_t*)(arg0 + 2);
    *(uint8_t*)(arg0 + 0x90) = *(uint8_t*)(arg0 + 0x90) | 1;
    p0 = (uint8_t*)rom_8005e23d();
    rom_8005d26d(p0, (uint32_t)v0);
    *(uint32_t*)(arg0 + 0x78) = *(uint32_t*)(arg0 + 0x78) | 0x20;
    *(uint8_t*)(arg0 + 0x8f) = *(uint8_t*)(arg0 + 0x8f) & 0xef;
    (*hook_12082c)(v0, 6);
    if ((*(uint8_t*)(arg0 + 0x90) & 2) != 0)
    {
        rom_8005ca01(arg0, 0xc, 1);
    }
    return 1;
}

uint32_t core_fn_35(uint16_t* arg0)
{
    int v0;
    uint32_t v1;
    uint32_t v2;
    uint16_t buf0[2];
    int tmp0;
    char buf1[7];
    uint32_t tmp1;
    uint32_t tmp2;

    tmp0 = 0;
    tmp1 = (uint32_t)read_u16_unaligned((uintptr_t)arg0 + 3u);
    v0 = rom_80060741(tmp1, buf0);
    if (v0 == 0)
    {
        v0 = (uint32_t)buf0[0] * entry_size(0x2b8);
        v2 = 0xc;
        v1 = *(uint8_t*)(v0 + 0x8012dd02u) - 4 & 0xff;
        if ((v1 < 0xc) && (v2 = (uint32_t)(uint8_t)(tbl_b7b4)[v1], v2 == 0))
        {
            buf1[0] = 0x25;
            buf1[1] = 0;
            buf1[2] = (char)ram_125b31;
            buf1[3] = (char)ram_120114;
            buf1[4] = (char)((uint16_t)ram_120114 >> 8);
            buf1[5] = (char)ram_120060;
            buf1[6] = (char)((uint16_t)ram_120060 >> 8);
            rom_800611e5((uint32_t)buf0[0], buf1, 7, 3, 100, 0);
            tmp2 = *(uint32_t*)(v0 + 0x8012dc80u);
            v1 = rom_800605a9(0x26, 0);
            *(uint32_t*)(v0 + 0x8012dc80u) = v1 | tmp2;
            *(uint16_t*)(v0 + 0x8012dcf4u) = *(uint16_t*)(v0 + 0x8012dcf4u) | 8;
        }
    }
    else
    {
        v2 = 2;
        if ((ram_1200ea_u16 & 2) != 0)
        {
            v2 = rom_80046621(tmp1, &tmp0);
        }
    }
    if ((ram_1200ea_u16 & 2) != 0)
    {
        rom_8001e5d9((uint32_t)*arg0, (char)v2);
        if (tmp0 != 0)
        {
            if ((*(uint8_t*)(tmp0 + 0x90) & 2) == 0)
            {
                *(uint16_t*)(tmp0 + 0x60) = *(uint16_t*)(tmp0 + 0x60) | 2;
                if ((v2 == 0) && ((*(uint8_t*)(tmp0 + 0x90) & 1) == 0))
                {
                    if ((*(int*)(tmp0 + 0x7c) == 0) &&
                        (*(int*)(tmp0 + 0x78) == 0))
                    {
                        core_fn_34(tmp0);
                    }
                    else
                    {
                        *(uint8_t*)(tmp0 + 0x8f) =
                            *(uint8_t*)(tmp0 + 0x8f) | 0x10;
                    }
                }
            }
            else
            {
                rom_8001d4a1((char)v2, tmp1, *(uint8_t*)(tmp0 + 2) + 10);
            }
        }
    }
    return v2;
}

void core_fn_36(int arg0)
{
    uint16_t buf0[6];

    buf0[0] = 0;
    rom_8001acd9(arg0, buf0);
}

uint32_t core_fn_37(uint8_t* arg0, uint32_t arg1, int* arg2, uint32_t arg3)
{
    int* p0;
    int v0;
    rom_fn_t p1;
    uint32_t v1;
    uint32_t v2;
    int* piStackX_8;
    char buf0[4];
    uint32_t tmp0;

    struct
    {
        uint32_t w[3];
        uint16_t* f3;
        int f4;
    } s80;

    uint32_t buf1[11];
    uint32_t tmp1;
    int* tmp2;
    uint32_t tmp3;
    uint16_t* tmp4;
    int tmp5;
    uint32_t tmp6;
    uint32_t tmp7;
    uint32_t tmp8;
    uint32_t* tmp9;

    v1 = (uint32_t)arg0[1];
    tmp9 = (uint32_t*)(v1 + 3 & 0xfffe);
    v2 = arg1 & 0xffff;
    tmp1 = (uint32_t)ram_121270 * 2 + 6 + (int)tmp9;
    if (v2 < tmp1)
    {
        rom_80074fa9(
            2,
            0xfa,
            0x441f,
            0xc8f,
            4,
            &g_patch_flags,
            *arg0 & 0xf,
            v1,
            tmp1,
            v2);
        return v2;
    }
    if (v1 == 0)
    {
        rom_80074fa9(2, 0xfa, 0x4426, 0xc90, 2, &g_patch_flags, *arg0 & 0xf, 0);
        return tmp1;
    }
    if (arg2 == (int*)0x0)
    {
        return tmp1;
    }
    tmp4 = (uint16_t*)(arg0 + (int)tmp9);
    tmp8 = 0xffff;
    core_fn_11((int)arg0, s80.w, buf1);
    tmp0 = 0;
    tmp6 = *tmp4 >> 3 & tmp8;
    tmp3 = arg3 ^ (arg3 ^ tmp6) & 0x1fff;
    if (tmp6 < (arg3 & 0x1fff))
    {
        tmp3 = tmp3 + 0x2000;
    }
    if (((((ram_124e59 & 1) != 0) && ((*arg0 & 0xf) == 7)) &&
            ((arg0[2] & 0x3f) != 0)) &&
        ((arg0[3] & 1) != 0))
    {
        rom_8000e85d((uint32_t*)&ram_124e66, (uint32_t*)(arg0 + 4), 6);
        reg_b60011fa = ram_124e66;
        reg_b60011fc = ram_124e68;
        reg_b60011fe = ram_124e6a;
    }
    tmp7 = rom_80056989(arg0, (uint32_t)tmp9, s80.w);
    p0 = ptr_124ea4;
    buf0[0] = 0;
    if ((*arg0 & 0xf) == 7)
    {
        tmp2 = ptr_124ea4;
        if (ptr_124ea4 == (int*)0x0)
        {
            if ((*tmp4 & 1) == 0)
            {
                tmp2 = (int*)0x0;
                p0 = arg2;
            }
            else
            {
                p0 = rom_8004f25d(tmp3, s80.f3);
                tmp5 = 0;
                piStackX_8 = arg2;
                tmp2 = p0;
                if (p0 == (int*)0x0)
                {
                    goto L0;
                }
            }
        }
        else
        {
            ptr_124ea4 = (int*)0x0;
        }
        if ((*(uint8_t*)(p0 + 2) & 1) == 0)
        {
            if (*(uint8_t*)(p0 + 2) == 6)
            {
                if (*(char*)((int)p0 + 0x1d) == 0)
                {
                    if (((arg0[2] & 0xc0) == 0x80) && (*(char*)p0[8] == 0x01))
                    {
                        *(uint8_t*)((int)p0 + 0x1d) = 1;
                        ptr_124ea4 = p0;
                        rom_800511b9((int)p0);
                    }
                }
                else if (*(char*)((int)p0 + 0x1d) == 0x01)
                {
                    *(uint8_t*)((int)p0 + 0x1d) = 2;
                }
            }
        }
        else
        {
            *(uint8_t*)(p0 + 8) = 0;
        }
        piStackX_8 = p0;
        if ((*(uint8_t*)(p0 + 2) & 0x10) == 0)
        {
            tmp9 = s80.w;
            v0 = rom_80050b2d(arg0, (int)tmp4, tmp7, (int*)tmp9, (int)p0);
            if ((v0 == 0) ||
                (v0 = rom_80050ff9(arg0, (int*)tmp9, (int)p0), v0 == 0))
            {
                goto L1;
            }
        }
        if ((s80.f4 == 0) ||
            ((*(uint8_t*)(s80.f4 + 2) & 0x1f) == 0 &&
                *(char*)(s80.f4 + 1) == 0))
        {
            tmp5 = 0;
        }
        else
        {
            tmp5 = (*hook_120880)(p0, arg0, tmp4, s80.w, tmp3, &tmp0);
            if (tmp5 == 0)
            {
                goto L0;
            }
        }
        buf0[0] = 0x01;
    }
    else
    {
        tmp2 = (int*)0x0;
        piStackX_8 = arg2;
    L1:
        tmp5 = 0;
    }
L0:
    p1 = *(rom_fn_t*)((*arg0 & 0xf) * 4 + 0x80121284u);
    if (p1 != (rom_fn_t)0x0)
    {
        (*p1)(arg0, tmp4, buf0, piStackX_8);
    }
    v1 = (*hook_120494)();
    v1 = v1 >> 1;
    if ((v1 - tmp3 & 0x4000000) != 0)
    {
        rom_80074fa9(
            2,
            0xfa,
            0x44df,
            0xd58,
            4,
            &g_patch_flags,
            tmp3,
            arg3,
            tmp6,
            v1);
    }
    if ((ram_124e8c & 8) != 0)
    {
        rom_80074fa9(
            1,
            0xfa,
            0x44e6,
            0xd50,
            5,
            &g_patch_flags,
            tmp3,
            tmp0,
            v1,
            (uint8_t)*tmp4 >> 1 & 3,
            (uint8_t)*tmp4 & 1);
        rom_8004f375((int)arg0, s80.w, (int)piStackX_8);
    }
    if ((buf0[0] == 0) || (ram_124e88 == 0))
    {
        if (ptr_124ea4 == (int*)0x0)
        {
            rom_8004e809((uint32_t*)piStackX_8[5]);
            piStackX_8[5] = 0;
        }
    }
    else
    {
        rom_80052c1d(arg0, tmp4, s80.w, piStackX_8, tmp5);
    }
    if (tmp2 != (int*)0x0)
    {
        rom_80051125(tmp2);
    }
    return tmp1;
}

uint32_t core_fn_38(int arg0)
{
    uint8_t v0;
    int v1;
    uint32_t v2;

    v1 = rom_8004e2d1(*(uint8_t*)(arg0 + 3));
    v0 = *(uint8_t*)(arg0 + 4);
    if (((v0 & 0x10) == 0) &&
        (((v0 & 3) == 3 ||
            ((v1 != 0 &&
                (((*(short*)(v1 + 0x2c) != 0 && ((v0 & 2) != 0)) ||
                    ((*(short*)(v1 + 0x2e) != 0 && ((v0 & 1) != 0))))))))))
    {
        v2 = 0x12;
    }
    else
    {
        v2 = 0;
    }
    return v2;
}

uint32_t core_fn_39(uint16_t* arg0)
{
    bool v0;
    uint8_t v1;
    int v2;
    uint32_t v3;
    uint8_t buf0[4];
    char buf1[5];
    uint32_t tmp0;
    int tmp1;
    uint32_t tmp2;

    buf0[0] = 0;
    v0 = rom_80044589(2);
    if ((((uint32_t)(uint8_t)(v0)) == 0) || ((ram_123854 & 1) != 0))
    {
        v3 = 0xc;
    }
    else
    {
        tmp1 = core_fn_38((int)arg0);
        v3 = 0x12;
        if (tmp1 == 0)
        {
            v2 = rom_8004e2d1(*(uint8_t*)((int)arg0 + 3));
            if (v2 == 0)
            {
                tmp1 = 0;
                tmp0 = 0;
                tmp2 = 0;
            }
            else
            {
                tmp2 = (uint32_t)*(uint16_t*)(v2 + 0x2c);
                if (tmp2 != 0)
                {
                    *(short*)(v2 + 0x2c) = (short)tmp1;
                }
                tmp0 = (uint32_t)*(uint16_t*)(v2 + 0x2e);
                tmp1 = 1;
                if (tmp0 != 0)
                {
                    *(uint16_t*)(v2 + 0x2e) = 0;
                }
            }
            v1 = rom_80047c51((int)arg0, buf0);
            v3 = ((uint32_t)(uint8_t)(v1));
            if (tmp1 != 0)
            {
                *(short*)(v2 + 0x2c) = (short)tmp2;
                *(uint16_t*)(v2 + 0x2e) = (uint16_t)tmp0;
            }
        }
    }
    tmp1 = v3;
    rom_80050305();
    rom_80044565((uint32_t)*arg0, buf1);
    buf1[3] = (uint8_t)tmp1;
    buf1[4] = buf0[0];
    rom_8001d071(0x0e, (uint32_t*)buf1, 5);
    return tmp1;
}

uint8_t core_fn_40(uint16_t* arg0)
{
    uint8_t v0;
    bool v1;
    int v2;
    uint8_t v3;
    char buf0[5];
    char* tmp0;

    v0 = ram_1233c0;
    v1 = rom_80044589(1);
    v3 = 0;
    if (((uint32_t)(uint8_t)(v1)) == 0)
    {
        v3 = 0xc;
    }
    v2 = (*hook_120650)(v0, 0);
    tmp0 = buf0;
    rom_80044565((uint32_t)*arg0, tmp0);
    buf0[4] = (uint8_t)(v2 >> 1);
    buf0[3] = v3;
    rom_8001d071(0x0e, (uint32_t*)tmp0, 5);
    return v3;
}

bool core_fn_41(uint16_t* arg0, uint16_t* arg1)
{
    bool v0;
    char buf0[4];
    char* tmp0;

    *arg0 = ~ram_123838 & *arg0;
    *arg1 = ~ram_12383a & *arg1;
    if ((*arg0 & 0x80) != 0)
    {
        if (ram_12b812_s8 != 0)
        {
            ram_123870 = ram_123870 & 0xfe;
            tmp0 = buf0;
            ram_12b812_s8 = 0;
            rom_80044565(0x200c, tmp0);
            buf0[3] = 0;
            rom_8001d071(0x0e, (uint32_t*)tmp0, 4);
        }
        rom_80074fa9(6, 0xfa, 0x366b, 0xca1, 0, &g_patch_flags, 0);
    }
    v0 = (*arg1 & 0x80) != 0;
    if (v0)
    {
        core_fn_31();
    }
    return v0;
}

uint32_t core_fn_42(int arg0, uint16_t* arg1, uint8_t* arg2)
{
    uint32_t v0;
    int v1;
    char buf0[4];
    uint32_t tmp0;

    tmp0 = (uint32_t)*(uint8_t*)(arg1 + 2);
    if (((*(uint8_t*)(arg0 + 0x20) & 2) == 0) &&
        ((tmp0 != 3 || (*(char*)(arg1 + 3) != 0))))
    {
        *arg2 = 0x12;
        rom_80044565((uint32_t)*arg1, buf0);
        buf0[3] = *arg2;
        rom_8001d071(0x0e, (uint32_t*)buf0, 4);
        v0 = 1;
    }
    else
    {
        if ((*(int*)(arg0 + 0x50) != 0) &&
            (*(int*)(*(int*)(arg0 + 0x50) + 0x24) != 0))
        {
            v1 = rom_8004faf5(arg0);
            if (((*(uint8_t*)(arg0 + 0x20) & 0x10) != 0) && (tmp0 == 3))
            {
                *(uint8_t*)(v1 + 0x11) = 0;
            }
        }
        v0 = 0;
    }
    return v0;
}

uint8_t core_fn_43(uint16_t* arg0)
{
    uint8_t v0;
    char buf0[4];

    if (((((ram_123854 & 1) == 0) && ((ram_123870 & 1) == 0)) &&
            ((ram_1239d0 & 1) == 0)) &&
        ((ram_124e88 == 0 && (ram_124e58 == 0))))
    {
        rom_8000e85d((uint32_t*)0x80123848, (uint32_t*)((int)arg0 + 3), 6);
        v0 = 0;
        rom_8005615d();
    }
    else
    {
        v0 = 0xc;
    }
    rom_80044565((uint32_t)*arg0, buf0);
    buf0[3] = v0;
    rom_8001d071(0x0e, (uint32_t*)buf0, 4);
    return v0;
}

uint8_t core_fn_44(uint16_t* arg0)
{
    uint8_t v0;
    uint8_t v1;
    uint8_t v2;
    bool v3;
    uint8_t v4;
    uint32_t v5;
    char* p0;
    uint8_t v6;
    char buf0[4];
    uint32_t tmp0;
    char* tmp1;

    tmp0 = (uint32_t)*(uint8_t*)((int)arg0 + 4);
    v0 = *(uint8_t*)((int)arg0 + 3);
    v3 = rom_80044589(1);
    if (((uint32_t)(uint8_t)(v3)) == 0)
    {
    L0:
        v6 = 0xc;
    }
    else if ((v0 < 2) && (tmp0 < 2))
    {
        if (v0 != 0)
        {
            v5 = rom_8005af8d(0x02, ram_123870 >> 6 & 1);
            if (v5 == 0)
            {
                goto L0;
            }
        }
        if (ram_12b812_s8 != 0)
        {
            goto L0;
        }
        v1 = (uint8_t)((tmp0 & 1) << 5);
        v4 = ram_123870 & 0xdf | v1;
        v2 = v4;
        if ((ram_1265e0 == 0x02) && (ram_1265e2 != 0))
        {
            if (v0 == 0)
            {
                ram_123871 = ram_123871 & 0x7f;
            }
            else if ((ram_123870 & 0x18) != 0)
            {
                ram_123871 = ram_123871 | 0x80;
                v2 = ram_123870 & 199 | v1;
            }
        }
        ram_123870 = v2;
        p0 = (char*)0x1;
        if ((ram_123870 & 1) != v0)
        {
            if (v0 == 0)
            {
                ram_12b812_s8 = 0x01;
                (*hook_1208b8)();
                rom_800572d9(0);
                rom_800572d9(0x01);
                p0 = (char*)0x0;
            }
            else
            {
                ram_123870 = ram_123870 & 0xfe | v0 & 1;
                tmp1 = (char*)(v4 >> 3 & 3);
                (*hook_1208b4)(0);
                ram_123870 = ram_123870 & 0xe7 | (uint8_t)((int)tmp1 << 3);
                p0 = (char*)0x1;
                ram_124df4 = ram_124df6;
                ram_124df8 = 0;
            }
        }
        if ((ram_120148_u32 & 0x80) != 0)
        {
            tmp1 = p0;
            rom_800096d5(ram_120000, 0);
            p0 = tmp1;
        }
        v6 = 0;
        if (p0 == (char*)0x0)
        {
            goto L1;
        }
    }
    else
    {
        v6 = 0x12;
    }
    tmp1 = buf0;
    rom_80044565((uint32_t)*arg0, tmp1);
    buf0[3] = v6;
    rom_8001d071(0x0e, (uint32_t*)tmp1, 4);
L1:
    rom_80074fa9(3, 0xfa, 0x377e, 0xc9d, 2, &g_patch_flags, v0, tmp0);
    return v6;
}
