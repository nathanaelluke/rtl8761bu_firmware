#include "rtl8761bu.h"

uint32_t radio_fn_01(void)
{
    int v0;
    uint32_t v1;
    uint32_t v2;
    uint16_t tmp0;

    reg_b000a013 = 0x80;
    v0 = rom_8000b821(0x7f, (uint8_t*)((int)&tmp0 + 1));
    if ((v0 != 0) && (v0 = rom_8000b821(0x7e, (uint8_t*)&tmp0), v0 != 0))
    {
        if ((tmp0 != 0xffff) && ((uint8_t)tmp0 <= (((uint8_t*)&(tmp0))[1])))
        {
            v2 = 2;
            while (true)
            {
                v1 = (int)(uint32_t)tmp0 >> (v2 * 5 & 0x1f) & 0x1f;
                if (v1 >> 4 == 0)
                {
                    return v1;
                }
                if (v2 == 0)
                {
                    break;
                }
                v2 = v2 - 1 & 0xff;
            }
        }
    }
    return 0xff;
}

void radio_fn_02(void)
{
    uint32_t v0;

    ram_12aed4 = (uint32_t)(uintptr_t)&hci_fn_35;
    ram_12ae8c = (uint32_t)(uintptr_t)&hci_fn_19;
    ram_12aec8 = (uint32_t)(uintptr_t)&hci_fn_32;
    ram_12aea4 = (uint32_t)(uintptr_t)&hci_fn_31;
    ram_12aebc = (uint32_t)(uintptr_t)&hci_fn_33;
    ram_12aeec = (uint32_t)(uintptr_t)&hci_fn_22;
    core_fn_24();
    ram_122518 = (uint32_t)(uintptr_t)&hci_fn_25;
    ram_1216e8 = (uint32_t)(uintptr_t)&hci_fn_15;
    rom_8003bd95(0x40, 0x01, 2);
    v0 = rom_8003bbf1(0x6b, 0x01);
    rom_8003bd95(0x6b, 0x01, v0 & 0x1fff | 0xa000);
    v0 = rom_8003bbf1(0x6c, 0x01);
    rom_8003bd95(0x6c, 0x01, v0 & 0xfff8 | 5);
    rom_8003bd95(0x40, 0x01, 0);
    ram_120dc0 = (uint32_t)(uintptr_t)&core_fn_08;
}

uint32_t radio_fn_03(int arg0, short arg1, int arg2, uint32_t* arg3, int* arg4)
{
    char v0;
    short v1;
    int v2;
    int v3;
    uint32_t v4;
    uint8_t* p0;
    uint8_t* p1;
    uint32_t v5;
    uint32_t v6;
    uint32_t v7;
    uint32_t v8;
    uint32_t buf0[20];
    short buf1[80];
    short buf2[80];
    short buf3[80];
    int tmp0;
    int tmp1;
    int tmp2;
    int tmp3;
    int tmp4;
    int tmp5;

    tmp0 = (int)arg1;
    v0 = *(char*)(arg0 + 0xd);
    if ((ram_122e04 & 8) != 0)
    {
        tmp5 = arg2;
        rom_80074fa9(5, 0xfa, 0x59b1, 0x1b86, 0, &g_patch_flags, 0);
        arg2 = tmp5;
    }
    if (*(int*)(arg0 + 0x1c) < 9)
    {
        rom_8000e98d(arg3, 0xff, 10);
        *(uint8_t*)((int)arg3 + 9) = 0x7f;
        *(uint8_t*)(arg0 + 0x18) = 0;
        *(uint32_t*)(arg0 + 0x14) = 0x20;
        *arg4 = 0x4f;
    }
    else
    {
        tmp3 =
            ((int)(short)*(char*)(arg0 + (uint32_t)*(uint8_t*)(arg0 + 10) + 4)
                << 0x17) >>
            0x10;
        tmp1 = ((*(char*)(arg0 + 0x10) * -0x10000 >> 0x10) << 0x17) >> 0x10;
        tmp4 = (int)*(char*)(arg0 + 0x11);
        rom_80077b2d(arg2, (int)buf3);
        v3 = 0;
        do
        {
            v1 = *(short*)(arg0 + (v3 + 0xc) * 2 + 8);
            buf2[v3] = (short)v3;
            v2 = v3 + 1;
            buf3[v3] = v0 * 0x80 * buf3[v3] + v1;
            v3 = v2;
        } while (v2 < 0x50);
        rom_800779d1(buf3, buf1, 0x50);
        if ((ram_122e04 & 8) != 0)
        {
            v3 = 0;
            do
            {
                v2 = v3 + 0x14;
                rom_80074fa9(
                    1,
                    0xfa,
                    0x59e0,
                    0x1b81,
                    0x15,
                    &g_patch_flags,
                    v3,
                    (int)*(short*)(arg0 + (v3 + 0xc) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0xd) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0xe) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0xf) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x10) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x11) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x12) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x13) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + v2 * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x15) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x16) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x17) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x18) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x19) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x1a) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x1b) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x1c) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x1d) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x1e) * 2 + 8) >> 7,
                    (int)*(short*)(arg0 + (v3 + 0x1f) * 2 + 8) >> 7);
                v3 = v2;
            } while (v2 < 0x50);
        }
        rom_80077ac5(buf1, buf2, 0, 0x4e);
        tmp2 = rom_80077989((int)buf1, 0x4f, 10);
        *arg4 = 0;
        v3 = 0x4e;
        do
        {
            if (tmp3 < tmp0 * 0x80 - (int)buf1[v3])
            {
                *arg4 = v3 + 1;
                break;
            }
            v3 = v3 + -1;
        } while (-1 < v3);
        if ((ram_122e04 & 8) != 0)
        {
            rom_80074fa9(
                1,
                0xfa,
                0x5a02,
                0x1b88,
                3,
                &g_patch_flags,
                tmp0,
                *arg4,
                (int)buf1[*arg4]);
        }
        v3 = 0x4e;
        do
        {
            if (buf1[v3] < tmp1)
            {
                v2 = v3 + 1;
                if ((v2 < 0x14) || (-tmp4 < tmp2))
                {
                    goto L0;
                }
                if (v2 < *arg4)
                {
                    *arg4 = v3 + -4;
                }
                else
                {
                    *arg4 = *arg4 + -5;
                }
                goto L1;
            }
            v3 = v3 + -1;
        } while (-1 < v3);
        v2 = 0;
    L0:
        *arg4 = 0x14;
    L1:
        v3 = rom_80077929(arg0, *arg4);
        *(char*)(arg0 + 0x18) = (char)v3;
        if ((ram_122e04 & 8) != 0)
        {
            tmp5 = 3;
            rom_80074fa9(
                4,
                0xfa,
                0x5a22,
                0x1b89,
                3,
                &g_patch_flags,
                v2,
                tmp2,
                tmp1);
            rom_80074fa9(
                4,
                0xfa,
                0x5a24,
                0x1b88,
                tmp5,
                &g_patch_flags,
                tmp0,
                *arg4,
                (int)buf1[*arg4]);
        }
        v3 = *arg4;
        if (v3 < 0x14)
        {
            v3 = 0x14;
        }
        *arg4 = v3;
        if (*(char*)(arg0 + 0xe) != 0)
        {
            *arg4 = (int)*(char*)(arg0 + 0xe);
        }
        rom_8000e98d(buf0, 0, 0x50);
        rom_8000e98d(arg3, 0, 10);
        for (v3 = 0; v3 < *arg4; v3 = v3 + 1)
        {
            *(uint8_t*)((int)buf0 + (int)buf2[v3]) = 1;
        }
        v3 = rom_800779a9((int)buf1, 0x4f, *arg4);
        *(short*)(arg0 + 0x1a) = (short)v3;
        if ((ram_122e04 & 8) != 0)
        {
            rom_80074fa9(3, 0xfa, 0x5a3f, 0x1b8a, 1, &g_patch_flags, v3);
        }
        rom_80077b05((int)buf0, (int)arg3);
        v4 = 0;
        do
        {
            p0 = (uint8_t*)(v4 + 0x80125658);
            p1 = (uint8_t*)((int)arg3 + v4);
            v4 = v4 + 1 & 0xff;
            *p1 = *p1 & *p0;
        } while (v4 < 10);
        v4 = radio_fn_60((int)arg3);
        if ((v4 & 0xff) < 0x14)
        {
            v8 = 0x14 - (v4 & 0xff) & 0xff;
            v3 = 0;
            for (v4 = 0; (v3 < (int)v8 && (v4 < 0x50)); v4 = v4 + 1 & 0xff)
            {
                v2 = (int)buf2[v4];
                v6 = v2 >> 3 & 0xff;
                v7 = 1 << (v2 % 8 & 0x1fU) & 0xff;
                v5 = *(uint8_t*)(v6 + 0x80125658) & v7;
                if ((v7 == v5) && ((*(uint8_t*)((int)arg3 + v6) & v5) == 0))
                {
                    *(uint8_t*)((int)buf0 + v2) = 1;
                    v3 = v3 + 1;
                }
            }
            rom_80077b05((int)buf0, (int)arg3);
            rom_80074fa9(2, 0xfa, 0x5a5d, 0x1b97, 1, &g_patch_flags, v8);
        }
        v4 = radio_fn_60((int)arg3);
        *arg4 = v4;
    }
    return 1;
}

