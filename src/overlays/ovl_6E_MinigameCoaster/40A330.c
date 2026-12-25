/*
 * The start of the Mini-Game Coaster: the player arrives, may hear the rules and picks the Easy, Normal or Hard
 * Course. The Hard Course needs a finished Normal Course. Mario Party 3 has no coaster.
 */
#include "common.h"
#include "rom.h"
#include "game/board.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/coaster.h"

#define OBJ_MODEL(obj) ((obj)->omObj1->model[0])
#define OPEN_MESSAGE(message, x, y)                                                   \
    HuWinMesMaxSizeGet(1, size, message);                                                  \
    window = MBWinBlankCreate((320 - size[0]) / 2 + (x), y, size[0], size[1]);           \
    HuWinMesSet(window, message, -1, -1);                                           \
    HuWinMesSpeedSet(window, 0);                                                         \
    MBWinSpinOpen(window)
#define CONFIRM_MESSAGE(message)                                                      \
    OPEN_MESSAGE(message, 0, 150);                                                    \
    MBWinInputTextWait(window, 0);                                                         \
    HuWinData[window].stat = 1;                                                     \
    HuPrcVSleep();                                                                    \
    coasterStart_WinPadSet(window);                                                            \
    choice = HuWinChoiceWait(window, 0, 1);                                             \
    MBWinSpinClose(window)

extern Object *coasterStart_SceneObjs[]; // 0: the guide, 1 and 2: two others, 3: the car
extern Vec coasterStart_CarStartPos; // where the car starts
extern Vec coasterStart_CarGoalPos; // where the car stops
extern Vec coasterStart_Obj1Pos; // place of object 1
extern Vec coasterStart_Obj2Pos; // place of object 2
extern Vec coasterStart_PipePos; // place of the pipe
extern Vec coasterStart_GuidePos; // place of the guide
extern Vec coasterStart_PlayerPosA[]; // places of player and partner
extern Vec coasterStart_PlayerPosB[]; // places in the car
extern s32 *coasterStart_PlayerMotionTbl[]; // motions of each character
extern s32 coasterStart_GuideMotions[]; // motions of the guide
extern Vec coasterStart_GuideJumpPos; // where the guide lands
extern Vec coasterStart_PlayerJumpPos[]; // where the players land

//?
void coasterStart_ObjKill(void);
void coasterStart_MapKill(void);
void coasterStart_ObjInit(void);
void coasterStart_CameraInit(void);
void coasterStart_Main(void);
void coasterStart_ExitCheck(omObjData *);

// Entry of the start of the Mini-Game Coaster.
void coasterStart_OvlEntry(void) {
    GwSystem.current_board_index = 7;
    omInitObjMan(50, 10);
    coasterStart_CameraInit();
    coasterStart_ObjInit();
    HuWinInit();
    MBSprSetInit();
    omAddPrcObj(coasterStart_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, coasterStart_ExitCheck);
}

// Lets only player 1 answer a window.
void coasterStart_WinPadSet(s16 win) {
    s32 pads = 1 << gPlayers[0].port;
    HuWinPadMaskSet(win, pads);
}

