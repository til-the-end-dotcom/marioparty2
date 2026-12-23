#include "common.h"
#include "game/board.h"
#include "types.h"

static void func_80050270_50E70(void);

extern Vec D_800DF960_E0560;
extern Vec D_800DF96C_E056C;
extern Vec D_800DF978_E0578;
extern Vec D_800DF984_E0584;
extern Vec D_800DF990_E0590;
extern s16 D_800DF99E_E059E;

extern u8 D_800CC0E0_CCCE0[];
extern s16 D_800DF99C_E059C;
s32 func_8008DFC4_8EBC4(s32, s32, s32);

static void func_80050270_50E70(void) {
    func_800202DC_20EDC(1, 40.0f, 80.0f, 8000.0f);
    func_80020260_20E60(1, &D_800DF960_E0560, &D_800DF96C_E056C, &D_800DF978_E0578);
    func_800203DC_20FDC(1);
    CameraViewportSet(1, &D_800DF984_E0584, &D_800DF990_E0590);
}

static void func_800502D8_50ED8(void) {
    while (1) {
        func_80050270_50E70();
        HuPrcVSleep();       
    }
}

UnkMBGuideData *func_80050304_50F04(s32 *motions, s32 y) {
    UnkMBGuideData *guide = HuMemMemoryAllocTemp(sizeof(UnkMBGuideData));
    s32 pos;
    s32 base;

    if (guide != NULL) {
        guide->obj = func_80043510_44110(D_800CC0E0_CCCE0[GwSystem.current_board_index], motions);
        func_800B3160_B3D60(&guide->obj->scale, 1.43f, 1.43f, 1.43f);
        guide->obj->flags |= 1;
        D_800DF99C_E059C = 0;
        D_800DF99E_E059E = 0;
        func_80029EDC_2AADC(guide->obj->omObj1->model[0], 2);
        guide->unk_04 = omAddPrcObj(func_800502D8_50ED8, 0x4000, 0, 0);
        guide->unk_04->user_data = guide;
        guide->spriteGroup = 105;
        D_800DF960_E0560.x = 0.0f;
        D_800DF960_E0560.y = 0.0f;
        D_800DF960_E0560.z = 120.0f;
        D_800DF96C_E056C.x = 0.0f;
        D_800DF96C_E056C.y = 0.0f;
        D_800DF96C_E056C.z = 0.0f;
        D_800DF978_E0578.x = 0.0f;
        D_800DF978_E0578.y = 1.0f;
        D_800DF978_E0578.z = 0.0f;
        D_800DF984_E0584.x = 1280.0f;
        D_800DF984_E0584.y = 960.0f;
        D_800DF984_E0584.z = 511.0f;
        D_800DF990_E0590.x = (-100.0f - D_800DF99C_E059C) * 4.0f + 640.0f;
        D_800DF990_E0590.y = (guide->spriteGroup + D_800DF99E_E059E) * 4.0f + 480.0f;
        D_800DF990_E0590.z = 511.5f;
        func_80050270_50E70();
        if (GwSystem.current_board_index == 7) {
            base = guide->spriteGroup;
            pos = y + 80;
            guide->amount = func_8008DFC4_8EBC4(75, base + pos, 4);
        } else {
            if (y != 0) {
                base = guide->spriteGroup;
                pos = y + 90;
                guide->amount = func_8008DFC4_8EBC4(91, base + pos, 8);
            } else {
                base = guide->spriteGroup;
                pos = y + 90;
                guide->amount = func_8008DFC4_8EBC4(75, base + pos, 3);
            }
        }
    }
    return guide;
}

void func_8005057C_5117C(UnkMBGuideData* arg0) {
    if (arg0 != NULL) {
        func_8004430C_44F0C(arg0->obj);
        omDelPrcObj(arg0->unk_04);
        func_8008E6AC_8F2AC(arg0->amount);
        HuMemMemoryFreeTemp(arg0);
    }
}

void func_800505C4_511C4(UnkMBGuideData *arg0, s16 arg1, s16 arg2) {
    s16 x;
    s16 y;

    arg0->spriteGroup = arg1;
    D_800DF990_E0590.y = (arg1 + D_800DF99E_E059E) * 4.0f + 480.0f;
    if (GwSystem.current_board_index == 7) {
        x = 0x4B;
        y = 0x50;
        func_800896DC_8A2DC(arg0->amount, x, arg0->spriteGroup + (arg2 + y));
    } else if (arg2 != 0 && GwSystem.current_board_index != 8) {
        x = 0x5B;
        y = 0x5A;
        func_800896DC_8A2DC(arg0->amount, x, arg0->spriteGroup + (arg2 + y));
    } else {
        x = 0x4B;
        y = 0x5A;
        func_800896DC_8A2DC(arg0->amount, x, arg0->spriteGroup + (arg2 + y));
    }
}