uint32_t radio_fn_04(void)
{
    ram_12004c = 0;
    return 0;
}

void radio_fn_05(void)
{
}

uint32_t radio_fn_06(int arg0)
{
    uint8_t v0;
    uint8_t v1;
    uint32_t v2;
    uint16_t v3;
    int v4;
    uint16_t v5;
    uint16_t v6;
    uint16_t v7;

    ram_12b949 = 0;
    ram_12b94a_s8 = 0;
    ram_12b94e = 0xffff;
    ram_12b78e = 0xffff;
    ram_12b790 = 0xffff;
    ram_12b78c = 0xffff;
    v0 = *(uint8_t*)(arg0 + (uint32_t)*(uint8_t*)(arg0 + 2) + 2);
    for (v2 = 0; (int)v2 < (int)(*(uint8_t*)(arg0 + 2) - 2); v2 = v2 + 3 & 0xff)
    {
        v4 = arg0 + v2;
        v1 = *(uint8_t*)(v4 + 6);
        v3 = (*(uint8_t*)(v4 + 5) & 0xf) << 8 | (uint16_t)*(uint8_t*)(v4 + 4);
        ram_12b94a_s8 = (v1 >> 1 & 1) + ram_12b94a_s8;
        ram_12b949 = (v1 >> 4 & 1) + ram_12b949;
        v5 = v3;
        if ((v1 & 1) == 0)
        {
            v5 = ram_12b94e;
        }
        v6 = v3;
        if ((v1 >> 1 & 1) == 0)
        {
            v6 = ram_12b78c;
        }
        v7 = v3;
        if ((v1 >> 3 & 1) == 0)
        {
            v7 = ram_12b790;
        }
        if (((v1 >> 2 & 1) == 0) || ((char)v1 < 0))
        {
            v3 = ram_12b78e;
        }
        ram_12b78c = v6;
        ram_12b78e = v3;
        ram_12b790 = v7;
        ram_12b94e = v5;
    }
    ram_12b94b = v0 & 1;
    ram_12b794_u8 = v0 >> 2 & 1;
    ram_12b792 = v0 >> 3 & 1;
    ram_12b94c = v0 >> 5 & 1;
    ram_12b948 = v0 >> 6 & 1;
    ram_12b793 = v0 >> 1 & 1 | ram_12b94c | ram_12b948;
    return 0;
}

uint32_t radio_fn_07(short arg0, short arg1, short arg2)
{
    uint32_t v0;

    v0 = 0;
    do
    {
        if (((((int)(uint32_t)ram_12b7a4 >> (v0 & 0x1f) & 1U) != 0) &&
                ((arg1 == 0 ||
                    (*(short*)(v0 * 0x10 + 0x80109c08u) == arg1)))) &&
            ((arg2 == 0 || (*(short*)(v0 * 0x10 + 0x80109c0au) == arg2))))
        {
            if (arg0 == 0)
            {
                return v0;
            }
            if (*(short*)(v0 * 0x10 + 0x80109c04u) == arg0)
            {
                return v0;
            }
        }
        v0 = v0 + 1 & 0xff;
        if (0xf < v0)
        {
            return 0x10;
        }
    } while (true);
}

void radio_fn_08(short arg0, uint16_t* arg1, char arg2)
{
    uint32_t v0;
    int v1;
    int* p0;
    uint16_t v2;
    uint16_t v3;

    v2 = arg1[1];
    if (arg2 == 0)
    {
        v3 = 0;
    }
    else
    {
        v3 = v2;
        v2 = 0;
    }
    v0 = radio_fn_07(arg0, v2, v3);
    if (v0 < 0x10)
    {
        v1 = v0 * 0x10;
        if ((*(short*)(v1 + 0x80109c08u) != 0xff) &&
            (*(short*)(v1 + 0x80109c0au) != 0xff))
        {
            if ((*(uint16_t*)(v1 + 0x80109c06u) & 8) == 0)
            {
                if ((((*(uint16_t*)(v1 + 0x80109c06u) & 4) != 0) &&
                        (100 < *arg1)) &&
                    (p0 = (int*)(v0 * 0x10 + 0x80109c0cu),
                        *p0 = *p0 + 1,
                        arg2 == 0))
                {
                    *(uint16_t*)(v1 + 0x80109c06u) =
                        *(uint16_t*)(v1 + 0x80109c06u) | 0x80;
                }
            }
            else
            {
                *(int*)(v0 * 0x10 + 0x80109c10u) =
                    *(int*)(v0 * 0x10 + 0x80109c10u) + 1;
            }
        }
    }
}

void radio_fn_09(void)
{
    ram_12b7a4 = 0;
    rom_8000e98d((uint32_t*)0x80109c04, 0, 0x100);
    if (ram_109d04_s32 != -1)
    {
        rom_80009ac9(&ram_109d04_s32);
    }
    ram_109d0a = 0;
    ram_109e0b = 0;
    ram_109d08 = 500;
}

void radio_fn_10(void)
{
    ram_109d04_u32 = 0xffffffff;
    radio_fn_09();
}

void radio_fn_11(short arg0, int arg1, char arg2)
{
    uint16_t v0;
    uint32_t v1;
    int v2;
    int v3;
    short v4;
    uint16_t v5;
    short v6;

    v6 = *(short*)(arg1 + 10);
    if (arg2 == 0)
    {
        v4 = 0;
    }
    else
    {
        v4 = v6;
        v6 = 0;
    }
    v0 = rom_800789c1(*(uint16_t*)(arg1 + 8));
    v2 = ((uint32_t)(uint16_t)(v0));
    if (v2 == 0)
    {
        return;
    }
    v1 = radio_fn_07(arg0, v4, v6);
    if (v1 < 0x10)
    {
        ram_12b7a4 = ~(uint16_t)(1 << (v1 & 0x1f)) & ram_12b7a4;
    }
    v1 = rom_80078a45();
    if (v1 == 0x10)
    {
        return;
    }
    v0 = *(uint16_t*)(arg1 + 10);
    if (v2 == 0x108)
    {
        if (arg2 == 0)
        {
            v2 = 0x308;
        L0:
            v5 = 0xff;
            goto L1;
        }
    }
    else if (arg2 == 0)
    {
        goto L0;
    }
    v5 = v0;
    v0 = 0xff;
L1:
    v3 = v1 * 0x10;
    *(short*)(v3 + 0x80109c06u) = (short)v2;
    *(uint16_t*)(v3 + 0x80109c08u) = v5;
    *(short*)(v3 + 0x80109c04u) = arg0;
    *(uint16_t*)(v3 + 0x80109c0au) = v0;
    *(uint32_t*)(v1 * 0x10 + 0x80109c0cu) = 0;
    *(uint32_t*)(v1 * 0x10 + 0x80109c10u) = 0;
    rom_80074fa9(
        2,
        0xf9,
        0x30c,
        0x4c2c,
        6,
        &g_patch_flags,
        arg2,
        *(short*)(v3 + 0x80109c04u),
        *(uint16_t*)(v3 + 0x80109c06u),
        *(uint16_t*)(v3 + 0x80109c08u),
        *(uint16_t*)(v3 + 0x80109c0au),
        v1);
}

void radio_fn_12(void)
{
    uint16_t v0;
    uint16_t v1;
    uint32_t v2;
    int v3;
    uint16_t v4;
    uint32_t v5;
    uint32_t v6;
    uint8_t v7;

    struct
    {
        uint16_t opcode;
        uint8_t len;
        uint8_t payload[265];
    } __attribute__((packed)) pkt;

    rom_8000e98d((uint32_t*)&pkt.opcode, 0, 0x102);
    ram_109d0a = ram_109d0a & 0x7c;
    ram_109d08 = 500;
    v2 = 0;
    v4 = 0;
    v6 = 0;
    do
    {
        if (((((int)(uint32_t)ram_12b7a4 >> (v2 & 0x1f) & 1U) != 0) &&
                (*(short*)(v2 * 0x10 + 0x80109c08u) != 0xff)) &&
            (v5 = 1, *(short*)(v2 * 0x10 + 0x80109c0au) != 0xff))
        {
            for (; (v5 < v6 * 3 &&
                     (PACK_U16(pkt.payload[v5 + 1], pkt.payload[v5]) !=
                         *(short*)(v2 * 0x10 + 0x80109c04u)));
                v5 = v5 + 3 & 0xff)
            {
            }
            if (v6 * 3 <= v5)
            {
                v0 = *(uint16_t*)(v2 * 0x10 + 0x80109c04u);
                pkt.payload[v5] = (uint8_t)v0;
                pkt.payload[v5 + 1] = (uint8_t)((uint16_t)v0 >> 8);
                v6 = v6 + 1 & 0xff;
            }
            v1 = *(uint16_t*)(v2 * 0x10 + 0x80109c06u);
            if ((v1 & 0x10) != 0)
            {
                ram_109d0a = ram_109d0a | 2;
            }
            if ((v1 & 1) != 0)
            {
                ram_109d08 = 1000;
                ram_109d0a = ram_109d0a & 0x7b | 1;
            }
            if ((v1 & 0x200) != 0)
            {
                ram_109d0a = ram_109d0a | 0x80;
                v4 = v4 | 0x80;
            }
            pkt.payload[v5 + 2] = pkt.payload[v5 + 2] | (uint8_t)v1;
            v4 = v4 | v1 & 0xff;
        }
        v2 = v2 + 1 & 0xff;
    } while (v2 < 0x10);
    pkt.payload[0] = (uint8_t)v6;
    ram_109d0a = ram_109d0a & (uint8_t)v4;
    pkt.payload[v6 * 3 + 1] = ram_109d0a;
    pkt.opcode = 0xfc19;
    v2 = v6 * 3 + 2;
    v6 = v2 & 0xff;
    v7 = (uint8_t)v2;
    pkt.len = v7;
    if ((ram_109e0b != v6) ||
        (v3 = rom_800092e4(
             (uint8_t*)0x80109d0c,
             pkt.payload,
             (uint32_t)ram_109e0b),
            v3 != 0))
    {
        ram_109e0b = v7;
        rom_8000e85d((uint32_t*)0x80109d0c, (uint32_t*)pkt.payload, v6);
        hci_fn_29((int)&pkt);
    }
}

