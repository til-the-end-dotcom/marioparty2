#include "common.h"
#include "types.h"
#include "game/sprite.h"
#include "game/hvq.h"
#include "game/board.h"

typedef struct SharksPathPoint {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 dist;
} SharksPathPoint;

// sizeof 0x28
typedef struct UnkPathPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} UnkPathPoint;

typedef struct UnkPathObj {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ char unk_01[1];
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ char unk_03[3];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ UnkPathPoint *points;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} UnkPathObj;

extern s16 D_8011236A_3A022A_name_5C;
extern s16 D_80112F38_3A0DF8_name_5C;
extern s16 D_80112420_3A02E0_name_5C;
extern s16 D_80112F28_3A0DE8_name_5C;
extern s16 D_80112426_3A02E6_name_5C;
extern UnkPathObj *D_80112350_3A0210_name_5C[5];
extern s8 D_80112458_3A0318_name_5C[];
extern u16 D_801106D2_39E592_name_5C;
extern s16 D_801106D4_39E594_name_5C;

void func_80106DE4_394CA4_name_5C(omObjData *);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80102800_3906C0_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80102AB0_390970_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80102B78_390A38_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80103770_391630_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801038A8_391768_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_8010392C_3917EC_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801039A8_391868_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80103A10_3918D0_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80103A54_391914_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/3906C0", D_801121C8_3A0088_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/3906C0", D_801121D4_3A0094_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80103B30_3919F0_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80103D08_391BC8_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80103E1C_391CDC_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/3906C0", D_80112220_3A00E0_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/3906C0", D_80112228_3A00E8_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80104484_392344_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80104F88_392E48_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801054F0_3933B0_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801055BC_39347C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80105688_393548_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80105DB0_393C70_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80105DD0_393C90_name_5C);

void func_801062AC_39416C_name_5C(s16 arg0, s8 arg1) {
    D_80112350_3A0210_name_5C[arg0]->unk_00 = arg1;
}

void func_801062C8_394188_name_5C(s16 arg0, s16 arg1) {
    UnkPathObj *obj = D_80112350_3A0210_name_5C[arg0];

    obj->unk_10 = obj->points[arg1].x;
    obj->unk_14 = obj->points[arg1].y;
    obj->unk_08 = obj->unk_0A = arg1;
    D_80112350_3A0210_name_5C[arg0]->unk_06 = 0;
    D_80112458_3A0318_name_5C[arg1] = arg0;
}

void func_80106348_394208_name_5C(s16 arg0, s16 arg1) {
    D_80112350_3A0210_name_5C[arg0]->unk_08 = arg1;
    D_80112458_3A0318_name_5C[arg1] = arg0;
}

s16 func_80106378_394238_name_5C(s16 arg0) {
    return D_80112350_3A0210_name_5C[arg0]->unk_06;
}

void func_80106394_394254_name_5C(s16 arg0, u16 arg1) {
    D_80112350_3A0210_name_5C[arg0]->unk_06 = arg1;
}

s16 func_801063B0_394270_name_5C(s16 arg0) {
    return D_80112350_3A0210_name_5C[arg0]->unk_08;
}

void func_801063CC_39428C_name_5C(UnkPathPoint *points, s8 count) {
    s16 i;

    for (i = 0; i < 5; i++) {
        D_80112350_3A0210_name_5C[i]->points = points;
        D_80112350_3A0210_name_5C[i]->unk_02 = count;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80106418_3942D8_name_5C);

void func_801064D4_394394_name_5C(s32 arg0) {
    func_800890CC_89CCC(D_8011236A_3A022A_name_5C, arg0, -1, -1);
}

s32 func_80106500_3943C0_name_5C(void) {
    while (func_8008BA30_8C630(D_8011236A_3A022A_name_5C) != 0) {
        HuPrcVSleep();
    }
    if (D_800F920C_F9E0C[D_8011236A_3A022A_name_5C].unk_30 != 0) {
        return func_8008BB48_8C748(D_8011236A_3A022A_name_5C, 0, 0);
    }
    return 0;
}

void func_80106588_394448_name_5C(void) {
    func_8008E2DC_8EEDC(D_8011236A_3A022A_name_5C, 1);
}

void func_801065AC_39446C_name_5C(void) {
    func_8008E4D0_8F0D0(D_8011236A_3A022A_name_5C, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801065D0_394490_name_5C);

void func_801065F8_3944B8_name_5C(void) {
    func_8008AD44_8B944(D_8011236A_3A022A_name_5C);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80106618_3944D8_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801066D4_394594_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801067BC_39467C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80106810_3946D0_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_8010687C_39473C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801068BC_39477C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80106C0C_394ACC_name_5C);

void func_80106D70_394C30_name_5C(omObjData *obj) {
    if (D_801106D2_39E592_name_5C != 0 || D_801011FC_101DFC != 0) {
        if (D_801106D4_39E594_name_5C == 0) {
            InitFadeOut(0, 8);
            func_800794A8_7A0A8(30);
            func_80079614_7A214(30);
        }
        obj->func = func_80106DE4_394CA4_name_5C;
    }
}

void func_80106DE4_394CA4_name_5C(omObjData *obj) {
    s32 stat;

    if (func_8008F618_90218() == 0) {
        func_8001AC44_1B844(D_80112F38_3A0DF8_name_5C);
        func_8008CE5C_8DA5C();
        stat = 0x100;
        if (D_80112F28_3A0DE8_name_5C == 0x58) {
            stat = 0x1000;
        }
        switch (D_80112420_3A02E0_name_5C) {
            case 0:
                omOvlReturnEx(1);
                break;
            case 2:
                omOvlCallEx(D_80112F28_3A0DE8_name_5C, D_80112426_3A02E6_name_5C, stat | 0x11);
                break;
            case 1:
                omOvlGotoEx(D_80112F28_3A0DE8_name_5C, D_80112426_3A02E6_name_5C, stat | 0x11);
                break;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80106EB8_394D78_name_5C);

f32 func_80107058_394F18_name_5C(SharksPathPoint *path, f32 speed) {
    SharksPathPoint *prev = NULL;
    f32 total = 0.0f;
    SharksPathPoint *p;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    s16 i;

    for (i = 0, p = path; p->pos.x != 0.0f || p->pos.y != 0.0f || p->pos.z != 0.0f; i++, p = &path[i]) {
        if (i > 0) {
            dx = prev->pos.x - p->pos.x;
            dy = prev->pos.y - p->pos.y;
            dz = prev->pos.z - p->pos.z;
            len = func_800B1830_B2430(dx * dx + dy * dy + dz * dz);
            if (len == 0.0f) {
                len = speed * 10.0f;
            }
            total += len / speed;
            p->dist = total;
        }
        prev = p;
    }
    return total;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801071E4_3950A4_name_5C);
