#include "common.h"
#include "types.h"

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", D_8010D2C0_2236B0_BombsAway);

typedef struct UnkSeqPlayParams {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
} UnkSeqPlayParams;

extern s16 D_8010DFE2_2243D2_BombsAway;

void func_801034E4_2198D4_BombsAway(void);
void func_801034B0_2198A0_BombsAway(void);
void func_80109164_21F554_BombsAway();
s32 func_801043A8_21A798_BombsAway(s32 arg0);
s32 func_8010488C_21AC7C_BombsAway(s32, UnkSeqPlayParams *);
void func_801043C4_21A7B4_BombsAway(s32 arg0);
void func_801043E0_21A7D0_BombsAway(s32 arg0);
void func_801043FC_21A7EC_BombsAway(s32 arg0);
s32 func_80107B28_21DF18_BombsAway(s32 arg0);
s32 func_80107B60_21DF50_BombsAway(s32, UnkSeqPlayParams *);
void func_80107B44_21DF34_BombsAway(s32 arg0);
f32 func_80108A4C_21EE3C_BombsAway(f32 x, f32 y);
void func_80109118_21F508_BombsAway(omObjData *);
void func_80109128_21F518_BombsAway();
void func_8010A4BC_2208AC_BombsAway(void);

void func_8010AC2C_22101C_BombsAway(s32);

void func_8010A298_220688_BombsAway(void);
void func_8010BFAC_22239C_BombsAway(void);
void func_8010A4CC_2208BC_BombsAway(void);
void func_8010AD18_221108_BombsAway(void);
void func_80109908_21FCF8_BombsAway(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80102800_218BF0_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80102D54_219144_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80102DB4_2191A4_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80102DDC_2191CC_BombsAway);

void func_801034B0_2198A0_BombsAway(void) {
    if (func_8008F618_90218() == 0) {
        func_801034E4_2198D4_BombsAway();
        omOvlReturnEx(1);
    }
}

void func_801034E4_2198D4_BombsAway(void) {
    func_80079464_7A064();
    func_80109164_21F554_BombsAway();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80103508_2198F8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010392C_219D1C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80103AC8_219EB8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80103BD4_219FC4_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80103F10_21A300_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80103FC4_21A3B4_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80104058_21A448_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_801040A0_21A490_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80104198_21A588_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80104284_21A674_BombsAway);

s32 func_801043A8_21A798_BombsAway(s32 arg0) {
    return func_8010488C_21AC7C_BombsAway(arg0, 0);
}

void func_801043C4_21A7B4_BombsAway(s32 arg0) {
    func_8010488C_21AC7C_BombsAway(arg0, 1);
}

void func_801043E0_21A7D0_BombsAway(s32 arg0) {
    func_8010488C_21AC7C_BombsAway(arg0, 2);
}

void func_801043FC_21A7EC_BombsAway(s32 arg0) {
    func_8010488C_21AC7C_BombsAway(arg0, 3);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80104418_21A808_BombsAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", D_8010D310_223700_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010488C_21AC7C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80104CD0_21B0C0_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_801055FC_21B9EC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_801060C8_21C4B8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80106228_21C618_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80106D78_21D168_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80106DB0_21D1A0_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80106E10_21D200_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80106ED4_21D2C4_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80106F60_21D350_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80106FC8_21D3B8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80107060_21D450_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010714C_21D53C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_801074D8_21D8C8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010770C_21DAFC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80107758_21DB48_BombsAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", D_8010D5F0_2239E0_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80107918_21DD08_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80107A34_21DE24_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80107A84_21DE74_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80107B00_21DEF0_BombsAway);

s32 func_80107B28_21DF18_BombsAway(s32 arg0) {
    return func_80107B60_21DF50_BombsAway(arg0, 0);
}

void func_80107B44_21DF34_BombsAway(s32 arg0) {
    func_80107B60_21DF50_BombsAway(arg0, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80107B60_21DF50_BombsAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", D_8010D600_2239F0_BombsAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", D_8010D620_223A10_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80107C48_21E038_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_801082EC_21E6DC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80108620_21EA10_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_801086A0_21EA90_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80108794_21EB84_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80108810_21EC00_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010883C_21EC2C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80108868_21EC58_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_801088FC_21ECEC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80108998_21ED88_BombsAway);

f32 func_80108A4C_21EE3C_BombsAway(f32 x, f32 y) {
    f32 angle = func_800B75A8_B81A8(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

void func_80108ACC_21EEBC_BombsAway(Vec *dir, f32 *out) {
    f32 xz = sqrtf(dir->x * dir->x + dir->z * dir->z);

    *out++ = func_80108A4C_21EE3C_BombsAway(xz, -dir->y);
    *out++ = func_80108A4C_21EE3C_BombsAway(dir->z, dir->x);
    *out = 0.0f;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80108B54_21EF44_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80108CFC_21F0EC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80108DE0_21F1D0_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80108E98_21F288_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80108F40_21F330_BombsAway);

void func_80109118_21F508_BombsAway(omObjData *arg0) {
    arg0->func = func_80109128_21F518_BombsAway;
}

void func_80109128_21F518_BombsAway(void) {
    func_80109908_21FCF8_BombsAway();
    func_8010A298_220688_BombsAway();
    func_8010A4CC_2208BC_BombsAway();
    func_8010BFAC_22239C_BombsAway();
    func_8010AD18_221108_BombsAway();
}

void func_80109164_21F554_BombsAway(s32 arg0) {
    func_8010AC2C_22101C_BombsAway(arg0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80109180_21F570_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_801091F4_21F5E4_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80109264_21F654_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80109810_21FC00_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80109908_21FCF8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_801099C4_21FDB4_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_80109A68_21FE58_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010A0D0_2204C0_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010A198_220588_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010A1EC_2205DC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010A298_220688_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010A350_220740_BombsAway);

void func_8010A4BC_2208AC_BombsAway(void) {
    D_8010DFE2_2243D2_BombsAway = TRUE;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010A4CC_2208BC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010AA9C_220E8C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010AB08_220EF8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010AC2C_22101C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010AC60_221050_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010AD18_221108_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010ADF8_2211E8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010B1AC_22159C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010B214_221604_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010B3B8_2217A8_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010B6FC_221AEC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010B7BC_221BAC_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010BD44_222134_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010BE7C_22226C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010BFAC_22239C_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010C444_222834_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010C8A0_222C90_BombsAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", func_8010CBF0_222FE0_BombsAway);