void radio_fn_13(int arg0)
{
    short v0;
    uint32_t v1;
    int v2;
    uint16_t v3;
    uint32_t v4;

    v0 = (short)read_u16_unaligned((uintptr_t)(arg0 + 3));
    v1 = rom_80009104();
    v4 = 0;
    do
    {
        if (((((int)(uint32_t)ram_12b7a4 >> (v4 & 0x1f) & 1U) != 0) &&
                (v2 = v4 * 0x10, *(short*)(v2 + 0x80109c04u) == v0)) &&
            (v3 = *(uint16_t*)(v2 + 0x80109c06u), (v3 & 2) != 0))
        {
            if ((*(char*)(arg0 + 5) == 0x02) || (*(char*)(arg0 + 5) == 0x04))
            {
                if (*(uint16_t*)(arg0 + 6) < 0x3c)
                {
                    v3 = v3 | 0x10;
                }
                else
                {
                    v3 = v3 & 0xffef;
                }
                *(uint16_t*)(v4 * 0x10 + 0x80109c06u) = v3;
            }
            else
            {
                *(uint16_t*)(v2 + 0x80109c06u) = v3 & 0xffef;
            }
            radio_fn_12();
        }
        v4 = v4 + 1 & 0xff;
    } while (v4 < 0x10);
    rom_80009120(v1);
}

void radio_fn_14(void)
{
    uint16_t v0;
    uint16_t v1;
    bool v2;
    uint32_t v3;
    int v4;
    int v5;
    uint32_t v6;
    uint8_t v7;
    uint32_t v8;
    uint32_t v9;

    v8 = 0;
    v3 = rom_80009104();
    v7 = ram_109d0a & 0x73;
    v2 = false;
    do
    {
        if (((int)(uint32_t)ram_12b7a4 >> (v8 & 0x1f) & 1U) != 0)
        {
            v5 = v8 * 0x10;
            v0 = *(uint16_t*)(v5 + 0x80109c06u);
            if ((v0 & 0xc) != 0)
            {
                if (((v0 & 4) == 0) || ((ram_109d0a & 1) != 0))
                {
                    if ((v0 & 8) != 0)
                    {
                        v4 = *(int*)(v8 * 0x10 + 0x80109c10u);
                        if (5 < v4)
                        {
                            v7 = v7 | 8;
                            v9 = 0x89;
                            v1 = *(uint16_t*)(v8 * 0x10 + 0x80109c04u);
                            v6 = 0x440;
                            goto L0;
                        }
                    }
                }
                else
                {
                    v4 = *(int*)(v5 + 0x80109c0cu);
                    if (0 < v4)
                    {
                        v7 = v7 | 4;
                        v9 = 0x49;
                        v1 = *(uint16_t*)(v5 + 0x80109c04u);
                        v6 = 0x438;
                    L0:
                        rom_80074fa9(
                            3,
                            0xf9,
                            v6,
                            0x23ae,
                            3,
                            &g_patch_flags,
                            v9,
                            v1,
                            v4);
                    }
                }
                if (((*(uint16_t*)(v8 * 0x10 + 0x80109c06u) & 0x80) != 0) &&
                    ((v7 & 4) != 0))
                {
                    v7 = v7 | 0x80;
                }
                *(uint32_t*)(v8 * 0x10 + 0x80109c0cu) = 0;
                *(uint32_t*)(v8 * 0x10 + 0x80109c10u) = 0;
                v2 = true;
            }
        }
        v8 = v8 + 1 & 0xff;
        if (0xf < v8)
        {
            if (ram_109d0a != v7)
            {
                ram_109d0a = v7;
                radio_fn_12();
            }
            if (v2)
            {
                rom_80009a6d(ram_109d04_u32, (uint32_t)ram_109d08);
            }
            else
            {
                rom_80009ac9(&ram_109d04_u32);
            }
            rom_80009120(v3);
            return;
        }
    } while (true);
}

void radio_fn_15(int arg0)
{
    short v0;
    bool v1;
    uint32_t v2;
    uint32_t v3;
    int v4;

    v0 = (short)read_u16_unaligned((uintptr_t)(arg0 + 3));
    v2 = rom_80009104();
    v3 = 0;
    v1 = false;
    do
    {
        if (((int)(uint32_t)ram_12b7a4 >> (v3 & 0x1f) & 1U) != 0)
        {
            v4 = v3 * 0x10;
            if (*(short*)(v4 + 0x80109c04u) == v0)
            {
                if ((*(short*)(v4 + 0x80109c08u) != 0xff) &&
                    (*(short*)(v4 + 0x80109c0au) != 0xff))
                {
                    v1 = true;
                }
                ram_12b7a4 = ~(uint16_t)(1 << (v3 & 0x1f)) & ram_12b7a4;
            }
        }
        v3 = v3 + 1 & 0xff;
    } while (v3 < 0x10);
    if (v1)
    {
        radio_fn_12();
    }
    rom_80009120(v2);
}

uint32_t radio_fn_16(uint16_t arg0, uint16_t arg1)
{
    uint32_t v0;
    uint32_t* p0;

    v0 = rom_80078a45();
    if (v0 < 0x10)
    {
        p0 = (uint32_t*)(v0 * 0x10 + 0x80109c04u);
        rom_8000e98d(p0, 0, 0x10);
        *(uint16_t*)p0 = arg0;
        *(uint16_t*)(v0 * 0x10 + 0x80109c06u) = arg1;
        radio_fn_12();
    }
    return v0;
}

void radio_fn_17(int arg0, char arg1)
{
    uint8_t v0;
    uint8_t v1;
    uint32_t v2;
    uint32_t v3;
    int v4;
    uint16_t v5;

    v2 = rom_80009104();
    if (arg1 == 0x01)
    {
        v3 = radio_fn_16(read_u16_unaligned(arg0 + 4), 2);
        if (0xf < v3)
        {
            goto L0;
        }
        if (*(char*)(arg0 + 2) == 0x01)
        {
            v0 = *(uint8_t*)(arg0 + 0xf);
            v1 = *(uint8_t*)(arg0 + 0xe);
        }
        else
        {
            v0 = *(uint8_t*)(arg0 + 0x1a);
            v1 = *(uint8_t*)(arg0 + 0x19);
        }
        v5 = PACK_U16(v0, v1);
    }
    else
    {
        v3 = radio_fn_07(read_u16_unaligned(arg0 + 4), 0, 0);
        if (0xf < v3)
        {
            goto L0;
        }
        v5 = *(uint16_t*)(arg0 + 6);
    }
    v4 = v3 * 0x10;
    if (v5 < 0x3c)
    {
        v5 = *(uint16_t*)(v4 + 0x80109c06u) | 0x10;
    }
    else
    {
        v5 = *(uint16_t*)(v4 + 0x80109c06u) & 0xffef;
    }
    *(uint16_t*)(v4 + 0x80109c06u) = v5;
    radio_fn_12();
L0:
    rom_80009120(v2);
}

void radio_fn_18(short arg0, int arg1, char arg2)
{
    uint32_t v0;
    short v1;
    short v2;

    v1 = *(short*)(arg1 + 10);
    v2 = *(short*)(arg1 + 8);
    if (arg2 == 0)
    {
        v1 = *(short*)(arg1 + 8);
        v2 = *(short*)(arg1 + 10);
    }
    v0 = radio_fn_07(arg0, v1, v2);
    if (v0 != 0x10)
    {
        rom_80074fa9(
            2,
            0xf9,
            0x369,
            0x4c2e,
            5,
            &g_patch_flags,
            arg2,
            arg0,
            *(uint16_t*)(v0 * 0x10 + 0x80109c06u),
            v1,
            v2);
        ram_12b7a4 = ~(uint16_t)(1 << (v0 & 0x1f)) & ram_12b7a4;
        radio_fn_12();
    }
}

