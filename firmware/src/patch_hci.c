#include "rtl8761bu.h"

void hci_fn_01(uint16_t* arg0)
{
    core_fn_44(arg0);
}

uint32_t hci_fn_02(int arg0)
{
    uint32_t v0;

    if ((ram_1200ea_u8 & 0x20) == 0)
    {
        v0 = rom_800566f9((uint16_t)*(uint8_t*)(arg0 + 2), 0xf);
        rom_8005770d((uint16_t)*(uint8_t*)(arg0 + 2), 0xf, v0 & 0xffffce03);
    }
    return 0;
}

uint32_t hci_fn_03(uint32_t* arg0)
{
    uint16_t v0;

    v0 = reg_b60001f0;
    if ((v0 & 4) != 0)
    {
        rom_8003f981();
    }
    if ((v0 & 8) != 0)
    {
        rom_800408ed();
        rom_80009a31(ram_120544, 0);
        ram_120fc4 = 0;
    }
    *arg0 = *arg0 & 0xffffff7f;
    return 0;
}

uint32_t hci_fn_04(void)
{
    rom_80011b6d();
    return 0;
}

void hci_fn_05(void)
{
    rom_8004d8b9();
    ram_124ca4 = 3;
}

uint32_t hci_fn_06(uint8_t* arg0)
{
    uint32_t v0;

    if (((*arg0 & 6) == 2) && ((ram_12b800_s8 != 0 || (ram_12b801_s8 != 0))))
    {
        ram_12b800_s8 = 0;
        ram_12b801_s8 = 0;
        rom_8002b921(0);
        (*hook_1208ac)(0);
        v0 = 1;
    }
    else
    {
        v0 = 0;
    }
    return v0;
}

int hci_fn_07(short* arg0)
{
    uint8_t v0;

    v0 = rom_800458dd(arg0);
    if ((((uint32_t)(uint8_t)(v0)) == 0) && ((ram_123854 & 1) != 0))
    {
        ram_12b800_u8 = 1;
        (*hook_1208b0)();
    }
    return ((uint32_t)(uint8_t)(v0));
}

int hci_fn_08(short* arg0)
{
    uint8_t v0;

    v0 = rom_80045855(arg0);
    if ((((uint32_t)(uint8_t)(v0)) == 0) && ((ram_123854 & 1) != 0))
    {
        ram_12b801_u8 = 1;
        (*hook_1208b0)();
    }
    return ((uint32_t)(uint8_t)(v0));
}

uint32_t hci_fn_09(void)
{
    uint32_t v0;

    v0 = rom_800115c9(0xfd);
    return v0 & 7;
}

void hci_fn_10(void)
{
    uint32_t v0;
    uint32_t v1;
    uint32_t v2;
    uint32_t buf0[15];

    v1 = hci_fn_09();
    if (v1 < 7)
    {
        switch (v1)
        {
            case 0:
                rom_8000e85d(buf0, (uint32_t*)tbl_reg_6, 0x2e);
                v1 = 0;
                do
                {
                    v0 = (uint32_t)*(uint16_t*)((int)buf0 + v1 * 2);
                    v2 = rom_80011585(v0);
                    rom_80011609(v0, v2 & 0xfffffeff, 1);
                    v1 = v1 + 1 & 0xff;
                } while (v1 < 0x17);
                break;
            case 1:
                rom_8000e85d(buf0, (uint32_t*)tbl_reg_5, 0x30);
                v1 = 0;
                do
                {
                    v0 = (uint32_t)*(uint16_t*)((int)buf0 + v1 * 2);
                    v2 = rom_80011585(v0);
                    rom_80011609(v0, v2 & 0xfffffeff, 1);
                    v1 = v1 + 1 & 0xff;
                } while (v1 < 0x18);
                break;
            case 2:
                rom_8000e85d(buf0, (uint32_t*)tbl_reg_4, 0x34);
                v1 = 0;
                do
                {
                    v0 = (uint32_t)*(uint16_t*)((int)buf0 + v1 * 2);
                    v2 = rom_80011585(v0);
                    rom_80011609(v0, v2 & 0xfffffeff, 1);
                    v1 = v1 + 1 & 0xff;
                } while (v1 < 0x1a);
                break;
            case 3:
                rom_8000e85d(buf0, (uint32_t*)tbl_reg_3, 0x22);
                v1 = 0;
                do
                {
                    v0 = (uint32_t)*(uint16_t*)((int)buf0 + v1 * 2);
                    v2 = rom_80011585(v0);
                    rom_80011609(v0, v2 & 0xfffffeff, 1);
                    v1 = v1 + 1 & 0xff;
                } while (v1 < 0x11);
                break;
            case 4:
                rom_8000e85d(buf0, (uint32_t*)tbl_reg_2, 0x28);
                v1 = 0;
                do
                {
                    v0 = (uint32_t)*(uint16_t*)((int)buf0 + v1 * 2);
                    v2 = rom_80011585(v0);
                    rom_80011609(v0, v2 & 0xfffffeff, 1);
                    v1 = v1 + 1 & 0xff;
                } while (v1 < 0x14);
                break;
            case 5:
                rom_8000e85d(buf0, (uint32_t*)tbl_reg_1, 0x20);
                v1 = 0;
                do
                {
                    v0 = (uint32_t)*(uint16_t*)((int)buf0 + v1 * 2);
                    v2 = rom_80011585(v0);
                    rom_80011609(v0, v2 & 0xfffffeff, 1);
                    v1 = v1 + 1 & 0xff;
                } while (v1 < 0x10);
                break;
            case 6:
                rom_8000e85d(buf0, (uint32_t*)tbl_reg_0, 0x1c);
                v1 = 0;
                do
                {
                    v0 = (uint32_t)*(uint16_t*)((int)buf0 + v1 * 2);
                    v2 = rom_80011585(v0);
                    rom_80011609(v0, v2 & 0xfffffeff, 1);
                    v1 = v1 + 1 & 0xff;
                } while (v1 < 0xe);
        }
    }
}

void hci_fn_11(uint32_t arg0, uint32_t arg1)
{
    uint16_t v0;
    uint16_t v1;

    arg0 = arg0 & 0xff;
    arg1 = arg1 & 0xff;
    if ((arg1 == 0) && (arg0 == 0))
    {
        v1 = 0xbfff;
        v0 = reg_b6000120;
    }
    else
    {
        v1 = reg_b6000120 | 0x4000;
        v0 = 0xffff;
    }
    (*hook_12048c)(0x120, v1& v0);
    rom_8003b819(arg0, arg1);
}

