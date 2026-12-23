#include "common.h"

void func_80102830_37F2C0_name_5A(void);

#include "game/board.h"
UnkBoard8 *func_8005E688_5F288(s16 arg0, s16 arg1);
void func_8005E6E4_5F2E4(UnkBoard8 *arg0);
extern u16 D_8010163C_10223C[];

void func_80102830_37F2C0_name_5A(void) {
    UnkBoard8 *spr;
    void *data;

    func_80088640_89240();
    func_8005E570_5F170();
    spr = func_8005E688_5F288(1, 0);
    data = DataRead(0x100019);
    spr->model[0] = SprAnimRead(data);
    SprAnimSet(spr->spriteGroup, 0, spr->model[0], 0);
    SprPrioSet(spr->spriteGroup, 0, 10);
    SprAttrSet(spr->spriteGroup, 0, 0x1000);
    SprPosSet(spr->spriteGroup, 0, 160, 120);
    func_800824B4_830B4(spr->spriteGroup, 0, 255, 255, 255, 255);
    DataClose(data);
    InitFadeIn(255, 8);
    while (func_8008F618_90218()) {
        HuPrcVSleep();
    }
    do {
        HuPrcVSleep();
    } while (!((D_8010163C_10223C[0] | D_8010163C_10223C[1] | D_8010163C_10223C[2] | D_8010163C_10223C[3]) & 0xF00F));
    InitFadeOut(255, 8);
    while (func_8008F618_90218()) {
        HuPrcVSleep();
    }
    func_8005E6E4_5F2E4(spr);
    func_8005E584_5F184();
    func_8008CE5C_8DA5C();
    omOvlGotoEx(0x57, 0, 0x81);
    omOvlKill();
    HuPrcVSleep();
}

void func_801029C8_37F458_name_5A(void) {
    omInitObjMan(0xA, 0xA);
    func_80079128_79D28();
    omAddPrcObj(func_80102830_37F2C0_name_5A, 0x1005, 0, 0);
}
