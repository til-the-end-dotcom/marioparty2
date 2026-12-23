#include "common.h"
#include "types.h"

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FC50_245B30_SlotCarDerby);

typedef struct UnkSeqPlayParams {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 slot;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
} UnkSeqPlayParams;

void func_80103874_239754_SlotCarDerby(s16, f32);
s32 func_8010389C_23977C_SlotCarDerby(s32 arg0);
s32 func_8010390C_2397EC_SlotCarDerby(s32, UnkSeqPlayParams *);
void func_801038B8_239798_SlotCarDerby(s32 arg0);
void func_801038D4_2397B4_SlotCarDerby(s32 arg0);
void func_801038F0_2397D0_SlotCarDerby(s32 arg0);
f32 func_8010640C_23C2EC_SlotCarDerby(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void func_8010646C_23C34C_SlotCarDerby(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out);
f32 func_801066D0_23C5B0_SlotCarDerby(f32 x, f32 y);
void func_80106750_23C630_SlotCarDerby(Vec *, f32 *);
void func_8010ADB0_240C90_SlotCarDerby(void *ptr);
void func_8010AD94_240C74_SlotCarDerby(void *ptr);
s16 func_8010D644_243524_SlotCarDerby(s32);

f32 func_80106508_23C3E8_SlotCarDerby(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void func_80106560_23C440_SlotCarDerby(f32, f32 *, f32 *, f32 *, f32 *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80102800_2386E0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80102BC0_238AA0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80102BE4_238AC4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80102C98_238B78_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80102F6C_238E4C_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801030B0_238F90_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801030D4_238FB4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80103154_239034_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801032A0_239180_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801032E0_2391C0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801032F8_2391D8_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FC80_245B60_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FC8C_245B6C_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80103650_239530_SlotCarDerby);

void func_80103874_239754_SlotCarDerby(s16 model, f32 arg1) {
    HmfModel *temp = &D_800FC834_FD434[model];

    temp->unk44 = arg1;
}

s32 func_8010389C_23977C_SlotCarDerby(s32 arg0) {
    return func_8010390C_2397EC_SlotCarDerby(arg0, 0);
}

void func_801038B8_239798_SlotCarDerby(s32 arg0) {
    func_8010390C_2397EC_SlotCarDerby(arg0, 1);
}

void func_801038D4_2397B4_SlotCarDerby(s32 arg0) {
    func_8010390C_2397EC_SlotCarDerby(arg0, 2);
}

void func_801038F0_2397D0_SlotCarDerby(s32 arg0) {
    func_8010390C_2397EC_SlotCarDerby(arg0, 3);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FCA0_245B80_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FCB0_245B90_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FCC4_245BA4_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FCD4_245BB4_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FCE4_245BC4_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FCFC_245BDC_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FD10_245BF0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010390C_2397EC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80103D00_239BE0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80103FE8_239EC8_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801048BC_23A79C_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80104E54_23AD34_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FE18_245CF8_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80104F3C_23AE1C_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FED0_245DB0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801056FC_23B5DC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801059F0_23B8D0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80105DB4_23BC94_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80105E60_23BD40_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80105F5C_23BE3C_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801062B8_23C198_SlotCarDerby);

f32 func_8010640C_23C2EC_SlotCarDerby(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f2;

    temp_f2 = (f32)(1.0 - (f64)arg0);
    return (f32)((f64)(temp_f2 * temp_f2 * arg1) + (2.0 * (f64)(temp_f2 * arg0 * arg2)) + (f64)(arg0 * arg0 * arg3));
}

void func_8010646C_23C34C_SlotCarDerby(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out) {
    s32 i;

    for (i = 0; i < 3; i++) {
        *out++ = func_8010640C_23C2EC_SlotCarDerby(t, *p0++, *p1++, *p2++);
    }
}

f32 func_80106508_23C3E8_SlotCarDerby(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    return (f32)(2.0 * ((((f64)arg0 - 1.0) * (f64)arg1) + ((1.0 - (2.0 * (f64)arg0)) * (f64)arg2) + (f64)(arg0 * arg3)));
}

void func_80106560_23C440_SlotCarDerby(f32 t, f32 *a, f32 *b, f32 *c, f32 *out) {
    f32 v[3];
    f32 len;
    s32 i;

    for (i = 0; i < 3; i++) {
        v[i] = func_80106508_23C3E8_SlotCarDerby(t, *a++, *b++, *c++);
    }
    len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (len != 0.0f) {
        len = 1.0 / len;
        for (i = 0; i < 3; i++) {
            *out++ = len * v[i];
        }
    } else {
        *out++ = 0.0f;
        *out++ = 0.0f;
        *out = 1.0f;
    }
}

f32 func_801066D0_23C5B0_SlotCarDerby(f32 x, f32 y) {
    f32 angle = func_800B75A8_B81A8(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

void func_80106750_23C630_SlotCarDerby(Vec *dir, f32 *out) {
    f32 xz = sqrtf(dir->x * dir->x + dir->z * dir->z);

    *out++ = func_801066D0_23C5B0_SlotCarDerby(xz, -dir->y);
    *out++ = func_801066D0_23C5B0_SlotCarDerby(dir->z, dir->x);
    *out = 0.0f;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801067D8_23C6B8_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80106874_23C754_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_8010FFD8_245EB8_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80106A00_23C8E0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80106B74_23CA54_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80106BE0_23CAC0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80106C68_23CB48_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80107708_23D5E8_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80107864_23D744_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80107AD4_23D9B4_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_801100B8_245F98_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80107C40_23DB20_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80107E0C_23DCEC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80107E74_23DD54_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80107F48_23DE28_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80108D48_23EC28_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80108D6C_23EC4C_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80108F14_23EDF4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80108FF0_23EED0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80109140_23F020_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801091DC_23F0BC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80109240_23F120_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80109468_23F348_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_801096D4_23F5B4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80109CDC_23FBBC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80109EC0_23FDA0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010A190_240070_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010A55C_24043C_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010A8CC_2407AC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010AC5C_240B3C_SlotCarDerby);

void func_8010AD94_240C74_SlotCarDerby(void *ptr) {
    func_8010ADB0_240C90_SlotCarDerby(ptr);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010ADB0_240C90_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010B098_240F78_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010B0B8_240F98_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010B0E4_240FC4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010B4D0_2413B0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010B688_241568_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010C8D4_2427B4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010C914_2427F4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010C954_242834_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010C9A4_242884_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010C9F4_2428D4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010CA44_242924_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010CA88_242968_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010CAD0_2429B0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010CB1C_2429FC_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010CC3C_242B1C_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010D0B0_242F90_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010D590_243470_SlotCarDerby);

s16 func_8010D644_243524_SlotCarDerby(s32 arg0) {
    s16 temp_s0;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s0 = SprAnimRead(temp_v0);
    DataClose(temp_v0);
    return temp_s0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010D68C_24356C_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_80110210_2460F0_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010D6DC_2435BC_SlotCarDerby);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", D_80110228_246108_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_8010DAD8_2439B8_SlotCarDerby);