void radio_fn_19(short arg0, int arg1, char arg2, short arg3)
{
    uint16_t v0;
    uint16_t v1;
    uint32_t v2;
    short v3;
    short v4;
    int v5;

    v3 = *(short*)(arg1 + 10);
    v4 = 0;
    if (arg2 == 0)
    {
        v3 = 0;
        v4 = *(short*)(arg1 + 10);
    }
    v2 = radio_fn_07(arg0, v4, v3);
    rom_80074fa9(5, 0xf9, 0x323, 0x23ae, 3, &g_patch_flags, v2, v4, v3);
    if (v2 != 0x10)
    {
        if (arg3 == 0)
        {
            v1 = *(uint16_t*)(arg1 + 8);
            v0 = *(uint16_t*)(arg1 + 10);
            if (arg2 == 0)
            {
                v1 = *(uint16_t*)(arg1 + 10);
                v0 = *(uint16_t*)(arg1 + 8);
            }
            v5 = v2 * 0x10;
            *(uint16_t*)(v5 + 0x80109c08u) = v1;
            *(uint16_t*)(v5 + 0x80109c0au) = v0;
            rom_80074fa9(
                2,
                0xf9,
                0x33b,
                0x4c2d,
                5,
                &g_patch_flags,
                arg2,
                *(uint16_t*)(v5 + 0x80109c04u),
                *(uint16_t*)(v5 + 0x80109c06u),
                *(uint16_t*)(v5 + 0x80109c08u),
                v0);
            if ((*(uint16_t*)(v5 + 0x80109c06u) & 0xc) != 0)
            {
                if (ram_109d04_s32 == -1)
                {
                    rom_80009b1d(
                        0,
                        &ram_109d04_s32,
                        (uint32_t)(uintptr_t)&radio_fn_14,
                        0,
                        0);
                    rom_80009a6d(ram_109d04_s32, (uint32_t)ram_109d08);
                }
            }
            radio_fn_12();
        }
        else
        {
            ram_12b7a4 = ~(uint16_t)(1 << (v2 & 0x1f)) & ram_12b7a4;
        }
    }
}

void radio_fn_20(uint16_t* arg0, char arg1)
{
    char v0;
    uint32_t v1;
    rom_fn_t p0;
    uint16_t v2;

    if (arg0 == (uint16_t*)0x0)
    {
        return;
    }
    if ((((uint8_t*)arg0)[1] & 0x30) == 0x10)
    {
        return;
    }
    v1 = rom_80009104();
    if (arg0[3] == 1)
    {
        v0 = (char)arg0[4];
        if (v0 == 0x03)
        {
            if (arg0[8] == 0)
            {
                radio_fn_19(*arg0 & 0xfff, (int)(arg0 + 2), arg1, arg0[8]);
            }
            goto L0;
        }
        if (v0 == 0x06)
        {
            v2 = *arg0 & 0xfff;
            p0 = (rom_fn_t)radio_fn_18;
        }
        else
        {
            if (v0 != 0x02)
            {
                goto L0;
            }
            v2 = *arg0 & 0xfff;
            p0 = (rom_fn_t)radio_fn_11;
        }
    }
    else
    {
        v2 = *arg0 & 0xfff;
        p0 = (rom_fn_t)radio_fn_08;
    }
    (*p0)(v2, (int)(arg0 + 2), arg1);
L0:
    rom_80009120(v1);
}

bool radio_fn_21(int arg0, int arg1, uint32_t arg2)
{
    uint32_t v0;
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t v4;
    uint32_t v5;
    uint32_t v6;
    uint32_t v7;
    uint32_t v8;
    uint32_t lo_val = 0;

    v7 = 0;
    v1 = 0;
    v8 = 0;
    do
    {
        if ((arg2 & 0xff) <= v7)
        {
            if (v1 == 0)
            {
                trap(7);
            }
            else
            {
                lo_val = (v8 << 8) / v1;
            }
            if ((ram_122e04 & 8) != 0)
            {
                rom_80074fa9(
                    5,
                    0xf7,
                    0x1a9,
                    0x1b91,
                    1,
                    &g_patch_flags,
                    lo_val & 0xffff);
            }
            return 0x28 < (lo_val & 0xffff);
        }
        v0 = 0;
        v6 = 0;
        v2 = 0;
        v3 = 0;
        do
        {
            v4 = v0 + v7;
            if ((arg2 & 0xff) <= v4)
            {
                break;
            }
            v5 = v0 << 3;
            v3 = v3 |
                (uint32_t)(*(uint8_t*)(arg1 + v4) ^ *(uint8_t*)(arg0 + v4))
                    << (v5 & 0x1f);
            v2 = v2 | (uint32_t)*(uint8_t*)(arg1 + v4) << (v5 & 0x1f);
            v6 = v6 | (uint32_t)*(uint8_t*)(arg0 + v4) << (v5 & 0x1f);
            v0 = v0 + 1 & 0xff;
        } while (v0 < 4);
        v3 = v3 - (v3 >> 1 & 0x55555555);
        v0 = (v3 >> 2 & 0x33333333) + (v3 & 0x33333333);
        v3 = v2 - (v2 >> 1 & 0x55555555);
        v3 = (v3 >> 2 & 0x33333333) + (v3 & 0x33333333);
        lo_val = ((v3 >> 4) + v3 & 0xf0f0f0f) * 0x1010101;
        v8 = v8 + (((v0 >> 4) + v0 & 0xf0f0f0f) * 0x1010101 >> 0x18) & 0xff;
        v1 = v1 + (lo_val >> 0x18) & 0xff;
        if ((ram_122e04 & 8) != 0)
        {
            rom_80074fa9(
                5,
                0xf7,
                0x19e,
                0x1b90,
                6,
                &g_patch_flags,
                v7,
                v6,
                v7,
                v2,
                v8,
                v1);
        }
        v7 = v7 + 4 & 0xff;
    } while (true);
}

uint8_t radio_fn_22(uint32_t arg0)
{
    int v0;
    uint32_t v1;
    short v2;
    int v3;
    uint32_t v4;
    uint8_t buf0[4];
    uint32_t tmp0;
    uint32_t buf1[2];
    uint32_t tmp1;
    int tmp2;
    int tmp3;

    v4 = arg0 & 0xffff;
    v0 = v4 * entry_size(0x2b8);
    v2 = rom_8006ae21(*(uint8_t*)(v0 + 0x8012dd1cu));
    tmp2 = ((uint32_t)(uint16_t)(v2));
    tmp1 = (uint32_t)*(uint16_t*)(v0 + 0x8012dcd2u);
    if (*(char*)(v0 + 0x8012de93u) != 0)
    {
        *(uint8_t*)(v0 + 0x8012de93u) = 0;
    }
    buf1[0] = tmp1 * 6;
    if (0xf0 < buf1[0])
    {
        buf1[0] = 0xf0;
    }
    if (*(char*)(v0 + 0x8012de56u) == 0x01)
    {
        v1 = (uint32_t)*(uint16_t*)(v0 + 0x8012dce4u) * 3;
        if (buf1[0] < v1)
        {
            buf1[0] = v1;
        }
        if (*(char*)(v0 + 0x8012deecu) == 0x03)
        {
            v1 = (uint32_t)*(uint16_t*)(v0 + 0x8012deeau) * 3;
            if (buf1[0] < v1)
            {
                buf1[0] = v1;
            }
            v1 = (uint32_t)*(uint16_t*)(v0 + 0x8012dee6u) *
                (uint32_t)*(uint16_t*)(v0 + 0x8012dce4u) * 3;
            if (buf1[0] < v1)
            {
                buf1[0] = v1;
            }
        }
    }
    if (buf1[0] < 0x60)
    {
        buf1[0] = 0x60;
    }
    if ((hook_1213b8 == (rom_fn_t)0x0) ||
        (v3 = (*hook_1213b8)(buf0, v4, buf1), v3 == 0))
    {
        rom_80035069();
        rom_80034a25(&tmp0, *(uint8_t*)(v0 + 0x8012dd1cu));
        tmp0 = tmp0 >> 1;
        tmp3 = tmp0 + buf1[0];
        *(uint32_t*)(v0 + 0x8012dca4u) = tmp3 + 1U & 0x7fffffe;
        buf1[0] = buf1[0] * 5 >> 3;
        rom_80009b1d(0, (int*)(v0 + 0x8012dca0u), 0x80063b49, v4, 0);
        rom_80009a6d(*(uint32_t*)(v0 + 0x8012dca0u), buf1[0]);
        rom_80074fa9(
            0,
            0xf7,
            0x3b5,
            0x87,
            4,
            &g_patch_flags,
            buf1[0],
            tmp3,
            tmp2 + 1,
            tmp1);
        buf0[0] = 0;
    }
    return buf0[0];
}