// Plays the second motion of the car after a wait.
void coasterStart_CarDoorProc(void) {
    HuPrcSleep(22);
    Hu3DMotionAttrChange(OBJ_MODEL(coasterStart_SceneObjs[3]), HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    omDelPrcObj(NULL);
}

// The pipe grows, guide and players jump out.
void coasterStart_ArriveExec(void) {
    Vec dir;
    f32 speed[4];
    Vec pos;
    Vec target;
    f32 step;
    Object *pipe;
    s32 i;
    s32 j;
    s32 stopped;

    for (i = 0; i < 2; i++) {
        MBPlayerModelCreate(i, coasterStart_PlayerMotionTbl[gPlayers[i].character], 2);
        HuVecCopy3F(&gPlayers[i].player_obj->coords, &coasterStart_PipePos);
        gPlayers[i].flags |= 2;
        MBVecDirGet(&gPlayers[i].player_obj->coords, &Hu3DCameraCur->pos, &gPlayers[i].player_obj->rot);
        MBMotionSet(gPlayers[i].player_obj, 0, 0);
        MBModelDispOff(gPlayers[i].player_obj);
        Hu3DMotionAttrChange(OBJ_MODEL(gPlayers[i].player_obj), HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    }

    pipe = MBModelCreate(14, NULL);
    HuVecCopy3F(&pipe->coords, &coasterStart_PipePos);
    HuVecCopyXYZ(&pipe->scale, 0.0f, 0.0f, 0.0f);
    coasterStart_SceneObjs[1] = MBModelCreate(176, NULL);
    MBModelTempAllocFree(coasterStart_SceneObjs[1]);
    coasterStart_SceneObjs[2] = MBModelCreate(175, NULL);
    MBModelTempAllocFree(coasterStart_SceneObjs[2]);
    coasterStart_SceneObjs[3] = MBModelCreate(171, NULL);
    MBModelTempAllocFree(coasterStart_SceneObjs[3]);
    coasterStart_SceneObjs[4] = MBModelCreate(177, NULL);
    Hu3DModelAttrChange(OBJ_MODEL(coasterStart_SceneObjs[4]), HU3D_ATTR_BLANK, HU3D_ATTR_BLANK);
    Hu3DModelRemakeStatic(OBJ_MODEL(coasterStart_SceneObjs[4]));
    MBModelTempAllocFree(coasterStart_SceneObjs[4]);
    HuVecCopy3F(&coasterStart_SceneObjs[1]->coords, &coasterStart_Obj1Pos);
    HuVecCopy3F(&coasterStart_SceneObjs[2]->coords, &coasterStart_Obj2Pos);
    HuVecCopy3F(&coasterStart_SceneObjs[3]->coords, &coasterStart_CarStartPos);
    HuVecCopyXYZ(&coasterStart_SceneObjs[3]->scale, 1.3f, 1.3f, 1.3f);
    HuVecCopyXYZ(&coasterStart_SceneObjs[3]->rot, -1.0f, 0.0f, 0.0f);
    Hu3DMotionAttrChange(OBJ_MODEL(coasterStart_SceneObjs[1]), HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(OBJ_MODEL(coasterStart_SceneObjs[2]), HU3D_MOTATTR_LOOP, HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(OBJ_MODEL(coasterStart_SceneObjs[3]), 4.0f);
    WipeColorSet(255, 255, 255);
    InitFadeIn(2, 16);
    HuPrcSleep(16);
    HuAudFXPlay(0x326);
    for (i = 0; i < 90; i += 10) {
        pipe->scale.z = 1.0f;
        pipe->scale.x = 1.0f;
        pipe->scale.y = sinf(i * (M_PI / 180.0));
        HuPrcVSleep();
    }

    coasterStart_SceneObjs[0] = MBModelCreate(167, coasterStart_GuideMotions);
    HuVecCopy3F(&coasterStart_SceneObjs[0]->coords, &coasterStart_PipePos);
    MBVecDirGet(&coasterStart_SceneObjs[0]->coords, &Hu3DCameraCur->pos, &coasterStart_SceneObjs[0]->rot);
    MBMotionSet(coasterStart_SceneObjs[0], 1, 2);
    HuAudFXPlay(0x328);
    MBModelDispOn(coasterStart_SceneObjs[0]);
    step = HuVecDistance(&coasterStart_SceneObjs[0]->coords, &coasterStart_GuideJumpPos) / 6.0f;
    MBVecDirGet(&coasterStart_SceneObjs[0]->coords, &coasterStart_GuideJumpPos, &dir);
    for (i = 0; i < 6; i++) {
        coasterStart_SceneObjs[0]->coords.x += step * dir.x;
        coasterStart_SceneObjs[0]->velocity.x += step * dir.y;
        coasterStart_SceneObjs[0]->coords.z += step * dir.z;
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        HuAudFXPlay(0x328);
        MBMotionSet(gPlayers[i].player_obj, 0, 0);
        MBModelDispOn(gPlayers[i].player_obj);
        step = HuVecDistance(&gPlayers[i].player_obj->coords, &coasterStart_PlayerJumpPos[i]) / 6.0f;
        MBVecDirGet(&gPlayers[i].player_obj->coords, &coasterStart_PlayerJumpPos[i], &dir);
        for (j = 0; j < 6; j++) {
            gPlayers[i].player_obj->coords.x += step * dir.x;
            gPlayers[i].player_obj->velocity.x += step * dir.y;
            gPlayers[i].player_obj->coords.z += step * dir.z;
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x327);
    HuAudFXPlay(0x457);
    MBTweenMoveCreate(0, &coasterStart_CarGoalPos, 24, coasterStart_SceneObjs[3]);
    omAddPrcObj(coasterStart_CarDoorProc, 0x300, 0, 0);
    for (i = 90; i >= 0; i -= 10) {
        pipe->scale.y = sinf(i * (M_PI / 180.0));
        HuPrcVSleep();
    }
    MBModelKill(pipe);

    speed[0] = 0.59f;
    speed[1] = 1.21f;
    speed[2] = 0.77f;
    speed[3] = 1.0f;
    for (i = 0; i < 2; i++) {
        HuVecCopy3F(&gPlayers[i].player_obj->coords, &coasterStart_PlayerPosA[i]);
    }
    while (TRUE) {
        stopped = 0;
        for (i = 0; i < 2; i++) {
            gPlayers[i].player_obj->velocity.x -= speed[i];
            if (gPlayers[i].player_obj->velocity.x <= 0.0f) {
                gPlayers[i].player_obj->velocity.x = 0.0f;
                if (speed[i] != 0.0f) {
                    MBMotionShiftSet(gPlayers[i].player_obj, 2, 0, 5, 2);
                }
                speed[i] = 0.0f;
                stopped++;
            }
            speed[i] *= 1.1f;
        }
        if (stopped == 2) {
            break;
        }
        HuPrcVSleep();
    }

    PlayMusic(14);
    speed[0] = 50.0f;
    HuVecCopy3F(&coasterStart_SceneObjs[0]->coords, &coasterStart_GuidePos);
    coasterStart_SceneObjs[0]->velocity.x = 700.0f;
    do {
        coasterStart_SceneObjs[0]->velocity.x -= speed[0];
        if (coasterStart_SceneObjs[0]->velocity.x <= 0.0f) {
            coasterStart_SceneObjs[0]->velocity.x = 0.0f;
            break;
        }
        if (coasterStart_SceneObjs[0]->velocity.x < 200.0f) {
            HuVecCopy3F(&pos, &coasterStart_SceneObjs[0]->coords);
            pos.z += 200.0f;
            MBTweenTurnCreate(0, &pos, 10, gPlayers[0].player_obj);
            MBTweenTurnCreate(0, &pos, 10, gPlayers[1].player_obj);
            MBMotionSet(gPlayers[0].player_obj, 3, 2);
            MBMotionSet(gPlayers[1].player_obj, 3, 2);
            HuVecCopy3F(&gPlayers[0].player_obj->coords, &coasterStart_PlayerPosB[0]);
            HuVecCopy3F(&gPlayers[1].player_obj->coords, &coasterStart_PlayerPosB[1]);
        }
        HuPrcVSleep();
    } while (TRUE);
    HuVecCopy3F(&target, &gPlayers[0].player_obj->coords);
    target.z += 200.0f;
    MBTweenTurnCreate(0, &target, 10, coasterStart_SceneObjs[0]);
    HuPrcSleep(5);
    MBMotionShiftSet(gPlayers[0].player_obj, 2, 0, 5, 2);
    MBMotionShiftSet(gPlayers[1].player_obj, 2, 0, 5, 2);
    HuPrcSleep(5);
    MBMotionShiftSet(coasterStart_SceneObjs[0], 0, 0, 5, 2);
}

// Shows a message and waits.
void coasterStart_MesExec(s32 message, s32 x, s32 y) {
    s16 size[2];
    s16 window;

    HuWinMesMaxSizeGet(1, size, message);
    window = MBWinBlankCreate((320 - size[0]) / 2 + x, y, size[0], size[1]);
    HuWinMesSet(window, message, -1, -1);
    HuWinMesSpeedSet(window, 0);
    MBWinSpinOpen(window);
    MBWinInputWait(window, 0);
    MBWinSpinClose(window);
}

// GOTO-REVIEW: the menu starts again from every case of the switch. Tried: while (TRUE) and do...while with continue. With a real loop the
// compiler keeps the constants 1 and 320 in registers for all rounds. The original loads them again each time.
void coasterStart_Main(void) {
    s16 size[2];
    s32 icon[3];
    Vec dir;
    Process *process;
    s16 window;
    s32 choice;
    s16 cursor;
    s32 result;

    HmfLightMaxSet(1);
    HmfLightColorSet(0, 120, 120, 120);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    coasterStart_ArriveExec();

    CONFIRM_MESSAGE(0x5E4);
    if (choice == 0) {
        coasterStart_MesExec(0x5E5, 20, 150);
        icon[0] = MBSprSlotCreate(0xA00A3, 32, 60, 100);
        icon[2] = MBSprSlotCreate(0xA00A4, 32, 60, 100);
        MBSprSlotTPLvlSet(icon[2], 255);
        MBSprSlotAttrSet(icon[2], 0x1000);
        MBSprSlotColorSet(icon[2], 255, 211, 79);
        icon[1] = MBSprSlotCreate(0xA00A0, 16, 60, 95);
        coasterStart_MesExec(0x5E6, 30, 150);
        MBSprSlotKill(icon[0]);
        MBSprSlotKill(icon[1]);
        MBSprSlotKill(icon[2]);
        coasterStart_MesExec(0x5E7, 20, 150);
        coasterStatus_LifeCreate();
        coasterStart_MesExec(0x5E8, 10, 150);
        coasterStatus_LifeKill();
        coasterStatus_CoinCreate();
        coasterStart_MesExec(0x5E9, 20, 150);
        coasterStatus_CoinKill();
        icon[0] = MBSprSlotCreate(0xA00A3, 32, 60, 100);
        icon[2] = MBSprSlotCreate(0xA00A4, 32, 60, 100);
        MBSprSlotTPLvlSet(icon[2], 255);
        MBSprSlotAttrSet(icon[2], 0x1000);
        MBSprSlotColorSet(icon[2], 255, 211, 79);
        icon[1] = MBSprSlotCreate(0xA00A2, 16, 60, 95);
        coasterStart_MesExec(0x5EA, 30, 150);
        MBSprSlotKill(icon[0]);
        MBSprSlotKill(icon[1]);
        MBSprSlotKill(icon[2]);
        coasterStart_MesExec(0x5EB, 0, 150);
    }
    coasterStart_MesExec(0x5EC, 20, 150);

    if (_CheckFlag(FLAG_COASTER_NORMAL_CLEAR)) {
        cursor = 2;
    } else if (_CheckFlag(FLAG_COASTER_EASY_CLEAR)) {
        cursor = 1;
    } else {
        cursor = choice = 0;
    }
retry:
    OPEN_MESSAGE(0x5ED, 20, 140);
    coasterStart_WinPadSet(window);
    result = HuWinChoiceWait(window, cursor, 1);
    cursor = result;
    choice = result;
    coasterWork.difficulty = choice;
    MBWinSpinClose(window);
    switch (choice) {
        case 0:
            CONFIRM_MESSAGE(0x5EE);
            if (choice != 0) {
                goto retry;
            }
            break;
        case 1:
            CONFIRM_MESSAGE(0x5EF);
            if (choice != 0) {
                goto retry;
            }
            break;
        case 2:
            if (!_CheckFlag(FLAG_COASTER_NORMAL_CLEAR)) {
                coasterStart_MesExec(0x5F0, 0, 150);
                goto retry;
            }
            CONFIRM_MESSAGE(0x5F1);
            if (choice != 0) {
                goto retry;
            }
            break;
    }
    switch (coasterWork.difficulty) {
        case 0:
            coasterStart_MesExec(0x5F2, 0, 150);
            break;
        case 1:
            coasterStart_MesExec(0x5F3, 0, 150);
            break;
        case 2:
            coasterStart_MesExec(0x5F4, 0, 150);
            break;
    }

    HuAudSeqFadeOut(60);
    MBVecForwardSet(&dir);
    process = MBVecTurnCreate(&coasterStart_SceneObjs[0]->rot, &dir, &coasterStart_SceneObjs[0]->rot, 10);
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
    MBMotionSet(coasterStart_SceneObjs[0], 2, 0);
    Hu3DMotionAttrChange(OBJ_MODEL(coasterStart_SceneObjs[1]), HU3D_MOTATTR_PAUSE, 0);
    HuPrcSleep(15);
    HuAudFXPlay(0x454);
    HuPrcSleep(15);
    coasterStart_SceneObjs[3]->velocity.x += 1000.0f;
    coasterStart_SceneObjs[3]->coords.y -= 1000.0f;
    gPlayers[0].player_obj->velocity.x += 1000.0f;
    gPlayers[0].player_obj->coords.y -= 1000.0f;
    gPlayers[1].player_obj->velocity.x += 1000.0f;
    gPlayers[1].player_obj->coords.y -= 1000.0f;
    Hu3DMotionAttrChange(OBJ_MODEL(coasterStart_SceneObjs[2]), HU3D_MOTATTR_PAUSE, 0);
    Hu3DMotionSpeedSet(OBJ_MODEL(coasterStart_SceneObjs[2]), 2.0f);
    HuAudFXPlay(0x453);
    HuPrcSleep(20);
    coasterStart_SceneObjs[3]->velocity.y = -1.0f;
    coasterStart_SceneObjs[3]->velocity.z = -5.0f;
    HuAudFXPlay(0x452);
    MBPlayerVibrate(-1, 2);
    HuPrcSleep(4);
    gPlayers[0].player_obj->coords.y += 60.0f;
    gPlayers[1].player_obj->coords.y += 60.0f;
    MBMotionSet(gPlayers[0].player_obj, 6, 2);
    MBMotionSet(gPlayers[1].player_obj, 6, 2);
    CharFXPlayPlayer(0x111, 0);
    CharFXPlayPlayer(0x111, 1);
    HuPrcSleep(3);
    gPlayers[0].player_obj->velocity.y = -0.0f;
    gPlayers[0].player_obj->velocity.z = -5.0f;
    gPlayers[1].player_obj->velocity.y = -0.0f;
    gPlayers[1].player_obj->velocity.z = -5.0f;
    HuPrcSleep(30);
    omSysExitReq = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Frees everything and returns.
void coasterStart_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        coasterStart_MapKill();
        coasterStart_ObjKill();
        HuWinAllKill();
        MBSprSetCloseAll();
        omOvlReturnEx(1);
    }
}

// Fades out once the scene is over.
void coasterStart_ExitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(2, 16);
        obj->func = coasterStart_ExitWait;
    }
}

// Clears the lists of figures and sprites.
void coasterStart_ObjInit(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
    MBTweenInit();
}

// Removes the figures and sprites.
void coasterStart_ObjKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }

    for (i = 0; i < 5; i++) {
        if (coasterStart_SceneObjs[i] != NULL) {
            MBModelKill(coasterStart_SceneObjs[i]);
            coasterStart_SceneObjs[i] = NULL;
        }
    }

    MBMotionEndShiftClose();
    MBSprSlotKillAll();
    MBTweenStoppedKill();
}

// Sets the camera and loads the ground.
void coasterStart_CameraInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0, 0, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBBackLoad(0x2E);
}

// Frees the ground.
void coasterStart_MapKill(void) {
    MBBackKill();
    MBBackClose();
}
