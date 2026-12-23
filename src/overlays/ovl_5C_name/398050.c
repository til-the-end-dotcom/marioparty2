#include "common.h"
#include "types.h"
#include "game/sprite.h"
#include "game/hvq.h"
#include "game/board.h"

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

extern u16 D_801123F6_3A02B6_name_5C[5];
extern s16 D_801123F0_3A02B0_name_5C;
extern u16 D_801123F4_3A02B4_name_5C;
extern s16 D_801123F2_3A02B2_name_5C;
extern s16 D_80112A00_3A08C0_name_5C;
extern s16 D_80112366_3A0226_name_5C;
extern s16 D_80112F6C_3A0E2C_name_5C;
extern s16 D_80112FB0_3A0E70_name_5C[][2];
extern s16 D_80112174_3A0034_name_5C[][2];
extern Vec2f D_80112A04_3A08C4_name_5C;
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
extern u16 D_801120B0_39FF70_name_5C[];
extern s8 D_801122CC_3A018C_name_5C[];
extern s16 D_80112428_3A02E8_name_5C[];
extern s16 D_80112440_3A0300_name_5C[];
extern s16 D_80112476_3A0336_name_5C;
extern s16 D_80112F40_3A0E00_name_5C[];
extern s32 D_801114D8_39F398_name_5C;
extern s16 D_80112F68_3A0E28_name_5C;
extern s16 D_80112F70_3A0E30_name_5C;
extern u16 D_8010163C_10223C[];
extern u16 D_800F9D24_FA924[];
extern s16 D_801123CA_3A028A_name_5C;
extern s32 D_800F8CD0_F98D0;

void func_8001A810_1B410(u16 spriteId, s16 arg1);
s16 func_80068040_68C40(s16 arg0);
void func_80088604_89204(s16 contId, s16 onTime, s16 offTime, s16 duration);
void func_8010DF5C_39BE1C_name_5C(void);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/398050", D_801122CC_3A018C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010A190_398050_name_5C);