void hci_fn_12(int arg0, uint8_t* arg1, uint8_t* arg2)
{
    uint8_t v0;
    uint16_t v1;
    int v2;
    uint32_t v3;
    int v4;
    int v5;
    uint32_t v6;
    char* p0;
    uint32_t v7;

    hold_activity_scores();
    let_page_scan_in(0);
    v0 = *(uint8_t*)(arg0 + 10);
    v4 = *(int*)(arg0 + 0x14);
    v7 = (uint32_t)*(uint8_t*)(arg0 + 9);
    v5 = (uint32_t)v0 * 8;
    if ((*(char*)(v4 + 0x2e) == 0x02) &&
        ((uint16_t)*(uint8_t*)(v4 + 0x2c) == *(uint16_t*)(arg0 + 0x10)))
    {
        *arg1 = 1;
        v2 = (uint32_t)*(uint16_t*)(arg0 + 0x10) * entry_size(0x2b8);
        if (*(char*)(arg0 + 8) == *(char*)(v4 + 0x30))
        {
            *(char*)(v4 + 0x33) = *(char*)(v4 + 0x33) + 0x01;
            if ((*(uint8_t*)(arg0 + 3) & 4) == 0)
            {
                *(char*)(v4 + 0x34) = *(char*)(v4 + 0x34) + 0x01;
            }
            if (*(char*)(v2 + 0x8012dd07u) == 0x02)
            {
                if ((*(uint32_t*)(arg0 + 4) & 0x4410) == 0)
                {
                    if ((*(uint32_t*)(arg0 + 4) & 0x8900) != 0)
                    {
                        *(short*)(v2 + 0x8012dd00u) =
                            *(short*)(v2 + 0x8012dd00u) + 1;
                    }
                }
                else
                {
                    *(short*)(v2 + 0x8012dcfau) =
                        *(short*)(v2 + 0x8012dcfau) + 1;
                }
            }
        }
        if ((((*(char*)(arg0 + 8) != 0) ||
                 (*(char*)(v2 + 0x8012dd20u) == 0x01)) &&
                ((*(uint8_t*)(arg0 + 3) & 2) != 0)) &&
            ((v1 = *(uint16_t*)(*(uint16_t*)(v5 + 0x80122e32u) + 0xb6000000),
                (v1 >> 8 & 0xfff0) == 0 || (v1 == 0xc000))))
        {
            *arg2 = 1;
            *(uint8_t*)(v4 + 0x2e) = 0;
            p0 = (char*)(v0 + 0x80120fb4);
            /* Stock adds 2 with no limit, so this wraps to 0 like the scores
             * do. */
            if ((uint8_t)*p0 < 0xfe)
            {
                *p0 = *p0 + 0x02;
            }
            rom_8002bae1(v7 + 2 & 0xff);
            rom_80013ced(v7);
            *(uint8_t*)(v7 + 0x80120fec) = 0;
            v3 = (uint32_t)(char)~(uint8_t)(1 << (v7 & 0x1f));
            v6 = ram_12104b & v3;
            ram_12104b = (uint8_t)v6;
            if (v6 == 0)
            {
                rom_800142f9(0);
                rom_80014291(0);
            }
            if (ram_12133a == 0)
            {
                if ((((int)(uint32_t)ram_121048 >> (v7 & 0x1f) & 1U) != 0) &&
                    (v3 = ram_121048 & v3, ram_121048 = (uint8_t)v3, v3 == 0))
                {
                    (*hook_120894)(ram_120066);
                }
            }
        }
    }
    *(uint8_t*)(v5 + 0x80122e2cu) = *(uint8_t*)(arg0 + 3) >> 2 & 1;
}

uint32_t hci_fn_13(int arg0)
{
    uint32_t v0;
    uint16_t v1;
    uint32_t v2;
    int v3;
    uint32_t v4;
    int v5;
    uint32_t v6;
    uint32_t tmp0;
    uint32_t tmp1 = 0;

    v0 = tmp1;
    v2 = ram_124ce8;
    v6 = (uint32_t)*(uint16_t*)(arg0 + 2);
    if (v6 < ram_124ce8)
    {
        rom_80074fa9(2, 0xfa, 0x2870, 0xc96, 2, &g_patch_flags, ram_124ce8, v6);
        ram_124ce8 = 0;
    }
    else
    {
        ram_124ce8 = 0;
        v2 = v6 - v2 & 0xffff;
        ram_1239ca =
            ram_1239ca & 0xcf | (uint8_t)((uint16_t)reg_b6001176 >> 0xe) << 4;
        if (v2 != 0)
        {
            tmp0 =
                (uint32_t)PACK_U32_21((short)((v2 << 3) >> 8), (char)(v2 << 3))
                    << 8 |
                0x200;
            v3 = rom_8004f241();
            v4 = 0;
            if (v3 != 0)
            {
                if ((*(uint8_t*)(v3 + 8) & 1) != 0)
                {
                    *(uint8_t*)(v3 + 0x21) = *(uint8_t*)(v3 + 0x21) | 1;
                }
                v4 = *(uint32_t*)(v3 + 0xc);
            }
            tmp1 = PACK_U32_22((((uint16_t*)&(tmp1))[1]), 0x2d0);
            v2 = tmp1;
            (((uint8_t*)&(tmp1))[3]) = BYTE_N(v0, 3);
            if (ram_1250d8 == 0)
            {
                tmp1 = v2 & 0xfeffffff;
            }
            else
            {
                v5 = rom_8004f999(ram_1250d8);
                tmp1 = (tmp1 & 0xff000000u) |
                    PACK_U32_12(*(uint8_t*)(v5 + 0x10), 0x2d0);
                tmp1 = PACK_U32_13((((uint8_t*)&(tmp1))[3]), (uint32_t)tmp1) |
                    0x1000000;
            }
            v1 = rom_800098d9(ram_122da8, tmp0, v3, tmp1, v4);
            if (((uint32_t)(uint16_t)(v1)) == 0)
            {
                rom_800511b9(v3);
            }
        }
    }
    rom_800519d9((uint32_t)*(uint16_t*)(arg0 + 10));
    return 1;
}

void hci_fn_14(void)
{
    radio_fn_55();
    rom_800083ed();
    rom_80007af1();
    ram_12133b = 1;
}