void radio_fn_23(char arg0, uint32_t arg1, char arg2)
{
    int v0;
    int v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t v4;
    uint32_t v5;
    uint32_t v6;
    uint32_t v7;

    v6 = arg1 & 0xffff;
    if ((ram_125dd5 & 8) != 0)
    {
        v0 = v6 * entry_size(0x2b8);
        if ((arg0 == 0) || (*(int*)(v0 + 0x8012dca0u) == -1))
        {
            if ((*(int*)(v0 + 0x8012dc98u) != -1) &&
                ((v1 = (*hook_120494)(),
                    (uint32_t)(v1 - *(int*)(v0 + 0x8012dc98u)) < 0xc80 &&
                        (rom_80074fa9(
                             6,
                             0xf7,
                             0x3e5,
                             0x674,
                             0,
                             &g_patch_flags,
                             0),
                            arg2 == 0))))
            {
                return;
            }
            if ((*(uint8_t*)(v0 + 0x8012dd37u) & 8) == 0)
            {
                return;
            }
            if (*(char*)(v0 + 0x8012de65u) == 0x01)
            {
                v7 = 1;
                v3 = 2;
                v4 = 0x3f9;
                v5 = 0x17a2;
            }
            else
            {
                if ((arg0 == 0x01) && (*(char*)(v0 + 0x8012de69u) == 0x01))
                {
                    v2 = 0;
                    do
                    {
                        v1 = v0 + 0x8012dc50u + v2;
                        if (*(char*)(v1 + 0x224) != *(char*)(v1 + 0x21a))
                        {
                            break;
                        }
                        v2 = v2 + 1 & 0xff;
                    } while (v2 < 10);
                    if (v2 == 10)
                    {
                        return;
                    }
                }
                if (((ram_1200ea_u8 & 4) == 0) || ((ram_1255d5 & 1) == 0))
                {
                    v2 = rom_80042db9(
                        (uint32_t)*(uint8_t*)(v0 + 0x8012dd27u),
                        (uint32_t)*(uint8_t*)(v0 + 0x8012dd1cu));
                    if (*(char*)(v2 + 0x80120d98) == 0)
                    {
                        radio_fn_22(v6);
                        rom_80063365(v6, arg0);
                        return;
                    }
                    rom_80074fa9(
                        2,
                        0xf7,
                        0x427,
                        0x124e,
                        4,
                        &g_patch_flags,
                        v6,
                        0x3c,
                        0,
                        *(char*)(v2 + 0x80120d98));
                    return;
                }
                v7 = 1;
                v3 = 2;
                v4 = 0x41b;
                v5 = 0x1249;
            }
        }
        else
        {
            v7 = 0;
            v6 = 0;
            v3 = 0;
            v4 = 0x3d2;
            v5 = 0x80;
        }
        rom_80074fa9(v3, 0xf7, v4, v5, v7, &g_patch_flags, v6);
    }
}

uint16_t radio_fn_24(void)
{
    uint16_t v0;

    v0 = 0;
    if ((ram_12b978 & 1) == 0)
    {
        v0 = rom_80064321();
    }
    return v0;
}

int radio_fn_25(short* arg0)
{
    int v0;
    int v1;

    v0 = (*hook_120a0c)();
    v1 = rom_80049551(arg0);
    if ((((v1 == 0) && (v0 == 1)) && (ram_121469 != 0)) &&
        ((ram_120199 & 1) != 0))
    {
        rom_800645a1();
    }
    return v1;
}

void radio_fn_26(void)
{
    rom_8000e85d(ptr_12b968, (uint32_t*)rom_data_8007acfc, 5);
    rom_8000e85d(ptr_12b96c, (uint32_t*)rom_data_8007acfc, 5);
    rom_8000e85d(ptr_12b964, (uint32_t*)rom_data_8007acfc, 5);
    rom_8000e85d(ptr_12b970, (uint32_t*)rom_data_8007acfc, 5);
    rom_8000e85d(ptr_12b974, (uint32_t*)rom_data_8007acf0, 10);
    rom_8000e85d(ptr_12b954, (uint32_t*)rom_data_8007acf0, 10);
    rom_8000e85d(ptr_12b958, (uint32_t*)rom_data_8007acf0, 10);
    rom_8000e85d(ptr_12b950, (uint32_t*)rom_data_8007acf0, 10);
    rom_8000e85d(ptr_12b95c, (uint32_t*)rom_data_8007acf0, 10);
    rom_8000e85d(ptr_12b960, (uint32_t*)rom_data_8007acf0, 10);
}

uint32_t radio_fn_27(char* arg0)
{
    uint8_t afh_buf[5];
    char* tmp0;

    tmp0 = arg0;
    rom_80063f71();
    rom_80074fa9(
        3,
        0xf7,
        0x2a4,
        0x688,
        10,
        &g_patch_flags,
        ram_125658,
        ram_125659,
        ram_12565a,
        ram_12565b,
        ram_12565c,
        ram_12565d,
        ram_12565e,
        ram_12565f,
        ram_125660,
        ram_125661);
    afh_buf[0] = 0;
    afh_buf[1] = 0;
    afh_buf[2] = 0;
    afh_buf[3] = 0;
    afh_buf[4] = 0;
    rom_800643a1((int)afh_buf, ram_12b958_s32);
    rom_8000e85d(ptr_12b96c, (uint32_t*)afh_buf, 5);
    if ((*tmp0 == 0x01) || (*tmp0 == 0))
    {
        rom_80066c3d();
    }
    if (ram_1209f0 == -1)
    {
        rom_80009b1d(0, &ram_1209f0, 0x80066d9d, 0, ram_1209f4);
        rom_80009a6d(ram_1209f0, ram_1209f4);
    }
    return 1;
}

uint32_t radio_fn_28(uint32_t* arg0, uint32_t arg1, char arg2)
{
    uint8_t v0;
    char v1;
    uint32_t v2;

    v2 = 0;
    if (ram_1255e8 == 0)
    {
        do
        {
            v0 = rom_data_8007acf0[v2];
            *(uint8_t*)(ram_12b950_s32 + v2) = v0;
            *(uint8_t*)((int)ptr_12b95c + v2) = v0;
            v2 = v2 + 1 & 0xff;
        } while (v2 < 10);
        ram_1255ea = 1;
        ram_1255ec = 1;
    }
    else
    {
        do
        {
            *(uint8_t*)((int)ptr_12b95c + v2) = rom_data_8007acf0[v2];
            *(uint8_t*)((int)ptr_12b95c + v2) =
                *(uint8_t*)((int)ptr_12b95c + v2) &
                *(uint8_t*)(ram_12b950_s32 + v2);
            *(uint8_t*)((int)ptr_12b95c + v2) = *(uint8_t*)(v2 + 0x80125658) &
                *(uint8_t*)((int)ptr_12b95c + v2);
            v2 = v2 + 1 & 0xff;
        } while (v2 < 10);
        v1 = rom_800642e9((int)ptr_12b95c, 0);
        if (((uint32_t)(uint8_t)(v1)) < 0x14)
        {
            rom_8000e85d(ptr_12b95c, (uint32_t*)0x80125658, 10);
        }
    }
    rom_8000e85d(arg0, ptr_12b95c, 10);
    ram_1255e8 = 1;
    if (arg2 == 0x01)
    {
        rom_800645a1();
    }
    return 1;
}

uint32_t radio_fn_29(void)
{
    uint8_t v0;
    char v1;
    bool v2;
    uint32_t v3;

    v3 = 0;
    if (ram_1255e9 == 0)
    {
        do
        {
            v0 = rom_data_8007acfc[v3];
            *(uint8_t*)(ram_12b964_s32 + v3) = v0;
            *(uint8_t*)((int)ptr_12b970 + v3) = v0;
            v3 = v3 + 1 & 0xff;
        } while (v3 < 5);
        ram_1255ea = 1;
        ram_1255ec = 1;
    }
    else
    {
        do
        {
            *(uint8_t*)((int)ptr_12b970 + v3) = rom_data_8007acfc[v3];
            *(uint8_t*)((int)ptr_12b970 + v3) =
                *(uint8_t*)((int)ptr_12b970 + v3) &
                *(uint8_t*)(ram_12b964_s32 + v3);
            *(uint8_t*)((int)ptr_12b970 + v3) =
                *(uint8_t*)((int)ptr_12b970 + v3) &
                *(uint8_t*)((int)ptr_12b968 + v3);
            *(uint8_t*)((int)ptr_12b970 + v3) =
                *(uint8_t*)((int)ptr_12b970 + v3) &
                *(uint8_t*)(ram_12b96c_s32 + v3);
            v3 = v3 + 1 & 0xff;
        } while (v3 < 5);
        v1 = rom_800642e9((int)ptr_12b970, 0x01);
        if (((uint32_t)(uint8_t)(v1)) < 2)
        {
            rom_8000e85d(ptr_12b970, ptr_12b968, 5);
        }
    }
    if ((ram_1255e9 != 0) &&
        (v2 = radio_fn_21(-0x7feda6f4, (int)ptr_12b970, 5),
            ((uint32_t)(uint8_t)(v2)) == 0))
    {
        ram_12b98e = ram_12b98e + 1;
        rom_80074fa9(5, 0xf7, 0x261, 0x1b93, 1, &g_patch_flags, ram_12b98e);
        ram_1255e9 = 1;
        return 1;
    }
    ram_12b98e = 0;
    rom_80074fa9(5, 0xf7, 0x24f, 0x1b95, 1, &g_patch_flags, 0);
    if ((ram_124ca4 & 1) != 0)
    {
        rom_80064445(ptr_12b970, 0x02);
    }
    rom_8000e85d((uint32_t*)0x8012590c, ptr_12b970, 5);
    ram_1255e9 = 1;
    return 1;
}

