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

typedef struct FrameWork {
    /* 0x00 */ s16 frame;
    /* 0x02 */ s16 count;
} FrameWork;

typedef struct ShakeWork {
    /* 0x00 */ f32 angle;
    /* 0x04 */ s32 unk_04[3];
} ShakeWork;

typedef struct RectWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
} RectWork;

typedef struct SharksPathPoint2 {
    /* 0x00 */ Vec rot;
    /* 0x0C */ s32 unk_0C[4];
} SharksPathPoint2;

typedef struct Unk800F8C60 {
    /* 0x00 */ s32 unk_00[28];
    /* 0x70 */ s32 playedGames;
} Unk800F8C60;

extern s16 D_8011236A_3A022A_name_5C;
extern s16 D_80112F38_3A0DF8_name_5C;
extern s16 D_80112420_3A02E0_name_5C;
extern s16 D_80112F28_3A0DE8_name_5C;
extern s16 D_80112426_3A02E6_name_5C;
extern UnkPathObj *D_80112350_3A0210_name_5C[5];
extern s8 D_80112458_3A0318_name_5C[];
extern u16 D_801106D2_39E592_name_5C;
extern s16 D_801106D4_39E594_name_5C;
extern s16 D_80112A00_3A08C0_name_5C;
extern s16 D_80112366_3A0226_name_5C;
extern s16 D_80112F6C_3A0E2C_name_5C;
extern s16 D_80112FB0_3A0E70_name_5C[][2];
extern s16 D_80112174_3A0034_name_5C[][2];
extern Vec D_80112A04_3A08C4_name_5C;
extern s16 D_80112334_3A01F4_name_5C;
extern s16 D_80112336_3A01F6_name_5C;
extern s16 D_801124D6_3A0396_name_5C;
extern s16 D_80112368_3A0228_name_5C;
extern s16 D_80113028_3A0EE8_name_5C;
extern s16 D_801106D0_39E590_name_5C;
extern f32 D_80111C40_39FB00_name_5C;
extern f32 D_80112F24_3A0DE4_name_5C;
extern f32 D_80112F54_3A0E14_name_5C;
extern ShakeWork D_80111470_39F330_name_5C[];
extern RectWork *D_80112408_3A02C8_name_5C[];
extern s8 D_80112318_3A01D8_name_5C[];
extern u16 D_801123F6_3A02B6_name_5C[5];
extern s16 D_80112428_3A02E8_name_5C[];
extern s16 D_80112440_3A0300_name_5C[];
extern SharksPathPoint2 *D_801129F0_3A08B0_name_5C;
extern s16 D_80112F60_3A0E20_name_5C[];
extern u16 D_801120B0_39FF70_name_5C[];
extern s8 D_801122CC_3A018C_name_5C[];
extern s16 D_80112476_3A0336_name_5C;
extern s16 D_80112F40_3A0E00_name_5C[];
extern s32 D_801114D8_39F398_name_5C;
extern s16 D_80112F68_3A0E28_name_5C;
extern s16 D_80112F70_3A0E30_name_5C;
extern u16 D_8010163C_10223C[];
extern u16 D_800F9D24_FA924[];
extern s16 D_801123F0_3A02B0_name_5C;
extern s16 D_801123F2_3A02B2_name_5C;
extern u16 D_801123F4_3A02B4_name_5C;
extern s32 D_800F8CD0_F98D0;
extern s16 D_80111C34_39FAF4_name_5C;
extern s16 D_8011236C_3A022C_name_5C;
extern s32 D_80111C24_39FAE4_name_5C[];
extern s16 D_801123CA_3A028A_name_5C;
extern s16 D_800F9208_F9E08;
extern u16 D_800FD80C_FE40C;
extern u16 D_800CAD94[][4];
extern Unk800F8C60 D_800F8C60;

void func_80029760_2A360(s16 idx, Vec *arg1);

