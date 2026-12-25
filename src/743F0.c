/*
 * Pause menu of the Mini-Game Coaster.
 */
#include "common.h"
#include "game/board.h"
#include "game/window.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#include "game/wipe_defs.h"

extern s16 coasterPauseQuitF;

extern MBGuide *coasterPauseGuide;
extern s32 coasterPauseGuideMotionTbl[]; // number and files of the motions of the guide

void coasterPause_MenuExec(s32 playerNo);
void coasterPause_MesShow(s32 mess, s32 padNo);

// Shows a message of the guide and waits for the text.
void coasterPause_MesShow(s32 mess, s32 padNo) {
    HuWinMesSet(coasterPauseGuide->winId, mess, -1, -1);
    HuWinPadMaskSet(coasterPauseGuide->winId, 1 << padNo);
    HuWinMesSpeedSet(coasterPauseGuide->winId, 0);
    while (HuWinStatGet(coasterPauseGuide->winId) != 0) {
        HuPrcVSleep();
    }
}

// GOTO-REVIEW: asks again from every case of the switch. Tried: do and while with continue, with a return or a break at the end. With a real
// loop the compiler keeps the constant 1 in a register for all rounds. The original loads it again each time.
void coasterPause_MenuExec(s32 playerNo) {
    MBSprSet *sprites;
    void *data;
    s32 choice;
    s32 answer;

    sprites = MBSprSetCreate(1, 0);
    data = DataRead(0xA0183);
    sprites->model[0] = SprAnimRead(data);
    SprAnimSet(sprites->spriteGroup, 0, sprites->model[0], 0);
    SprPrioSet(sprites->spriteGroup, 0, 7);
    SprAttrSet(sprites->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(sprites->spriteGroup, 0, 0xA0, 0x50);
    DataClose(data);
    coasterPauseGuide = MBGuideCreate(coasterPauseGuideMotionTbl, 0);
    coasterPauseGuide->obj->coords.x -= 1.0f;
    HuVecCopyXYZ(&coasterPauseGuide->obj->scale, 0.8f, 0.8f, 0.8f);
    MBModelTempAllocFree(coasterPauseGuide->obj);
    Hu3DModelAttrChange(coasterPauseGuide->obj->omObj1->model[0], HU3D_ATTR_NOPAUSE, HU3D_ATTR_NOPAUSE);
    coasterPauseGuide->obj->flags |= 0x10;
    MBGuidePosSet(coasterPauseGuide, 0x104, 8);
    sMBPauseGuideMove(coasterPauseGuide, 0x55);
    HuWinStyledPriSet(coasterPauseGuide->winId, 5);
    HuWinStyledOpen(coasterPauseGuide->winId, 1);
    choice = 0;
retry:
    coasterPause_MesShow(0x5C6, playerNo);
    HuWinAdvanceButtonSet(coasterPauseGuide->winId, 0x5000);
    choice = HuWinChoiceWait(coasterPauseGuide->winId, choice, 0);
    switch (choice) {
        case 0:
            break;
        case 1:
            HuWinMesClear(coasterPauseGuide->winId);
            coasterPause_MesShow(0x5C7, playerNo);
            answer = HuWinChoiceWait(coasterPauseGuide->winId, 0, 0);
            HuWinMesClear(coasterPauseGuide->winId);
            if (answer != 0) {
                goto retry;
            }
            coaster_FlagSet(0);
            _ClearFlag(FLAG_BOARD_SAVED);
            SLSaveCoasterBackup();
            coasterPauseQuitF = 1;
            coasterPause_MesShow(0x5C8, playerNo);
            break;
        case 2:
            HuWinMesClear(coasterPauseGuide->winId);
            coasterPause_MesShow(0x5C9, playerNo);
            answer = HuWinChoiceWait(coasterPauseGuide->winId, 1, 0);
            HuWinMesClear(coasterPauseGuide->winId);
            if (answer != 0) {
                goto retry;
            }
            coasterPause_MesShow(0x5CA, playerNo);
            if (HuWinChoiceWait(coasterPauseGuide->winId, 1, 0) != 0) {
                HuWinMesClear(coasterPauseGuide->winId);
                goto retry;
            }
            coasterPauseQuitF = 1;
            break;
    }
    MBSprSetKill(sprites);
    HuWinStyledClose(coasterPauseGuide->winId, 1);
    sMBPauseGuideMove(coasterPauseGuide, 0x104);
    MBGuideKill(coasterPauseGuide);
    coasterPauseGuide = NULL;
}

// Process: dims the screen and runs the pause menu.
void coasterPause_Main(void) {
    s32 playerNo;
    MBSprSet *shade;
    void *data;

    playerNo = (s32)HuPrcCurrentGet()->user_data;
    HuPrcVSleep();
    HmfPauseF = 1;
    shade = MBSprSetCreate(1, 0);
    data = DataRead(0xA00D6);
    shade->model[0] = SprAnimRead(data);
    SprAnimSet(shade->spriteGroup, 0, shade->model[0], 0);
    SprPrioSet(shade->spriteGroup, 0, 9);
    SprAttrSet(shade->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(shade->spriteGroup, 0, 0xA0, 0x78);
    SprScaleSet(shade->spriteGroup, 0, 40.0f, 30.0f);
    HuSprColorAlphaSet(shade->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(data);
    HuPrcVSleep();
    coasterPause_MenuExec(playerNo);
    if (coasterPauseQuitF == 0) {
        HmfPauseF = 0;
    }
    MBSprSetKill(shade);
    omDelPrcObj(NULL);
}

// Pauses the Mini-Game Coaster and waits for the pause menu.
void coasterPause_Create(s32 playerNo) {
    Process *process;
    Process *child;
    s32 i;

    HuWinPauseF = 1;
    omAllPause();
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0) {
            ResetVibrator(i);
        }
    }
    HuAudSeqVolSet(0x60);
    Hu3DModelLayerSet(HuSprReplayHookModelId, 2);
    Hu3DModelCameraSet(HuSprReplayHookModelId, 1);
    coasterPauseQuitF = 0;
    process = HuPrcCurrentGet();
    child = omAddPrcObj(coasterPause_Main, 0xEFFF, 0, 0);
    child->user_data = (void *)playerNo;
    omPrcSetStatBit(child, OM_STAT_NO_ALL_PAUSE);
    HuPrcChildLink(process, child);
    HuPrcChildWatch();
    Hu3DModelLayerSet(HuSprReplayHookModelId, 6);
    HuAudSeqVolSet(0x7F);
    if (coasterPauseQuitF != 0) {
        HuAudSeqFadeOut(0x5A);
        InitFadeOut(WIPE_FADE, 0x10);
        HuPrcSleep(0x11);
        coaster_Exit();
        coaster_OvlEnd();
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
    omAllResume();
    HuWinPauseF = 0;
}
