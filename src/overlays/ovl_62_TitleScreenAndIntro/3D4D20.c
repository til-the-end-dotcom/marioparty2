/*
 * Overlay entries of the title screen and of the opening scene. Mario Party 3 has the same overlay (opening).
 */
#include "common.h"
#include "rom.h"
#include "types.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/mgobj.h"

extern s32 opening_EntryNo; // entry of the overlay: 0 is the title, 1 the opening scene

void opening_Setup(void);
void opening_TitleCreate(void);

void opening_SceneCreate(void);

// Prepares the overlay and its picture.
void opening_Setup(void) {
    omInitObjMan(38, 4);
    HmfSprInit(32);
    omSysObjInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBTweenInit();
    MBSprSlotInit();
    MBDiceInit();
    HuAudSeqStop();
    HuWinInit();
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 128, 128, 128);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(1, 0.0f, 64.0f, 192.0f);
    pauseInfoDispF = 0;
}

// Entry of the title screen.
void opening_OvlEntry0(void) {
    opening_EntryNo = 0;
    opening_Setup();
    opening_TitleCreate();
}

// Entry of the opening scene.
void opening_OvlEntry1(void) {
    opening_EntryNo = 1;
    opening_Setup();
    opening_SceneCreate();
}

// Which entry was used.
s32 opening_EntryGet(void) {
    return opening_EntryNo;
}
