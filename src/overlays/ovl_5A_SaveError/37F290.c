/*
 * The picture that is shown when the save memory does not work. Any button goes on to the logos.
 * Mario Party 3 has the same screen (overlay slerror).
 */
#include "common.h"
#include "game/board.h"
#include "game/ovlno.h"

void slError_Main(void);

// Shows a picture until a button is pressed, then goes on to the logos.
void slError_Main(void) {
    MBSprSet *spr;
    void *data;

    HuWinInit();
    MBSprSetInit();
    spr = MBSprSetCreate(1, 0);
    data = DataRead(0x100019);
    spr->model[0] = SprAnimRead(data);
    SprAnimSet(spr->spriteGroup, 0, spr->model[0], 0);
    SprPrioSet(spr->spriteGroup, 0, 10);
    SprAttrSet(spr->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(spr->spriteGroup, 0, 160, 120);
    HuSprColorAlphaSet(spr->spriteGroup, 0, 255, 255, 255, 255);
    DataClose(data);
    InitFadeIn(255, 8);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    do {
        HuPrcVSleep();
    } while (!((HuPadBtnDown[0] | HuPadBtnDown[1] | HuPadBtnDown[2] | HuPadBtnDown[3]) & 0xF00F));
    InitFadeOut(255, 8);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    MBSprSetKill(spr);
    MBSprSetCloseAll();
    HuWinAllKill();
    omOvlGotoEx(OVL_BOOT_LOGOS, 0, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_FRAMEBUF_3);
    omOvlKill();
    HuPrcVSleep();
}

// Overlay entry.
void slError_OvlEntry0(void) {
    omInitObjMan(0xA, 0xA);
    omSysObjInit();
    omAddPrcObj(slError_Main, 0x1005, 0, 0);
}
