#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "types.h"

typedef struct UnkBlastHit {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 unk10;
} UnkBlastHit;

extern u16 D_8010163C_10223C[];
extern UnkBlastHit D_80107D50_284A40_BowsersBigBlast;
extern omObjData *D_80107D28_284A18_BowsersBigBlast;
extern u16 D_800FA606_FB206;
extern const s16 D_80107CF0_2849E0_BowsersBigBlast[];
extern const s16 D_80107CFC_2849EC_BowsersBigBlast[];
extern const s16 D_80107D0C_2849FC_BowsersBigBlast[];

void func_80107840_284530_BowsersBigBlast(void);
void func_80104F04_281BF4_BowsersBigBlast(s32 arg0);
void func_8010721C_283F0C_BowsersBigBlast(void);
void func_80107240_283F30_BowsersBigBlast(omObjData *obj);
void func_80107278_283F68_BowsersBigBlast(omObjData *obj);
u8 func_80107A08_2846F8_BowsersBigBlast(f32 *out, u8 *timer, f32 start, f32 end, f32 duration);
void func_80103F9C_280C8C_BowsersBigBlast(omObjData *);
void func_80103A54_280744_BowsersBigBlast(omObjData *);
void func_801048C4_2815B4_BowsersBigBlast(omObjData *);
void func_80104B28_281818_BowsersBigBlast(omObjData *);
void func_80102B74_27F864_BowsersBigBlast(void);
void func_80102C94_27F984_BowsersBigBlast(void);
void func_80106A50_283740_BowsersBigBlast(omObjData *);
void func_80106EC4_283BB4_BowsersBigBlast(omObjData *);
void func_8000C460_D060(void);
void func_801065CC_2832BC_BowsersBigBlast(omObjData *);
void func_8000C018_CC18(u16);
void func_8010290C_27F5FC_BowsersBigBlast(omObjData *);
void func_80102974_27F664_BowsersBigBlast(omObjData *);
void func_80102AA8_27F798_BowsersBigBlast(omObjData *);
s32 func_80018F58_19B58(s32);

void func_80102800_27F4F0_BowsersBigBlast(void) {
    func_80107840_284530_BowsersBigBlast();
}

void func_8010281C_27F50C_BowsersBigBlast(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80102824_27F514_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_8010290C_27F5FC_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80102974_27F664_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107B50_284840_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80102AA8_27F798_BowsersBigBlast);