void radio_fn_30(void)
{
    ram_120cb8 = (uint32_t)(uintptr_t)&radio_fn_58;
    radio_fn_54();
}

void radio_fn_31(uint32_t arg0)
{
    uint16_t v0;
    uint32_t v1;
    uint32_t v2;
    uint8_t v3;
    uint32_t v4;
    uint8_t buf0[4];
    uint8_t buf1[4];
    uint32_t tmp0;
    uint32_t* tmp1;

    v2 = 0;
    do
    {
        v4 = (int)(arg0 & 0xffff) >> ((v2 & 7) << 2) & 0xf;
        v3 = (uint8_t)v4;
        if (v4 >> 3 != 0)
        {
            v3 = v3 ^ 0xf0;
        }
        buf0[v2] = v3;
        v2 = v2 + 1 & 0xff;
    } while (v2 < 4);
    if (ram_12b990_s8 == 0x01)
    {
        v2 = ram_1233ca >> 2 & 0x3e;
        v3 = ram_1233ca & 3;
        ram_1233ca = v3 | (uint8_t)(v2 << 2);
        if (((((char)buf0[0] < 0x03) && ((char)buf0[1] < 0x03)) &&
                ((char)buf0[2] < 0x03)) &&
            ((char)buf0[3] < 0x03))
        {
            ram_1233ca = v3 | (uint8_t)((v2 | 1) << 2);
        }
    }
    v2 = 0;
    v0 = (*hook_12066c)(0x10);
    (*hook_120670)(0x10, v0 | 0x40);
    do
    {
        v4 = (*hook_12066c)(0x11);
        (*hook_120670)(0x11, v2 & 3 | v4 & 0xfffc);
        v4 = (uint32_t)(char)buf0[v2];
        if ((ram_12b990_s8 == 0x01) && ((ram_1233ca >> 2 & 1) != 0))
        {
            v4 = (int)((v4 + 2) * 0x1000000) >> 0x18;
        }
        if (v4 == 7)
        {
            v4 = 6;
        }
        tmp1 = (uint32_t*)0x8012066c;
        v1 = (*hook_12066c)(0x12);
        tmp0 = 0xff;
        (*hook_120670)(
            0x12,
            (((int)(v4 & 0xe) >> 1) + (v4 & 1)) * 0x2000 & 0xffff |
                v1 & 0x1fff);
        v2 = v2 + 1 & tmp0;
    } while (v2 < 4);
    v2 = (*(rom_fn_t)*tmp1)(0x10);
    (*hook_120670)(0x10, v2 & 0xffbf);
    v2 = 0;
    do
    {
        v3 = buf0[v2];
        if (v3 == 7)
        {
            v3 = 0;
        }
        if ((v3 & 1) == 0)
        {
            v3 = 5;
        }
        else
        {
            v3 = 4;
        }
        buf1[v2] = v3;
        v2 = v2 + 1 & 0xff;
    } while (v2 < 4);
    v2 = (*hook_120674)(3, 0x59, 1);
    (*hook_120678)(
        3,
        0x59,
        1,
        v2 & 0xf000 |
            ((uint32_t)buf1[3] << 9 | (uint32_t)buf1[2] << 6) & 0xfff |
            (uint32_t)buf1[0] | (uint32_t)buf1[1] << 3);
}

void radio_fn_32(void)
{
    uint16_t v0;

    if ((ram_1202e8 & 4) == 0)
    {
        v0 = 0;
        if ((ram_1234b5 & 1) == 0)
        {
            goto L0;
        }
        v0 = ram_1234e0;
    }
    else
    {
        v0 = ram_1202ea;
    }
    ram_12b990_u8 = 1;
L0:
    radio_fn_31((uint32_t)v0);
}

void radio_fn_33(uint8_t* arg0)
{
    uint8_t v0;
    uint8_t v1;

    v1 = ram_1233a4;
    v0 = ram_1233a3;
    if ((ram_1233ca >> 2 & 1) != 0)
    {
        *arg0 = *arg0 - 2;
    }
    if (v0 < *arg0)
    {
        *arg0 = v0;
        return;
    }
    if (*arg0 < v1)
    {
        *arg0 = v1;
    }
}

void radio_fn_34(void)
{
    (*hook_1205b4)(ram_123440, ram_123444);
}

int radio_fn_35(void)
{
    int v0;
    uint32_t v1;
    int v2;

    v0 = (*hook_120610)(ram_120478);
    if (((ram_1202e8 & 2) == 0) || (v1 = (uint32_t)ram_1202fc, v1 == 0xff))
    {
        v1 = (uint32_t)ram_120478 << 2;
    }
    v2 = (int)((v0 * (uint32_t)ram_1234ac - (v1 * v0 >> 2)) * 0x10000) >> 0x10;
    v0 = (int)(short)((v2 * 0x506 + -0xd94) / 10000);
    if (1999 < v2)
    {
        v0 = (v0 + 0x41) * 0x10000 >> 0x10;
    }
    return (int)(char)(v0 / 100);
}

int radio_fn_36(void)
{
    int v0;

    if ((ram_1202e8 & 2) != 0)
    {
        return (int)ram_1202e9;
    }
    v0 = 0;
    if ((ram_1234b4_u8 & 0x40) != 0)
    {
        v0 = (int)ram_1234db;
    }
    return v0;
}

void radio_fn_37(uint32_t arg0)
{
    uint32_t v0;

    v0 = (*hook_12066c)(0x23);
    (*hook_120670)(0x23, v0 & 0xff1f | (arg0 & 7) << 5);
}

void radio_fn_38(void)
{
    if ((ram_1234b5 & 0x40) != 0)
    {
        radio_fn_37((uint32_t)ram_1234e4);
    }
}

void radio_fn_39(void)
{
    rom_fn_t p0;
    uint32_t v0;

    p0 = hook_12063c;
    if (ram_120476 != 0)
    {
        v0 = (*hook_120644)();
        (*p0)(v0);
    }
    p0 = hook_120640;
    if (ram_120477 != 0)
    {
        v0 = (*hook_120644)();
        (*p0)(v0);
    }
}

void radio_fn_40(void)
{
    uint32_t v0;

    if ((ram_1202e8 & 0x20) != 0)
    {
        v0 = (*hook_120674)(6, 0x4a, 1);
        (*hook_120678)(
            6,
            0x4a,
            1,
            v0 & 0xff0f | ((ram_1202e8 >> 3 & 3) + 1) * 0x10);
    }
}

void radio_fn_41(void)
{
    rom_80039449();
    ptr_123430 = tbl_rf_2;
    ram_123434 = 6;
    ptr_1233d8 = tbl_rf_0;
    ram_1233dc = 0x168;
    ptr_123410 = tbl_rf_1;
    ram_123414 = 0x6c;
    ptr_123458 = tbl_rf_3;
    ptr_123418 = tbl_rf_4;
    ram_12341c = 0x10;
    ram_12345c = 0x3c;
    ram_1234ae = 0x23;
    ram_1234b0 = 0x9e1;
    if (ram_1202f0 == 0x50)
    {
        ram_1202f0 = 0x3c;
        ram_1202f1 = 0x43;
        ram_1202f2 = 0x43;
        ram_1202f3 = 0x3c;
        ram_1202f4 = 0x3c;
        ram_1202f7 = 0x3c;
    }
    if ((ram_1202e8 & 0x40) == 0)
    {
        ram_1202f4 = ram_1202f3;
        ram_1202f5 = ram_1202f3;
        ram_1202f6 = ram_1202f3;
        ram_1202f7 = ram_1202f3;
    }
    ram_1233a7 = 0x80;
    ram_1233d0 = ram_1233d0 | 8;
}

void radio_fn_42(void)
{
    rom_80039519((uint8_t)ram_1230d3);
}

void radio_fn_43(void)
{
    ram_1234ac = (*hook_12066c)(4);
    ram_1234ac = ram_1234ac & 0x3f;
    if ((ram_1233ca & 2) != 0)
    {
        rom_80074fa9(5, 0xfd, 0x3e6, 0x4e55, 1, &g_patch_flags, ram_1234ac);
    }
}

