#include "common.h"
#include "types.h"
#include "game/object.h"
void func_80103154_239034_SlotCarDerby(omObjData *obj);
s32 func_80019B9C_1A79C(omObjData *, u16);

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

void func_801032A0_239180_SlotCarDerby(omObjData *obj) {
    func_80103154_239034_SlotCarDerby(obj);
    func_80019B9C_1A79C(obj, 0);
    func_80103874_239754_SlotCarDerby(obj->model[0], 0.0f);
}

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

void func_801067D8_23C6B8_SlotCarDerby(HuMtx4F mtx, f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    *out++ = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    *out = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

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

void func_80108D48_23EC28_SlotCarDerby(void) {
    func_80079464_7A064();
    func_80109140_23F020_SlotCarDerby(6);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80108D6C_23EC4C_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80108F14_23EDF4_SlotCarDerby);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_30_SlotCarDerby/2386E0", func_80108FF0_23EED0_SlotCarDerby);