void hci_fn_15(uint32_t arg0, uint16_t* arg1, uint16_t arg2, uint8_t arg3)
{
    uint32_t v0;
    uint32_t* p0;
    uint32_t tmp0 = 0;
    uint32_t tmp1 = 0;
    uint32_t tmp2 = 0;

    if (arg0 == 2)
    {
        p0 = *(uint32_t**)(arg1 + 0x206);
        v0 = (*hook_120494)();
        *p0 = v0;
        if (ram_125b65 == 0x01)
        {
            rom_8002ef19(arg1);
        }
        else
        {
            radio_fn_20(arg1, 0x01);
            tmp2 = PACK_U32_22((((uint16_t*)&(tmp2))[1]), 0x200);
            tmp1 = PACK_U32_22(arg2, 800);
            tmp2 = (tmp2 & 0xffffff00u) | (uint8_t)arg3;
            rom_800098d9(ram_12254c, arg1, tmp0, tmp1, tmp2);
        }
    }
    else
    {
        rom_8002ef49(arg0, arg1, arg2, arg3);
    }
}

uint32_t hci_fn_16(uint32_t* arg0)
{
    uint8_t v0;
    char v1;
    int v2;
    uint32_t v3;

    if (arg0[2] == 0)
    {
        return 0;
    }
    if ((arg0[2] & 1) == 0)
    {
    L0:
        if ((arg0[2] & 4) != 0)
        {
            v2 = rom_80000821(arg0);
            if (v2 != 0)
            {
                v0 = (uint8_t)arg0[2];
                v1 = 0x05;
                goto L1;
            }
            if (ram_120bd9 == 0)
            {
                rom_80011b6d();
            }
            *(uint8_t*)(arg0 + 2) = (uint8_t)arg0[2] & 0xfb;
        }
        if ((*(uint8_t*)((int)arg0 + 6) & 0x80) != 0)
        {
            ram_125b56 = 0;
            rom_8003ce51(0);
            v1 = rom_80073b75();
            if ((((uint32_t)(uint8_t)(v1)) != 0) && ((ram_121879 & 0xc) != 4))
            {
                *(uint8_t*)((int)arg0 + 6) = *(uint8_t*)((int)arg0 + 6) & 0x7f;
                rom_80073b09(1, 0xb4);
            }
        }
        if (arg0[2] == 0)
        {
            if ((ram_1200ae & 4) != 0)
            {
                *(uint8_t*)((int)arg0 + 6) = *(uint8_t*)((int)arg0 + 6) & 0x5f;
            }
            if ((ram_1200af & 0x40) != 0)
            {
                *(uint8_t*)((int)arg0 + 6) = *(uint8_t*)((int)arg0 + 6) & 0xdf;
            }
            if ((((ram_1200b1 & 4) != 0) && ((ram_121878 & 0x1e) == 2)) &&
                ((arg0[2] & 4) != 0))
            {
                if (ram_120bd9 == 0x01)
                {
                    v3 = 0;
                    if ((*(uint8_t*)((int)arg0 + 6) & 0xa0) != 0)
                    {
                        goto L2;
                    }
                }
                else
                {
                    if (ram_120bd9 != 0)
                    {
                        goto L2;
                    }
                    v3 = 1;
                }
                rom_8001189d(v3);
            }
        L2:
            rom_80012659(arg0 + 1);
            rom_80074fa9(
                4,
                0xfa,
                0x2789,
                0x9ba,
                5,
                &g_patch_flags,
                *arg0,
                arg0[3],
                arg0[2],
                arg0[1],
                arg0[4]);
            return 1;
        }
    }
    else
    {
        v2 = rom_800009c1(arg0);
        v0 = (uint8_t)arg0[2];
        if (v2 == 0)
        {
            *(uint8_t*)(arg0 + 2) = v0 & 0xfe;
            goto L0;
        }
        v1 = 0x02;
    L1:
        *(uint8_t*)(arg0 + 2) = -v1 & v0;
    }
    return 0;
}

void hci_fn_17(short* arg0)
{
    char v0;
    uint8_t v1;

    v0 = *(char*)((int)arg0 + 3);
    v1 = rom_80046ce9(arg0);
    if ((((uint32_t)(uint8_t)(v1)) == 0) && (v0 == 0))
    {
        reg_b6001290 = reg_b6001290 & 0xffef;
    }
}

void hci_fn_18(int arg0)
{
    bool v0;
    uint8_t v1;
    uint8_t v2;
    char v3;
    int v4;
    char v5;
    uint32_t v6;
    uint8_t v7;
    int v8;
    int v9;
    uint64_t v10;
    uint32_t v11;

    if (*(short*)(arg0 + 8) == 0x67)
    {
        if (2000 < ram_12b944)
        {
            ram_12b944 = 0;
            rom_80074fa9(
                3,
                0xfa,
                0x228a,
                0x5213,
                5,
                &g_patch_flags,
                0,
                ram_1234b4_u16,
                read_u16_unaligned(0x801234b9u),
                read_u16_unaligned(0x801234bbu),
                read_u16_unaligned(0x801234bdu));
        }
        v8 = ram_124ea0;
        v3 = ram_124e88;
        v5 = ram_124e58;
        ram_12b944 = ram_12b944 + 1;
        if (((ram_124e88 == 0) && (ram_124e58 == 0)) && ((ram_124e8a & 1) == 0))
        {
            ram_12b828 = ram_124e8a & 1;
        }
        else
        {
            v9 = 0;
            if (ram_124e1c != 0)
            {
                v9 = *(int*)(ram_124e1c + 0xc);
            }
            if (ram_12b824 == v9)
            {
                v7 = ram_12b828 + 1;
            }
            else
            {
                v7 = 0;
                ram_12b824 = v9;
            }
            v4 = ram_12b824;
            ram_12b828 = v7;
            if (200 < v7)
            {
                v1 = ram_124e8a >> 2;
                v2 = ram_124e8a >> 3;
                v6 = rom_80009a05(ram_124ea0);
                rom_80074fa9(
                    2,
                    0xfa,
                    0x22df,
                    0x23b6,
                    0xb,
                    &g_patch_flags,
                    0xdead55,
                    v3,
                    v5,
                    v7,
                    v9,
                    v4,
                    v1 & 1,
                    v2 & 1,
                    v8,
                    0xffffffff,
                    v6);
                if (ram_124ea0 != -1)
                {
                    ram_124e8a = ram_124e8a | 0xc;
                    rom_80009a31(ram_124ea0, 0);
                    rom_80009a6d(ram_124ea0, 3);
                }
            }
        }
        if ((ram_125b56 & 1) != 0)
        {
            v10 = core_fn_07(0x2d, 0);
            if (((uint32_t)v10 >> 8 & 0xf) == 5)
            {
                v5 = ram_12b81c + 0x01;
                v0 = ram_12b81c == 9;
                ram_12b81c = v5;
                if (v0)
                {
                    rom_8003ce51(0);
                    rom_8003ce51(ram_125b56);
                }
            }
            else
            {
                ram_12b81c = 0;
            }
        }
        if (((ram_125b5a_s8 != 0) || (ram_123a00 != 0)) ||
            (((ram_123870 & 1) != 0 || (ram_124e88 != 0))))
        {
            v11 = reg_b000a33c;
            if ((ram_12b820 == v11) &&
                ((v8 = (ram_12b820 & 0x7ff) - (ram_12b820 >> 0x10 & 0x7ff),
                    v8 == 0x3fe || (v8 == -0x402))))
            {
                ram_12b81d = ram_12b81d + 1;
            }
            else
            {
                ram_12b820 = v11;
                ram_12b81d = 0;
            }
            if (200 < ram_12b81d)
            {
                rom_80074fa9(
                    2,
                    0xfa,
                    0x2340,
                    0x23af,
                    4,
                    &g_patch_flags,
                    0xdead,
                    ram_12b820,
                    v11,
                    ram_12b81d);
                rom_80043039();
            }
        }
        ram_12b80c = ram_12b80c + 1;
    }
}