void radio_fn_44(int arg0)
{
    char v0;
    uint16_t v1;
    int v2;
    uint32_t v3;

    v1 = (*hook_12066c)(0xe);
    (*hook_120670)(0xe, v1 | 4);
    v3 = 0;
    do
    {
        v2 = v3 * 2;
        v0 = (char)v3;
        v3 = v3 + 1 & 0xff;
        rom_8003bd95(v0 + 0x10, 0, (int)*(uint16_t*)(arg0 + v2));
    } while (v3 < 0x1a);
    v3 = (*hook_12066c)(0xe);
    (*hook_120670)(0xe, v3 & 0xfffb);
}

void radio_fn_45(uint8_t* arg0, uint32_t arg1, uint32_t arg2)
{
    char v0;
    uint32_t v1;
    uint8_t v2;
    uint32_t v3;
    uint32_t v4;
    uint8_t v5;
    uint32_t v6;
    uint8_t buf0[8];
    uint32_t tmp0;
    uint32_t tmp1;
    uint32_t tmp2;
    int tmp3;
    uint32_t tmp4;
    uint32_t tmp5;
    uint32_t tmp6;
    rom_fn_t tmp7;
    uint32_t tmp8;
    uint32_t tmp9;

    tmp5 = arg1 & 0xff;
    tmp2 = arg2 & 0xff;
    buf0[0] = 7;
    buf0[1] = 0xb;
    buf0[2] = 0xf;
    tmp3 = 0;
    tmp0 = 3;
    for (v4 = 0; v4 < tmp5; v4 = v4 + 1 & 0xff)
    {
        if (v4 == 0)
        {
            v1 = (uint32_t)*arg0;
        }
        else
        {
            v1 = (arg0[tmp0] & 3) + tmp3 & 0xff;
        }
        tmp9 = v1 & 0x7f;
        tmp3 = 0;
        v3 = 0;
        do
        {
            v6 = v3 + 1;
            tmp3 = tmp3 + ((int)(uint32_t)arg0[tmp0] >> (v6 * 2 & 0x1f) & 3U);
            tmp9 = tmp9 | tmp3 << (buf0[v3] & 0x1f);
            v3 = v6;
        } while (v6 < 3);
        v0 = (char)tmp2;
        if (v4 < 0x14)
        {
            v2 = (char)v4 + v0;
            v5 = v0 + 0x14 + (char)(v4 / 5);
            tmp8 = (v4 % 5) * 3;
            tmp1 = tmp8 + 2;
        }
        else
        {
            v2 = v0 + 0x18;
            v5 = v0 + 0x19;
            tmp1 = 2;
            tmp8 = 0;
        }
        tmp3 = tmp3 + v1;
        rom_8003bd95(v2, 0, tmp9 & 0xffff);
        tmp4 = rom_8003bbf1(v5, 0);
        tmp7 = (rom_fn_t)rom_80038f6d;
        tmp6 = rom_80038f6d(tmp8, tmp1);
        v1 = (*tmp7)(tmp8, tmp1);
        rom_8003bd95(
            v5,
            0,
            ~tmp6 & tmp4 & 0xffff | (tmp9 >> 0x10) << (tmp8 & 0x1f) & v1);
        tmp0 = tmp0 + 1 & 0xff;
    }
}

void radio_fn_46(void)
{
    uint16_t v0;
    uint32_t v1;

    v0 = (*hook_12066c)(0xe);
    (*hook_120670)(0xe, v0 | 4);
    radio_fn_45((uint8_t*)0x801234bf, 0x15, 0x10);
    v1 = (*hook_12066c)(0xe);
    (*hook_120670)(0xe, v1 & 0xfffb);
}

void radio_fn_47(void)
{
    if ((ram_1234b4_u8 & 4) == 0)
    {
        rom_8003aa21();
    }
    else
    {
        radio_fn_46();
        ram_1233d1 = ram_1234d9;
    }
}

void radio_fn_48(void)
{
    rom_80039845();
    write_u16_unaligned(0x8012339bu, (uint16_t)(ram_1202f8));
    ram_12339c = ram_1202f9;
}

void radio_fn_49(char arg0)
{
    rom_80039c99(arg0);
    reg_b60010e8 = ram_1233c0;
    reg_b60010ea = read_u16_unaligned(0x8012339du);
    reg_b60010f0 = read_u16_unaligned(0x8012339bu);
}

void radio_fn_50(void)
{
    uint16_t v0;
    uint32_t v1;
    int v2;
    uint32_t v3;

    v3 = 0;
    rom_8003aa7d();
    v0 = (*hook_12066c)(0xe);
    (*hook_120670)(0xe, v0 | 4);
    do
    {
        v1 = rom_8003bbf1((char)v3 + 0x10, 0);
        v2 = v3 * 2;
        v3 = v3 + 1 & 0xff;
        *(short*)(v2 + 0x80123464u) = (short)v1;
    } while (v3 < 0x1a);
    v3 = (*hook_12066c)(0xe);
    (*hook_120670)(0xe, v3 & 0xfffb);
}

void radio_fn_51(void)
{
    uint32_t v0;

    rom_800393f9();
    v0 = rom_800115c9(0x111);
    rom_80011609(0x111, v0 & 0xff | 2, 0);
    rom_80009681(0x14);
}

void radio_fn_52(void)
{
    rom_80039175();
    ram_120241 = 0x94;
}

void radio_fn_53(void)
{
    uint32_t v0;
    uint32_t v1;
    uint8_t buf0[8];
    uint32_t tmp0;

    v1 = (uint32_t)ram_1205f4;
    v0 = 0;
    do
    {
        reg_b000a013 = 0x80;
        tmp0 = v0;
        rom_8000b821(v1, buf0);
        v0 = tmp0 + 1;
        *(uint8_t*)(tmp0 + 0x801234b6) = buf0[0];
        v1 = v1 + 1 & 0xffff;
    } while (v0 < 0x40);
    ram_1234b4_u16 = ~read_u16_unaligned(0x801234b7u);
    rom_80074fa9(
        3,
        0xfd,
        0x219,
        0x4e53,
        8,
        &g_patch_flags,
        ram_1234b4_u16 & 1,
        (uint8_t)ram_1234b4_u16 >> 1 & 1,
        (uint8_t)ram_1234b4_u16 >> 2 & 1,
        (uint8_t)ram_1234b4_u16 >> 3 & 1,
        (uint8_t)ram_1234b4_u16 >> 4 & 1,
        (uint8_t)ram_1234b4_u16 >> 5 & 1,
        (uint8_t)ram_1234b4_u16 >> 6 & 1,
        (uint8_t)ram_1234b4_u16 >> 7);
    rom_80074fa9(
        3,
        0xfd,
        0x222,
        0x4e54,
        7,
        &g_patch_flags,
        (uint8_t)ram_1234b4_u16 >> 7,
        ram_1234b5 & 1,
        ram_1234b5 >> 1 & 1,
        ram_1234b5 >> 2 & 1,
        ram_1234b5 >> 3 & 1,
        ram_1234b5 >> 5 & 1,
        ram_1234b5 >> 6 & 1,
        ram_1234b5 >> 7);
}

void radio_fn_54(void)
{
    ram_12005c = (uint32_t)(uintptr_t)&radio_fn_56;
}

void radio_fn_55(void)
{
    uint16_t v0;
    uint16_t v1;
    int v2;
    uint8_t* p0;
    uint16_t v3;
    uint16_t v4;

    v1 = reg_b60010c0;
    v0 = reg_b60000ac;
    if ((short)v1 < 0)
    {
        rom_80074fa9(2, 0xf8, 0x1d7, 0xe05, 2, &g_patch_flags, 0, 1);
        reg_b60010c0 = v1 & 0x7fff;
    }
    if ((v0 & 0x10) != 0)
    {
        rom_80074fa9(2, 0xf8, 0x1de, 0xe05, 2, &g_patch_flags, 1, 0);
        (*hook_12048c)(0xac, v0 & 0xffef);
    }
    ram_123727 = 0;
    do
    {
        v2 = (uint32_t)ram_123724 * 0x10;
        p0 = (uint8_t*)(v2 + 0x801236a4u);
        if ((reg_b60010ce & 1) == 0)
        {
            if ((reg_b6001080 & 1) == 0)
            {
                return;
            }
            *(uint16_t*)(v2 + 0x801236aau) = reg_b6001172;
            *(uint16_t*)(v2 + 0x801236acu) = reg_b6001174;
            *(uint16_t*)(v2 + 0x801236aeu) = reg_b60010c0;
            v4 = reg_b60010ca;
            v3 = reg_b60010cc;
            *p0 = *p0 | 1;
            ram_12312c = ram_12312c & 0xfe;
        }
        else
        {
            if ((reg_b60000be & 1) == 0)
            {
                return;
            }
            *(uint16_t*)(v2 + 0x801236b0u) = reg_b6000242;
            *(uint16_t*)(v2 + 0x801236b2u) = reg_b6000244;
            v4 = reg_b6000004;
            *(uint16_t*)(v2 + 0x801236aeu) = reg_b60001f6;
            v3 = reg_b6000006;
            *p0 = *p0 & 0xfe;
            ram_123727 = 1;
        }
        *(uint16_t*)(v2 + 0x801236a8u) = v3;
        *(uint16_t*)(v2 + 0x801236a6u) = v4;
        ram_123724 = ram_123724 + 1 & 7;
        ram_123726 = ram_123726 + 0x01;
    } while (true);
}

