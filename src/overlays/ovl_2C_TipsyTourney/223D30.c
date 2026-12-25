/*
 * Tipsy Tourney, everyone for themselves: the whole minigame.
 * Each player tilts a floor to roll a shell over its tiles; a tile flips when the shell is on it. The first player who
 * has flipped all tiles wins.
 * Objects: background, floors, shells, players. The mesh of a floor is changed so that each tile can turn by itself.
 * The computer players do the edge first and then the middle.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/hmfman.h"
#include "game/sprite.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define FLOOR_SIZE 5 // a floor has 5 * 5 tiles
#define TILE_FLIPPED -1 // the tile has finished its turn

typedef struct UnkSphere {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 radius;
} UnkSphere;

/* face of a model */
typedef struct FloorTile {
    /* 0x00 */ u8 vtxNum;
    /* 0x02 */ s16 vtxNo[4];
    /* 0x0C */ Vec center;
} FloorTile; // size: 0x18

typedef struct CpuStick {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} CpuStick;

extern f32 tipsyTourney_ShellSlide; // speed of the shells on the floor
extern s16 tipsyTourney_EndTime; // time since the end of the game
extern s16 tipsyTourney_TileTurn[4][FLOOR_SIZE][FLOOR_SIZE]; // turn of each tile
extern Vec tipsyTourney_ShellPos[4]; // places of the shells on their floors
extern s8 tipsyTourney_Winner; // number of the winner, -1 without one
extern s32 tipsyTourney_IntroTime; // time in the opening
extern s32 tipsyTourney_TimeLeft; // time left
extern s32 tipsyTourney_ResultTime; // time in the result
extern s32 tipsyTourney_ExitTime;
extern Gfx tipsyTourney_BackgroundDl[];
extern Vec tipsyTourney_ShellRot[4]; // tilt of each shell
extern f32 tipsyTourney_ShellSpin[4]; // spin of each shell
extern Vec tipsyTourney_ShellNormal[4]; // normal of the floor below each shell
extern f32 tipsyTourney_ComForce[4]; // force of the stick for each player of the computer
extern u16 tipsyTourney_ComWaits[4];
extern f32 tipsyTourney_ComTurns[4];
extern s16 tipsyTourney_ComPauses[4];
extern CpuStick tipsyTourney_ComSticks[4];
extern f32 tipsyTourney_TiltStepX;
extern f32 tipsyTourney_TiltStepZ;
extern f32 tipsyTourney_FloorMtx[4][4];
extern f32 tipsyTourney_FloorInvMtx[4][4];
extern s32 tipsyTourney_WinMotions[4]; // motion of a winner
extern s32 tipsyTourney_LoseMotions[4]; // motion of a loser
extern s16 tipsyTourney_TileFaces[4][FLOOR_SIZE][FLOOR_SIZE]; // face number of each tile
extern s16 tipsyTourney_BackgroundSpr; // sprite of the picture behind the floors

void tipsyTourney_ExitAfterFade(omObjData *obj);
void tipsyTourney_StageInit(omObjData *obj);
void tipsyTourney_Floor1Init(omObjData *obj);
void tipsyTourney_Floor2Init(omObjData *obj);
void tipsyTourney_Floor3Init(omObjData *obj);
void tipsyTourney_Floor4Init(omObjData *obj);
void tipsyTourney_Shell1Init(omObjData *obj);
void tipsyTourney_Shell2Init(omObjData *obj);
void tipsyTourney_Shell3Init(omObjData *obj);
void tipsyTourney_Shell4Init(omObjData *obj);
void tipsyTourney_Player1Init(omObjData *obj);
void tipsyTourney_Player2Init(omObjData *obj);
void tipsyTourney_Player3Init(omObjData *obj);
void tipsyTourney_Player4Init(omObjData *obj);
void tipsyTourney_BackgroundInit(omObjData *obj);
void tipsyTourney_OvlEntry(void);
void tipsyTourney_TimerShow(void);
void tipsyTourney_PlayerPush(UnkSphere *sphere);
s8 MgPlayerWallCheck(omObjData *obj, UnkSphere *sphere, f32 speed);
void tipsyTourney_TileFlipAll(void);
void tipsyTourney_FloorHide(void);
void tipsyTourney_FloorMain(omObjData *obj);
void tipsyTourney_TileFaceFind(s16 model, s32 no);
void tipsyTourney_PlayerMain(omObjData *obj);
s32 tipsyTourney_ShellPush(omObjData *obj, omObjData *shell);
void tipsyTourney_ShellMain(omObjData *obj);
void tipsyTourney_BackgroundDraw(omObjData *obj);
void tipsyTourney_ComMain(omObjData *obj);
f32 fabsf(f32);