void hci_fn_19(uint8_t* arg0)
{
    rom_800138cd(arg0);
    hci_fn_18((int)arg0);
}

void hci_fn_20(void)
{
    uint32_t v0;
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t v4;

    v0 = reg_b000a050;
    v1 = reg_b000a05c;
    v2 = rom_80011511(0x15c, 2);
    v3 = rom_80011511(0x1fc, 2);
    v4 = core_fn_19();
    reg_b000af04 = 0xff00;
    reg_b000a050 = v0 & 0xfd08eeff;
    reg_b000a05c = v1;
    rom_80011609(
        0x15c,
        v2 & 0xfc0f00df | 0xb00b16 | (v4 & 0xf) << 0xc | 0x1000000,
        2);
    rom_80011609(0x1fc, v3 & 0xff0ff0df | 0xb00b16, 2);
    rom_80011a75();
}

void hci_fn_21(void)
{
    uint16_t v0;
    uint16_t v1;
    uint8_t v2;
    uint32_t v3;
    uint32_t v4;
    uint32_t v5;

    if ((ram_121878 & 0x1e) == 6)
    {
        v3 = rom_80011585(4);
        rom_80011609(4, v3 & 0xffff | 0x200, 1);
    }
    v2 = ram_12015c;
    v1 = ram_120142;
    v0 = ram_1200b4;
    v3 = reg_b000a050;
    if ((ram_1200b6 & 8) != 0)
    {
        v3 = v3 & 0xfc00ee7f | (ram_1200b4 & 1) << 0x10 |
            (ram_1200b4 >> 1 & 1) << 0x11 | (ram_1200b4 >> 2 & 1) << 0x12 |
            (ram_1200b4 >> 3 & 1) << 0x13 | (ram_1200b4 >> 4 & 1) << 0x14 |
            (ram_1200b4 >> 5 & 1) << 0x15 | (ram_1200b4 >> 6 & 1) << 0x16 |
            (ram_1200b4 >> 7 & 1) << 0x17 | (ram_1200b4 >> 8 & 1) << 0x18 |
            (ram_1200b4 >> 9 & 1) << 0x19 | (ram_1200b4 >> 0xc & 1) << 7 |
            (ram_1200b4 >> 0xb & 1) << 8 | (ram_1200b4 >> 10 & 1) << 0xc;
        v4 = rom_80011511(0x15c, 2);
        v5 = rom_80011511(0x1fc, 2);
        rom_80011609(
            0x15c,
            v4 & 0xff0ff0c9 | (v2 & 1) << 1 | (v2 >> 1 & 1) << 2 |
                (v2 >> 3 & 1) << 4 | (v2 >> 2 & 1) << 5 | (v1 & 0xf) << 8 |
                (v1 >> 4 & 0xf) << 0x14,
            2);
        rom_80011609(
            0x1fc,
            v5 & 0xff0ff0c9 | (v2 >> 4 & 1) << 1 | (v2 >> 5 & 1) << 2 |
                (uint32_t)(v2 >> 7) << 4 | (v2 >> 6 & 1) << 5 |
                (v1 >> 8 & 0xf) << 8 | (uint32_t)(v1 >> 0xc) << 0x14,
            2);
        reg_b000a05c = reg_b000a05c & 0xdfffffff | (v0 >> 0xd & 1) << 0x1d;
    }
    if (((ram_121878 & 0x1e) == 2) && ((ram_1200af & 0x10) == 0))
    {
        v3 = v3 | 0x20000;
    }
    reg_b000a050 = v3;
    if (ram_1230d3 == 0)
    {
        rom_80074fa9(4, 0xfa, 0x2ede, 0x988, 1, &g_patch_flags, ram_1200b4);
    }
    rom_800117a5();
    rom_8000c3f5();
    ram_121948 = 0;
    rom_800122b9(0x01);
    hci_fn_20();
}

void hci_fn_22(uint8_t* arg0)
{
    rom_80066e69(arg0);
}

void hci_fn_23(void)
{
    uint16_t tmp0;

    (*hook_12048c)(0x120, reg_b6000120 | 0x400);
    tmp0 = reg_b600027c | 0x100;
    (*hook_12048c)(0x27c, tmp0);
    rom_8004310d(0x5e, 0x1000);
    radio_fn_26();
    (*hook_12048c)(0x290, reg_b6000290 | 0x200);
}

uint32_t hci_fn_24(int arg0)
{
    uint8_t v0;
    int v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t v4;
    uint32_t v5;
    uint32_t v6;

    for (v6 = 0; v6 < *(uint8_t*)(arg0 + 0x20); v6 = v6 + 1 & 0xff)
    {
        v0 = *(uint8_t*)(arg0 + v6 + 0x12);
        if (v0 < 0xb)
        {
            v1 = (uint32_t)v0 * entry_size(0x1ac);
            v3 = (uint32_t)(uint8_t)(&ram_123a06)
                [*(uint8_t*)(v1 + 0x80123a23u) >> 3 & 3];
            if (v0 == (&ram_123a06)[*(uint8_t*)(v1 + 0x80123a23u) >> 3 & 3])
            {
                v2 = rom_80056735(v3);
                v2 = v2 & 0xffff;
                v4 = (uint32_t)*(uint16_t*)(v1 + 0x80123ac4u);
                v5 = v4 - v2;
                if (v4 < v2)
                {
                    v5 = (v4 + 0x10000) - v2;
                }
                if ((v5 & 0xffff) < 4)
                {
                    *(uint16_t*)(v3 * 0x10 + 0x80124d24u) = 0x400;
                    rom_80074fa9(
                        1,
                        0xfa,
                        0x1fbd,
                        0xd69,
                        10,
                        &g_patch_flags,
                        0,
                        v3,
                        *(uint16_t*)(v3 * entry_size(0x1ac) + 0x80123a48u),
                        ram_123a06,
                        *(uint8_t*)(arg0 + 0x20),
                        *(uint16_t*)(arg0 + 0xc),
                        *(uint8_t*)(arg0 + 0x12),
                        *(uint8_t*)(arg0 + 0x13),
                        *(uint8_t*)(arg0 + 0x14),
                        *(uint8_t*)(arg0 + 0x15));
                }
            }
        }
    }
    return 0;
}