void radio_fn_56(void)
{
    uint8_t v0;
    uint16_t v1;
    uint32_t v2;

    ram_1230fc = ram_1230fc | 0x800000;
    v2 = (*hook_120494)();
    if (((ram_125b56 & 3) != 0) &&
        (v2 = rom_8003d019(ram_1230e4, v2, 0), 0x7ffffff < v2))
    {
        if (ram_125b56 == 3)
        {
            v2 = rom_80043885();
            if (v2 != 0)
            {
                ram_12312c = ram_12312c | 0x20;
            }
        }
        else
        {
            rom_80043a61();
        }
    }
    if ((ram_1230fc & 0x80000) != 0)
    {
        v2 = (*hook_120494)();
        v1 = rom_80055e51(1, (v2 >> 1) + 3);
        if ((ram_123870 & 1) == 0)
        {
            rom_80078fdd((uint8_t*)0x8012b7e4, 1);
        }
        else
        {
            v0 = ram_123870 >> 3;
            if ((ram_123871 & 0x80) != 0)
            {
                ram_123870 = ram_123870 & 0xe7;
            }
            (*hook_1208b4)(1);
            ram_123870 = ram_123870 & 0xe7 | (v0 & 3) << 3;
        }
        if (((uint32_t)(uint16_t)(v1)) == 0)
        {
            rom_80055e51(0, 0);
        }
    }
    if ((ram_1230fc & 0x100000) != 0)
    {
        v2 = (*hook_120494)();
        v1 = rom_80055ddd(1, (v2 >> 1) + 3);
        (*hook_1208ac)(1);
        if (((uint32_t)(uint16_t)(v1)) == 0)
        {
            rom_80055ddd(0, 0);
        }
    }
}

void radio_fn_57(void)
{
    uint32_t v0;

    reg_b000a0bc = reg_b000a0bc & 0xfffffffd;
    reg_b000a05c = reg_b000a05c | 0x800000;
    v0 = rom_8001136d(0);
    rom_8001139d(0, v0 & 0x7f3f);
    v0 = rom_8001136d(3);
    rom_8001139d(3, (v0 | 0xffff8000) & 0xffff);
    v0 = rom_8001136d(5);
    rom_8001139d(5, v0 & 0xfc00 | ram_123130 & 0x3ff);
    v0 = rom_8001136d(6);
    rom_8001139d(6, v0 & 0x8000 | ram_123132_u16 & 0x7fff);
    v0 = rom_8001136d(2);
    rom_8001139d(2, v0 & 0xc03f);
    v0 = rom_8001136d(0);
    rom_8001139d(0, v0 & 0x7f3f | 0x880);
    rom_80009681(10);
    v0 = rom_8001136d(0);
    rom_8001139d(0, (v0 | 0xffff8000) & 0xffff);
    reg_b000a0b0 = reg_b000a0b0 | 0x40000000;
    v0 = rom_80011511(0x15c, 2);
    rom_80011609(0x15c, v0 | 0x1000000, 2);
    ram_12312c = ram_12312c | 0x40;
}

uint32_t radio_fn_58(uint8_t* arg0)
{
    uint32_t v0;

    if ((ram_12312c & 8) == 0)
    {
        rom_80033631();
        if ((ram_12312c & 8) != 0)
        {
            if (ram_120254 != -1)
            {
                ram_123132_s16 = ram_120254;
            }
            if (ram_120257 != 0xff)
            {
                ram_123130 = (uint16_t)ram_120257;
            }
            radio_fn_57();
        }
        v0 = 0x20000;
    }
    else
    {
        if ((((ram_125b5f == 0) && ((ram_1239fc & 1) == 0)) &&
                (ram_123a00 == 0)) &&
            (((ram_1250d0_u8 & 1) == 0 && (ram_124e88 == 0))))
        {
            return 0;
        }
        v0 = 0x10000;
    }
    ram_123100 = ram_123100 | v0;
    *arg0 = 0;
    return 1;
}

uint32_t radio_fn_59(uint32_t arg0, uint32_t arg1, uint32_t arg2, int arg3)
{
    uint16_t v0;
    int v1;
    rom_fn_t p0;
    uint16_t v2;
    uint32_t v3;
    uint32_t v4;
    uint32_t v5;

    v3 = arg1 & 0xff;
    v1 = (uint32_t)*(uint8_t*)(arg3 + 0x2c) * entry_size(0x2b8);
    v4 = 0;
    v5 = -(uint32_t)(*(char*)(v1 + 0x8012dd20u) == 0x01) & 0xc0;
    if (v3 != 0)
    {
        v4 = v5 >> 4 | v5;
    }
    v2 = rom_80013bcd(0x290);
    if ((((uint32_t)(uint16_t)(v2)) == 0) || (ram_120064 == 0))
    {
        if (v3 == 0)
        {
            return 0;
        }
        goto L0;
    }
    if (v3 == 0)
    {
        return 0;
    }
    if (*(char*)(arg3 + 0x36) != 0)
    {
        goto L0;
    }
    v2 = *(uint16_t*)(v1 + 0x8012dea0u);
    v0 = *(uint16_t*)(arg3 + 0x28);
    if (*(char*)(v1 + 0x8012dd07u) == 0x02)
    {
        if (v0 == 0xb000)
        {
        L1:
            if (((v2 & 4) == 0) || (*(uint16_t*)(arg3 + 0x26) < 0x53))
            {
                if (((v2 & 2) == 0) || (*(uint16_t*)(arg3 + 0x26) < 0x36))
                {
                    goto L0;
                }
                goto L2;
            }
            v4 = 8;
        }
        else
        {
            if (v0 < 0xb001)
            {
                if (v0 != 0xa000)
                {
                    goto L0;
                }
                goto L1;
            }
            if ((v0 != 0xe000) && (v0 != 0xf000))
            {
                goto L0;
            }
            if (((v2 & 0x200) == 0) || (*(uint16_t*)(arg3 + 0x26) < 0x228))
            {
                if (((v2 & 0x100) == 0) || (*(uint16_t*)(arg3 + 0x26) < 0x16f))
                {
                    goto L1;
                }
                v4 = 0x8a;
                if ((v2 & 4) != 0)
                {
                    goto L0;
                }
                if ((v2 & 2) != 0)
                {
                    goto L3;
                }
            L4:
                v4 = 10;
            }
            else
            {
                v4 = 0x8b;
                if ((v2 & 4) != 0)
                {
                    goto L0;
                }
                if ((v2 & 2) != 0)
                {
                    goto L5;
                }
            L6:
                v4 = 0xb;
            }
        }
    }
    else
    {
        if (v0 != 0xb000)
        {
            if (v0 < 0xb001)
            {
                if (v0 != 0xa000)
                {
                    goto L0;
                }
            }
            else
            {
                if ((v0 != 0xe000) && (v0 != 0xf000))
                {
                    goto L0;
                }
                if (((v2 & 0x800) != 0) && (0xb6 < *(uint16_t*)(arg3 + 0x26)))
                {
                    if ((v2 & 0x10) != 0)
                    {
                    L5:
                        v4 = 0x4b;
                        goto L0;
                    }
                    v4 = 0x3b;
                    if ((v2 & 8) != 0)
                    {
                        goto L0;
                    }
                    goto L6;
                }
                if (((v2 & 0x400) != 0) && (0x78 < *(uint16_t*)(arg3 + 0x26)))
                {
                    if ((v2 & 0x10) != 0)
                    {
                    L3:
                        v4 = 0x4a;
                        goto L0;
                    }
                    v4 = 0x3a;
                    if ((v2 & 8) != 0)
                    {
                        goto L0;
                    }
                    goto L4;
                }
            }
        }
        if (((v2 & 0x10) == 0) || (*(uint16_t*)(arg3 + 0x26) < 0x1b))
        {
            if (((v2 & 8) == 0) || (*(uint16_t*)(arg3 + 0x26) < 0x11))
            {
                goto L0;
            }
            v4 = 3;
            goto L7;
        }
    L2:
        v4 = 4;
    }
L7:
    v4 = v4 | v5;
L0:
    v3 = rom_80042db9(v3, arg2 & 0xff);
    if ((v3 & 1) == 0)
    {
        p0 = (rom_fn_t)rom_80013be5;
    }
    else
    {
        p0 = (rom_fn_t)rom_80013c0d;
    }
    (*p0)((v3 - 1 & 0xfffffffe) + 0x286 & 0xffff, v4);
    return 0;
}

uint32_t radio_fn_60(int arg0)
{
    const uint8_t* p = (const uint8_t*)arg0;
    uint32_t total = 0;
    for (uint32_t i = 0; i < 10; i++)
    {
        uint8_t v = p[i];
        v = (uint8_t)(v - ((v >> 1) & 0x55u));
        v = (uint8_t)((v & 0x33u) + ((v >> 2) & 0x33u));
        total += (uint32_t)((v + (v >> 4)) & 0x0fu);
    }
    return total & 0xffu;
}