// Starts the minigame.
void tipsyTourney_OvlEntry(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(50, 0);
    omSysObjInit();
    Hu3DBackClearSet(0);
    MgPlayStatInitSet();
    omCameraInitMulti(5);
    omCameraViewAddMulti(5);
    ScissorSet(0, 8.0f, 8.0f, 160.0f, 120.0f);
    ViewportSet(0, 320.0f, 240.0f, 511.0f, 320.0f, 240.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
    ScissorSet(1, 160.0f, 8.0f, 312.0f, 120.0f);
    ViewportSet(1, 320.0f, 240.0f, 511.0f, 960.0f, 240.0f, 511.0f);
    Hu3DCamSetPerspective(1, 20.0f, 80.0f, 8000.0f);
    ScissorSet(2, 8.0f, 120.0f, 160.0f, 232.0f);
    ViewportSet(2, 320.0f, 240.0f, 511.0f, 320.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(2, 20.0f, 80.0f, 8000.0f);
    ScissorSet(3, 160.0f, 120.0f, 312.0f, 232.0f);
    ViewportSet(3, 320.0f, 240.0f, 511.0f, 960.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(3, 20.0f, 80.0f, 8000.0f);
    ScissorSet(4, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(4, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(4, 25.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    MgPlayerModelTypeSet(1);
    MgFallTimeMax = 1.0f;
    MgShadowTypeSet(1);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, tipsyTourney_StageInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, tipsyTourney_Floor1Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, tipsyTourney_Floor2Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, tipsyTourney_Floor3Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, tipsyTourney_Floor4Init);
    MgObjs[MgObjNum++] = omAddObj(400, 3, 0, -1, tipsyTourney_Shell1Init);
    MgObjs[MgObjNum++] = omAddObj(400, 3, 0, -1, tipsyTourney_Shell2Init);
    MgObjs[MgObjNum++] = omAddObj(400, 3, 0, -1, tipsyTourney_Shell3Init);
    MgObjs[MgObjNum++] = omAddObj(400, 3, 0, -1, tipsyTourney_Shell4Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 10, 60, -1, tipsyTourney_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 10, 60, -1, tipsyTourney_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 10, 60, -1, tipsyTourney_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 10, 60, -1, tipsyTourney_Player4Init);
    MgAccelDiv = 10.0f;
    omSetStatBit(omAddObj(500, 0, 0, -1, tipsyTourney_BackgroundInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj = omAddObj(32730, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 5;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    Hu3DClipRatioSet(1);
}

// Shows the timer.
void tipsyTourney_TimerShow(void) {
    GMesCreate(GMES_MES_TIMER, 30, 160, 24);
}

// Leaves the game when the picture is dark.
void tipsyTourney_ExitAfterFade(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// Start message and timer.
void tipsyTourney_MessageMain(omObjData *obj, s32 state, u32 time) {
    state &= 0xFF;
    switch (state) {
        case 0:
            if (time == 0) {
                GMesCreate(GMES_MES_START_A, state);
                PlayMusic(0x2B);
            }
            break;
        case 1:
            GMesTimerValueSet(time / 60);
            break;
    }
}

// Opening, game and end.
void tipsyTourney_GameMain(omObjData *obj) {
    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case 0:
            if (WipeStatGet() != 0) {
                return;
            }
            tipsyTourney_MessageMain(obj, (u8)mgPlayStat, tipsyTourney_IntroTime);
            if (tipsyTourney_IntroTime == 80) {
                tipsyTourney_TimerShow();
                MgPlayStatGameSet();
            }
            tipsyTourney_IntroTime += 2;
            break;
        case 1:
            if (tipsyTourney_TimeLeft <= 0) {
                MgPlayStatFinishSet();
            }
            tipsyTourney_MessageMain(obj, (u8)mgPlayStat, tipsyTourney_TimeLeft);
            tipsyTourney_TimeLeft -= 2;
            break;
        case 2:
            if (tipsyTourney_ResultTime == 0) {
                GMesCreate(GMES_MES_FINISH_A);
                Hu3DClipRatioSet(5);
                HuAudSeqFadeOut(40);
                tipsyTourney_TileFlipAll();
                GMesTimerEnd();
            }
            tipsyTourney_MessageMain(obj, (u8)mgPlayStat, tipsyTourney_ResultTime);
            if ((GMesStatGet() == 0 || (GMesStatGet() & 2)) && _CheckFlag(FLAG_COASTER) == 0 && tipsyTourney_EndTime == 0) {
                if (tipsyTourney_TimeLeft > 0) {
                    PlayMusic(0x51);
                    GMesCreate(GMES_MES_WINNER, gPlayers[tipsyTourney_Winner].character);
                } else {
                    GMesCreate(GMES_MES_DRAW);
                    PlayMusic(0x57);
                }
                tipsyTourney_EndTime++;
            }
            tipsyTourney_FloorHide();
            tipsyTourney_ResultTime += 2;
            if (tipsyTourney_EndTime != 0) {
                if (tipsyTourney_EndTime == 120) {
                    MgPlayStatExitSet();
                }
                tipsyTourney_EndTime++;
            }
            if (_CheckFlag(FLAG_COASTER) != 0 && (GMesStatGet() == 0 || (GMesStatGet() & 2))) {
                if (tipsyTourney_EndTime == 60) {
                    MgPlayStatExitSet();
                }
                tipsyTourney_EndTime++;
            }
            break;
        case 3:
            if (tipsyTourney_ExitTime == 0) {
                HuAudSeqFadeOut(40);
            }
            InitFadeOut(0, 20);
            obj->func = tipsyTourney_ExitAfterFade;
            tipsyTourney_MessageMain(obj, (u8)mgPlayStat, tipsyTourney_ResultTime);
            tipsyTourney_ExitTime += 2;
            break;
    }
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
        obj->func = tipsyTourney_ExitAfterFade;
    }
}

// Makes the stage and sets the four cameras.
void tipsyTourney_StageInit(omObjData *obj) {
    MgObjWork *work;

    obj->model[0] = ModelRead(0x3C0003, 0x499);
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func = tipsyTourney_GameMain;
    work->type = 1;
    MgObjFlagSet(obj, 2, -400.0f);
    MgFloorSlowdownSet(obj, 0.6f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 0;
    InitFadeIn(0, 16);
    CenterM[0].x = 1000.0f;
    CenterM[0].y = 500.0f;
    CenterM[0].z = 600.0f;
    CRotM[0].x = 320.0f;
    CRotM[0].y = 0.0f;
    CRotM[0].z = 0.0f;
    CZoomM[0] = 750.0f;
    CenterM[1].x = -1000.0f;
    CenterM[1].y = 500.0f;
    CenterM[1].z = 600.0f;
    CRotM[1].x = 320.0f;
    CRotM[1].y = 0.0f;
    CRotM[1].z = 0.0f;
    CZoomM[1] = 750.0f;
    CenterM[2].x = 3000.0f;
    CenterM[2].y = 500.0f;
    CenterM[2].z = 600.0f;
    CRotM[2].x = 320.0f;
    CRotM[2].y = 0.0f;
    CRotM[2].z = 0.0f;
    CZoomM[2] = 750.0f;
    CenterM[3].x = -3000.0f;
    CenterM[3].y = 500.0f;
    CenterM[3].z = 600.0f;
    CRotM[3].x = 320.0f;
    CRotM[3].y = 0.0f;
    CRotM[3].z = 0.0f;
    CZoomM[3] = 750.0f;
    CenterM[4].x = 0.0f;
    CenterM[4].y = 0.0f;
    CenterM[4].z = 0.0f;
    CRotM[4].x = 270.0f;
    CRotM[4].y = 0.0f;
    CRotM[4].z = 0.0f;
    CZoomM[4] = 180.0f;
    Hu3DModelCameraSet(obj->model[0], 0x10);
}

// Makes the floor of the first player.
void tipsyTourney_Floor1Init(omObjData *obj) {
    MgObjWork *work;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->model[0] = ModelRead(0x3C0002, 0xAB9);
    obj->model[1] = ModelRead(0x3C0001, 0xA89);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->trans.x = 1000.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func = tipsyTourney_FloorMain;
    work->type = 1;
    MgObjBoxSet(obj, 5.0f, -250.0f, -250.0f, 250.0f, 250.0f);
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 1;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    tipsyTourney_TileFaceFind(obj->model[1], work->no - 1);
    MgObjNoBounceSet(obj);
}

// Makes the floor of the second player.
void tipsyTourney_Floor2Init(omObjData *obj) {
    MgObjWork *work;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->model[0] = ModelRead(0x3C0002, 0xAB9);
    obj->model[1] = ModelRead(0x3C0001, 0xA89);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->trans.x = -1000.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func = tipsyTourney_FloorMain;
    work->type = 1;
    MgObjBoxSet(obj, 5.0f, -250.0f, -250.0f, 250.0f, 250.0f);
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 2;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    tipsyTourney_TileFaceFind(obj->model[1], work->no - 1);
    MgObjNoBounceSet(obj);
}

// Makes the floor of the third player.
void tipsyTourney_Floor3Init(omObjData *obj) {
    MgObjWork *work;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->model[0] = ModelRead(0x3C0002, 0xAB9);
    obj->model[1] = ModelRead(0x3C0001, 0xA89);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->trans.x = 3000.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func = tipsyTourney_FloorMain;
    work->type = 1;
    MgObjBoxSet(obj, 5.0f, -250.0f, -250.0f, 250.0f, 250.0f);
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 3;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 4);
    Hu3DModelCameraSet(obj->model[1], 4);
    HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    tipsyTourney_TileFaceFind(obj->model[1], work->no - 1);
    MgObjNoBounceSet(obj);
}

// Makes the floor of the fourth player.
void tipsyTourney_Floor4Init(omObjData *obj) {
    MgObjWork *work;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->model[0] = ModelRead(0x3C0002, 0xAB9);
    obj->model[1] = ModelRead(0x3C0001, 0xA89);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->trans.x = -3000.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func = tipsyTourney_FloorMain;
    work->type = 1;
    MgObjBoxSet(obj, 5.0f, -250.0f, -250.0f, 250.0f, 250.0f);
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 4;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 8);
    Hu3DModelCameraSet(obj->model[1], 8);
    HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    tipsyTourney_TileFaceFind(obj->model[1], work->no - 1);
    MgObjNoBounceSet(obj);
}

// Makes a player.
void tipsyTourney_PlayerInit(omObjData *obj, s32 dir, s32 file, s32 subFile, u16 player, f32 x, f32 y, f32 z) {
    MgPlayerData *work;
    s32 lose;
    s32 win;
    s32 bodyAttr = 0x20A89;
    s32 shadowAttr = 0x20A99;

    MgPlayerCreate(obj, dir, file, player, bodyAttr, shadowAttr);
    work = obj->data;
    obj->model[3] = ModelRead3(7, 0xA8D);
    obj->model[4] = ModelRead3(8, 0xA8D);
    obj->model[5] = ModelRead3(10, 0xA8D);
    MgPlayerSubModelCreate(obj, 9, dir | subFile, 0x20A89, 850.0f);
    MgPlayerTexAnimLoad(obj, obj->model[9], 1);
    win = rand8() < 128 ? 0x4F : 0x4E;
    lose = rand8() >= 128 ? 0x55 : 0x56;
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 2, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, 17, dir | 0xF, 0, 0);
    MgPlayerMotionRegisterData(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegisterData(obj, 3, dir | 0x2C, 1, 0);
    MgPlayerMotionRegisterData(obj, 4, dir | 0x2D, 1, 0);
    MgPlayerMotionRegisterData(obj, 32, dir | 0x31, 0, 0);
    MgPlayerMotionRegisterChrData(obj, 14, dir | lose, 1, 120, 2);
    MgPlayerMotionRegisterChrData(obj, 13, dir | win, 1, 120, 1);
    tipsyTourney_WinMotions[player] = dir | win;
    tipsyTourney_LoseMotions[player] = dir | lose;
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->func = tipsyTourney_PlayerMain;
    work->hitFunc = tipsyTourney_ShellPush;
    MgPlayerHitFlagSet(obj, 0, 2);
}

// Makes the first player.
void tipsyTourney_Player1Init(omObjData *obj) {
    s32 file = CharFileNoTbl[gPlayers[0].character].model[0];
    s32 dir = CharFileNoTbl[gPlayers[0].character].motionDir;
    s32 motion = CharFileNoTbl[gPlayers[0].character].model[2];

    tipsyTourney_PlayerInit(obj, dir, file, motion, 0, 1150.0f, 0.0f, 150.0f);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 1);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[3], 1);
    Hu3DModelCameraSet(obj->model[4], 1);
    Hu3DModelCameraSet(obj->model[5], 1);
}

// Makes the second player.
void tipsyTourney_Player2Init(omObjData *obj) {
    s32 file = CharFileNoTbl[gPlayers[1].character].model[0];
    s32 dir = CharFileNoTbl[gPlayers[1].character].motionDir;
    s32 motion = CharFileNoTbl[gPlayers[1].character].model[2];

    tipsyTourney_PlayerInit(obj, dir, file, motion, 1, -850.0f, 0.0f, 150.0f);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 1);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    Hu3DModelCameraSet(obj->model[3], 2);
    Hu3DModelCameraSet(obj->model[4], 2);
    Hu3DModelCameraSet(obj->model[5], 2);
}

// Makes the third player.
void tipsyTourney_Player3Init(omObjData *obj) {
    s32 file = CharFileNoTbl[gPlayers[2].character].model[0];
    s32 dir = CharFileNoTbl[gPlayers[2].character].motionDir;
    s32 motion = CharFileNoTbl[gPlayers[2].character].model[2];

    tipsyTourney_PlayerInit(obj, dir, file, motion, 2, 2850.0f, 0.0f, 150.0f);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 1);
    Hu3DModelCameraSet(obj->model[0], 4);
    Hu3DModelCameraSet(obj->model[1], 4);
    Hu3DModelCameraSet(obj->model[3], 4);
    Hu3DModelCameraSet(obj->model[4], 4);
    Hu3DModelCameraSet(obj->model[5], 4);
}

// Makes the fourth player.
void tipsyTourney_Player4Init(omObjData *obj) {
    s32 file = CharFileNoTbl[gPlayers[3].character].model[0];
    s32 dir = CharFileNoTbl[gPlayers[3].character].motionDir;
    s32 motion = CharFileNoTbl[gPlayers[3].character].model[2];

    tipsyTourney_PlayerInit(obj, dir, file, motion, 3, -3150.0f, 0.0f, 150.0f);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 2);
    Hu3DModelCameraSet(obj->model[0], 8);
    Hu3DModelCameraSet(obj->model[1], 8);
    Hu3DModelCameraSet(obj->model[3], 8);
    Hu3DModelCameraSet(obj->model[4], 8);
    Hu3DModelCameraSet(obj->model[5], 8);
}

// Makes a shell.
void tipsyTourney_ShellInit(omObjData *obj, s32 file, f32 scale, f32 rotY, f32 x, f32 y, f32 z, s32 no) {
    MgItemWork *item;

    obj->data = HuMemAllocTag(sizeof(MgItemWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgItemWork));
    obj->func = tipsyTourney_ShellMain;
    item = obj->data;
    obj->model[0] = ModelRead3(file, 0x899);
    obj->model[1] = 0;
    obj->model[2] = ModelRead3(11, 0x88D);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    item->unk44 = 0.1f;
    item->height = item->radius = 45.0f;
    item->rotY = rotY;
    item->type = 7;
    item->timer = no;
    item->active = 1;
    MgObjScaleSet(obj, scale, scale, scale);
}

// Makes the shell of the first player.
void tipsyTourney_Shell1Init(omObjData *obj) {
    tipsyTourney_ShellInit(obj, 0x3C0000, 1.5f, 180.0f, 1000.0f, 0.0f, 0.0f, 0);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.7f;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[2], 1);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 1);
}

