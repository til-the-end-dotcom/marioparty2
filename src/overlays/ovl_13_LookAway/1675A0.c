#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "game/sprite.h"
#include "game/wipe.h"

typedef struct CogsSlotFull84 {
    omObjData *obj;
    s16 unk4[10];
    f32 unk18[10];
    s16 unk40;
    s16 unk42;
    Vec unk44;
    Vec unk50;
    Vec unk5C;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
    Vec unk78;
} CogsSlotFull84;

void func_8010640C_16B1AC_LookAway(void);
void func_80103304_1680A4_LookAway(omObjData *);
void func_801033F8_168198_LookAway(omObjData *);
void func_80103D04_168AA4_LookAway(omObjData *);
void func_80102CE8_167A88_LookAway(omObjData *);
void func_80102FD8_167D78_LookAway(Gfx **gfxp);
void func_80105D3C_16AADC_LookAway(omObjData *obj);
void func_80105F4C_16ACEC_LookAway(omObjData *obj);
void func_8000C018_CC18(u16);

extern u16 D_8010163C_10223C[4];
extern CogsSlotFull84 D_80106E38_16BBD8_LookAway[];
extern CogsSlotFull84 D_80106E80_16BC20_LookAway[];
extern CogsSlotFull84 D_80106F10_16BCB0_LookAway[];
extern omObjData *D_80106DF0_16BB90_LookAway;
extern u16 D_801069A0_16B740_LookAway;
extern s16 D_801069A4_16B744_LookAway;
extern s16 D_80106C6A_16BA0A_LookAway;
extern HuSprite_Unk84_Struct *D_80106A64_16B804_LookAway;

void func_80102800_1675A0_LookAway(void) {
    func_8010640C_16B1AC_LookAway();
}

void func_8010281C_1675BC_LookAway(u8 arg0) {
    D_800F9D24_FA924[gPlayers[arg0].port] = 0;
    D_8010163C_10223C[gPlayers[arg0].port] = 0;
    D_800F870C_F930C[gPlayers[arg0].port] = 0;
    D_800FDC94_FE894[gPlayers[arg0].port] = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_801028A0_167640_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_801029F0_167790_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80102AE0_167880_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80102CE8_167A88_LookAway);

void func_80102F90_167D30_LookAway(void) {
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_80106DF0_16BB90_LookAway = omAddObj(10, 2, 2, -1, func_80102CE8_167A88_LookAway);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80102FD8_167D78_LookAway);

void func_801032FC_16809C_LookAway(void) {
}

void func_80103304_1680A4_LookAway(omObjData *obj) {
    D_80106C6A_16BA0A_LookAway = func_8001A2F8_1AEF8(0x230001);
    D_80106A64_16B804_LookAway = SprAnimGet(D_80106C6A_16BA0A_LookAway);
    func_80029EDC_2AADC(func_8002838C_28F8C(0, func_80102FD8_167D78_LookAway, 2), 1);
    obj->func = func_801032FC_16809C_LookAway;
}

void func_8010337C_16811C_LookAway(void) {
    D_80106E38_16BBD8_LookAway[0].obj = omAddObj(10, 0, 0, -1, func_80103304_1680A4_LookAway);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_801033B8_168158_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_801033F8_168198_LookAway);

void func_80103414_1681B4_LookAway(void) {
    D_80106E80_16BC20_LookAway[0].obj = omAddObj(100, 0, 0, -1, func_801033F8_168198_LookAway);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80103450_1681F0_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80103508_1682A8_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_801067C8_16B568_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_801067D4_16B574_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_801037B0_168550_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80103A48_1687E8_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80103A98_168838_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_801067E0_16B580_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80103D04_168AA4_LookAway);

void func_80103FB0_168D50_LookAway(void) {
    D_80106F10_16BCB0_LookAway[0].obj = omAddObj(110, 0, 0, -1, func_80103D04_168AA4_LookAway);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80103FEC_168D8C_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80104060_168E00_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_80106858_16B5F8_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_80106864_16B604_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_80106870_16B610_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_8010687C_16B61C_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_80106888_16B628_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_80106894_16B634_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_801068A0_16B640_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80104238_168FD8_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80104318_1690B8_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_801043E0_169180_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_801044E0_169280_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80104514_1692B4_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_801068D8_16B678_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_801068E0_16B680_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_801045FC_16939C_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_801068E8_16B688_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_801068F0_16B690_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_801068F4_16B694_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_801068FC_16B69C_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_80106904_16B6A4_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_80106918_16B6B8_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_801046E4_169484_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_80106960_16B700_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_8010580C_16A5AC_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80105B4C_16A8EC_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80105D3C_16AADC_LookAway);

void func_80105D64_16AB04_LookAway(omObjData *obj) {
    if (D_801069A0_16B740_LookAway == 3) {
        D_801069A4_16B744_LookAway = 60;
        func_800691FC_69DFC(3);
        obj->func = func_80105D3C_16AADC_LookAway;
        func_800794A8_7A0A8(40);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80105DBC_16AB5C_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80105E30_16ABD0_LookAway);

void func_80105F28_16ACC8_LookAway(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80105F4C_16ACEC_LookAway);

void func_80106008_16ADA8_LookAway(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
        obj->func = func_80105F4C_16ACEC_LookAway;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80106060_16AE00_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_80106328_16B0C8_LookAway);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", D_80106990_16B730_LookAway);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_13_LookAway/1675A0", func_8010640C_16B1AC_LookAway);