void func_80102B74_27F864_BowsersBigBlast(void) {
    u8 i;

    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(100, 0, 0, -1, func_8010290C_27F5FC_BowsersBigBlast);
    D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(100, 2, 0, -1, func_80102974_27F664_BowsersBigBlast);
    for (i = 0; i < 4; i++) {
        D_800FC7B0_FD3B0[(u16)D_800F8FE0_F9BE0++] = omAddObj(100, 1, 0, -1, func_80102AA8_27F798_BowsersBigBlast);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80102C94_27F984_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80102D50_27FA40_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80102E10_27FB00_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80102F34_27FC24_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80103060_27FD50_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_8010319C_27FE8C_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80103214_27FF04_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80103A54_280744_BowsersBigBlast);

void func_80103B84_280874_BowsersBigBlast(void) {
    D_80107D28_284A18_BowsersBigBlast = omAddObj(800, 3, 0, -1, func_80103A54_280744_BowsersBigBlast);
    omSetStatBit(D_80107D28_284A18_BowsersBigBlast, 0xA0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80103BCC_2808BC_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80103F9C_280C8C_BowsersBigBlast);

void func_80104044_280D34_BowsersBigBlast(void) {
    omAddObj(800, 1, 0, -1, func_80103F9C_280C8C_BowsersBigBlast);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107B84_284874_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107B9C_28488C_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107BA4_284894_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80104078_280D68_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107BF8_2848E8_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_801048C4_2815B4_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80104A5C_28174C_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107C00_2848F0_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107C08_2848F8_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107C1C_28490C_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80104B28_281818_BowsersBigBlast);

void func_80104D10_281A00_BowsersBigBlast(void) {
    omAddObj(200, 6, 0, -1, func_801048C4_2815B4_BowsersBigBlast);
    omAddObj(200, 5, 0, -1, func_80104B28_281818_BowsersBigBlast);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80104D64_281A54_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80104E98_281B88_BowsersBigBlast);

void func_80104F04_281BF4_BowsersBigBlast(s32 arg0) {
    s32 temp_a0;

    temp_a0 = arg0 & 0xFF;
    D_800F870C_F930C[temp_a0] = 0;
    D_800FDC94_FE894[temp_a0] = 0;
    D_800F9D24_FA924[temp_a0] = 0;
    D_8010163C_10223C[temp_a0] = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80104F40_281C30_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80104FE4_281CD4_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_8010500C_281CFC_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80105248_281F38_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_801053E0_2820D0_BowsersBigBlast);

void func_80105470_282160_BowsersBigBlast(omObjData *obj) {
    D_80107D50_284A40_BowsersBigBlast.unk00 = 0;
    D_80107D50_284A40_BowsersBigBlast.pos.x = obj->trans.x;
    D_80107D50_284A40_BowsersBigBlast.pos.y = obj->trans.y;
    D_80107D50_284A40_BowsersBigBlast.pos.z = obj->trans.z;
    D_80107D50_284A40_BowsersBigBlast.unk10 = obj->rot.x;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_801054A0_282190_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107C30_284920_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107C44_284934_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_801056A8_282398_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80105C50_282940_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80106400_2830F0_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_801065CC_2832BC_BowsersBigBlast);

void func_801069C8_2836B8_BowsersBigBlast(void) {
    u8 i;

    func_8000C460_D060();
    func_8000C578_D178(1);
    for (i = 0; i < 4; i++) {
        D_800FFFD8_100BD8[i] = omAddObj(500, 9, 44, -1, func_801065CC_2832BC_BowsersBigBlast);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80106A50_283740_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80106D64_283A54_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80106EC4_283BB4_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_80107104_283DF4_BowsersBigBlast);

void func_801071B0_283EA0_BowsersBigBlast(omObjData *obj) {
    func_80106A50_283740_BowsersBigBlast(obj);
    func_80102B74_27F864_BowsersBigBlast();
    func_80102C94_27F984_BowsersBigBlast();
    func_80103B84_280874_BowsersBigBlast();
    func_80104044_280D34_BowsersBigBlast();
    func_80104D10_281A00_BowsersBigBlast();
    func_801069C8_2836B8_BowsersBigBlast();
    InitFadeIn(0, 16);
    obj->func = func_80106EC4_283BB4_BowsersBigBlast;
}

void func_8010721C_283F0C_BowsersBigBlast(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80107240_283F30_BowsersBigBlast(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = (void *)func_8010721C_283F0C_BowsersBigBlast;
    }
}

void func_80107278_283F68_BowsersBigBlast(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        obj->func = func_80107240_283F30_BowsersBigBlast;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_801072C0_283FB0_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_801073E4_2840D4_BowsersBigBlast);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", func_801074A8_284198_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107CF0_2849E0_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107CFC_2849EC_BowsersBigBlast);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_39_BowsersBigBlast/27F4F0", D_80107D0C_2849FC_BowsersBigBlast);

void func_80107840_284530_BowsersBigBlast(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(32);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(0, 64, 64, 64);
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, 0.0f, 100.0f, 100.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, func_80079FF4_7ABF4);
    obj->work[0] = 1;
    omSetStatBit(obj, 0xA0);
    func_80018E30_19A30(1);
    func_80018F58_19B58(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 26.2f, 80.0f, 8000.0f);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    omAddObj(1000, 0, 0, -1, func_801071B0_283EA0_BowsersBigBlast);
    omAddObj(1000, 0, 0, -1, func_80107278_283F68_BowsersBigBlast);
    func_8007273C_7333C(D_80107CF0_2849E0_BowsersBigBlast, 1);
    func_8007273C_7333C(D_80107CFC_2849EC_BowsersBigBlast, 1);
    func_8007273C_7333C(D_80107D0C_2849FC_BowsersBigBlast, 1);
}

u8 func_80107A08_2846F8_BowsersBigBlast(f32 *out, u8 *timer, f32 start, f32 end, f32 duration) {
    f32 t = *timer / duration;

    *out = start + (end - start) * t;
    if (++(*timer) > duration) {
        *timer = 0;
        *out = end;
        return TRUE;
    }
    return FALSE;
}

f32 func_80107A80_284770_BowsersBigBlast(f32 t, f32 p0, f32 p1, f32 p2) {
    f32 u = 1.0f - t;
    f32 ret;

    ret = u * u * p0;
    ret += 2.0f * u * t * p1;
    ret += u * u * p2; // Bug? Should be t * t * p2.
    return ret;
}
