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

INCLUDE_ASM("asm/nonmatchings/50E70", func_80050304_50F04);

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
