/*
 * Bowl Over, the lane, the pit behind it, and the pictures of the shells that are left.
 */
#include "common.h"
#include "game/mgobj.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/careffect.h"
#include "overlays/ovl_0E.h"
#include "libfuncs.h"

extern u8 bowlOver_lane; // number of the lane (0 to 2)
extern s8 bowlOver_ballNum; // number of balls that are left
extern s8 bowlOver_lastBallNum; // number of balls in the last frame
extern s8 bowlOver_iconNo; // ball on the screen that disappears next
extern s8 bowlOver_isIconFading[2]; // the ball on the screen disappears
extern s16 bowlOver_iconAlpha[2]; // alpha of the balls on the screen that disappear

/* models for each lane: the lane, the hall around the bowler, and the floor for the run-up */
const s32 bowlOver_laneFiles[3] = { 0x1E0003, 0x1E0004, 0x1E0005 };
const s32 bowlOver_hallFiles[3] = { 0x1E0000, 0x1E0002, 0x1E0000 };
const s32 bowlOver_approachFiles[3] = { 0x1E0006, 0x1E0007, 0x1E0008 };

void bowlOver_BallIconMain(omObjData *obj);

// Fades the picture of a shell when it is thrown.
void bowlOver_BallIconMain(omObjData *obj) {
    s8 i;

    if (bowlOver_lastBallNum > bowlOver_ballNum) {
        espTPLvlFadeSet(bowlOver_ballIcons[bowlOver_iconNo], 0, 0xFF, -0x10);
        bowlOver_isIconFading[bowlOver_iconNo] = 1;
        bowlOver_iconAlpha[bowlOver_iconNo] = 0xFF;
        bowlOver_iconNo++;
    }
    bowlOver_lastBallNum = bowlOver_ballNum;
    for (i = 0; i < 2; i++) {
        if (bowlOver_isIconFading[i] == 1) {
            bowlOver_iconAlpha[i] -= 0x10;
            if (bowlOver_iconAlpha[i] < 0) {
                bowlOver_isIconFading[i] = 0;
                espDispOff(bowlOver_ballIcons[i]);
            }
        }
    }
}

// Loads the lane and the pictures of the shells that are left.
void bowlOver_LaneInit(omObjData *obj) {
    MgObjWork *work;
    s8 i;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    obj->model[0] = ModelRead(bowlOver_laneFiles[bowlOver_lane], 0x20699);
    obj->model[1] = ModelRead3(bowlOver_hallFiles[bowlOver_lane], 0x20699);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->model[2] = ModelRead3(bowlOver_approachFiles[bowlOver_lane], 0x699);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    for (i = 0; i < 2; i++) {
        bowlOver_ballIcons[i] = InitEspriteSlot(espFileLoad(0x1E001A), 0, 1);
        espScaleSet(bowlOver_ballIcons[i], 1.0f, 1.0f);
        espPriSet(bowlOver_ballIcons[i], 8);
        espPosSet(bowlOver_ballIcons[i], 270 - (1 - i) * 24, 48);
    }
    obj->func = bowlOver_BallIconMain;
}

// Adds an invisible box under the pins.
void bowlOver_PitInit(omObjData *obj) {
    MgObjWork *work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);

    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 1;
    obj->model[0] = -1;
    MgObjBoxSet(obj, 0.0f, -250.0f, -5000.0f, 250.0f, 500.0f);
    obj->func = NULL;
}
