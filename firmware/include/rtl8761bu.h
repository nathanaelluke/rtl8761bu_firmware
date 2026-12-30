#ifndef RTL8761BU_H
#define RTL8761BU_H

#include "rom_api.h"

#include <stdbool.h>
#include <stdint.h>

#define PACK_U16(a, b) ((((uint16_t)(uint8_t)(a)) << 8) | (uint8_t)(b))
#define PACK_U32_12(a, b) ((((uint32_t)(uint8_t)(a)) << 16) | (uint16_t)(b))
#define PACK_U32_21(a, b) ((((uint32_t)(uint16_t)(a)) << 8) | (uint8_t)(b))
#define PACK_U32_13(a, b)                                                      \
    ((((uint32_t)(uint8_t)(a)) << 24) | ((uint32_t)(b) & 0xffffffu))
#define PACK_U32_22(a, b) ((((uint32_t)(uint16_t)(a)) << 16) | (uint16_t)(b))
#define PACK_U64(a, b) ((((uint64_t)(uint32_t)(a)) << 32) | (uint32_t)(b))
#define BYTE_N(a, b) ((uint8_t)((uint32_t)(a) >> ((b) * 8)))

/* A pointer the compiler can't see through, so fields become short offsets
 * instead of a full address each. */
static inline volatile uint8_t* base_ptr(uint32_t addr)
{
    volatile uint8_t* p = (volatile uint8_t*)(uintptr_t)addr;
    __asm__("" : "+r"(p));
    return p;
}

/*
 * Use for multiplying by a table entry's size. The compiler would otherwise
 * turn it into 8 to 10 shifts and adds, where the CPU's multiply takes 3
 * instructions.
 */
static inline uint32_t entry_size(uint32_t size)
{
    __asm__("" : "+r"(size));
    return size;
}

#define U8(p, off) (*(volatile uint8_t*)((p) + (off)))
#define U16(p, off) (*(volatile uint16_t*)((p) + (off)))
#define U32(p, off) (*(volatile uint32_t*)((p) + (off)))

static inline void trap(int code_id)
{
    (void)code_id;
    __asm__ volatile("break 7");
}

