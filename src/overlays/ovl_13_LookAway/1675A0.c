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

extern u16 D_8010163C_10223C[4];
extern CogsSlotFull84 D_80106E38_16BBD8_LookAway[];
extern CogsSlotFull84 D_80106E80_16BC20_LookAway[];
extern CogsSlotFull84 D_80106F10_16BCB0_LookAway[];
extern omObjData *D_80106DF0_16BB90_LookAway;
extern u16 D_801069A0_16B740_LookAway;
extern s16 D_801069A4_16B744_LookAway;
extern s16 D_80106C6A_16BA0A_LookAway;
extern HuSprite_Unk84_Struct *D_80106A64_16B804_LookAway;
void func_80105F28_16ACC8_LookAway(omObjData *obj);
void func_80106328_16B0C8_LookAway(omObjData *obj);
void func_80106008_16ADA8_LookAway(omObjData *obj);
extern const s16 D_80106990_16B730_LookAway[];
extern s16 D_80106BE0_16B980_LookAway[];
extern void *D_80106AE0_16B880_LookAway[][16];
extern s32 D_801067A0_16B540_LookAway[];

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

void func_80102FD8_167D78_LookAway(Gfx **gfxp) {
    Gfx *gfx = *gfxp;
    s32 i;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, 0x3F0604);
    gSPSetGeometryMode(gfx++, 0x200404);
    gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, 0x553048, 0);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, D_80106A64_16B804_LookAway->unk0C);
    for (i = 0; i < 48; i += 4) {
        gDPLoadTextureTile(gfx++, D_80106A64_16B804_LookAway->unk08, G_IM_FMT_RGBA, G_IM_SIZ_8b, 320, 0, 0, i, 319, i + 4, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 4 << 2);
        gSPTextureRectangle(gfx++, 0, (i + 96) << 2, 320 << 2, (i + 100) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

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

void func_80104514_1692B4_LookAway(omObjData *obj, u8 anim) {
    s8 chr = gPlayers[obj->work[0]].character;

    func_8003E888_3F488(D_80106BE0_16B980_LookAway[obj->work[1]]);
    D_80106BE0_16B980_LookAway[obj->work[1]] = func_8003D8F0_3E4F0(D_800FC834_FD434[obj->model[0]].hmf, D_80106AE0_16B880_LookAway[obj->work[1]][anim], 0, D_801067A0_16B540_LookAway[chr]);
}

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

void func_80105F28_16ACC8_LookAway(omObjData *obj) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80105F4C_16ACEC_LookAway(omObjData *obj) {
    s16 i;
    s16 j;

    if (func_8008F618_90218() == 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 16; j++) {
                DataClose(D_80106AE0_16B880_LookAway[i][j]);
            }
        }
        obj->func = func_80105F28_16ACC8_LookAway;
    }
}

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

const s16 D_80106990_16B730_LookAway[] = {0x8260, 0x8261, 0x8262, 0};

void func_8010640C_16B1AC_LookAway(void) {
    omObjData *obj;
    s16 i;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(0x20);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(0, 0, 0, 0);
    func_80026DAC_279AC(1, 0x40, 0x40, 0x60);
    func_80026E00_27A00(1, 0.0f, 10.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, func_80079FF4_7ABF4);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    func_80018E30_19A30(2);
    func_80018F58_19B58(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 26.2f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(1, 26.2f, 80.0f, 8000.0f);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    omAddObj(1000, 0, 0, -1, func_80106328_16B0C8_LookAway);
    omAddObj(1000, 0, 0, -1, func_80106008_16ADA8_LookAway);
    func_8007273C_7333C(D_80106990_16B730_LookAway, 0);
    func_8007273C_7333C(D_80106990_16B730_LookAway, 1);
}