// Makes the shell of the second player.
void tipsyTourney_Shell2Init(omObjData *obj) {
    tipsyTourney_ShellInit(obj, 0x3C0000, 1.5f, 180.0f, -1000.0f, 0.0f, 0.0f, 1);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.7f;
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[2], 2);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 1);
}

// Makes the shell of the third player.
void tipsyTourney_Shell3Init(omObjData *obj) {
    tipsyTourney_ShellInit(obj, 0x3C0000, 1.5f, 180.0f, 3000.0f, 0.0f, 0.0f, 2);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.7f;
    Hu3DModelCameraSet(obj->model[0], 4);
    Hu3DModelCameraSet(obj->model[2], 4);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 1);
}

// Makes the shell of the fourth player.
void tipsyTourney_Shell4Init(omObjData *obj) {
    tipsyTourney_ShellInit(obj, 0x3C0000, 1.5f, 180.0f, -3000.0f, 0.0f, 0.0f, 3);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.7f;
    Hu3DModelCameraSet(obj->model[0], 8);
    Hu3DModelCameraSet(obj->model[2], 8);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 2);
}

// Loads the picture behind the floors.
void tipsyTourney_BackgroundInit(omObjData *obj) {
    tipsyTourney_BackgroundSpr = InitEspriteSlot(espFileLoad(0x3C0004), 0, 1);
    espDispOff(tipsyTourney_BackgroundSpr);
    obj->work[1] = 0;
    obj->func = tipsyTourney_BackgroundDraw;
}