void hci_fn_25(uint32_t arg0, uint8_t* arg1, uint16_t arg2, uint32_t arg3)
{
    uint32_t v0;

    if (arg0 == 2)
    {
        radio_fn_20((uint16_t*)arg1, 0);
    }
    if ((((ram_121878 & 0x1e) == 2) && (ram_120bd9 == 0x01)) &&
        (v0 = rom_8000bd55(), v0 != 0))
    {
        v0 = rom_80009104();
        rom_80011b6d();
        rom_80009120(v0);
        rom_80009695(2);
    }
    rom_8000aa65(arg0, arg1, arg2, arg3);
}

void hci_fn_26(uint32_t arg0)
{
    int v0;
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t v4;

    ram_12b804_u8 = 0;
    v1 = rom_80009104();
    v0 = (arg0 & 0xffff) * entry_size(0x2b8);
    v4 = 0;
    v2 = ram_12ae14;
    do
    {
        if ((int)ram_12ae20 <= (int)v4)
        {
        L0:
            if (v4 == ram_12ae20)
            {
                *(uint32_t*)(v0 + 0x8012dca0u) = ram_12b808_u32;
            }
            rom_80009120(v1);
            return;
        }
        if ((*(short*)(ram_12ae10 + v2 * 0x10 + 8) == 0x32c) &&
            ((uint32_t)ram_125dc4 == (arg0 & 0xffff)))
        {
            rom_80009ac9((uint32_t*)0x8012b808);
            *(uint32_t*)(v0 + 0x8012dca0u) = 0xffffffff;
            goto L0;
        }
        v3 = ram_12ae1c ^ v2 + 1;
        v2 = v2 + 1 & (int)(-v3 | v3) >> 0x1f;
        v4 = v4 + 1 & 0xff;
    } while (true);
}

void hci_fn_27(void)
{
    if (ram_12b82c != -1)
    {
        rom_80009ac9(&ram_12b82c);
    }
    ram_12b82c = 0xffffffff;
    ram_12b830 = 0;
    ram_12b831_u8 = 0xff;
    if ((ram_1200ea_u8 & 0x10) == 0)
    {
        ram_1208d8 = ram_1200ea_u8 & 0x10;
    }
    ram_12b800_u8 = 0;
    ram_12b801_u8 = 0;
    if ((ram_120148_u8 & 1) == 0)
    {
        ram_124d08 = ram_124d08 & 0xfd;
        ram_124d0c = ram_124d0c & 0xbf;
    }
    ram_12b804_u8 = 0;
    ram_12b808_u32 = 0xffffffff;
    ram_12b803_u8 = 0;
    ram_125de1 = ram_125de1 & 0xfe;
    radio_fn_09();
    radio_fn_05();
    ram_12312f = ram_12312f | 0x80;
    ram_122e20 = ram_122e20 | 4;
    ram_1230d2 = 0;
    ram_120118 = 0x80;
    ram_120119 = 0;
    if (((char)ram_120256 < 0) && ((ram_120256 & 8) == 0))
    {
        reg_b000a0c4 = reg_b000a0c4 & 0xfffe7fff;
        ram_12312c = ram_12312c & 0xb9 | 0xc;
    }
    else
    {
        rom_800335f1();
    }
    hci_fn_20();
    ram_12b812_u8 = 0;
    ram_12b83c_u8 = 0;
    rom_8000e98d((uint32_t*)0x8012b840, 0, 0x102);
    ram_12b942_u8 = 0;
    ram_12b943_u8 = 0;
    if ((ram_120148_u8 & 1) == 0)
    {
        reg_b6001134 = reg_b6001134 | 0x200;
    }
    reg_b6001136 = reg_b6001136 | 0x8000;
    reg_b600110c = 0x4a78;
}

uint32_t hci_fn_28(
    uint16_t* arg0,
    char arg1,
    uint32_t arg2,
    uint32_t arg3,
    uint32_t* arg4,
    uint8_t* arg5)
{
    short v0;
    uint16_t v1;
    uint8_t v2;
    int v3;
    rom_fn_t p0;
    uint8_t v4;
    int v5;
    uint8_t v6;
    uint32_t v7;
    uint16_t* p1;

    v1 = *arg0;
    v7 = arg2 & 0xffff;
    if (v1 == 0x408)
    {
        if (arg1 != 0)
        {
            return 0;
        }
        if (ram_12b83c_s8 == 0)
        {
            return 0;
        }
        p0 = (rom_fn_t)core_fn_13;
    L0:
        (*p0)();
        return 0;
    }
    if (v1 < 0x409)
    {
        if ((v1 != 0x402) && (v1 != 0x404))
        {
            return 0;
        }
        if (arg1 != 0)
        {
            return 0;
        }
        if (ram_12b83c_s8 == 0)
        {
            return 0;
        }
        p0 = (rom_fn_t)core_fn_12;
        goto L0;
    }
    if (v1 == 0x1002)
    {
        rom_8001cd75((int)(arg4 + 1));
        *(uint8_t*)((int)arg4 + 0x15) = *(uint8_t*)((int)arg4 + 0x15) & 0xef;
        *(uint8_t*)(arg4 + 9) = *(uint8_t*)(arg4 + 9) & 0xf7;
        if ((ram_120148_u8 & 1) == 0)
        {
            *(uint8_t*)((int)arg4 + 0x26) = *(uint8_t*)((int)arg4 + 0x26) & 7;
            *(uint8_t*)((int)arg4 + 0x27) =
                *(uint8_t*)((int)arg4 + 0x27) & 0xf8;
            *(uint8_t*)((int)arg4 + 0x2b) =
                *(uint8_t*)((int)arg4 + 0x2b) & 0xfb;
        }
        v6 = 0x44;
        goto L1;
    }
    if (v1 != 0x1405)
    {
        p0 = (rom_fn_t)hci_fn_27;
        if (v1 != 0xc03)
        {
            return 0;
        }
        goto L0;
    }
    if ((v7 < 0xf) || ((ram_1200ea_u8 & 2) == 0))
    {
        v5 = (int)ram_120174;
        v3 = (int)(char)((int)*(short*)(v7 * entry_size(0x2b8) + 0x8012dcd8u) /
            0x10);
        if (v5 < v3)
        {
        L2:
            v4 = (uint8_t)((uint32_t)((v3 - v5) * 0x1000000) >> 0x18);
        }
        else
        {
            v5 = (int)ram_120172;
            v4 = 0;
            if (v3 < v5)
            {
                goto L2;
            }
        }
        *(char*)(arg4 + 1) =
            (char)*(uint16_t*)(v7 * entry_size(0x2b8) + 0x8012dea2u);
        v2 = (uint8_t)((uint16_t)*(
                           uint16_t*)(v7 * entry_size(0x2b8) + 0x8012dea2u) >>
            8);
    }
    else
    {
        v5 = (v7 - 0xf & 0xffff) * entry_size(0x1ac);
        p1 = (uint16_t*)(v5 + 0x80123a20u);
        v0 = *(short*)(v5 + 0x80123a90u);
        *(char*)(arg4 + 1) = (char)*p1;
        v2 = (uint8_t)((uint16_t)*p1 >> 8);
        v4 = (uint8_t)((int)v0 / 0x10);
    }
    *(uint8_t*)((int)arg4 + 6) = v4;
    *(uint8_t*)((int)arg4 + 5) = v2;
    *arg5 = 7;
    v6 = 7;
L1:
    rom_8001d071(0x0e, arg4, v6);
    return 1;
}

