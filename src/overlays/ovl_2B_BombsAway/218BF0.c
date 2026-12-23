#include "common.h"
#include "game/mgplayer.h"
#include "types.h"

extern Vec D_8010DB60_223F50_BombsAway;

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_2B_BombsAway/218BF0", D_8010D2C0_2236B0_BombsAway);

typedef struct UnkSeqPlayParams {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
} UnkSeqPlayParams;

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

void func_80104284_21A674_BombsAway(void) {
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(4, 9, 60, -1, func_801043A8_21A798_BombsAway);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(5, 9, 60, -1, func_801043C4_21A7B4_BombsAway);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(6, 9, 60, -1, func_801043E0_21A7D0_BombsAway);
    D_800FFFD8_100BD8[D_800FC87A_FD47A++] = omAddObj(7, 9, 60, -1, func_801043FC_21A7EC_BombsAway);
}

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

f32 func_80106DB0_21D1A0_BombsAway(Vec *pos) {
    f32 dx = pos->x - D_8010DB60_223F50_BombsAway.x;
    f32 dz = pos->z - D_8010DB60_223F50_BombsAway.z;

    return sqrtf(dx * dx + dz * dz);
}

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