/* draws the background in strips of 10 lines */
void tipsyTourney_BackgroundDraw(omObjData *obj) {
    HuSprite *sprite = HuSprGet(tipsyTourney_BackgroundSpr, 0);
    HuSprBitmap *bitmap = &sprite->res->images[sprite->imageNo];
    s16 no;
    s16 x;
    s16 y;

    gSPDisplayList(gMainGfxPos++, tipsyTourney_BackgroundDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, sprite->res->palette);
    for (no = 0; no < 16; no++) {
        HuGfxLoadTile(&gMainGfxPos, bitmap->pixels + no * 1600, G_IM_FMT_CI, G_IM_SIZ_8b, 160, 160, 0, 0, 160, 10, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        for (y = no * 10; y < 240; y += 160) {
            for (x = 0; x < 320; x += 160) {
                gSPTextureRectangle(gMainGfxPos++, x << 2, y << 2, (x + 160) << 2, (y + 10) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
            }
        }
    }
}

// Moves a player, and its camera at the end.
void tipsyTourney_PlayerMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 no;
    u16 press;
    u16 hold;
    s32 stickX;
    s32 stickY;
    f32 dx;
    f32 dy;
    f32 dz;

    switch (mgPlayStat) {
        case 1:
            if (gPlayers[work->playerNo].flags & PLAYER_IS_CPU) {
                no = work->padNo;
                press = HuPadBtnDown[no];
                hold = HuPadBtn[no];
                stickX = HuPadStkX[no];
                stickY = HuPadStkY[no];
                HuPadBtn[no] = HuPadBtnDown[no] = HuPadStkX[no] = HuPadStkY[no] = 0;
                tipsyTourney_ComMain(obj);
                MgPlayerMain(obj);
                HuPadBtnDown[no] = press;
                HuPadBtn[no] = hold;
                HuPadStkX[no] = stickX;
                HuPadStkY[no] = stickY;
            } else {
                MgPlayerMain(obj);
            }
            break;
        case 2:
            no = work->playerNo;
            if (tipsyTourney_EndTime != 0 && _CheckFlag(FLAG_COASTER) == 0 && work->velY == 1000.0f) {
                if (no == tipsyTourney_Winner) {
                    MgPlayerMotionSet(obj, 13);
                    CharVoicePlay(tipsyTourney_WinMotions[no]);
                    tipsyTourney_WinMotions[no] = -1;
                } else {
                    MgPlayerMotionSet(obj, 14);
                    CharVoicePlay(tipsyTourney_LoseMotions[no]);
                    tipsyTourney_LoseMotions[no] = -1;
                }
            }
            work->speed = MgSpeedStop;
            work->angle = 0.0f;
            CZoomM[no] -= CZoomM[no] * 0.01f;
            if (CZoomM[no] < 600.0f) {
                CZoomM[no] = 600.0f;
            }
            dx = CenterM[no].x - obj->trans.x;
            dy = CenterM[no].y - obj->trans.y;
            dz = CenterM[no].z - obj->trans.z;
            if (dx > 20.0f) {
                CenterM[no].x -= dx * 0.05f;
            } else if (dx < -20.0f) {
                CenterM[no].x -= dx * 0.05f;
            }
            if (tipsyTourney_Winner == no) {
                dy = CenterM[no].y - (obj->trans.y + 80.0f);
                if (dy > 100.0f) {
                    CenterM[no].y -= dy * 0.05f;
                } else if (dy < -100.0f) {
                    CenterM[no].y -= dy * 0.05f;
                }
            } else {
                if (dy > 100.0f) {
                    CenterM[no].y -= dy * 0.05f;
                } else if (dy < -100.0f) {
                    CenterM[no].y -= dy * 0.05f;
                }
            }
            if (dz > 100.0f) {
                CenterM[no].z -= dz * 0.05f;
            } else if (dz < -100.0f) {
                CenterM[no].z -= dz * 0.05f;
            }
            CRotM[no].x += 0.5f;
            if (CRotM[no].x > 330.0f) {
                CRotM[no].x = 330.0f;
            }
            MgPlayerMain(obj);
            break;
        default:
            MgPlayerMain(obj);
            break;
    }
}

// Tilts a floor within its limits.
void tipsyTourney_FloorTilt(omObjData *obj, f32 x, f32 z) {
    if (omPauseChk() + omAllPauseF == 0) {
        obj->rot.x += x;
        obj->rot.z += z;
        if (obj->rot.x > 15.0f) {
            obj->rot.x = 15.0f;
        }
        if (obj->rot.x < -15.0f) {
            obj->rot.x = -15.0f;
        }
        if (obj->rot.z > 15.0f) {
            obj->rot.z = 15.0f;
        }
        if (obj->rot.z < -15.0f) {
            obj->rot.z = -15.0f;
        }
    }
}

/* change of the tilt of a floor around the x axis */
f32 tipsyTourney_TiltStepXGet(omObjData *obj) {
    f32 step = 0.0f;
    MgObjWork *work = obj->data;
    omObjData *playerObj;
    s32 floorNo = work->no;
    f32 inverse[4][4];
    f32 mtx[4][4];
    Vec pos;
    f32 x;
    f32 z;
    f32 rot = obj->rot.x;
    f32 dist;
    f32 angle;
    s16 i;

    for (i = 0; i < MgPlayerNum; i++) {
        playerObj = MgPlayerObjs[i];
        if (((MgPlayerData *)playerObj->data)->floorNo == floorNo) {
            pos.x = playerObj->trans.x;
            pos.y = playerObj->trans.y;
            pos.z = playerObj->trans.z;
            MgObjMtxInvGet(inverse, mtx, &pos, obj);
            x = pos.x;
            z = pos.z;
            dist = kmc_sqrtf(x * x + z * z);
            if (dist != 0.0f) {
                angle = atan2df(pos.x, -pos.z);
                if (angle > 120.0f || angle < -120.0f) {
                    step += dist / 400.0f;
                } else if (angle < 60.0f && angle > -60.0f) {
                    step += -dist / 400.0f;
                }
            }
            break;
        }
    }
    if (fabsf(rot) > 15.0f && step != 0.0f) {
        step = 0.0f;
    } else if (rot != 0.0f && step == 0.0f) {
        step = -rot / 15.0f;
    }
    return step;
}

/* change of the tilt of a floor around the z axis */
f32 tipsyTourney_TiltStepZGet(omObjData *obj) {
    f32 step = 0.0f;
    MgObjWork *work = obj->data;
    omObjData *playerObj;
    s32 floorNo = work->no;
    f32 inverse[4][4];
    f32 mtx[4][4];
    Vec pos;
    f32 x;
    f32 z;
    f32 rot = obj->rot.z;
    f32 dist;
    f32 angle;
    s16 i;

    for (i = 0; i < MgPlayerNum; i++) {
        playerObj = MgPlayerObjs[i];
        if (((MgPlayerData *)playerObj->data)->floorNo == floorNo) {
            pos.x = playerObj->trans.x;
            pos.y = playerObj->trans.y;
            pos.z = playerObj->trans.z;
            MgObjMtxInvGet(inverse, mtx, &pos, obj);
            x = pos.x;
            z = pos.z;
            dist = kmc_sqrtf(x * x + z * z);
            if (dist != 0.0f) {
                angle = atan2df(pos.x, -pos.z);
                if (angle < 150.0f && angle > 30.0f) {
                    step += -dist / 400.0f;
                } else if (angle > -150.0f && angle < -30.0f) {
                    step += dist / 400.0f;
                }
            }
            break;
        }
    }
    if (fabs(rot) > 15.0 && step != 0.0f) {
        step = 0.0f;
    } else if (rot != 0.0f && step == 0.0f) {
        step = -rot / 15.0f;
    }
    return step;
}

/* ends the game when all tiles of a floor are flipped */
void tipsyTourney_WinnerCheck(omObjData *obj) {
    MgObjWork *work = obj->data;
    omObjData *shell;
    MgItemWork *item;
    s32 no; // number of flipped tiles, then the number of the shell
    s32 i;
    s32 j;

    for (i = 0, no = 0; i < FLOOR_SIZE; i++) {
        for (j = 0; j < FLOOR_SIZE; j++) {
            no += tipsyTourney_TileTurn[work->no - 1][i][j] != 0;
        }
    }
    if (no == FLOOR_SIZE * FLOOR_SIZE) {
        MgPlayStatFinishSet();
        if (tipsyTourney_Winner == -1) {
            tipsyTourney_Winner = work->no - 1;
            gPlayers[work->no - 1].coins_mg_bonus += 10;
            for (no = 0; no < MgObjNum; no++) {
                shell = MgObjs[no];
                item = shell->data;
                if (item->active != 0) {
                    item->active = 0;
                    Hu3DModelAttrChange(shell->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(shell->model[2], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelPosSet(shell->model[2], shell->trans.x, shell->trans.y + 50.0f, shell->trans.z);
                    Hu3DMotionTimeSet(shell->model[2], 0.0f);
                }
            }
        }
    }
}

/* starts to flip the tile below the shell of a floor */
void tipsyTourney_TileFlipStart(omObjData *obj) {
    MgObjWork *work = obj->data;
    u8 floorNo = work->no;
    omObjData *shell;
    MgItemWork *item;
    Vec pos;
    f32 x;
    f32 z;
    s16 col;
    s16 row;
    s16 i;

    for (i = 0; i < MgObjNum; i++) {
        shell = MgObjs[i];
        item = shell->data;
        if (item->floorNo == floorNo) {
            pos.x = shell->trans.x;
            pos.y = shell->trans.y;
            pos.z = shell->trans.z;
            MgObjMtxInvGet(tipsyTourney_FloorMtx, tipsyTourney_FloorInvMtx, &pos, obj);
            x = (pos.x + 250.0f) / 100.0f;
            col = x;
            z = (pos.z + 250.0f) / 100.0f;
            row = z;
            x -= col;
            z -= row;
            tipsyTourney_ShellPos[item->timer].x = pos.x;
            tipsyTourney_ShellPos[item->timer].y = pos.y;
            tipsyTourney_ShellPos[item->timer].z = pos.z;
            if (x > 0.0f && x < 1.0f) {
                if (z > 0.0f && z < 1.0f) {
                    if (tipsyTourney_TileTurn[work->no - 1][row][col] == 0) {
                        tipsyTourney_TileTurn[work->no - 1][row][col]++;
                        HuAudFXPlayPlayerChecked(0x295, floorNo);
                    }
                }
            }
        }
    }
}

/* turns the tiles of a floor that have started to flip */
void tipsyTourney_TileFlipMain(omObjData *obj) {
    MgObjWork *work = obj->data;
    s32 i;
    s32 j;

    if (omPauseChk() + omAllPauseF == 0) {
        for (i = 0; i < FLOOR_SIZE; i++) {
            for (j = 0; j < FLOOR_SIZE; j++) {
                if (tipsyTourney_TileTurn[work->no - 1][i][j] > 0) {
                    tipsyTourney_TileTurn[work->no - 1][i][j] += 2;
                    if (tipsyTourney_TileTurn[work->no - 1][i][j] >= 55) {
                        tipsyTourney_TileTurn[work->no - 1][i][j] = TILE_FLIPPED;
                    }
                }
            }
        }
    }
}

/* starts to flip all tiles */
void tipsyTourney_TileFlipAll(void) {
    s32 no;
    s32 i;
    s32 j;

    for (no = 0; no < 4; no++) {
        for (i = 0; i < FLOOR_SIZE; i++) {
            for (j = 0; j < FLOOR_SIZE; j++) {
                if (tipsyTourney_TileTurn[no][i][j] == 0) {
                    tipsyTourney_TileTurn[no][i][j]++;
                }
            }
        }
    }
}

/* hides the floors whose tiles are all flipped; isTurning is not cleared for each floor, so a floor after one that is not
 * done stays */
void tipsyTourney_FloorHide(void) {
    s32 isTurning;
    s32 no;
    s32 i;
    s32 j;

    for (no = 0, isTurning = 0; no < 4; no++) {
        for (i = 0; i < FLOOR_SIZE; i++) {
            for (j = 0; j < FLOOR_SIZE; j++) {
                if (tipsyTourney_TileTurn[no][i][j] != TILE_FLIPPED) {
                    isTurning = 1;
                }
            }
        }
        if (isTurning == 0) {
            Hu3DModelAttrChange(MgFloorObjs[no + 1]->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

/* finds the face of each tile in the model of a floor */
void tipsyTourney_TileFaceFind(s16 model, s32 no) {
    HmfData *hmf = HmfModelData[model].hmf;
    FloorTile *tile;
    f32 minX;
    f32 minZ;
    f32 maxX;
    f32 maxZ;
    f32 width;
    f32 depth;
    s16 face;
    s16 i;
    s16 j;

    minX = minZ = 10000.0f;
    maxX = maxZ = -10000.0f;
    tile = (FloorTile *)hmf->explodeGroups + (s16)hmf->objs->polyStart;
    for (face = hmf->objs->polyStart; face < (s16)hmf->objs->polyNum; face++, tile++) {
        if (tile->center.x < minX) {
            minX = tile->center.x;
        }
        if (tile->center.z < minZ) {
            minZ = tile->center.z;
        }
        if (tile->center.x > maxX) {
            maxX = tile->center.x;
        }
        if (tile->center.z > maxZ) {
            maxZ = tile->center.z;
        }
    }
    width = (maxX - minX) / 5.0f;
    depth = (maxZ - minZ) / 5.0f;
    for (i = 0; i < FLOOR_SIZE; i++) {
        for (j = 0; j < FLOOR_SIZE; j++) {
            tile = (FloorTile *)hmf->explodeGroups + (s16)hmf->objs->polyStart;
            for (face = hmf->objs->polyStart; face < (s16)hmf->objs->polyNum; face++, tile++) {
                if (minX + width * j <= tile->center.x && tile->center.x <= minX + width * j + width && minZ + depth * i <= tile->center.z && tile->center.z <= minZ + depth * i + depth) {
                    break;
                }
            }
            if (face != (s16)hmf->objs->polyNum) {
                tipsyTourney_TileFaces[no][j][i] = face;
            }
            tipsyTourney_TileTurn[no][j][i] = 0;
        }
    }
}

/* turns and shrinks the tiles that flip */
void tipsyTourney_TileMeshSet(s16 model, s32 no) {
    HmfData *hmf = HmfModelData[model].hmf;
    FloorTile *tile;
    Vtx *src;
    Vtx *dst;
    f32 turn;
    f32 size;
    f32 angle;
    f32 dist;
    f32 x;
    f32 z;
    s32 drop;
    s16 i;
    s16 j;
    s16 k;

    for (i = 0; i < FLOOR_SIZE; i++) {
        for (j = 0; j < FLOOR_SIZE; j++) {
            if (tipsyTourney_TileTurn[no][i][j] != 0) {
                tile = (FloorTile *)hmf->explodeGroups + tipsyTourney_TileFaces[no][j][i];
                if (tipsyTourney_TileTurn[no][i][j] < 0) {
                    for (k = 0; k < tile->vtxNum; k++) {
                        dst = &hmf->vtxBuf[Hu3DBufNo][tile->vtxNo[k]];
                        src = (Vtx *)hmf->vtx + tile->vtxNo[k];
                        dst->v.tc[0] = src->v.tc[0] + 0x600;
                    }
                } else {
                    turn = tipsyTourney_TileTurn[no][i][j] * (((i | j) & 1) ? 10.0f : -10.0f);
                    size = 1.0f - tipsyTourney_TileTurn[no][i][j] / 54.0f;
                    drop = tipsyTourney_TileTurn[no][i][j] >> 3;
                    if (drop > 10) {
                        drop = 10;
                    }
                    for (k = 0; k < tile->vtxNum; k++) {
                        dst = &hmf->vtxBuf[Hu3DBufNo][tile->vtxNo[k]];
                        src = (Vtx *)hmf->vtx + tile->vtxNo[k];
                        angle = atan2df(tile->center.x - src->v.ob[0], tile->center.z - src->v.ob[2]);
                        x = tile->center.x - src->v.ob[0];
                        z = tile->center.z - src->v.ob[2];
                        dist = kmc_sqrtf(x * x + z * z) * size;
                        angle += turn;
                        dst->v.ob[0] = sindf(angle) * dist + tile->center.x;
                        dst->v.ob[2] = cosdf(angle) * dist + tile->center.z;
                        dst->v.ob[1] = src->v.ob[1] - drop;
                    }
                }
            }
        }
    }
}

// Moves a floor.
void tipsyTourney_FloorMain(omObjData *obj) {
    MgObjWork *work = obj->data;

    if (mgPlayStat == 1) {
        tipsyTourney_TileFlipStart(obj);
        tipsyTourney_WinnerCheck(obj);
        MgFloorTiltScaleSet(obj, 30.0f);
        tipsyTourney_TiltStepX = tipsyTourney_TiltStepXGet(obj);
        tipsyTourney_TiltStepZ = tipsyTourney_TiltStepZGet(obj);
        tipsyTourney_FloorTilt(obj, tipsyTourney_TiltStepX, tipsyTourney_TiltStepZ);
        Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    } else {
        MgFloorTiltScaleSet(obj, 0.0f);
    }
    tipsyTourney_TileFlipMain(obj);
    tipsyTourney_TileMeshSet(obj->model[1], work->no - 1);
}

/* height of the floor below a shell */
f32 tipsyTourney_ShellGroundGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal) {
    MgItemWork *item = obj->data;
    UnkSphere sphere;
    f32 floorY = -10000.0f;
    f32 newY;

    sphere.pos.x = x;
    sphere.pos.y = y;
    sphere.pos.z = z;
    sphere.radius = item->radius;
    if (item->active != 0) {
        tipsyTourney_PlayerPush(&sphere);
    }
    MgPlayerWallCheck(obj, &sphere, 0.0f);
    newY = MgFloorHeightGet(obj, x + MgFloorPushX, y, z + MgFloorPushZ, normal);
    if (newY > floorY) {
        floorY = newY;
    }
    return floorY;
}

/* brings the tilt of a shell closer to that of the floor */
void tipsyTourney_ShellTilt(omObjData *obj, Vec *normal) {
    MgItemWork *item = obj->data;
    s32 no = item->timer;
    f32 goalX = -(atan2df(normal->y, normal->z) - 90.0f);
    f32 goalZ = atan2df(normal->y, normal->x) - 90.0f;
    f32 x = tipsyTourney_ShellRot[no].x;
    f32 z = tipsyTourney_ShellRot[no].z;

    if (x < goalX) {
        x += 4.0f;
        if (x > goalX) {
            x = goalX;
        }
    } else if (x > goalX) {
        x -= 4.0f;
        if (x < goalX) {
            x = goalX;
        }
    }
    if (z < goalZ) {
        z += 4.0f;
        if (z > goalZ) {
            z = goalZ;
        }
    } else if (z > goalZ) {
        z -= 4.0f;
        if (z < goalZ) {
            z = goalZ;
        }
    }
    obj->rot.x = tipsyTourney_ShellRot[no].x = x;
    obj->rot.z = tipsyTourney_ShellRot[no].z = z;
}

/* moves a shell */
void tipsyTourney_ShellMove(omObjData *obj) {
    MgItemWork *item = obj->data;
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    f32 floorY = -10000.0f;
    s32 no = item->timer;
    f32 velY = item->velY;
    f32 rotY = item->rotY;
    f32 speed = item->speed;
    f32 newY;

    MgFloorPushX = MgFloorPushZ = 0.0f;
    if (velY < 1000.0f) {
        if (velY > 1.0f) {
            velY = 1.0f;
        }
        y += velY * velY * (velY >= 0.0f ? -35.0f : 35.0f);
        velY += 0.04f;
        x += sindf(rotY) * speed;
        z += cosdf(rotY) * speed;
        newY = tipsyTourney_ShellGroundGet(obj, x, y, z, &tipsyTourney_ShellNormal[no]);
        if (newY != -65536.0f) {
            floorY = newY;
            if (y < newY) {
                y = floorY;
                if (fabs(velY) < 0.6) {
                    velY = 1000.0f;
                } else {
                    velY = -velY * 0.2f;
                }
            } else {
                item->floorNo = -1;
            }
        } else {
            item->floorNo = -1;
        }
    } else {
        x += sindf(rotY) * speed + tipsyTourney_ShellNormal[no].x * tipsyTourney_ShellSlide;
        z += cosdf(rotY) * speed + tipsyTourney_ShellNormal[no].z * tipsyTourney_ShellSlide;
        newY = tipsyTourney_ShellGroundGet(obj, x, y, z, &tipsyTourney_ShellNormal[no]);
        if (newY != -65536.0f) {
            if (y < newY + 35.0f) {
                y = newY;
            } else {
                velY = 0.2f;
                item->floorNo = -1;
            }
        } else {
            velY = 0.2f;
        }
        floorY = y;
        rotY = atan2df(x, z);
    }
    obj->trans.x = x + MgFloorPushX;
    obj->trans.y = y;
    obj->trans.z = z + MgFloorPushZ;
    item->velY = velY;
    item->rotY = rotY;
    item->speed = speed;
    tipsyTourney_ShellSpin[no] = HuAngleWrap(tipsyTourney_ShellSpin[no] + 4.0f);
    if (obj->model[1] != 0 && floorY != -10000.0f) {
        Hu3DModelPosSet(obj->model[1], x + MgFloorPushX, floorY, z + MgFloorPushZ);
        Hu3DModelScaleSet(obj->model[1], 0.3f, 0.3f, 0.3f);
        Hu3DShadowConform(obj->model[1], &tipsyTourney_ShellNormal[no]);
    }
    tipsyTourney_ShellTilt(obj, &tipsyTourney_ShellNormal[no]);
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, tipsyTourney_ShellSpin[no], 0.0f);
}

// Moves a shell, or blows it up at the end.
void tipsyTourney_ShellMain(omObjData *obj) {
    MgItemWork *item;

    if (mgPlayStat < 2) {
        tipsyTourney_ShellSlide = 30.0f;
    } else {
        item = obj->data;
        if (item->active != 0) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + 50.0f, obj->trans.z);
            Hu3DMotionTimeSet(obj->model[2], 0.0f);
            item->active = 0;
        }
        tipsyTourney_ShellSlide = 0.0f;
    }
    tipsyTourney_ShellMove(obj);
}

/* 1 if all tiles at the edge of a floor are flipped */
s32 tipsyTourney_EdgeDoneCheck(s32 no) {
    s32 row;
    s32 col;

    row = 0;
    for (col = 0; col < FLOOR_SIZE; col++) {
        if (tipsyTourney_TileTurn[no][row][col] == 0) {
            return 0;
        }
    }
    col = 0;
    for (row = 0; row < FLOOR_SIZE; row++) {
        if (tipsyTourney_TileTurn[no][row][col] == 0) {
            return 0;
        }
    }
    row = FLOOR_SIZE - 1;
    for (col = 0; col < FLOOR_SIZE; col++) {
        if (tipsyTourney_TileTurn[no][row][col] == 0) {
            return 0;
        }
    }
    col = FLOOR_SIZE - 1;
    for (row = 0; row < FLOOR_SIZE; row++) {
        if (tipsyTourney_TileTurn[no][row][col] == 0) {
            return 0;
        }
    }
    return 1;
}

/* 1 if all tiles around the middle of a floor are flipped */
s32 tipsyTourney_RingDoneCheck(s32 no) {
    if (tipsyTourney_TileTurn[no][1][1] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][1][2] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][1][3] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][2][1] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][2][3] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][3][1] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][3][2] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][3][3] == 0) {
        return 0;
    }
    return 1;
}