uint32_t hci_fn_29(int arg0)
{
    uint32_t v0;
    uint16_t tmp0;

    v0 = radio_fn_06(arg0);
    if ((ram_12b794_s8 != 0) && (ram_1259fc == 1))
    {
        tmp0 = reg_b6000120 & 0xffeb;
        (*hook_12048c)(0x120, tmp0);
    }
    rom_80074fa9(
        1,
        0xfa,
        0x198a,
        0x4a39,
        5,
        &g_patch_flags,
        ram_12b94b,
        ram_12b793,
        ram_12b794_s8,
        ram_12b792,
        ram_12b94a_u8);
    return v0;
}

uint32_t hci_fn_30(uint16_t* arg0, char* arg1, char* arg2)
{
    uint16_t v0;
    rom_fn_t p0;
    uint8_t v1;
    int v2;
    uint32_t v3;

    v0 = *arg0;
    if (v0 == 0xfcad)
    {
        p0 = (rom_fn_t)core_fn_36;
    L0:
        v1 = (*p0)(arg0);
    L1:
        rom_8002fea1(*arg0, v1, 0);
        v3 = 1;
    }
    else
    {
        if (v0 < 0xfcae)
        {
            if (v0 == 0xfc19)
            {
                if ((*arg1 == -1) && (*arg2 == -1))
                {
                    p0 = (rom_fn_t)hci_fn_29;
                    goto L0;
                }
                rom_80074fa9(2, 0xfa, 0x16bb, 0x4c2f, 0, &g_patch_flags, 0);
            L2:
                v1 = 0;
                goto L1;
            }
            if ((v0 == 0xfc6e) && ((*(uint8_t*)((int)arg0 + 3) >> 1 & 1) != 0))
            {
                if (((char)ram_120256 < 0) && ((ram_120256 & 8) == 0))
                {
                    reg_b000a0c4 = reg_b000a0c4 & 0xfffe7fff;
                    ram_12312c = ram_12312c & 0xb9 | 0xc;
                }
                else
                {
                    rom_800335f1();
                }
            }
        }
        else
        {
            if (v0 == 0xfcef)
            {
                ram_12b817 = *(uint8_t*)((int)arg0 + 3);
                ram_12b818 = (uint8_t)arg0[2];
                ram_12b819 = *(uint8_t*)((int)arg0 + 5);
                ram_12b81a = arg0[3];
                v1 = 0;
                if (*arg0 == 0xfcef)
                {
                    v2 = core_fn_22(
                        (uint32_t)ram_12b817,
                        (uint32_t)ram_12b81a,
                        (int)(arg0 + 4),
                        (uint32_t)ram_12b818);
                    v1 = (uint8_t)v2;
                }
                goto L1;
            }
            if (v0 == 0xfd9d)
            {
                core_fn_20();
                goto L2;
            }
        }
        *arg1 = 0x01;
        *arg2 = 0;
        v3 = 0;
    }
    return v3;
}

void hci_fn_31(uint16_t* arg0)
{
    int v0;
    rom_fn_t p0;
    int v1;
    uint16_t* p1;

    if (arg0[4] == 0x2cd)
    {
        p1 = (uint16_t*)(uint32_t)ram_125dc4;
        v0 = (int)p1 * entry_size(0x2b8);
        v1 = *(int*)(v0 + 0x8012dca0u);
        if (v1 != -1)
        {
            ram_12b804_s8 = 0x01;
            ram_12b808_s32 = v1;
            *(uint32_t*)(v0 + 0x8012dca0u) = 0xffffffff;
        }
        rom_80042189(arg0);
        if (ram_12b804_s8 == 0)
        {
            return;
        }
        if (arg0[4] != 0x2cd)
        {
            return;
        }
        p0 = (rom_fn_t)hci_fn_26;
        arg0 = p1;
    }
    else
    {
        p0 = (rom_fn_t)rom_80042189;
    }
    (*p0)(arg0);
}

void hci_fn_32(uint32_t* arg0)
{
    int v0;
    uint16_t buf0[4];

    if (((short)arg0[2] != 0x32e) ||
        (v0 = rom_80060709(
             (uint32_t)*(uint8_t*)(*arg0 + 0x19),
             (uint32_t)*(uint8_t*)(*arg0 + 0x1a),
             buf0),
            v0 == 0))
    {
        rom_80042421(arg0);
    }
}