void func_8010B050_398F10_name_5C(FrameWork *work) {
    if (work->count - work->frame == 20) {
        func_80088604_89204(D_80112A00_3A08C0_name_5C, 2, 2, 20);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010B08C_398F4C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010B16C_39902C_name_5C);

void func_8010B96C_39982C_name_5C(s16 window) {
    s8 text[8];
    s16 item;

    item = D_801120B0_39FF70_name_5C[D_80112476_3A0336_name_5C];
    func_8010DF5C_39BE1C_name_5C();
    if (D_80112F40_3A0E00_name_5C[item] == 0) {
        if (D_80112428_3A02E8_name_5C[item] == D_80112440_3A0300_name_5C[item]) {
            func_800890CC_89CCC(window, item + 0x3C6, -1, -1);
        } else {
            func_800890CC_89CCC(window, item + 0x3BC, -1, -1);
        }
    } else {
        sprintf((char *)text, (char *)D_801122CC_3A018C_name_5C, D_80112F40_3A0E00_name_5C[item]);
        func_80089308_89F08(window, (u32)text, 0);
        func_800890CC_89CCC(window, item + 0x3C1, -1, -1);
    }
    while (func_8008BA30_8C630(window) != 0) {
        HuPrcVSleep();
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/398050", D_8011230C_3A01CC_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010BA98_399958_name_5C);

void func_8010D93C_39B7FC_name_5C(s16 window) {
    s8 before[8];
    s8 added[8];
    s8 after[8];

    sprintf((char *)before, "%2d", D_80112428_3A02E8_name_5C[D_801123CA_3A028A_name_5C]);
    if (before[0] == ' ') {
        before[0] = 0x1A;
    }
    func_80089308_89F08(window, (u32)before, 0);
    sprintf((char *)added, "%2d", D_80112F40_3A0E00_name_5C[D_801123CA_3A028A_name_5C]);
    if (added[0] == ' ') {
        added[0] = 0x1A;
    }
    func_80089308_89F08(window, (u32)added, 1);
    sprintf((char *)after, "%2d", D_80112428_3A02E8_name_5C[D_801123CA_3A028A_name_5C] + D_80112F40_3A0E00_name_5C[D_801123CA_3A028A_name_5C]);
    if (after[0] == ' ') {
        after[0] = 0x1A;
    }
    func_80089308_89F08(window, (u32)after, 2);
    func_80089C78_8A878(window, 1);
    func_80089DA0_8A9A0(window, 0xC0, 0xC0, 0xC0);
    func_800890CC_89CCC(window, 0x3D2, -1, -1);
    while (func_8008BA30_8C630(window) != 0) {
        HuPrcVSleep();
    }
    func_80089284_89E84(window, 4, 4);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010DAD4_39B994_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/398050", D_80112314_3A01D4_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010DD00_39BBC0_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010DF5C_39BE1C_name_5C);

void func_8010E2AC_39C16C_name_5C(void) {
    func_8010DF5C_39BE1C_name_5C();
    if ((s16)func_80068040_68C40(15) != 0) {
        D_801124D6_3A0396_name_5C--;
    }
    if ((s16)func_80068040_68C40(34) != 0) {
        D_801124D6_3A0396_name_5C--;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010E318_39C1D8_name_5C);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5C_name/398050", D_80112318_3A01D8_name_5C);

void func_8010E560_39C420_name_5C(u32 value) {
    s8 text[8];
    s16 i;

    D_801123F0_3A02B0_name_5C = func_8001A2F8_1AEF8(0x2E);
    D_801123F4_3A02B4_name_5C = func_8001AAAC_1B6AC(D_801123F0_3A02B0_name_5C, 0, 1);
    espPosSet(D_801123F4_3A02B4_name_5C, 39, 24);
    D_801123F2_3A02B2_name_5C = func_8001A2F8_1AEF8(0x38);
    if (value > 99999) {
        value = 99999;
    }
    sprintf((char *)text, (char *)D_80112318_3A01D8_name_5C, value);
    for (i = 0; i < 5; i++) {
        D_801123F6_3A02B6_name_5C[i] = func_8001AAAC_1B6AC(D_801123F2_3A02B2_name_5C, text[i] & 0xF, 0);
        espPosSet(D_801123F6_3A02B6_name_5C[i], i * 12 + 63, 24);
        if (text[i] < '0') {
            espDispOff(D_801123F6_3A02B6_name_5C[i]);
        } else {
            espDispOn(D_801123F6_3A02B6_name_5C[i]);
        }
    }
}

void func_8010E6D4_39C594_name_5C(u32 value) {
    s8 text[8];
    s16 i;

    if (value > 99999) {
        value = 99999;
    }
    sprintf((char *)text, (char *)D_80112318_3A01D8_name_5C, value);
    for (i = 0; i < 5; i++) {
        if (text[i] < '0') {
            espDispOff(D_801123F6_3A02B6_name_5C[i]);
        } else {
            espDispOn(D_801123F6_3A02B6_name_5C[i]);
            func_8001A810_1B410(D_801123F6_3A02B6_name_5C[i], text[i] & 0xF);
        }
    }
}

void func_8010E7C4_39C684_name_5C(void) {
    s16 i;

    func_8001AC44_1B844(D_801123F4_3A02B4_name_5C);
    SprAnimKill(D_801123F0_3A02B0_name_5C);
    for (i = 0; i < 5; i++) {
        func_8001AC44_1B844(D_801123F6_3A02B6_name_5C[i]);
    }
    SprAnimKill(D_801123F2_3A02B2_name_5C);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010E848_39C708_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010E8CC_39C78C_name_5C);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010EE64_39CD24_name_5C);

void func_8010FB28_39D9E8_name_5C(u16 sprite, s16 index) {
    espPosSet(sprite, D_80112174_3A0034_name_5C[index][0] + D_80112A04_3A08C4_name_5C.x - 68.0f, D_80112174_3A0034_name_5C[index][1] + D_80112A04_3A08C4_name_5C.y - 3.0f);
}

void func_8010FBDC_39DA9C_name_5C(u16 sprite, s16 index) {
    D_800CD1DC_main_Struct *data = &D_800F93FC_F9FFC[index];

    espPosSet(sprite, data->unkA, data->unkC);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_8010FC20_39DAE0_name_5C);

void func_8010FFDC_39DE9C_name_5C(s16 index, s32 arg1, s32 arg2, s32 arg3) {
    D_80112408_3A02C8_name_5C[index]->unk_08 = arg1;
    D_80112408_3A02C8_name_5C[index]->unk_0C = arg2;
    D_80112408_3A02C8_name_5C[index]->unk_10 = arg3;
    D_80112408_3A02C8_name_5C[index]->unk_04 = 5.0f;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5C_name/398050", func_80110020_39DEE0_name_5C);