/* Safe byte-wise unaligned 16-bit helpers for odd-addressed RAM fields. */
static inline uint16_t read_u16_unaligned(uint32_t addr)
{
    const volatile uint8_t* p = (const volatile uint8_t*)addr;
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static inline void write_u16_unaligned(uint32_t addr, uint16_t val)
{
    volatile uint8_t* p = (volatile uint8_t*)addr;
    p[0] = (uint8_t)(val & 0xffu);
    p[1] = (uint8_t)(val >> 8);
}

/* Patch data tables & linker-provided end/version symbols */
extern uint32_t g_patch_flags;
extern const uint16_t tbl_reg_0[14], tbl_reg_1[16], tbl_reg_2[20],
    tbl_reg_3[18];
extern const uint16_t tbl_reg_4[26], tbl_reg_5[24], tbl_reg_6[24];
extern const uint8_t g_init_flags[16];
extern const uint8_t tbl_b7b4[12];
extern const uint16_t tbl_rf_0[0x168], tbl_rf_1[0x6c], tbl_rf_2[6],
    tbl_rf_3[0x3c], tbl_rf_4[0x14];
extern volatile uint32_t _patch_version;
extern uint8_t _patch_end[];

/* Fixed RAM (0x8010xxxx / 0x8012xxxx) and MMIO (0xb000xxxx / 0xb600xxxx)
 * symbols */
extern uint8_t ram_109d0a;
extern uint8_t ram_109e0b;
extern uint8_t ram_120000;
extern uint8_t ram_1200ae;
extern uint8_t ram_1200af;
extern uint8_t ram_1200b1;
extern uint8_t ram_1200b6;
extern uint8_t ram_1200ea_u8;
extern uint8_t ram_120148_u8;
extern uint8_t ram_12015c;
extern uint8_t ram_120199;
extern uint8_t ram_120256;
extern uint8_t ram_120257;
extern uint8_t ram_1202e8;
extern uint8_t ram_1202fc;
extern uint8_t ram_120478;
extern uint8_t ram_1205f4;
extern uint8_t ram_12081b;
extern uint8_t ram_1208d8;
extern uint8_t ram_121048;
extern uint8_t ram_12104b;
extern uint8_t ram_121270;
extern uint8_t ram_121878;
extern uint8_t ram_121879;
extern uint8_t ram_12194e;
extern uint8_t ram_122e04;
extern uint8_t ram_122e20;
extern uint8_t ram_122fc4;
extern uint8_t ram_12312c;
extern uint8_t ram_12312f;
extern uint8_t ram_1233a3;
extern uint8_t ram_1233a4;
extern uint8_t ram_1233ca;
extern uint8_t ram_1233d0;
extern uint8_t ram_1234ac;
extern uint8_t ram_1234b4_u8;
extern uint8_t ram_1234b5;
extern uint8_t ram_123724;
extern uint8_t ram_123831;
extern uint8_t ram_123854;
extern uint8_t ram_123870;
extern uint8_t ram_123871;
extern uint8_t ram_1239ca;
extern uint8_t ram_1239d0;
extern uint8_t ram_1239fc;
extern uint8_t ram_124ca4;
extern uint8_t ram_124d08;
extern uint8_t ram_124d0c;
extern uint8_t ram_124e59;
extern uint8_t ram_124e8a;
extern uint8_t ram_124e8c;
extern uint8_t ram_1250d0_u8;
extern uint8_t ram_1255d5;
extern uint8_t ram_125b56;
extern uint8_t ram_125b5a_u8;
extern uint8_t ram_125dd5;
extern uint8_t ram_125de1;
extern uint8_t ram_12b792;
extern uint8_t ram_12b793;
extern uint8_t ram_12b794_u8;
extern uint8_t ram_12b802;
extern uint8_t ram_12b81d;
extern uint8_t ram_12b828;
extern uint8_t ram_12b830;
extern uint8_t ram_12b84b;
extern uint8_t ram_12b84c;
extern uint8_t ram_12b84f;
extern uint8_t ram_12b948;
extern uint8_t ram_12b94b;
extern uint8_t ram_12b94c;
extern uint8_t ram_12b978;
extern volatile uint8_t reg_b000a0a6;
extern int8_t ram_120064;
extern int8_t ram_1202e9;
extern int8_t ram_1202f0;
extern int8_t ram_120476;
extern int8_t ram_120477;
extern int8_t ram_120bd9;
extern int8_t ram_120ccd;
extern int8_t ram_120dd4_s8;
extern int8_t ram_12133a;
extern int8_t ram_121469;
extern int8_t ram_1230d3;
extern int8_t ram_1234db;
extern int8_t ram_123726;
extern int8_t ram_123a00;
extern int8_t ram_124e58;
extern int8_t ram_124e88;
extern int8_t ram_1255e8;
extern int8_t ram_1255e9;
extern int8_t ram_1259e8;
extern int8_t ram_125b5a_s8;
extern int8_t ram_125b5d;
extern int8_t ram_125b5f;
extern int8_t ram_125b65;
extern int8_t ram_1265e0;
extern int8_t ram_1265e2;
extern int8_t ram_12b794_s8;
extern int8_t ram_12b800_s8;
extern int8_t ram_12b801_s8;
extern int8_t ram_12b803_s8;
extern int8_t ram_12b804_s8;
extern int8_t ram_12b812_s8;
extern int8_t ram_12b815;
extern int8_t ram_12b816;
extern int8_t ram_12b81c;
extern int8_t ram_12b831_s8;
extern int8_t ram_12b83c_s8;
extern int8_t ram_12b942_s8;
extern int8_t ram_12b943_s8;
extern int8_t ram_12b949;
extern int8_t ram_12b94a_s8;
extern int8_t ram_12b990_s8;
extern int32_t ram_109d04_s32;
extern int32_t ram_1209f0;
extern int32_t ram_1209f4;
extern int32_t ram_124e1c;
extern int32_t ram_124ea0;
extern int32_t ram_1250d8;
extern int32_t ram_1259f0_s32;
extern int32_t ram_1259fc;
extern int32_t ram_12ae10;
extern int32_t ram_12b808_s32;
extern int32_t ram_12b824;
extern int32_t ram_12b82c;
extern int32_t ram_12b950_s32;
extern int32_t ram_12b958_s32;
extern int32_t ram_12b964_s32;
extern int32_t ram_12b96c_s32;
extern rom_fn_t hook_12048c;
extern rom_fn_t hook_120494;
extern rom_fn_t hook_1205b4;
extern rom_fn_t hook_120610;
extern rom_fn_t hook_12063c;
extern rom_fn_t hook_120640;
extern rom_fn_t hook_120644;
extern rom_fn_t hook_120650;
extern rom_fn_t hook_12066c;
extern rom_fn_t hook_120670;
extern rom_fn_t hook_120674;
extern rom_fn_t hook_120678;
extern rom_fn_t hook_12082c;
extern rom_fn_t hook_120880;
extern rom_fn_t hook_120894;
extern rom_fn_t hook_1208a0;
extern rom_fn_t hook_1208ac;
extern rom_fn_t hook_1208b0;
extern rom_fn_t hook_1208b4;
extern rom_fn_t hook_1208b8;
extern rom_fn_t hook_120958;
extern rom_fn_t hook_120a0c;
extern rom_fn_t hook_1213b8;
extern int32_t* ptr_124ea4;
extern uint32_t* ptr_1233d8;
extern uint32_t* ptr_123410;
extern uint32_t* ptr_123418;
extern uint32_t* ptr_123430;
extern uint32_t* ptr_123458;
extern uint32_t* ptr_12b950;
extern uint32_t* ptr_12b954;
extern uint32_t* ptr_12b958;
extern uint32_t* ptr_12b95c;
extern uint32_t* ptr_12b960;
extern uint32_t* ptr_12b964;
extern uint32_t* ptr_12b968;
extern uint32_t* ptr_12b96c;
extern uint32_t* ptr_12b970;
extern uint32_t* ptr_12b974;
extern int16_t ram_120172;
extern int16_t ram_120174;
extern int16_t ram_120254;
extern int16_t ram_123132_s16;
extern int16_t ram_12b80c;
extern int16_t ram_12b98e;
extern uint32_t ram_109d04_u32;
extern uint16_t ram_109d08;
extern uint8_t ram_12004c;
extern uint32_t ram_12005c;
extern uint16_t ram_120060;
extern uint16_t ram_120062;
extern uint8_t ram_120066;
extern uint16_t ram_1200b4;
extern uint16_t ram_1200ea_u16;
extern uint16_t ram_120114;
extern uint8_t ram_120118;
extern uint8_t ram_120119;
extern uint16_t ram_120142;
extern uint32_t ram_120148_u32;
extern uint32_t ram_120150;
extern uint8_t ram_120198;
extern uint8_t ram_120241;
extern uint16_t ram_1202ea;
extern uint8_t ram_1202f1;
extern uint8_t ram_1202f2;
extern uint8_t ram_1202f3;
extern uint8_t ram_1202f4;
extern uint8_t ram_1202f5;
extern uint8_t ram_1202f6;
extern uint8_t ram_1202f7;
extern uint8_t ram_1202f8;
extern uint8_t ram_1202f9;
extern uint32_t ram_120488;
extern uint8_t ram_120538;
extern uint32_t ram_120544;
extern uint32_t ram_120590;
extern uint32_t ram_1205a0;
extern uint32_t ram_1205ac;
extern uint32_t ram_1205b0;
extern uint32_t ram_1205c4;
extern uint32_t ram_1205d0;
extern uint32_t ram_1205d8;
extern uint32_t ram_1205e0;
extern uint32_t ram_1205f8;
extern uint32_t ram_1205fc;
extern uint32_t ram_120600;
extern uint32_t ram_120608;
extern uint32_t ram_120624;
extern uint32_t ram_120628;
extern uint32_t ram_120634;
extern uint32_t ram_12063c;
extern uint32_t ram_120644;
extern uint32_t ram_120648;
extern uint32_t ram_12067c;
extern uint32_t ram_1206c8;
extern uint32_t ram_1206cc;
extern uint32_t ram_1206d0;
extern uint32_t ram_1206dc;
extern uint32_t ram_1206fc;
extern uint32_t ram_120784;
extern uint32_t ram_120824;
extern uint32_t ram_120844;
extern uint32_t ram_12084c;
extern uint32_t ram_12088c;
extern uint32_t ram_120990;
extern uint32_t ram_120a0c;
extern uint32_t ram_120bfc;
extern uint32_t ram_120c9c;
extern uint32_t ram_120cb8;
extern uint32_t ram_120cd4;
extern uint32_t ram_120cdc;
extern uint32_t ram_120cf4;
extern uint32_t ram_120cf8;
extern uint32_t ram_120dbc;
extern uint32_t ram_120dc0;
extern uint8_t ram_120dd4_u8;
extern uint32_t ram_120de8;
extern uint32_t ram_120f10;
extern uint32_t ram_120f3c;
extern uint32_t ram_120f4c;
extern uint8_t ram_120fc4;
extern uint32_t ram_121020;
extern uint32_t ram_1210f4;
extern uint32_t ram_121100;
extern uint32_t ram_121220;
extern uint32_t ram_121318;
extern uint32_t ram_121334;
extern uint8_t ram_12133b;
extern uint32_t ram_121344;
extern uint32_t ram_121348;
extern uint32_t ram_121360;
extern uint32_t ram_121368;
extern uint32_t ram_12136c;
extern uint32_t ram_121370;
extern uint32_t ram_1213c8;
extern uint32_t ram_1213dc;
extern uint32_t ram_1213e8;
extern uint32_t ram_121410;
extern uint32_t ram_121414;
extern uint32_t ram_121458;
extern uint32_t ram_12167c;
extern uint32_t ram_1216e8;
extern uint32_t ram_121948;
extern uint32_t ram_122518;
extern uint32_t ram_122524;
extern uint32_t ram_12254c;
extern uint32_t ram_122da8;
extern uint8_t ram_1230d2;
extern uint32_t ram_1230e4;
extern uint32_t ram_1230fc;
extern uint32_t ram_123100;
extern uint16_t ram_123130;
extern uint16_t ram_123132_u16;
extern uint8_t ram_12339c;
extern uint8_t ram_1233a7;
extern uint16_t ram_1233c0;
extern uint8_t ram_1233d1;
extern uint16_t ram_1233dc;
extern uint16_t ram_123414;
extern uint16_t ram_12341c;
extern uint16_t ram_123434;
extern uint32_t ram_123440;
extern uint16_t ram_123444;
extern uint16_t ram_12345c;
extern uint16_t ram_1234ae;
extern uint16_t ram_1234b0;
extern uint16_t ram_1234b4_u16;
extern uint8_t ram_1234d9;
extern uint16_t ram_1234e0;
extern uint8_t ram_1234e4;
extern uint8_t ram_123727;
extern uint16_t ram_123838;
extern uint16_t ram_12383a;
extern uint8_t ram_123a06;
extern uint32_t ram_124ce8;
extern uint16_t ram_124df4;
extern uint16_t ram_124df6;
extern uint8_t ram_124df8;
extern uint16_t ram_124e66;
extern uint16_t ram_124e68;
extern uint16_t ram_124e6a;
extern uint16_t ram_1250d0_u16;
extern uint32_t ram_125550;
extern uint32_t ram_1255bc;
extern uint32_t ram_1255c0;
extern uint8_t ram_1255ea;
extern uint8_t ram_1255ec;
extern uint8_t ram_125658;
extern uint8_t ram_125659;
extern uint8_t ram_12565a;
extern uint8_t ram_12565b;
extern uint8_t ram_12565c;
extern uint8_t ram_12565d;
extern uint8_t ram_12565e;
extern uint8_t ram_12565f;
extern uint8_t ram_125660;
extern uint8_t ram_125661;
extern uint32_t ram_1259f0_u32;
extern uint16_t ram_125a04;
extern uint16_t ram_125a06;
extern uint16_t ram_125a08;
extern uint16_t ram_125a0a;
extern uint8_t ram_125b31;
extern uint8_t ram_125b68;
extern uint16_t ram_125dc4;
extern uint8_t ram_126372;
extern uint32_t ram_1286c0;
extern uint32_t ram_12ae14;
extern uint32_t ram_12ae1c;
extern uint32_t ram_12ae20;
extern uint32_t ram_12ae8c;
extern uint32_t ram_12aea4;
extern uint32_t ram_12aebc;
extern uint32_t ram_12aec8;
extern uint32_t ram_12aed4;
extern uint32_t ram_12aeec;
extern uint16_t ram_12b78c;
extern uint16_t ram_12b78e;
extern uint16_t ram_12b790;
extern uint16_t ram_12b7a4;
extern uint8_t ram_12b800_u8;
extern uint8_t ram_12b801_u8;
extern uint8_t ram_12b803_u8;
extern uint8_t ram_12b804_u8;
extern uint32_t ram_12b808_u32;
extern uint8_t ram_12b812_u8;
extern uint8_t ram_12b814;
extern uint8_t ram_12b817;
extern uint8_t ram_12b818;
extern uint8_t ram_12b819;
extern uint16_t ram_12b81a;
extern uint32_t ram_12b820;
extern uint8_t ram_12b831_u8;
extern uint16_t ram_12b834;
extern uint16_t ram_12b836;
extern uint16_t ram_12b838;
extern uint16_t ram_12b83a;
extern uint8_t ram_12b83c_u8;
extern uint8_t ram_12b847;
extern uint8_t ram_12b84d;
extern uint8_t ram_12b84e;
extern uint8_t ram_12b942_u8;
extern uint8_t ram_12b943_u8;
extern uint16_t ram_12b944;
extern uint8_t ram_12b94a_u8;
extern uint16_t ram_12b94e;
extern uint32_t ram_12b950_u32;
extern uint32_t ram_12b954;
extern uint32_t ram_12b958_u32;
extern uint32_t ram_12b95c;
extern uint32_t ram_12b960;
extern uint32_t ram_12b964_u32;
extern uint32_t ram_12b968;
extern uint32_t ram_12b96c_u32;
extern uint32_t ram_12b970;
extern uint32_t ram_12b974;
extern uint8_t ram_12b990_u8;
extern volatile uint8_t reg_b000a013;
extern volatile uint32_t reg_b000a028;
extern volatile uint32_t reg_b000a030;
extern volatile uint32_t reg_b000a050;
extern volatile uint32_t reg_b000a05c;
extern volatile uint32_t reg_b000a0b0;
extern volatile uint32_t reg_b000a0bc;
extern volatile uint32_t reg_b000a0c4;
extern volatile uint32_t reg_b000a33c;
extern volatile uint32_t reg_b000af04;
extern volatile uint16_t reg_b6000004;
extern volatile uint16_t reg_b6000006;
extern volatile uint16_t reg_b60000ac;
extern volatile uint16_t reg_b60000be;
extern volatile uint16_t reg_b600011c;
extern volatile uint16_t reg_b6000120;
extern volatile uint16_t reg_b60001f0;
extern volatile uint16_t reg_b60001f6;
extern volatile uint16_t reg_b6000242;
extern volatile uint16_t reg_b6000244;
extern volatile uint16_t reg_b600027c;
extern volatile uint16_t reg_b6000290;
extern volatile uint16_t reg_b6001080;
extern volatile uint16_t reg_b6001084;
extern volatile uint16_t reg_b6001086;
extern volatile uint16_t reg_b60010c0;
extern volatile uint16_t reg_b60010c2;
extern volatile uint16_t reg_b60010ca;
extern volatile uint16_t reg_b60010cc;
extern volatile uint16_t reg_b60010ce;
extern volatile uint16_t reg_b60010e8;
extern volatile uint16_t reg_b60010ea;
extern volatile uint16_t reg_b60010f0;
extern volatile uint16_t reg_b600110c;
extern volatile uint16_t reg_b6001134;
extern volatile uint16_t reg_b6001136;
extern volatile uint16_t reg_b6001172;
extern volatile uint16_t reg_b6001174;
extern volatile uint16_t reg_b6001176;
extern volatile uint16_t reg_b60011fa;
extern volatile uint16_t reg_b60011fc;
extern volatile uint16_t reg_b60011fe;
extern volatile uint16_t reg_b600124a;
extern volatile uint16_t reg_b6001290;

/* Patch function prototypes */
void patch_init(void);
void patch_parse_config(void);
void hold_activity_scores(void);
#define NO_LINK 0xFFu
void set_le_priority(uint32_t index, volatile uint8_t* link);
void le_before_transmit(uint32_t index);
uint32_t le_before_close(uint32_t index);
uint32_t set_page_scan(void);
uint32_t page_scan_done(void);
void let_page_scan_in(uint32_t only_end);
void core_fn_01(void);
uint32_t core_fn_02(void);
uint32_t core_fn_03(uint8_t* arg0, uint32_t arg1, uint8_t* arg2);
uint32_t core_fn_04(uint32_t* arg0);
uint32_t core_fn_05(void);
void core_fn_06(short* arg0, uint32_t arg1);
uint64_t core_fn_07(short arg0, char arg1);
uint32_t core_fn_08(void);
void core_fn_09(void);
void core_fn_10(void);
void core_fn_11(int arg0, uint32_t* arg1, uint32_t* arg2);
void core_fn_12(void);
void core_fn_13(void);
void core_fn_14(void);
void core_fn_15(uint32_t arg0, char arg1);
void core_fn_16(int arg0, char arg1, uint32_t arg2);
uint32_t core_fn_17(uint8_t* arg0);
uint32_t core_fn_18(void);
uint32_t core_fn_19(void);
void core_fn_20(void);
uint32_t core_fn_21(uint32_t arg0, uint8_t* arg1);
int core_fn_22(uint32_t arg0, uint32_t arg1, int arg2, uint32_t arg3);
void core_fn_23(void);
void core_fn_24(void);
void core_fn_25(void);
uint32_t core_fn_26(uint16_t* arg0);
bool core_fn_27(uint8_t* arg0, char arg1);
void core_fn_28(
    uint8_t* arg0,
    uint32_t arg1,
    uint32_t arg2,
    uint32_t arg3,
    uint8_t arg4,
    uint8_t arg5);
void core_fn_29(uint8_t arg0);
void core_fn_30(uint8_t arg0, char arg1);
void core_fn_31(void);
uint32_t core_fn_32(uint32_t arg0);
void core_fn_33(int arg0, uint32_t arg1, uint32_t arg2);
uint32_t core_fn_34(int arg0);
uint32_t core_fn_35(uint16_t* arg0);
void core_fn_36(int arg0);
uint32_t core_fn_37(uint8_t* arg0, uint32_t arg1, int* arg2, uint32_t arg3);
uint32_t core_fn_38(int arg0);
uint32_t core_fn_39(uint16_t* arg0);
uint8_t core_fn_40(uint16_t* arg0);
bool core_fn_41(uint16_t* arg0, uint16_t* arg1);
uint32_t core_fn_42(int arg0, uint16_t* arg1, uint8_t* arg2);
uint8_t core_fn_43(uint16_t* arg0);
uint8_t core_fn_44(uint16_t* arg0);
void hci_fn_01(uint16_t* arg0);
uint32_t hci_fn_02(int arg0);
uint32_t hci_fn_03(uint32_t* arg0);
uint32_t hci_fn_04(void);
void hci_fn_05(void);
uint32_t hci_fn_06(uint8_t* arg0);
int hci_fn_07(short* arg0);
int hci_fn_08(short* arg0);
uint32_t hci_fn_09(void);
void hci_fn_10(void);
void hci_fn_11(uint32_t arg0, uint32_t arg1);
void hci_fn_12(int arg0, uint8_t* arg1, uint8_t* arg2);
uint32_t hci_fn_13(int arg0);
void hci_fn_14(void);
void hci_fn_15(uint32_t arg0, uint16_t* arg1, uint16_t arg2, uint8_t arg3);
uint32_t hci_fn_16(uint32_t* arg0);
void hci_fn_17(short* arg0);
void hci_fn_18(int arg0);
void hci_fn_19(uint8_t* arg0);
void hci_fn_20(void);
void hci_fn_21(void);
void hci_fn_22(uint8_t* arg0);
void hci_fn_23(void);
uint32_t hci_fn_24(int arg0);
void hci_fn_25(uint32_t arg0, uint8_t* arg1, uint16_t arg2, uint32_t arg3);
void hci_fn_26(uint32_t arg0);
void hci_fn_27(void);
uint32_t hci_fn_28(
    uint16_t* arg0,
    char arg1,
    uint32_t arg2,
    uint32_t arg3,
    uint32_t* arg4,
    uint8_t* arg5);
uint32_t hci_fn_29(int arg0);
uint32_t hci_fn_30(uint16_t* arg0, char* arg1, char* arg2);
void hci_fn_31(uint16_t* arg0);
void hci_fn_32(uint32_t* arg0);
void hci_fn_33(uint16_t* arg0);
uint32_t hci_fn_34(uint16_t* arg0);
void hci_fn_35(uint32_t* arg0);
uint32_t radio_fn_01(void);
void radio_fn_02(void);
uint32_t radio_fn_03(int arg0, short arg1, int arg2, uint32_t* arg3, int* arg4);
uint32_t radio_fn_04(void);
void radio_fn_05(void);
uint32_t radio_fn_06(int arg0);
uint32_t radio_fn_07(short arg0, short arg1, short arg2);
void radio_fn_08(short arg0, uint16_t* arg1, char arg2);
void radio_fn_09(void);
void radio_fn_10(void);
void radio_fn_11(short arg0, int arg1, char arg2);
void radio_fn_12(void);
void radio_fn_13(int arg0);
void radio_fn_14(void);
void radio_fn_15(int arg0);
uint32_t radio_fn_16(uint16_t arg0, uint16_t arg1);
void radio_fn_17(int arg0, char arg1);
void radio_fn_18(short arg0, int arg1, char arg2);
void radio_fn_19(short arg0, int arg1, char arg2, short arg3);
void radio_fn_20(uint16_t* arg0, char arg1);
bool radio_fn_21(int arg0, int arg1, uint32_t arg2);
uint8_t radio_fn_22(uint32_t arg0);
void radio_fn_23(char arg0, uint32_t arg1, char arg2);
uint16_t radio_fn_24(void);
int radio_fn_25(short* arg0);
void radio_fn_26(void);
uint32_t radio_fn_27(char* arg0);
uint32_t radio_fn_28(uint32_t* arg0, uint32_t arg1, char arg2);
uint32_t radio_fn_29(void);
void radio_fn_30(void);
void radio_fn_31(uint32_t arg0);
void radio_fn_32(void);
void radio_fn_33(uint8_t* arg0);
void radio_fn_34(void);
int radio_fn_35(void);
int radio_fn_36(void);
void radio_fn_37(uint32_t arg0);
void radio_fn_38(void);
void radio_fn_39(void);
void radio_fn_40(void);
void radio_fn_41(void);
void radio_fn_42(void);
void radio_fn_43(void);
void radio_fn_44(int arg0);
void radio_fn_45(uint8_t* arg0, uint32_t arg1, uint32_t arg2);
void radio_fn_46(void);
void radio_fn_47(void);
void radio_fn_48(void);
void radio_fn_49(char arg0);
void radio_fn_50(void);
void radio_fn_51(void);
void radio_fn_52(void);
void radio_fn_53(void);
void radio_fn_54(void);
void radio_fn_55(void);
void radio_fn_56(void);
void radio_fn_57(void);
uint32_t radio_fn_58(uint8_t* arg0);
uint32_t radio_fn_59(uint32_t arg0, uint32_t arg1, uint32_t arg2, int arg3);
uint32_t radio_fn_60(int arg0);

#endif /* RTL8761BU_H */