void hci_fn_33(uint16_t* arg0)
{
    uint16_t v1;
    bool v2;
    uint32_t v0;
    rom_fn_t p0;
    uint32_t v3;
    uint8_t* p1;
    uint8_t v4;

    if (arg0[4] != 0x452)
    {
        goto L0;
    }
    p1 = *(uint8_t**)arg0;
    v4 = *p1;
    if (v4 == 0xe)
    {
        /* The stock patch cut the LE buffer size (0x2002) to 27 here, see
         * le_packets.c. */
        if ((short)read_u16_unaligned((uintptr_t)(p1 + 3)) != 0x402)
        {
            goto L0;
        }
        if ((p1[5] == 0xc) && (ram_12b830 == 0))
        {
            if (ram_12b82c != -1)
            {
                rom_80009ac9(&ram_12b82c);
            }
            p1[5] = 0;
        }
        ram_12b830 = 0;
        p1 = (uint8_t*)0x0;
        v3 = 0xfe;
        p0 = (rom_fn_t)core_fn_15;
        goto L1;
    }
    if (v4 < 0xf)
    {
        if (v4 == 3)
        {
            v1 = read_u16_unaligned((uintptr_t)(p1 + 3));
            if (ram_120dd4_s8 == 0)
            {
                core_fn_13();
            }
            if ((p1[2] != 0) || (p1[0xb] != 0))
            {
                goto L0;
            }
            p1 = (uint8_t*)rom_80009104();
            radio_fn_16(v1, 1);
        L2:
            p0 = (rom_fn_t)rom_80009120;
        }
        else
        {
            if (v4 < 4)
            {
                if (v4 == 1)
                {
                    if (ram_120dd4_s8 == 0)
                    {
                        core_fn_12();
                    }
                    if ((ram_12b830 != 0) && (*p1 == 1))
                    {
                        if (ram_12b82c != -1)
                        {
                            v2 = rom_80076051(ram_12b82c);
                            if (((uint32_t)(uint8_t)(v2)) != 0)
                            {
                                core_fn_15(0, ram_12b831_s8);
                            }
                            rom_80009ac9(&ram_12b82c);
                        }
                        rom_80009b1d(
                            0,
                            &ram_12b82c,
                            (uint32_t)(uintptr_t)&core_fn_15,
                            0,
                            0);
                        rom_80009a6d(ram_12b82c, (uint32_t)ram_12b830 * 0x500);
                        ram_12b831_s8 = 0;
                        ram_12b830 = 0;
                    L3:
                        rom_80009b8d(ram_122524, *(int*)arg0);
                        return;
                    }
                }
                goto L0;
            }
            if (v4 != 5)
            {
                v4 = v4 ^ 7;
            L4:
                if ((v4 == 0) && (ram_120dd4_s8 == 0))
                {
                    core_fn_13();
                }
                goto L0;
            }
            p0 = (rom_fn_t)radio_fn_15;
        }
    L5:
        (*p0)(p1);
        goto L0;
    }
    if (v4 == 0x2c)
    {
        if (p1[2] != 0)
        {
            goto L0;
        }
        v1 = read_u16_unaligned((uintptr_t)(p1 + 3));
        p1 = (uint8_t*)rom_80009104();
        radio_fn_16(v1, 1);
        goto L2;
    }
    if (v4 < 0x2d)
    {
        if ((v4 != 0x14) || (p1[2] != 0))
        {
            goto L0;
        }
        p0 = (rom_fn_t)radio_fn_13;
        goto L5;
    }
    if (v4 != 0x3e)
    {
        v4 = v4 ^ 0x53;
        goto L4;
    }
    switch (p1[2] - 1)
    {
        case 0:
        case 9:
            if (p1[3] != 0)
            {
                goto L0;
            }
            v3 = 1;
            break;
        case 1:
        case 0xc:
            v0 = rom_80009b7d(ram_122524);
            if ((v0 & 0xff) < 3)
            {
                goto L3;
            }
            goto L0;
        case 2:
            if (p1[3] != 0)
            {
                goto L0;
            }
            v3 = 0;
            break;
        default:
            goto L0;
    }
    p0 = (rom_fn_t)radio_fn_17;
L1:
    (*p0)(p1, v3);
L0:
    rom_80020bed(arg0);
}

uint32_t hci_fn_34(uint16_t* arg0)
{
    int v0;
    char* p0;
    char v1;
    uint16_t v2;
    uint32_t v3;

    v2 = *arg0;
    if (v2 == 0x408)
    {
        p0 = &ram_12b943_u8;
        if (ram_12b83c_s8 != 0x01)
        {
            return 0;
        }
    L0:
        if (*p0 == 0)
        {
            return 0;
        }
        rom_8000e98d((uint32_t*)0x8012b840, 0, 0x102);
        *p0 = 0;
        return 1;
    }
    if (v2 < 0x409)
    {
        if (v2 == 0x402)
        {
            if (ram_12b83c_s8 != 0x02)
            {
                return 0;
            }
            p0 = &ram_12b942_u8;
            goto L0;
        }
        if (v2 < 0x403)
        {
            if (v2 != 0x401)
            {
                return 0;
            }
            if (4 < (uint8_t)arg0[3])
            {
                reg_b6001084 = 5;
                v1 = (char)((uint32_t)reg_b6001086 % 3) +
                    ((uint8_t)arg0[3] / 5) * 0x03;
                ram_12b830 = (uint8_t)arg0[3];
                *(char*)(arg0 + 3) = v1;
                ram_12b830 = ram_12b830 - v1;
                core_fn_14();
            }
            if (ram_12b794_s8 == 0)
            {
                v3 = reg_b6000120 | 0x14;
            }
            else
            {
                v3 = reg_b6000120 & 0xffeb;
            }
            (*hook_12048c)(0x120, v3);
            if (ram_12b83c_s8 != 0)
            {
                if (ram_12b83c_s8 != 0x02)
                {
                    return 0;
                }
                v0 = rom_8002155d((int)arg0);
                if (v0 == 0)
                {
                    rom_8000e85d((uint32_t*)0x8012b840, (uint32_t*)arg0, 0x102);
                    ram_12b942_u8 = 1;
                }
                v3 = 0x401;
            L1:
                rom_8001e5d9(v3, (char)v0);
                return 1;
            }
        }
        else
        {
            if (v2 != 0x403)
            {
                if (v2 != 0x405)
                {
                    return 0;
                }
                core_fn_01();
                p0 = &ram_12b83c_s8;
                if (ram_12b83c_s8 == 0)
                {
                    v1 = 0x02;
                    goto L2;
                }
                if (ram_12b83c_s8 != 0x01)
                {
                    return 0;
                }
                v3 = 0;
                if (ram_125b65 == 0x02)
                {
                    do
                    {
                        if (*(char*)(v3 * entry_size(0x2b8) + 0x8012dd02u) != 0)
                        {
                            break;
                        }
                        v3 = v3 + 1 & 0xff;
                    } while (v3 < 10);
                }
                v0 = rom_800214f5((int)arg0);
                if (v0 == 0)
                {
                    rom_8000e85d((uint32_t*)0x8012b840, (uint32_t*)arg0, 0x102);
                    ram_12b943_u8 = 1;
                }
                v3 = 0x405;
                goto L1;
            }
            if (ram_12b83c_s8 != 0)
            {
                if (ram_12b83c_s8 != 0x02)
                {
                    return 0;
                }
                v0 = rom_800213d1((int)arg0);
                if (v0 == 0)
                {
                    rom_8000e85d((uint32_t*)0x8012b840, (uint32_t*)arg0, 0x102);
                    ram_12b942_u8 = 1;
                }
                v2 = 0x403;
                goto L3;
            }
        }
        p0 = &ram_12b83c_s8;
        v1 = 0x01;
    }
    else
    {
        if (v2 == 0x41d)
        {
            core_fn_35(arg0);
            return 1;
        }
        if (v2 < 0x41e)
        {
            if (v2 == 0x419)
            {
                core_fn_01();
                return 0;
            }
            return 0;
        }
        if (v2 != 0xc3f)
        {
            if (v2 != 0x203c)
            {
                return 0;
            }
            v0 = rom_8004e2d1(*(uint8_t*)((int)arg0 + 3));
            if ((v0 != 0) && ((*(uint8_t*)(v0 + 0x1d) & 2) == 0))
            {
                return 0;
            }
            v2 = *arg0;
            v0 = 0xc;
        L3:
            rom_8001dc11(v2, (char)v0, 0, 0, 0);
            return 1;
        }
        v1 = 0x01;
        p0 = (char*)0x8012b803;
    }
L2:
    *p0 = v1;
    return 0;
}