void func_801071E4_3950A4_name_5C(s32 arg0, s16 model, f32 y);
void *func_8002A9F4_2B5F4(s16 model, s32 name);
void func_800B1E50_B2A50(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_80023554_24154(s16 arg0, s16 arg1, s32 arg2, void *arg3);
void func_801098A4_397764_name_5C(s16 model, Vec *out, f32 (*mtx)[4]);
void func_8010E2AC_39C16C_name_5C(void);
void func_80089BBC_8A7BC(s16 win_id, s32 alpha);
s32 func_8008DFC4_8EBC4(s16 x, s16 y, s32 type);
void func_8008E644_8F244(s32 win, s32 alpha);
void func_80106DE4_394CA4_name_5C(omObjData *);
f32 func_80107058_394F18_name_5C(SharksPathPoint *path, f32 speed);
void func_801064D4_394394_name_5C(s32 arg0);
s32 func_80106500_3943C0_name_5C(void);
void func_801065D0_394490_name_5C(u32 message, s16 index);
void func_8010687C_39473C_name_5C(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80102800_3906C0_name_5C);

void func_80102AB0_390970_name_5C(void) {
    func_8010E2AC_39C16C_name_5C();
    if (D_801124D6_3A0396_name_5C != 0) {
        D_80112368_3A0228_name_5C = 1;
    } else {
        D_80112368_3A0228_name_5C = 0;
    }
    if (D_801124D6_3A0396_name_5C < 10) {
        D_80112366_3A0226_name_5C = 0;
    } else {
        D_80112366_3A0226_name_5C = 1;
    }
    if (D_80112428_3A02E8_name_5C[0] == D_80112440_3A0300_name_5C[0] && D_80112428_3A02E8_name_5C[1] == D_80112440_3A0300_name_5C[1] && D_80112428_3A02E8_name_5C[2] == D_80112440_3A0300_name_5C[2]) {
        D_80113028_3A0EE8_name_5C = 1;
    } else {
        D_80113028_3A0EE8_name_5C = 0;
    }
    D_801106D0_39E590_name_5C = 1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80102B78_390A38_name_5C);

void func_80103770_391630_name_5C(void) {
    if (D_80112366_3A0226_name_5C == 0) {
        func_800298A4_2A4A4(D_80112F6C_3A0E2C_name_5C, 4, 4);
    }
    if (D_80112368_3A0228_name_5C == 0) {
        D_801114D8_39F398_name_5C = 0x393;
    } else {
        D_801114D8_39F398_name_5C = 0x394;
    }
    if (D_80113028_3A0EE8_name_5C == 0) {
        func_800298A4_2A4A4(D_80112F70_3A0E30_name_5C, 4, 4);
    }
    if (_CheckFlag(16) == 0) {
        func_800B1E50_B2A50(func_8002A9F4_2B5F4(D_80112F60_3A0E20_name_5C[4], "item") + 0x58, 0.0f, 0.0f, 0.0f);
        func_800B1E50_B2A50(func_8002A9F4_2B5F4(D_80112F60_3A0E20_name_5C[4], "bmerge3") + 0x58, 0.0f, 0.0f, 0.0f);
    }
    if (_CheckFlag(17) == 0) {
        func_800B1E50_B2A50(func_8002A9F4_2B5F4(D_80112F60_3A0E20_name_5C[4], "battle") + 0x58, 0.0f, 0.0f, 0.0f);
        func_800B1E50_B2A50(func_8002A9F4_2B5F4(D_80112F60_3A0E20_name_5C[4], "bmerge4") + 0x58, 0.0f, 0.0f, 0.0f);
    }
}

void func_801038A8_391768_name_5C(FrameWork *work) {
    s16 depth = (f32)work->frame / work->count * 700.0f + 290.0f;

    func_8002C59C_2D19C(depth, 1000, 255, 255, 255);
}

void func_8010392C_3917EC_name_5C(FrameWork *work) {
    s16 depth = 990.0f - (f32)work->frame / work->count * 990.0f;

    func_8002C59C_2D19C(depth, 1000, 255, 255, 255);
}

void func_801039A8_391868_name_5C(s16 count, s16 arg1, s16 frame) {
    if (count - frame == 5) {
        InitFadeOut(0, 5);
    }
    if (arg1 == 3) {
        func_800298A4_2A4A4(D_80112F6C_3A0E2C_name_5C, 4, 4);
    }
}

void func_80103A10_3918D0_name_5C(s16 arg0, s16 arg1) {
    if (arg1 == 2 && D_80112366_3A0226_name_5C != 0) {
        func_800298A4_2A4A4(D_80112F6C_3A0E2C_name_5C, 4, 0);
    }
}

void func_80103A54_391914_name_5C(s16 count, s16 arg1, s16 frame) {
    s16 step;

    if (count - frame == 5) {
        InitFadeOut(0, 5);
        func_800794A8_7A0A8(30);
    }
    if (count - frame < 10) {
        step = frame + 10;
        step -= count;
        D_80111C40_39FB00_name_5C = step * -0.7f + 17.0f;
        func_800202DC_20EDC(0, D_80111C40_39FB00_name_5C, D_80112F24_3A0DE4_name_5C, D_80112F54_3A0E14_name_5C);
    }
}

void func_80103B30_3919F0_name_5C(void) {
    s16 models[6] = { 2, 4, 6, 8, 9, 10 };
    Vec offsets[6] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 51.375f, 152.5f }, { 0.0f, 51.375f, 148.25f }, { 0.0f, 51.375f, 73.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
    Vec pos;
    Vec2f screen;
    s16 i;

    func_8010687C_39473C_name_5C();
    for (i = 0; i < 6; i++) {
        func_80029760_2A360(D_80112F60_3A0E20_name_5C[models[i]], &pos);
        pos.x += offsets[i].x;
        pos.y += offsets[i].y;
        pos.z += offsets[i].z;
        func_800207C4_213C4(0, &pos, &screen);
        D_80112FB0_3A0E70_name_5C[i][0] = screen.x;
        D_80112FB0_3A0E70_name_5C[i][1] = screen.y;
    }
    if (D_80112366_3A0226_name_5C == 0) {
        D_80112458_3A0318_name_5C[2] = 0;
    }
    if (D_80113028_3A0EE8_name_5C == 0) {
        D_80112458_3A0318_name_5C[3] = 0;
    }
}

void func_80103D08_391BC8_name_5C(void) {
    s8 text[8];
    s16 i;
    s32 total = D_800F8C60.playedGames;

    if (total == 0) {
        func_801064D4_394394_name_5C(0x39F);
    } else if (total == 7) {
        func_801064D4_394394_name_5C(0x39A);
    } else if (total == 77) {
        func_801064D4_394394_name_5C(0x39B);
    } else if (total == 777) {
        func_801064D4_394394_name_5C(0x39C);
    } else if (total == 7777) {
        func_801064D4_394394_name_5C(0x39D);
    } else if (total == 77777) {
        func_801064D4_394394_name_5C(0x39E);
    } else if (total == 99999) {
        func_801064D4_394394_name_5C(0x3A0);
    } else {
        sprintf((char *)text, "%5d", total);
        for (i = 0; i < 4; i++) {
            if (text[i] != ' ') {
                break;
            }
        }
        func_801065D0_394490_name_5C((u32)&text[i], 0);
        func_801064D4_394394_name_5C(0x399);
    }
    func_80106500_3943C0_name_5C();
    func_801064D4_394394_name_5C(0x392);
    func_80106500_3943C0_name_5C();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80103E1C_391CDC_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/3906C0", D_80112220_3A00E0_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/3906C0", D_80112228_3A00E8_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80104484_392344_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80104F88_392E48_name_5C);

s16 func_801054F0_3933B0_name_5C(s16 x, s16 y) {
    s16 window;

    window = func_800888A8_894A8(x, y, 200, 32, 0, 8);
    func_80089A7C_8A67C(window, 5);
    func_80089284_89E84(window, 32, 32);
    func_80089BBC_8A7BC(window, 0);
    func_80089B2C_8A72C(window, 0);
    func_8008D5D8_8E1D8(window);
    func_80089A48_8A648(window, 0);
    func_80089C78_8A878(window, 1);
    func_80089DA0_8A9A0(window, 0xC0, 0xC0, 0xC0);
    func_800890CC_89CCC(window, 0x3AF, -2, -1);
    return window;
}

s16 func_801055BC_39347C_name_5C(s16 x, s16 y) {
    s16 window;

    window = func_800888A8_894A8(x, y, 200, 20, 0, 8);
    func_80089A7C_8A67C(window, 5);
    func_80089284_89E84(window, 32, 32);
    func_8008D5D8_8E1D8(window);
    func_80089BBC_8A7BC(window, 0);
    func_80089B2C_8A72C(window, 0);
    func_80089A48_8A648(window, 0);
    func_80089C78_8A878(window, 1);
    func_80089DA0_8A9A0(window, 0xC0, 0xC0, 0xC0);
    func_800890CC_89CCC(window, 0x535, -2, -1);
    return window;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_80105688_393548_name_5C);

void func_80105DB0_393C70_name_5C(s16 index) {
    D_80111470_39F330_name_5C[index].angle = 270.0f;
}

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

void func_80106418_3942D8_name_5C(void) {
    s16 window;

    window = func_8008DFC4_8EBC4(85, 72, 5);
    D_8011236A_3A022A_name_5C = window;
    func_8008D59C_8E19C(window, 1 << D_80112A00_3A08C0_name_5C);
    func_80089284_89E84(D_8011236A_3A022A_name_5C, 32, 32);
    func_8008E644_8F244(D_8011236A_3A022A_name_5C, 0xC0);
    D_80112336_3A01F6_name_5C = 1;
    while (TRUE) {
        if (D_80112334_3A01F4_name_5C != 0) {
            break;
        }
        HuPrcVSleep();
    }
    func_8008E4D0_8F0D0(D_8011236A_3A022A_name_5C, 1);
    while (TRUE) {
        HuPrcVSleep();
    }
}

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

void func_801065D0_394490_name_5C(u32 message, s16 index) {
    func_80089308_89F08(D_8011236A_3A022A_name_5C, message, 0);
}

void func_801065F8_3944B8_name_5C(void) {
    func_8008AD44_8B944(D_8011236A_3A022A_name_5C);
}

void func_80106618_3944D8_name_5C(s16 model, u16 sprite, s32 node) {
    f32 mtx[4][4];

    func_80023554_24154(model, func_80029CE4_2A8E4(model), node, mtx);
    func_801098A4_397764_name_5C(model, &D_80112A04_3A08C4_name_5C, mtx);
    espPosSet(sprite, D_80112A04_3A08C4_name_5C.x, D_80112A04_3A08C4_name_5C.y);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801066D4_394594_name_5C);

void func_801067BC_39467C_name_5C(s16 index, s16 sprite, s16 x, s16 y) {
    D_80112FB0_3A0E70_name_5C[index][0] = D_800F93FC_F9FFC[sprite].unkA + x;
    D_80112FB0_3A0E70_name_5C[index][1] = D_800F93FC_F9FFC[sprite].unkC + y;
}

void func_80106810_3946D0_name_5C(s16 index, Vec2f *pos, s16 x, s16 y) {
    D_80112FB0_3A0E70_name_5C[index][0] = x + pos->x;
    D_80112FB0_3A0E70_name_5C[index][1] = y + pos->y;
}

void func_8010687C_39473C_name_5C(void) {
    s16 i;

    for (i = 0; i < 30; i++) {
        D_80112458_3A0318_name_5C[i] = -1;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/3906C0", func_801068BC_39477C_name_5C);

void func_80106C0C_394ACC_name_5C(void) {
    s16 sprite;
    s16 x;
    s16 y;
    s16 step;

    x = 160;
    y = 120;
    sprite = func_8001AAAC_1B6AC(func_8001A2F8_1AEF8(0x900FF), 0, 1);
    espPosSet(sprite, x, y);
    espDispOff(sprite);
    while (TRUE) {
        if (D_8010163C_10223C[2] & 0x2000) {
            break;
        }
        HuPrcVSleep();
    }
    espDispOn(sprite);
    while (TRUE) {
        step = 1;
        if (D_800F9D24_FA924[2] & 0x2000) {
            step = 5;
        }
        if (D_800F9D24_FA924[2] & 0x200) {
            x -= step;
        }
        if (D_800F9D24_FA924[2] & 0x100) {
            x += step;
        }
        if (D_800F9D24_FA924[2] & 0x800) {
            y -= step;
        }
        if (D_800F9D24_FA924[2] & 0x400) {
            y += step;
        }
        if (D_8010163C_10223C[2] & 0x8000) {
            osSyncPrintf("XY = %d,%d\n", x, y);
        }
        espPosSet(sprite, x, y);
        HuPrcVSleep();
    }
}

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

void func_80106EB8_394D78_name_5C(void) {
    s16 model;
    s16 count;
    s16 kind;
    f32 y;

    if (D_80111C34_39FAF4_name_5C == 0) {
        D_8011236C_3A022C_name_5C = func_80018A98_19698(0x900B8, 0x299);
        model = D_8011236C_3A022C_name_5C;
    } else {
        model = func_80027D3C_2893C(D_8011236C_3A022C_name_5C);
    }
    count = D_80111C34_39FAF4_name_5C++;
    kind = count % 4;
    func_80029E80_2AA80(model, 2, 2);
    func_800297E8_2A3E8(model, 0.3f, 0.3f, 0.3f);
    func_80029714_2A314(model, 0.0f, -100.0f, 0.0f);
    func_8002979C_2A39C(model, 0.0f, 90.0f, 0.0f);
    y = func_80107058_394F18_name_5C(D_80111C24_39FAE4_name_5C[kind], 8.0f);
    if (count >= 4) {
        HuPrcSleep(count / 4 * 30);
    }
    while (TRUE) {
        func_801071E4_3950A4_name_5C(D_80111C24_39FAE4_name_5C[kind], model, y);
        HuPrcVSleep();
    }
}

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
