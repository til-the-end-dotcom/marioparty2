#include "common.h"
#include "game/board.h"

UnkBoard8 *func_8005E688_5F288(s32, s32);
void func_8007388C_7448C(s32 playerNo);
s32 func_8005E6E4_5F2E4(UnkBoard8 *);

extern s16 D_800E20C0_E2CC0;

#include "game/window.h"

extern UnkMBGuideData *D_800E20C4_E2CC4;
extern Unk800CD2A0 D_800CD2B0_CDEB0;
extern s16 D_800FD2A6_FDEA6;
UnkMBGuideData *func_80050304_50F04(Unk800CD2A0 *, s32);
void func_8005057C_5117C(UnkMBGuideData *);
void func_8005B424_5C024(UnkMBGuideData *, s16);
void func_800737F0_743F0(s32 mess, s32 padNo);
void func_800740AC_74CAC(void);
void func_800744C0_750C0(void);
void func_8007E070_7EC70(void);
void func_8008DF9C_8EB9C(s16, s32);
void func_8008E6CC_8F2CC(s16, s16);
void func_8008E2DC_8EEDC(s32, s32);
void func_8008E4D0_8F0D0(s32, s32);

void func_800737F0_743F0(s32 mess, s32 padNo) {
    func_800890CC_89CCC(D_800E20C4_E2CC4->amount, mess, -1, -1);
    func_8008D59C_8E19C(D_800E20C4_E2CC4->amount, 1 << padNo);
    func_80089A48_8A648(D_800E20C4_E2CC4->amount, 0);
    while (func_8008BA30_8C630(D_800E20C4_E2CC4->amount) != 0) {
        HuPrcVSleep();
    }
}

void func_8007388C_7448C(s32 playerNo) {
    UnkBoard8 *sprites;
    void *data;
    s32 choice;
    s32 answer;

    sprites = func_8005E688_5F288(1, 0);
    data = DataRead(0xA0183);
    sprites->model[0] = SprAnimRead(data);
    SprAnimSet(sprites->spriteGroup, 0, sprites->model[0], 0);
    SprPrioSet(sprites->spriteGroup, 0, 7);
    SprAttrSet(sprites->spriteGroup, 0, 0x1000);
    SprPosSet(sprites->spriteGroup, 0, 0xA0, 0x50);
    DataClose(data);
    D_800E20C4_E2CC4 = func_80050304_50F04(&D_800CD2B0_CDEB0, 0);
    D_800E20C4_E2CC4->obj->coords.x -= 1.0f;
    func_800B3160_B3D60(&D_800E20C4_E2CC4->obj->scale, 0.8f, 0.8f, 0.8f);
    func_80043DAC_449AC(D_800E20C4_E2CC4->obj);
    func_800298A4_2A4A4(D_800E20C4_E2CC4->obj->omObj1->model[0], 0x8000, 0x8000);
    D_800E20C4_E2CC4->obj->flags |= 0x10;
    func_800505C4_511C4(D_800E20C4_E2CC4, 0x104, 8);
    func_8005B424_5C024(D_800E20C4_E2CC4, 0x55);
    func_8008E6CC_8F2CC(D_800E20C4_E2CC4->amount, 5);
    func_8008E2DC_8EEDC(D_800E20C4_E2CC4->amount, 1);
    choice = 0;
retry:
    func_800737F0_743F0(0x5C6, playerNo);
    func_8008DF9C_8EB9C(D_800E20C4_E2CC4->amount, 0x5000);
    choice = func_8008BB48_8C748(D_800E20C4_E2CC4->amount, choice, 0);
    switch (choice) {
        case 0:
            break;
        case 1:
            func_8008AD44_8B944(D_800E20C4_E2CC4->amount);
            func_800737F0_743F0(0x5C7, playerNo);
            answer = func_8008BB48_8C748(D_800E20C4_E2CC4->amount, 0, 0);
            func_8008AD44_8B944(D_800E20C4_E2CC4->amount);
            if (answer != 0) {
                goto retry;
            }
            func_800753D4_75FD4(0);
            _ClearFlag(0);
            func_8007E070_7EC70();
            D_800E20C0_E2CC0 = 1;
            func_800737F0_743F0(0x5C8, playerNo);
            break;
        case 2:
            func_8008AD44_8B944(D_800E20C4_E2CC4->amount);
            func_800737F0_743F0(0x5C9, playerNo);
            answer = func_8008BB48_8C748(D_800E20C4_E2CC4->amount, 1, 0);
            func_8008AD44_8B944(D_800E20C4_E2CC4->amount);
            if (answer != 0) {
                goto retry;
            }
            func_800737F0_743F0(0x5CA, playerNo);
            if (func_8008BB48_8C748(D_800E20C4_E2CC4->amount, 1, 0) != 0) {
                func_8008AD44_8B944(D_800E20C4_E2CC4->amount);
                goto retry;
            }
            D_800E20C0_E2CC0 = 1;
            break;
    }
    func_8005E6E4_5F2E4(sprites);
    func_8008E4D0_8F0D0(D_800E20C4_E2CC4->amount, 1);
    func_8005B424_5C024(D_800E20C4_E2CC4, 0x104);
    func_8005057C_5117C(D_800E20C4_E2CC4);
    D_800E20C4_E2CC4 = NULL;
}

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

void func_80073D2C_7492C(s32 playerNo) {
    Process *process;
    Process *child;
    s32 i;

    D_800F851A_F911A = 1;
    func_80078EC8_79AC8();
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0) {
            func_800884AC_890AC(i);
        }
    }
    func_800794F0_7A0F0(0x60);
    func_80028334_28F34(D_800FD2A6_FDEA6, 2);
    func_80029EDC_2AADC(D_800FD2A6_FDEA6, 1);
    D_800E20C0_E2CC0 = 0;
    process = HuPrcCurrentGet();
    child = omAddPrcObj(func_80073BF4_747F4, 0xEFFF, 0, 0);
    child->user_data = (void *)playerNo;
    omPrcSetStatBit(child, 0x80);
    HuPrcChildLink(process, child);
    HuPrcChildWatch();
    func_80028334_28F34(D_800FD2A6_FDEA6, 6);
    func_800794F0_7A0F0(0x7F);
    if (D_800E20C0_E2CC0 != 0) {
        func_800794A8_7A0A8(0x5A);
        InitFadeOut(0, 0x10);
        HuPrcSleep(0x11);
        func_800744C0_750C0();
        func_800740AC_74CAC();
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
    func_80078FF8_79BF8();
    D_800F851A_F911A = 0;
}