void hci_fn_35(uint32_t* arg0)
{
    char v0;
    short v1;
    uint8_t v2;
    short* p0;
    int v3;
    int v4;
    uint32_t v5;
    uint32_t v6;

    v1 = (short)arg0[2];
    if (v1 == 0x480)
    {
        v6 = *arg0;
        v5 = (uint32_t)*(uint16_t*)(v6 + 0x16);
        v0 = *(char*)(v6 + 5);
        v4 = v5 * entry_size(0x2b8);
        v2 = *(uint8_t*)(v6 + 4) >> 1;
        v3 = v4 + 0x8012dc50u;
        if (v2 < 0xd)
        {
            if (10 < v2)
            {
                p0 = *(short**)(v4 + 0x8012dca8u);
                if (*p0 == 0x1c0e)
                {
                    if ((char)p0[0x28] != 0x02)
                    {
                        goto L0;
                    }
                }
                else if ((*p0 != 0xc) || ((char)p0[0x28] != 0))
                {
                    goto L0;
                }
                ram_12b802 = ram_125dd5 >> 2 & 1;
                ram_125dd5 = ram_125dd5 & 0xfb;
                goto L0;
            }
            if (v2 != 3)
            {
                if (v2 == 4)
                {
                    if (v0 == 11)
                    {
                        if ((*(char*)(*(int*)(v4 + 0x8012dca8u) + 1) == 7) &&
                            (*(char*)(v6 + 6) == 0x06))
                        {
                            rom_80024ca5(*(uint16_t*)(v6 + 0x16), 0x06);
                            return;
                        }
                    }
                    else if ((v0 == 0x17) &&
                        (*(char*)(v4 + 0x8012dd02u) == 0x10))
                    {
                        rom_8001d5b5(*(uint8_t*)(v6 + 6), v5, 0, 0);
                    }
                }
                goto L0;
            }
            if (v0 != 0x13)
            {
                goto L0;
            }
        }
        else
        {
            if (v2 != 0x13)
            {
                goto L0;
            }
            if (ram_1259fc == 2)
            {
                rom_80072405(v5, 0x13, 1, 0x21);
                rom_80009b8d(ram_1255c0, v6);
                return;
            }
        }
    }
    else
    {
        if (v1 != 0x489)
        {
            if (v1 == 0x270)
            {
                v4 = (uint32_t)(uint8_t)*arg0 * entry_size(0x1ac);
                if (((((*(uint8_t*)(v4 + 0x80123a23u) & 1) != 0) &&
                         (*(int*)(v4 + 0x80123a9cu) == 0)) &&
                        (*(int*)(v4 + 0x80123a98u) == 0)) &&
                    ((*(uint8_t*)(v4 + 0x80123aafu) & 0x10) != 0))
                {
                    if ((*(uint8_t*)(v4 + 0x80123a26u) & 2) != 0)
                    {
                        *(uint8_t*)(v4 + 0x80123a26u) =
                            *(uint8_t*)(v4 + 0x80123a26u) & 0xfd;
                    }
                    v4 = core_fn_34(v4 + 0x80123a20u);
                    if (v4 != 0)
                    {
                        return;
                    }
                }
            }
            goto L0;
        }
        v5 = *arg0;
        if ((*(uint8_t*)(v5 + 4) >> 1 != 3) || (*(char*)(v5 + 5) != 0x13))
        {
            goto L0;
        }
        v3 =
            (uint32_t)*(uint16_t*)(v5 + 0x16) * entry_size(0x2b8) + 0x8012dc50u;
    }
    if (*(int*)(v3 + 0x50) != -1)
    {
        ram_12b804_s8 = 0x01;
        ram_12b808_s32 = *(int*)(v3 + 0x50);
        *(uint32_t*)(v3 + 0x50) = 0xffffffff;
    }
L0:
    rom_80071635((uint16_t*)arg0);
    if ((short)arg0[2] == 0x259)
    {
        if ((ram_12b83c_s8 == 0x01) && (ram_1259fc == 1))
        {
            ram_1259f0_u32 = 3;
        }
    }
    else if ((short)arg0[2] == 0x26f)
    {
        v5 = *arg0;
        if ((((v5 & 0x1f) == 0) || ((v5 & 0x1f) == 6)) &&
            (((ram_1250d0_u8 & 1) != 0 &&
                (((ram_1250d8 != 0 && ((v5 & 0x7f800) == 0)) &&
                    (v4 = (v5 >> 5 & 0xf) * entry_size(0x1ac),
                        (*(uint8_t*)(v4 + 0x80123a23u) & 4) == 0))))))
        {
            rom_80055205(0, ram_1250d8, *(uint16_t*)(v4 + 0x80123a20u));
            rom_800512a5(3, 0);
        }
    }
    if ((ram_12b804_s8 != 0) &&
        (((short)arg0[2] == 0x489 || ((short)arg0[2] == 0x480))))
    {
        hci_fn_26((uint32_t)*(uint16_t*)(*arg0 + 0x16));
    }
    if (ram_12b802 != 0)
    {
        ram_125dd5 = ram_125dd5 | 4;
    }
}
