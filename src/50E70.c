/*
 * Board: the guide who talks to the player in the pause menu and at events, drawn with a separate
 * camera.
 *
 * Mario Party 3: in src/overlays/ovl_80_shared_board/F5E80.c.
 */
#include "common.h"
#include "game/board.h"
#include "types.h"
#include "libfuncs.h"

extern Vec mbGuideCameraPos;
extern Vec mbGuideCameraAt;
extern Vec mbGuideCameraUp;
extern Vec mbGuideViewportScale;
extern Vec mbGuideViewportTrans;
extern s16 mbGuideOfsY; // always 0

extern u8 mbGuideModelTbl[]; // model of the guide on each board
extern s16 mbGuideOfsX; // always 0

static void MBGuideCameraCreate(void);

// Set up camera 1, which draws the guide character.
static void MBGuideCameraCreate(void) {
    Hu3DCamSetPerspective(1, 40.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(1, &mbGuideCameraPos, &mbGuideCameraAt, &mbGuideCameraUp);
    Hu3DCamUpdateMtx(1);
    CameraViewportSet(1, &mbGuideViewportScale, &mbGuideViewportTrans);
}

// Set the guide's camera up again every frame.
static void MBGuideMain(void) {
    while (1) {
        MBGuideCameraCreate();
        HuPrcVSleep();       
    }
}

// Make the guide model on its own camera, with a message window beside it.
MBGuide *MBGuideCreate(s32 *motions, s32 y) {
    MBGuide *guide = HuMemMemoryAllocTemp(sizeof(MBGuide));
    s32 pos;
    s32 base;

    if (guide != NULL) {
        guide->obj = MBModelCreate(mbGuideModelTbl[GwSystem.current_board_index], motions);
        HuVecCopyXYZ(&guide->obj->scale, 1.43f, 1.43f, 1.43f);
        guide->obj->flags |= 1;
        mbGuideOfsX = 0;
        mbGuideOfsY = 0;
        Hu3DModelCameraSet(guide->obj->omObj1->model[0], 2);
        guide->process = omAddPrcObj(MBGuideMain, 0x4000, 0, 0);
        guide->process->user_data = guide;
        guide->y = 105;
        mbGuideCameraPos.x = 0.0f;
        mbGuideCameraPos.y = 0.0f;
        mbGuideCameraPos.z = 120.0f;
        mbGuideCameraAt.x = 0.0f;
        mbGuideCameraAt.y = 0.0f;
        mbGuideCameraAt.z = 0.0f;
        mbGuideCameraUp.x = 0.0f;
        mbGuideCameraUp.y = 1.0f;
        mbGuideCameraUp.z = 0.0f;
        mbGuideViewportScale.x = 1280.0f;
        mbGuideViewportScale.y = 960.0f;
        mbGuideViewportScale.z = 511.0f;
        mbGuideViewportTrans.x = (-100.0f - mbGuideOfsX) * 4.0f + 640.0f;
        mbGuideViewportTrans.y = (guide->y + mbGuideOfsY) * 4.0f + 480.0f;
        mbGuideViewportTrans.z = 511.5f;
        MBGuideCameraCreate();
        if (GwSystem.current_board_index == 7) {
            base = guide->y;
            pos = y + 80;
            guide->winId = HuWinStyledCreate(75, base + pos, 4);
        } else {
            if (y != 0) {
                base = guide->y;
                pos = y + 90;
                guide->winId = HuWinStyledCreate(91, base + pos, 8);
            } else {
                base = guide->y;
                pos = y + 90;
                guide->winId = HuWinStyledCreate(75, base + pos, 3);
            }
        }
    }
    return guide;
}

// Delete the guide's model, process and message window.
void MBGuideKill(MBGuide* guide) {
    if (guide != NULL) {
        MBModelKill(guide->obj);
        omDelPrcObj(guide->process);
        HuWinStyledKill(guide->winId);
        HuMemMemoryFreeTemp(guide);
    }
}

// Move the guide and its window up or down. y is a screen y; ofsY also shifts the window.
void MBGuidePosSet(MBGuide *guide, s16 winY, s16 ofsY) {
    s16 x;
    s16 y;

    guide->y = winY;
    mbGuideViewportTrans.y = (winY + mbGuideOfsY) * 4.0f + 480.0f;
    if (GwSystem.current_board_index == 7) {
        x = 75;
        y = 80;
        HuWinPosSet(guide->winId, x, guide->y + (ofsY + y));
    } else if (ofsY != 0 && GwSystem.current_board_index != 8) {
        x = 91;
        y = 90;
        HuWinPosSet(guide->winId, x, guide->y + (ofsY + y));
    } else {
        x = 75;
        y = 90;
        HuWinPosSet(guide->winId, x, guide->y + (ofsY + y));
    }
}