/* number of tiles around the middle of a floor that are not flipped */
s32 tipsyTourney_RingLeftGet(s32 no) {
    s32 count = 0;

    count += tipsyTourney_TileTurn[no][1][1] == 0;
    count += tipsyTourney_TileTurn[no][1][2] == 0;
    count += tipsyTourney_TileTurn[no][1][3] == 0;
    count += tipsyTourney_TileTurn[no][2][1] == 0;
    count += tipsyTourney_TileTurn[no][2][3] == 0;
    count += tipsyTourney_TileTurn[no][3][1] == 0;
    count += tipsyTourney_TileTurn[no][3][2] == 0;
    count += tipsyTourney_TileTurn[no][3][3] == 0;
    return count;
}

/* controls a player of the computer */
void tipsyTourney_ComMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 pad = work->padNo;
    omObjData *floor;
    MgObjWork *floorWork;
    Vec pos;
    Vec dir;
    f32 level;
    f32 angle;
    f32 force;
    s32 dx;
    s32 dz;
    u8 random;

    switch (gPlayers[work->playerNo].cpu_difficulty) {
        case 0:
            level = 0.6f;
            break;
        case 1:
            level = 0.7f;
            break;
        case 2:
            level = 0.8f;
            break;
        default:
            level = 0.9f;
            break;
    }
    if (work->floorNo >= 0) {
        floor = MgFloorObjs[work->floorNo];
        floorWork = floor->data;
        pos.x = obj->trans.x;
        pos.y = obj->trans.y;
        pos.z = obj->trans.z;
        MgObjMtxInvGet(tipsyTourney_FloorMtx, tipsyTourney_FloorInvMtx, &pos, floor);
        dir.y = 0.0f;
        if (tipsyTourney_EdgeDoneCheck(floorWork->no - 1) == 0) {
            angle = atan2df(pos.x, pos.z) + tipsyTourney_ComTurns[work->playerNo] * 15.0f;
            dir.x = sindf(angle) * 250.0f - pos.x;
            dir.z = cosdf(angle) * 250.0f - pos.z;
            HuVecNormalizeCheck(&dir);
            dir.x = level * 60.0f * dir.x;
            dir.z = level * 60.0f * dir.z;
            HuPadStkX[pad] = dir.x;
            HuPadStkY[pad] = -dir.z;
            return;
        }
        switch (gPlayers[work->playerNo].cpu_difficulty) {
            case 2:
            case 3:
                if (tipsyTourney_RingDoneCheck(floorWork->no - 1) == 0) {
                    angle = atan2df(pos.x, pos.z) + tipsyTourney_ComTurns[work->playerNo] * 15.0f;
                    dir.x = sindf(angle) * 165.0f - pos.x;
                    dir.z = cosdf(angle) * 165.0f - pos.z;
                    HuVecNormalizeCheck(&dir);
                    if (tipsyTourney_RingLeftGet(floorWork->no - 1) >= 3) {
                        dir.x *= 39.0f;
                        dir.z *= 39.0f;
                        HuPadStkX[pad] = dir.x;
                        HuPadStkY[pad] = -dir.z;
                        return;
                    }
                }
                break;
        }
        dx = tipsyTourney_ShellPos[floorWork->no - 1].x - pos.x;
        dz = tipsyTourney_ShellPos[floorWork->no - 1].z - pos.z;
        force = kmc_sqrtf(dx * dx + dz * dz);
        if (force > 500.0f) {
            dir.x = dir.z = force = 0.0f;
        } else if (force < 150.0f && tipsyTourney_ComPauses[work->playerNo] < 0) {
            HuPadBtnDown[pad] = A_BUTTON;
            tipsyTourney_ComPauses[work->playerNo] = 90;
            dir.x = sindf(work->angle);
            dir.z = -cosdf(work->angle);
            tipsyTourney_ComSticks[work->playerNo].x = dir.x *= 60.0f;
            tipsyTourney_ComSticks[work->playerNo].y = dir.z *= 60.0f;
        } else {
            angle = atan2df(pos.x, pos.z) + tipsyTourney_ComTurns[work->playerNo] * 10.0f;
            dir.x = sindf(angle) * 165.0f - pos.x;
            dir.z = cosdf(angle) * 165.0f - pos.z;
            HuVecNormalizeCheck(&dir);
            if (tipsyTourney_ComWaits[work->playerNo] == 0.0f) {
                random = rand8();
                switch (random >> 6) {
                    case 0:
                        tipsyTourney_ComForce[work->playerNo] = level * 0.9f;
                        tipsyTourney_ComWaits[work->playerNo] = level * 90.0f;
                        break;
                    case 1:
                        tipsyTourney_ComForce[work->playerNo] = level * 0.8f;
                        tipsyTourney_ComWaits[work->playerNo] = level * 90.0f;
                        break;
                    case 2:
                        tipsyTourney_ComForce[work->playerNo] = level * 0.75f;
                        tipsyTourney_ComWaits[work->playerNo] = level * 90.0f;
                        break;
                    default:
                        tipsyTourney_ComForce[work->playerNo] = 0.0f;
                        tipsyTourney_ComWaits[work->playerNo] = 45;
                        break;
                }
                if (random > 128) {
                    if (tipsyTourney_ComTurns[work->playerNo] > 0.0) {
                        tipsyTourney_ComTurns[work->playerNo] = -1.0f;
                    } else {
                        tipsyTourney_ComTurns[work->playerNo] = 1.0f;
                    }
                }
            } else {
                tipsyTourney_ComPauses[work->playerNo]--;
                tipsyTourney_ComWaits[work->playerNo]--;
            }
            force = tipsyTourney_ComForce[work->playerNo];
        }
        dir.x = force * 60.0f * dir.x;
        dir.z = force * 60.0f * dir.z;
        HuPadStkX[pad] = dir.x;
        HuPadStkY[pad] = -dir.z;
    } else {
        HuPadBtn[pad] = A_BUTTON;
        HuPadStkX[pad] = tipsyTourney_ComSticks[work->playerNo].x;
        HuPadStkY[pad] = tipsyTourney_ComSticks[work->playerNo].y;
    }
}

