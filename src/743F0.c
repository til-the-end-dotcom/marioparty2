#include "common.h"
#include "game/board.h"

UnkBoard8 *func_8005E688_5F288(s32, s32);
void func_8007388C_7448C(s32 playerNo);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);

extern s16 D_800E20C0_E2CC0;

INCLUDE_ASM("asm/nonmatchings/743F0", func_800737F0_743F0);

INCLUDE_ASM("asm/nonmatchings/743F0", func_8007388C_7448C);

void func_80073BF4_747F4(void) {
    s32 playerNo;
    UnkBoard8 *shade;
    void *data;

    playerNo = (s32)HuPrcCurrentGet()->user_data;
    HuPrcVSleep();
    D_800FDC9C_FE89C = 1;
    shade = func_8005E688_5F288(1, 0);
    data = DataRead(0xA00D6);
    shade->model[0] = SprAnimRead(data);
    SprAnimSet(shade->spriteGroup, 0, shade->model[0], 0);
    SprPrioSet(shade->spriteGroup, 0, 9);
    SprAttrSet(shade->spriteGroup, 0, 0x1000);
    SprPosSet(shade->spriteGroup, 0, 0xA0, 0x78);
    SprScaleSet(shade->spriteGroup, 0, 40.0f, 30.0f);
    func_800824B4_830B4(shade->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(data);
    HuPrcVSleep();
    func_8007388C_7448C(playerNo);
    if (D_800E20C0_E2CC0 == 0) {
        D_800FDC9C_FE89C = 0;
    }
    func_8005E6E4_5F2E4(shade);
    omDelPrcObj(NULL);
}

INCLUDE_ASM("asm/nonmatchings/743F0", func_80073D2C_7492C);