// A shell pushes the players.
void tipsyTourney_PlayerPush(UnkSphere *sphere) {
    MgPlayerData *work;
    omObjData *obj;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 i;

    for (i = 0; i < MgPlayerNum; i++) {
        obj = MgPlayerObjs[i];
        work = obj->data;
        dx = obj->trans.x - sphere->pos.x;
        dy = obj->trans.y - sphere->pos.y;
        dz = obj->trans.z - sphere->pos.z;
        dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (sphere->radius + work->radius);
        if (dist < 0.0f && work->velY == 1000.0f) {
            MgPlayerPushAdd(dx, dz, dist);
        }
    }
}

/* pushes a player out of a shell */
s32 tipsyTourney_ShellPush(omObjData *obj, omObjData *shell) {
    MgPlayerData *work = obj->data;
    MgItemWork *item = shell->data;
    f32 speed = work->speed;
    f32 x;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    if (work->stateFlags & 6) {
        speed *= 0.6f;
    }
    x = sindf(work->angle) * speed + obj->trans.x;
    z = cosdf(work->angle) * speed + obj->trans.z;
    dx = shell->trans.x - x;
    dy = shell->trans.y - obj->trans.y;
    dz = shell->trans.z - z;
    dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (item->radius + work->radius);
    if (dist < 0.0f) {
        if (work->velY != 1000.0f) {
            MgPlayerStumble(obj, dx, dz);
            omVibrate(work->playerNo, 2, 3, 10);
            return 1;
        }
        MgPlayerPushAdd(dx, dz, dist);
    }
    return 1;
}
