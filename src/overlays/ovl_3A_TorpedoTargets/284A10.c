/*
 * Torpedo Targets, 2 vs 2. Each pair has a submarine: one player steers, the other fires torpedoes that can still be
 * steered. The pair with more hits on the moving target after 60 seconds wins 10 coins for each player.
 *
 * This file has the overlay entry, the submarines and torpedoes, the collisions, the split screen cameras and the
 * score. Opening, end and computer players are in 289BC0.c, the target in 28AB10.c.
 *
 * Mario Party 3 has no such minigame.
 */
#include "common.h"
#include "overlays/ovl_3A.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

/* angle that the camera of a submarine without steering goes back to */
#define CAM_ROT_X_REST -5.0f
#define CAM_ROT_X_MAX 20.0f
#define CAM_ROT_X_MIN -30.0f
#define CAM_ROT_Y_RANGE 20.0f
#define POOL_RADIUS 3700.0f
#define POOL_LENGTH (POOL_RADIUS * 2.0f * 3.14159f)
#define ROCK_RADIUS 200.0f
#define SUB_RADIUS 150.0f
#define TORPEDO_RADIUS 80.0f

// mgPlayStat: phase of the minigame
enum TORPEDO_TARGETS_PHASE {
    PHASE_START,
    PHASE_PLAY,
    PHASE_FINISH,
    PHASE_FADE_OUT
};

void torpedoTargets_Main(omObjData *obj);
void torpedoTargets_DriverMain(omObjData *obj);
void torpedoTargets_GunnerMain(omObjData *obj);
void torpedoTargets_ScoreLoad(void);
s16 torpedoTargets_ScoreCreate(s32 no, s16 x, s16 y);
void torpedoTargets_HitPicCreate(s32 no, s16 x, s16 y);
void torpedoTargets_StageCreate(omObjData *obj);
void torpedoTargets_Sub1Create(omObjData *obj);
void torpedoTargets_Sub2Create(omObjData *obj);
void torpedoTargets_Player1Create(omObjData *obj);
void torpedoTargets_Player2Create(omObjData *obj);
void torpedoTargets_Player3Create(omObjData *obj);
void torpedoTargets_Player4Create(omObjData *obj);
void torpedoTargets_CameraMain(omObjData *obj);
void torpedoTargets_ScoreShow(s16 no, s16 score);
f32 torpedoTargets_HitFloor(f32 radius, f32 x, f32 y, f32 z);
f32 fabsf(f32);
void torpedoTargets_Exit(omObjData *obj);

// Overlay entry: creates the objects, lights and cameras.
void torpedoTargets_OvlEntry(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 64);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omCameraInit(2);
    omCameraViewAddMulti(2);
    Hu3DBackClearSet(1);
    Hu3DBGColorSet(20, 20, 30);
    ScissorSet(0, 8.0f, 8.0f, 312.0f, 119.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 240.0f, 511.0f);
    Hu3DCamSetPerspective(0, 40.0f, 80.0f, 12000.0f);
    ScissorSet(1, 8.0f, 121.0f, 312.0f, 232.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(1, 40.0f, 80.0f, 12000.0f);
    torpedoTargets_ScoreLoad();
    torpedoTargets_ScoreCreate(0, 36, 28);
    torpedoTargets_ScoreCreate(1, 36, 138);
    torpedoTargets_HitPicCreate(0, 64, 100);
    torpedoTargets_HitPicCreate(1, 64, 210);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 8, 0, -1, torpedoTargets_StageCreate);
    omAddObj(2, 9, 60, -1, torpedoTargets_Sub1Create);
    omAddObj(2, 9, 60, -1, torpedoTargets_Sub2Create);
    omAddObj(3, 10, 60, -1, torpedoTargets_Player1Create);
    omAddObj(3, 10, 60, -1, torpedoTargets_Player2Create);
    omAddObj(3, 10, 60, -1, torpedoTargets_Player3Create);
    omAddObj(3, 10, 60, -1, torpedoTargets_Player4Create);
    obj = omAddObj(0x7FDA, 0, 0, -1, torpedoTargets_CameraMain);
    obj->work[0] = 2;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    Hu3DFogSet(995, 999, 20, 20, 30);
    Hu3DClipRatioSet(4);
    GMesPreload((s16 *)"\x82\x71\x82\x64\x82\x60\x82\x63\x82\x78\x82\x66\x82\x6E\x82\x76\x82\x6B\x81\x49", 1); // "READYGOWL!" in full width letters (Shift-JIS)
    HmfLightColorSet(0, 96, 96, 192);
    HmfLightColorSet(1, 200, 200, 240);
    HmfLightDirSet(1, 23.0f, 94.0f, 70.0f);
    HuAudSeqVolSet(127);
    HuAudFXVolSetAll(127);
    CZoomM[0] = 700.0f;
    CZoomM[1] = 700.0f;
    CRotM[0].x = 0.0f;
    CRotM[1].x = 0.0f;
}

// Leaves the overlay when the fade is over.
void torpedoTargets_Exit(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

/* show the surface of the water only to the cameras that can see it */
void torpedoTargets_WaterShow(omObjData *obj) {
    Vec dir;
    omObjData *sub;
    s32 surface = 0;
    s32 under = 0;
    s32 i;

    for (i = 0; i < SUB_NUM; i++) {
        sub = torpedoTargets_subObjs[i];
        if (sub->trans.y < -1000.0f) {
            under |= 1 << i;
        } else if (sub->trans.y < 1650.0f && CRotM[i].x < -10.0f) {
            under |= 1 << i;
        } else if (CRotM[i].x > -2.0f) {
            if (sub->trans.y < -300.0f) {
                under |= 1 << i;
            }
        } else if (sub->trans.y < 1000.0f) {
            under |= 1 << i;
        }
        dir.x = torpedoTargets_CameraPos[i].x - CenterM[i].x;
        dir.y = torpedoTargets_CameraPos[i].y - CenterM[i].y;
        dir.z = torpedoTargets_CameraPos[i].z - CenterM[i].z;
        HuVecNormalizeCheck(&dir);
        if (!((under >> i) & 1) || dir.y < -0.3f) {
            surface |= 1 << i;
        }
    }
    Hu3DModelCameraSet(obj->model[1], surface);
    Hu3DModelCameraSet(obj->model[2], under);
}

/* run the game: start, play and result */
void torpedoTargets_Main(omObjData *obj) {
    SubWork *work;
    f32 x;
    f32 z;
    f32 bubbleX;
    f32 bubbleZ;
    f32 height;
    s32 i;

    if (omPauseChk() + omAllPauseF == 0) {
        MgPlayStatUpdate();
        switch (mgPlayStat) {
            case PHASE_START:
                if (torpedoTargets_StartTimer == 5) {
                    InitFadeIn(0, 16);
                    torpedoTargets_SubSe = HuAudFXPlay(0x30A);
                }
                if (torpedoTargets_StartTimer > 5) {
                    if (WipeStatGet() != 0) {
                        return;
                    }
                    if (torpedoTargets_StartTimer == 45) {
                        PlayMusic(42);
                    }
                    if (torpedoTargets_StartTimer == 80) {
                        GMesCreate(GMES_MES_START_A);
                    }
                    if (torpedoTargets_StartTimer > 120) {
                        torpedoTargets_SubStart();
                        GMesCreate(GMES_MES_TIMER, 60, 160, 24);
                        MgPlayStatGameSet();
                    }
                }
                torpedoTargets_StartTimer++;
                break;
            case PHASE_PLAY:
                GMesTimerValueSet(torpedoTargets_TimeLeft / 60);
                torpedoTargets_TargetMain();
                torpedoTargets_TimeLeft -= 2;
                if (torpedoTargets_TimeLeft == 0) {
                    MgPlayStatFinishSet();
                }
                break;
            case PHASE_FINISH:
                if (torpedoTargets_EndTimer == 0) {
                    if (torpedoTargets_Score[0] == torpedoTargets_Score[1]) {
                        torpedoTargets_subObjs[0]->func = torpedoTargets_SubLose;
                        torpedoTargets_subObjs[1]->func = torpedoTargets_SubLose;
                        torpedoTargets_EndResult = -2;
                    } else {
                        if (torpedoTargets_Score[0] > torpedoTargets_Score[1]) {
                            torpedoTargets_subObjs[0]->func = torpedoTargets_SubWin;
                            torpedoTargets_subObjs[1]->func = torpedoTargets_SubLose;
                            work = torpedoTargets_subObjs[0]->data;
                        } else {
                            torpedoTargets_subObjs[1]->func = torpedoTargets_SubWin;
                            torpedoTargets_subObjs[0]->func = torpedoTargets_SubLose;
                            work = torpedoTargets_subObjs[1]->data;
                        }
                        torpedoTargets_WinnerDriver = work->driverNo;
                        torpedoTargets_WinnerGunner = work->gunnerNo;
                    }
                    HuAudSeqFadeOut(40);
                    GMesTimerEnd();
                    GMesCreate(GMES_MES_FINISH_A);
                } else if (_CheckFlag(FLAG_COASTER)) {
                    if (torpedoTargets_EndTimer == 60) {
                        /* only the first pair can win coins in the coaster */
                        if (torpedoTargets_Score[0] > torpedoTargets_Score[1]) {
                            gPlayers[torpedoTargets_WinnerDriver].coins_mg_bonus += 10;
                            gPlayers[torpedoTargets_WinnerGunner].coins_mg_bonus += 10;
                        }
                        MgPlayStatExitSet();
                    }
                } else if (torpedoTargets_EndResult == -2) {
                    if (torpedoTargets_EndTimer == 50) {
                        GMesCreate(GMES_MES_DRAW);
                        PlayMusic(87);
                    }
                    if (torpedoTargets_EndTimer == 170) {
                        MgPlayStatExitSet();
                    }
                } else {
                    if (torpedoTargets_EndTimer == 50) {
                        GMesCreate(GMES_MES_WINNERS_2, gPlayers[torpedoTargets_WinnerDriver].character, gPlayers[torpedoTargets_WinnerGunner].character);
                        gPlayers[torpedoTargets_WinnerDriver].coins_mg_bonus += 10;
                        gPlayers[torpedoTargets_WinnerGunner].coins_mg_bonus += 10;
                        PlayMusic(82);
                    }
                    if (torpedoTargets_EndTimer == 215) {
                        MgPlayStatExitSet();
                    }
                }
                torpedoTargets_TargetFade();
                torpedoTargets_EndTimer++;
                break;
            case PHASE_FADE_OUT:
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(40);
                HuAudFXFadeOutAll(40);
                obj->func = torpedoTargets_Exit;
                torpedoTargets_WaterAlpha += 2;
                break;
        }
        torpedoTargets_WaveScroll += 0.3f;
        x = sindf(torpedoTargets_FishAngle) * 2500.0f;
        z = cosdf(torpedoTargets_FishAngle) * 2500.0f;
        Hu3DModelPosSet(obj->model[7], x, 1800.0f, z);
        Hu3DModelRotSet(obj->model[7], 0.0f, torpedoTargets_FishAngle + 90.0f, 0.0f);
        torpedoTargets_FishAngle += 0.25f;
        work = torpedoTargets_subObjs[0]->data;
        torpedoTargets_ScoreShow(0, work->score);
        work = torpedoTargets_subObjs[1]->data;
        torpedoTargets_ScoreShow(1, work->score);
        for (i = 0; i < 3; i++) {
            if (Hu3DMotionTimeGet(obj->model[i + 4]) >= Hu3DModelMotionMaxTimeGet(obj->model[i + 4])) {
                bubbleX = rand8();
                bubbleX *= 12.0f;
                bubbleZ = rand8();
                bubbleZ *= 12.0f;
                height = 0.0f; // height of the start position
                height = torpedoTargets_HitFloor(20.0f, bubbleX, height, bubbleZ) - 100.0f;
                Hu3DModelPosSet(obj->model[i + 4], bubbleX, height, bubbleZ);
                Hu3DMotionTimeSet(obj->model[i + 4], 0.0f);
                HmfModelData[obj->model[i + 4]].hmf->colorMotion->time = 0.0f;
            }
        }
        torpedoTargets_HitPicFlash(0, 0);
        torpedoTargets_HitPicFlash(1, 0);
    }
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
        obj->func = torpedoTargets_Exit;
    }
    Hu3DModelObjTexScrollSet(obj->model[1], torpedoTargets_WaveScroll, 0.0f, torpedoTargets_WaveTexSize[0], torpedoTargets_WaveTexSize[1], "m177_005-grid1", 1);
    torpedoTargets_WaterShow(obj);
}

/* create the stage, the target and the bubbles */
void torpedoTargets_StageCreate(omObjData *obj) {
    obj->model[0] = torpedoTargets_StageModel = ModelRead(0x4A0010, 0x99);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->model[1] = ModelRead(0x4A0011, 0x99);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    HuTexSizeGet("nami1_DEF", torpedoTargets_WaveTexSize);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    obj->model[2] = ModelRead(0x4A0012, 0x99);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    obj->model[3] = torpedoTargets_TargetModel = ModelRead(0x4A000C, 0x8CD);
    Hu3DModelScaleSet(obj->model[3], 2.0f, 2.0f, 2.0f);
    Hu3DModelColorChangeInit(torpedoTargets_TargetModel);
    Hu3DModelPosSet(torpedoTargets_TargetModel, torpedoTargets_TargetPos.x, torpedoTargets_TargetPos.y, torpedoTargets_TargetPos.z);
    Hu3DModelDynamicFree(torpedoTargets_TargetModel);
    obj->model[4] = ModelRead(0x4A0016, 0x899);
    obj->model[5] = Hu3DModelLink(obj->model[4]);
    obj->model[6] = Hu3DModelLink(obj->model[4]);
    obj->model[7] = ModelRead(0x4A0017, 0x899);
    Hu3DMotionAttrChange(obj->model[7], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->func = torpedoTargets_Main;
}

/* create the submarine of the first pair */
void torpedoTargets_Sub1Create(omObjData *obj) {
    SubWork *work;

    obj->data = work = HuMemAllocTag(sizeof(SubWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(SubWork));
    Hu3DMatColScale = 0.8f;
    Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead3(0x4A0000, 0x208D9);
    obj->model[1] = ModelRead3(0x4A0001, 0x208D9);
    obj->model[2] = ModelRead3(0x4A0002, 0x208D9);
    obj->model[3] = ModelRead3(0x4A0003, 0x2089D);
    obj->model[4] = ModelRead3(0x4A0004, 0x20899);
    obj->model[5] = ModelRead3(0x4A0014, 0x20899);
    obj->model[6] = ModelRead3(0x4A000A, 0x2089D);
    obj->model[7] = ModelRead3(0x4A0015, 0x2089D);
    obj->model[8] = ModelRead3(0x4A0013, 0x2089D);
    obj->func = torpedoTargets_SubIntro;
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[5], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[7], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    HmfModelObjAttrSet(obj->model[8], 0x70000000, 0x70000000);
    Hu3DModelScaleSet(obj->model[8], 2.0f, 2.0f, 2.0f);
    work->rotY = 150.0f;
    work->speed = 0.0f;
    work->driverNo = 0;
    work->gunnerNo = 0;
    work->driver = NULL;
    work->gunner = NULL;
    work->isHit = 0;
    work->unk125 = 0;
    work->unk126 = 0;
    work->no = 0;
    work->zoom = 1350.0f;
    torpedoTargets_subObjs[0] = obj;
    obj->trans.x = sindf(0.0f) * 3800.0f;
    obj->trans.y = -1000.0f;
    obj->trans.z = cosdf(0.0f) * 3800.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
    CRotM[0].x = CAM_ROT_X_REST;
    CRotM[0].y = work->rotY - 180.0f;
}

/* create the submarine of the second pair */
void torpedoTargets_Sub2Create(omObjData *obj) {
    SubWork *work;

    obj->data = work = HuMemAllocTag(sizeof(SubWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(SubWork));
    Hu3DMatColScale = 0.8f;
    Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead3(0x4A0005, 0x208D9);
    obj->model[1] = ModelRead3(0x4A0006, 0x20899);
    obj->model[2] = ModelRead3(0x4A0007, 0x20899);
    obj->model[3] = ModelRead3(0x4A0008, 0x2089D);
    obj->model[4] = ModelRead3(0x4A0009, 0x20899);
    obj->model[5] = ModelRead3(0x4A0014, 0x20899);
    obj->model[6] = ModelRead3(0x4A000B, 0x2089D);
    obj->model[7] = ModelRead3(0x4A0015, 0x2089D);
    obj->model[8] = ModelRead3(0x4A0013, 0x2089D);
    obj->func = torpedoTargets_SubIntro;
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[5], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[7], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    HmfModelObjAttrSet(obj->model[8], 0x70000000, 0x70000000);
    Hu3DModelScaleSet(obj->model[8], 2.0f, 2.0f, 2.0f);
    work->rotY = 330.0f;
    work->speed = 0.0f;
    work->driverNo = 0;
    work->gunnerNo = 0;
    work->driver = NULL;
    work->gunner = NULL;
    work->isHit = 0;
    work->unk125 = 0;
    work->unk126 = 0;
    work->no = 1;
    work->zoom = 1350.0f;
    torpedoTargets_subObjs[1] = obj;
    obj->trans.x = sindf(180.0f) * 3800.0f;
    obj->trans.y = -1000.0f;
    obj->trans.z = cosdf(180.0f) * 3800.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
    CRotM[1].x = CAM_ROT_X_REST;
    CRotM[1].y = work->rotY - 180.0f;
}

/* create the player that steers a submarine */
void torpedoTargets_DriverCreate(omObjData *obj, s32 dir, s32 file, s32 farFile, s32 subNo, s32 playerNo) {
    MgPlayerData *work;
    SubWork *sub;
    s32 sprite;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    work = obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgPlayerData));
    work = obj->data;
    work->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    Hu3DAmbColScale = Hu3DMatColScale = 0.8f;
    obj->model[0] = ModelRead3(dir | file, 0x20A99);
    obj->model[1] = ModelRead3(dir | farFile, 0x20A99);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->motions[i].attr = 0;
        work->motions[i].loopStart = 0;
        work->motions[i].texAnimNo = -1;
        work->motions[i].dataNum = -1;
    }
    obj->func = torpedoTargets_DriverMain;
    work->motionLockF = 0;
    work->speedScale = 1.0f;
    work->loopCount = 0xFFFF;
    work->cameraYaw = 0;
    work->padNo = gPlayers[playerNo].port;
    MgPlayerFallSpeedSet(obj, 1000.0f);
    work->tiltX = work->tiltY = work->tiltZ = 0.0f;
    work->soundState = -1;
    work->playerNo = playerNo;
    // NO-EFFECT-REVIEW: sprite is set and never read, so this switch leaves no code of its own. The ROM still keeps
    // playerNo * sizeof(GW_PLAYER) in a saved register for it. Tried: without the switch, and with empty cases.
    switch (gPlayers[playerNo].character) {
        case 0:
            sprite = 13;
            break;
        case 1:
            sprite = 14;
            break;
        case 2:
            sprite = 15;
            break;
        case 3:
            sprite = 16;
            break;
        case 4:
            sprite = 17;
            break;
        case 5:
            sprite = 18;
            break;
    }
    sub = torpedoTargets_subObjs[subNo]->data;
    sub->driverNo = playerNo;
    sub->driver = obj;
    obj->trans.x = torpedoTargets_subObjs[subNo]->trans.x;
    obj->trans.y = torpedoTargets_subObjs[subNo]->trans.y;
    obj->trans.z = torpedoTargets_subObjs[subNo]->trans.z;
    obj->rot.x = torpedoTargets_subObjs[subNo]->rot.x;
    obj->rot.y = torpedoTargets_subObjs[subNo]->rot.y;
    obj->rot.z = torpedoTargets_subObjs[subNo]->rot.z;

    Hu3DAmbColScale = Hu3DMatColScale = 1.0f;
}

/* create the player that fires the torpedoes of a submarine */
void torpedoTargets_GunnerCreate(omObjData *obj, s32 dir, s32 file, s32 farFile, s32 subNo, s32 playerNo) {
    MgPlayerData *work;
    SubWork *sub;
    s32 sprite;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    work = obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgPlayerData));
    work = obj->data;
    work->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    Hu3DAmbColScale = Hu3DMatColScale = 0.8f;
    obj->model[0] = ModelRead3(dir | file, 0x20A99);
    obj->model[1] = ModelRead3(dir | farFile, 0x20A99);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->motions[i].attr = 0;
        work->motions[i].loopStart = 0;
        work->motions[i].texAnimNo = -1;
        work->motions[i].dataNum = -1;
    }
    obj->func = torpedoTargets_GunnerMain;
    work->padNo = gPlayers[playerNo].port;
    work->playerNo = playerNo;
    work->motionLockF = 0;
    work->speedScale = 1.0f;
    work->loopCount = 0xFFFF;
    work->cameraYaw = 0;
    MgPlayerFallSpeedSet(obj, 1000.0f);
    work->tiltX = work->tiltY = work->tiltZ = 0.0f;
    work->soundState = -1;
    MgPlayerMotionSet(obj, 0);
    sub = torpedoTargets_subObjs[subNo]->data;
    sub->gunner = obj;
    sub->gunnerNo = playerNo;
    obj->trans.x = torpedoTargets_subObjs[subNo]->trans.x;
    obj->trans.y = torpedoTargets_subObjs[subNo]->trans.y;
    obj->trans.z = torpedoTargets_subObjs[subNo]->trans.z;
    obj->rot.x = torpedoTargets_subObjs[subNo]->rot.x;
    obj->rot.y = torpedoTargets_subObjs[subNo]->rot.y;
    obj->rot.z = torpedoTargets_subObjs[subNo]->rot.z;
    // NO-EFFECT-REVIEW: sprite is set and never read, so this switch leaves no code of its own. The ROM still keeps
    // playerNo * sizeof(GW_PLAYER) in a saved register for it. Tried: without the switch, and with empty cases.
    switch (gPlayers[playerNo].character) {
        case 0:
            sprite = 13;
            break;
        case 1:
            sprite = 14;
            break;
        case 2:
            sprite = 15;
            break;
        case 3:
            sprite = 16;
            break;
        case 4:
            sprite = 17;
            break;
        case 5:
            sprite = 18;
            break;
    }
    Hu3DAmbColScale = Hu3DMatColScale = 1.0f;
}

// Creates player 1 as driver or gunner.
void torpedoTargets_Player1Create(omObjData *obj) {
    u32 group = gPlayers[0].group;
    s32 file = torpedoTargets_DriverFile[gPlayers[0].character];
    s32 farFile = torpedoTargets_DriverFarFile[gPlayers[0].character];
    s32 dir = 0x4A0000;
    s32 subNo = (group >> 1) & 1;

    switch (group) {
        case 0:
        case 2:
            torpedoTargets_DriverCreate(obj, dir, file, farFile, subNo, 0);
            break;
        case 1:
        case 3:
            file = torpedoTargets_GunnerFile[gPlayers[0].character];
            farFile = torpedoTargets_GunnerFarFile[gPlayers[0].character];
            torpedoTargets_GunnerCreate(obj, dir, file, farFile, subNo, 0);
            break;
    }
}

// Creates player 2 as driver or gunner.
void torpedoTargets_Player2Create(omObjData *obj) {
    u32 group = gPlayers[1].group;
    s32 file = torpedoTargets_DriverFile[gPlayers[1].character];
    s32 farFile = torpedoTargets_DriverFarFile[gPlayers[1].character];
    s32 dir = 0x4A0000;
    s32 subNo = (group >> 1) & 1;

    switch (group) {
        case 0:
        case 2:
            torpedoTargets_DriverCreate(obj, dir, file, farFile, subNo, 1);
            break;
        case 1:
        case 3:
            file = torpedoTargets_GunnerFile[gPlayers[1].character];
            farFile = torpedoTargets_GunnerFarFile[gPlayers[1].character];
            torpedoTargets_GunnerCreate(obj, dir, file, farFile, subNo, 1);
            break;
    }
}

// Creates player 3 as driver or gunner.
void torpedoTargets_Player3Create(omObjData *obj) {
    u32 group = gPlayers[2].group;
    s32 file = torpedoTargets_DriverFile[gPlayers[2].character];
    s32 farFile = torpedoTargets_DriverFarFile[gPlayers[2].character];
    s32 dir = 0x4A0000;
    s32 subNo = (group >> 1) & 1;

    switch (group) {
        case 0:
        case 2:
            torpedoTargets_DriverCreate(obj, dir, file, farFile, subNo, 2);
            break;
        case 1:
        case 3:
            file = torpedoTargets_GunnerFile[gPlayers[2].character];
            farFile = torpedoTargets_GunnerFarFile[gPlayers[2].character];
            torpedoTargets_GunnerCreate(obj, dir, file, farFile, subNo, 2);
            break;
    }
}

// Creates player 4 as driver or gunner.
void torpedoTargets_Player4Create(omObjData *obj) {
    u32 group = gPlayers[3].group;
    s32 file = torpedoTargets_DriverFile[gPlayers[3].character];
    s32 farFile = torpedoTargets_DriverFarFile[gPlayers[3].character];
    s32 dir = 0x4A0000;
    s32 subNo = (group >> 1) & 1;

    switch (group) {
        case 0:
        case 2:
            torpedoTargets_DriverCreate(obj, dir, file, farFile, subNo, 3);
            break;
        case 1:
        case 3:
            file = torpedoTargets_GunnerFile[gPlayers[3].character];
            farFile = torpedoTargets_GunnerFarFile[gPlayers[3].character];
            torpedoTargets_GunnerCreate(obj, dir, file, farFile, subNo, 3);
            break;
    }
}

/* make the matrix that turns by angle around axis */
void torpedoTargets_MtxRotAxis(f32 m[4][4], Vec *pos, Vec *axis, f32 angle) {
    f32 sine;
    f32 cosine;
    f32 rest;
    f32 x;
    f32 y;
    f32 z;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 xx;
    f32 yy;

    sincosdf(angle, &sine, &cosine);
    rest = 1.0f - cosine;
    x = axis->x;
    y = axis->y;
    z = axis->z;
    xy = x * y;
    yz = y * z;
    zx = z * x;
    xx = x * x;
    yy = y * y;
    x *= sine;
    y *= sine;
    z *= sine;
    m[0][0] = rest * xx + cosine;
    m[0][1] = rest * xy + z;
    m[0][2] = rest * zx - y;
    m[1][0] = rest * xy - z;
    m[1][1] = rest * yy + cosine;
    m[1][2] = rest * yz + x;
}

/* place the cameras behind the submarines */
void torpedoTargets_CameraMain(omObjData *obj) {
    Vec pos;
    Vec at;
    Vec up;
    f32 m[4][4];
    Vec dir;
    f32 rotX;
    f32 rotY;
    f32 x;
    f32 z;
    f32 over;
    f32 angle;
    u8 i;

    for (i = 0; i < obj->work[0]; i++) {
        rotX = CRotM[i].x;
        rotY = CRotM[i].y;
        pos.x = sindf(rotY) * cosdf(rotX) * CZoomM[i] + CenterM[i].x;
        pos.y = -sindf(rotX) * CZoomM[i] + CenterM[i].y;
        pos.z = cosdf(rotY) * cosdf(rotX) * CZoomM[i] + CenterM[i].z;
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        over = kmc_sqrtf(pos.x * pos.x + pos.z * pos.z) - POOL_RADIUS;
        if (over > 0.0f) {
            /* slide along the wall of the pool */
            angle = over / POOL_LENGTH * 360.0f;
            angle += atan2df(pos.x, pos.z);
            pos.x = sindf(angle) * POOL_RADIUS;
            pos.z = cosdf(angle) * POOL_RADIUS;
            x = torpedoTargets_subObjs[i]->trans.x - pos.x;
            z = torpedoTargets_subObjs[i]->trans.z - pos.z;
            over = 450.0f - kmc_sqrtf(x * x + z * z);
            if (over > 0.0f) {
                pos.y += over;
            }
        }
        torpedoTargets_CameraPos[i].x = pos.x;
        torpedoTargets_CameraPos[i].y = pos.y;
        torpedoTargets_CameraPos[i].z = pos.z;
        dir.x = at.x - pos.x;
        dir.y = at.y - pos.y;
        dir.z = at.z - pos.z;
        HuVecNormalizeCheck(&dir);
        torpedoTargets_MtxRotAxis(m, &at, &dir, torpedoTargets_SubLean[i]);
        up.x = m[1][0];
        up.y = m[1][1];
        up.z = m[1][2];
        HuVecNormalizeCheck(&up);
        omOutViewData[i].x = pos.x;
        omOutViewData[i].z = pos.z;
        omOutViewData[i].rot = atan2df(pos.x - CenterM[i].x, pos.z - CenterM[i].z);
        omOutViewData[i].fov = 50.0f;
        omOutViewData[i].len = 19000.0f;
        omOutViewData[i].dist = 2600.0f;
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

/* let the camera follow the steering of a submarine */
void torpedoTargets_CameraFollow(omObjData *obj, f32 turn, f32 rotY, f32 pitch, f32 rotX) {
    SubWork *work = obj->data;
    s32 no = work->no;

    if (turn != 0.0f) {
        CRotM[no].y += turn * 0.4f;
    } else {
        turn = (work->rotY + 181.0f - CRotM[no].y) / 100.0f;
        CRotM[no].y += turn;
    }
    if (CRotM[no].y > work->rotY + 180.0f + CAM_ROT_Y_RANGE) {
        CRotM[no].y = work->rotY + 180.0f + CAM_ROT_Y_RANGE;
    }
    if (CRotM[no].y < work->rotY + 180.0f - CAM_ROT_Y_RANGE) {
        CRotM[no].y = work->rotY + 180.0f - CAM_ROT_Y_RANGE;
    }
    if (pitch != 0.0f) {
        CRotM[no].x -= pitch * 0.3f;
    } else {
        pitch = (CRotM[no].x - CAM_ROT_X_REST) / 100.0f;
        CRotM[no].x -= pitch;
    }
    if (CRotM[no].x > CAM_ROT_X_MAX) {
        CRotM[no].x = CAM_ROT_X_MAX;
    }
    if (CRotM[no].x < CAM_ROT_X_MIN) {
        CRotM[no].x = CAM_ROT_X_MIN;
    }
    CenterM[no].x = obj->trans.x;
    CenterM[no].y = obj->trans.y - (CRotM[no].x * 2.0f - 20.0f);
    CenterM[no].z = obj->trans.z;
    CZoomM[no] = work->speed * 5.0f + work->zoom;
}

/* the player that steers sits in the submarine */
void torpedoTargets_DriverMain(omObjData *obj) {
    s32 farCameras = 0;
    MgPlayerData *work = obj->data;
    omObjData *sub = torpedoTargets_subObjs[(gPlayers[work->playerNo].group >> 1) & 1];
    SubWork *subWork = sub->data;
    f32 x;
    f32 y;
    f32 z;
    s32 other;
    s32 nearCameras;

    subWork->stickX = HuPadStkX[work->padNo];
    subWork->stickY = HuPadStkY[work->padNo];
    subWork->button = HuPadBtn[work->padNo];
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, subWork->turn, -subWork->roll);
    HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx, 0.0f, subWork->turn, -subWork->roll);
    obj->trans.x = sub->trans.x;
    obj->trans.y = sub->trans.y;
    obj->trans.z = sub->trans.z;
    obj->rot.x = sub->rot.x;
    obj->rot.y = sub->rot.y;
    obj->rot.z = sub->rot.z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    other = subWork->no == 0;
    x = torpedoTargets_CameraPos[other].x - obj->trans.x;
    y = torpedoTargets_CameraPos[other].y - obj->trans.y;
    z = torpedoTargets_CameraPos[other].z - obj->trans.z;
    if (kmc_sqrtf(x * x + y * y + z * z) < 2300.0f) {
        nearCameras = (1 << subWork->no) | (1 << other);
    } else {
        nearCameras = 1 << subWork->no;
        farCameras = 1 << other;
    }
    Hu3DModelCameraSet(obj->model[0], nearCameras);
    Hu3DModelCameraSet(obj->model[1], farCameras);
}

/* the player that fires sits in the submarine */
void torpedoTargets_GunnerMain(omObjData *obj) {
    s32 farCameras = 0;
    MgPlayerData *work = obj->data;
    omObjData *sub = torpedoTargets_subObjs[(gPlayers[work->playerNo].group >> 1) & 1];
    SubWork *subWork = sub->data;
    f32 x;
    f32 y;
    f32 z;
    s32 other;
    s32 nearCameras;

    subWork->gunStickX = HuPadStkX[work->padNo];
    subWork->gunStickY = HuPadStkY[work->padNo];
    subWork->gunButton = HuPadBtnDown[work->padNo];
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, subWork->turn, -subWork->roll);
    HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx, 0.0f, subWork->turn, -subWork->roll);
    obj->trans.x = sub->trans.x;
    obj->trans.y = sub->trans.y;
    obj->trans.z = sub->trans.z;
    obj->rot.x = sub->rot.x;
    obj->rot.y = sub->rot.y;
    obj->rot.z = sub->rot.z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    other = subWork->no == 0;
    x = torpedoTargets_CameraPos[other].x - obj->trans.x;
    y = torpedoTargets_CameraPos[other].y - obj->trans.y;
    z = torpedoTargets_CameraPos[other].z - obj->trans.z;
    if (kmc_sqrtf(x * x + y * y + z * z) < 2300.0f) {
        nearCameras = (1 << subWork->no) | (1 << other);
    } else {
        nearCameras = 1 << subWork->no;
        farCameras = 1 << other;
    }
    Hu3DModelCameraSet(obj->model[0], nearCameras);
    Hu3DModelCameraSet(obj->model[1], farCameras);
}

// Adds a push along a direction to the total push. Bug in the original: the height is added to X instead of Y.
void torpedoTargets_PushAdd(f32 x, f32 y, f32 z, f32 scale) {
    Vec dir;

    dir.x = x;
    dir.y = y;
    dir.z = z;
    HuVecNormalizeCheck(&dir);
    torpedoTargets_PushX += scale * dir.x;
    torpedoTargets_PushX += scale * dir.y;
    torpedoTargets_PushZ += scale * dir.z;
}

/* push a sphere out of the floor; returns the height of the floor */
f32 torpedoTargets_HitFloor(f32 radius, f32 x, f32 y, f32 z) {
    Vec pos;
    s16 (*verts)[3];
    s16 *face;
    f32 height;

    pos.x = x;
    pos.y = y - radius;
    pos.z = z;
    verts = HmfModelData[torpedoTargets_StageModel].hmf->srcVtx;
    Hu3DGridHitCheck(torpedoTargets_StageModel, &MgHitList, MgFaceCallInsideCheck, &pos);
    face = Hu3DGridHitListNext(&MgHitList);
    while (face != NULL) {
        height = HuFaceHeightGet(x, y, z, verts, face);
        if (y - radius < height) {
            torpedoTargets_PushY += height - (y - radius);
            return height;
        }
        face = Hu3DGridHitListNext(&MgHitList);
    }
    return height;
}

/* keep a submarine in the pool */
void torpedoTargets_HitWall(omObjData *obj, f32 x, f32 y, f32 z) {
    f32 dist = kmc_sqrtf(x * x + z * z);

    if (dist > 3850.0f) {
        torpedoTargets_PushAdd(x, 0.0f, z, -(dist - 3850.0f));
    }
    torpedoTargets_HitFloor(SUB_RADIUS, x + torpedoTargets_PushX, y + torpedoTargets_PushY, z + torpedoTargets_PushZ);
}

/* push a sphere out of the rocks */
void torpedoTargets_HitRocks(f32 radius, f32 x, f32 y, f32 z) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 i;

    for (i = 0; i < ROCK_NUM; i++) {
        dx = torpedoTargets_rockPos[i].x - x;
        dy = torpedoTargets_rockPos[i].y - 100.0f - y;
        dz = torpedoTargets_rockPos[i].z - z;
        if (dy > 0.0f) {
            dist = kmc_sqrtf(dx * dx + dz * dz);
            if (dist < radius + ROCK_RADIUS) {
                torpedoTargets_PushAdd(dx, 0.0f, dz, dist - (radius + ROCK_RADIUS));
                break;
            }
        } else {
            dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist < radius + ROCK_RADIUS) {
                torpedoTargets_PushAdd(dx, dy, dz, dist - (radius + ROCK_RADIUS));
                break;
            }
        }
    }
}

/* push the submarines apart */
void torpedoTargets_HitSub(omObjData *obj, f32 x, f32 y, f32 z) {
    SubWork *work = obj->data;
    s32 otherNo = work->no == 0;
    omObjData *other = torpedoTargets_subObjs[otherNo];
    f32 dist;

    x = other->trans.x - x;
    y = other->trans.y - y;
    z = other->trans.z - z;
    dist = kmc_sqrtf(x * x + y * y + z * z);

    if (dist < SUB_RADIUS * 2.0f) {
        torpedoTargets_PushAdd(x, y, z, dist - SUB_RADIUS * 2.0f);
        if (work->rumbleTime == 0 && mgPlayStat == PHASE_PLAY) {
            omVibrate(work->driverNo, 10, 0, 10);
            omVibrate(work->gunnerNo, 10, 0, 10);
            work->rumbleTime = 20;
        }
    }
}

/* add up everything that pushes a submarine */
void torpedoTargets_HitAll(omObjData *obj, f32 x, f32 y, f32 z) {
    SubWork *work = obj->data;
    s32 i;

    torpedoTargets_PushX = torpedoTargets_PushY = torpedoTargets_PushZ = 0.0f;
    for (i = 0; i < 3; i++) {
        switch (i) {
            case 0:
                torpedoTargets_HitSub(obj, x + torpedoTargets_PushX, y + torpedoTargets_PushY, z + torpedoTargets_PushZ);
                break;
            case 1:
                torpedoTargets_HitRocks(SUB_RADIUS, x + torpedoTargets_PushX, y + torpedoTargets_PushY, z + torpedoTargets_PushZ);
                break;
            case 2:
                torpedoTargets_HitWall(obj, x + torpedoTargets_PushX, y + torpedoTargets_PushY, z + torpedoTargets_PushZ);
                break;
        }
    }
    if (work->rumbleTime != 0) {
        work->rumbleTime--;
    }
}

/* check what the torpedo of a submarine hits */
s32 torpedoTargets_TorpedoHit(omObjData *obj) {
    SubWork *work = obj->data;
    s32 otherNo;
    omObjData *other;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    torpedoTargets_PushX = torpedoTargets_PushY = torpedoTargets_PushZ = 0.0f;
    x = torpedoTargets_TorpedoPos[work->no].x;
    y = torpedoTargets_TorpedoPos[work->no].y;
    z = torpedoTargets_TorpedoPos[work->no].z;
    otherNo = work->no == 0;
    other = torpedoTargets_subObjs[otherNo];
    dx = other->trans.x - x;
    dy = other->trans.y - y;
    dz = other->trans.z - z;
    if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < TORPEDO_RADIUS + SUB_RADIUS) {
        return HIT_SUB;
    }
    if (kmc_sqrtf(x * x + z * z) > 3920.0f) {
        return HIT_WALL;
    }
    torpedoTargets_HitFloor(TORPEDO_RADIUS, x, y, z);
    torpedoTargets_HitRocks(TORPEDO_RADIUS, x, y, z);
    if (torpedoTargets_PushX != 0.0f || torpedoTargets_PushY != 0.0f || torpedoTargets_PushZ != 0.0f) {
        return HIT_WALL;
    }
    dx = torpedoTargets_TargetPos.x - x;
    dy = torpedoTargets_TargetPos.y - y;
    dz = torpedoTargets_TargetPos.z - z;
    dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
    if (torpedoTargets_TargetWait == 1) {
        if (dist < 280.0f) {
            if (mgPlayStat == PHASE_PLAY) {
                torpedoTargets_Score[work->no]++;
                work->score++;
                omVibrate(work->driverNo, 2, 2, 20);
                omVibrate(work->gunnerNo, 2, 2, 20);
                torpedoTargets_HitPicFlash(work->no, 1);
                torpedoTargets_ScoreScaleAngle[work->no] = 1.0f;
            }
            return HIT_TARGET;
        }
    }
    return HIT_NONE;
}

/* steer a torpedo */
void torpedoTargets_TorpedoSteer(SubWork *work) {
    work->torpedoRotX += work->gunStickY * 0.005f;
    work->torpedoRotY -= work->gunStickX * 0.01f;
}

/* move the torpedo of a submarine */
s32 torpedoTargets_TorpedoMain(omObjData *obj) {
    SubWork *work = obj->data;
    SubWork *otherWork;
    s32 hit;
    s32 other;

    switch (torpedoTargets_torpedoState[work->no]) {
        case 0:
            if ((work->gunButton & A_BUTTON) && work->isHit == 0) {
                Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(obj->model[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(obj->model[3], Hu3DModelMotionMaxTimeGet(obj->model[3]));
                torpedoTargets_torpedoState[work->no] = 1;
                Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, 0);
                torpedoTargets_TorpedoTime[work->no] = 0;
                work->torpedoRotY = work->rotY;
                work->torpedoRotX = obj->rot.x;
                work->torpedoSpeed = 0.0f;
                work->torpedoAccel = 1.0f;
                work->torpedoRotZ = 0.0f;
                work->torpedoTime = 0.0f;
                Hu3DMotionTimeSet(obj->model[7], work->torpedoTime);
                HmfModelData[obj->model[7]].hmf->colorMotion->time = 0.0f;
                torpedoTargets_TorpedoPos[work->no].x = obj->trans.x;
                torpedoTargets_TorpedoPos[work->no].y = obj->trans.y - TORPEDO_OFS_Y;
                torpedoTargets_TorpedoPos[work->no].z = obj->trans.z;
                Hu3DModelPosSet(obj->model[6], torpedoTargets_TorpedoPos[work->no].x, torpedoTargets_TorpedoPos[work->no].y, torpedoTargets_TorpedoPos[work->no].z);
                Hu3DModelRotSet(obj->model[6], work->torpedoRotX, work->torpedoRotY, 0.0f);
                HuAudFXPlayPlayerChecked(0x308, work->gunnerNo);
            }
            HuMtxRotXYZF(HmfModelData[obj->model[7]].mtx, 0.0f, 0.0f, -work->roll);
            Hu3DModelPosSet(obj->model[7], torpedoTargets_TorpedoPos[work->no].x, torpedoTargets_TorpedoPos[work->no].y, torpedoTargets_TorpedoPos[work->no].z);
            Hu3DModelRotSet(obj->model[7], 0.0f, obj->rot.y, 0.0f);
            Hu3DModelAttrChange(obj->model[8], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            break;
        case 1:
            torpedoTargets_TorpedoTime[work->no]++;
            torpedoTargets_TorpedoSteer(work);
            torpedoTargets_TorpedoPos[work->no].x += sindf(work->torpedoRotY) * work->torpedoSpeed;
            torpedoTargets_TorpedoPos[work->no].y -= sindf(work->torpedoRotX) * work->torpedoSpeed;
            torpedoTargets_TorpedoPos[work->no].z += cosdf(work->torpedoRotY) * work->torpedoSpeed;
            hit = torpedoTargets_TorpedoHit(obj);
            if (hit != HIT_NONE) {
                torpedoTargets_torpedoState[work->no] = -30;
                Hu3DMotionTimeSet(obj->model[4], 0.0f);
                Hu3DMotionTimeSet(obj->model[8], 0.0f);
                Hu3DModelAttrChange(obj->model[8], HU3D_ATTR_DISPOFF, 0);
                Hu3DModelPosSet(obj->model[8], torpedoTargets_TorpedoPos[work->no].x, torpedoTargets_TorpedoPos[work->no].y, torpedoTargets_TorpedoPos[work->no].z);
                HuAudFXPlay(0x309);
                if (hit == HIT_TARGET && mgPlayStat == PHASE_PLAY) {
                    HuAudFXPlayPlayerChecked(gPlayers[work->driverNo].character + 0x103, work->driverNo);
                    HuAudFXPlayPlayerChecked(gPlayers[work->gunnerNo].character + 0x103, work->gunnerNo);
                    HuAudFXPlay(0x30B);
                }
                if (hit == HIT_SUB) {
                    other = work->no == 0;
                    otherWork = torpedoTargets_subObjs[other]->data;
                    omVibrate(otherWork->driverNo, 2, 2, 20);
                    omVibrate(otherWork->gunnerNo, 2, 2, 20);
                    otherWork->isHit = 1;
                    otherWork->hitSpeed = 70.0f;
                    otherWork->hitRotX += 720.0f;
                    if (torpedoTargets_torpedoState[other] == 0) {
                        torpedoTargets_torpedoState[other] = -30;
                    }
                } else if (hit == HIT_TARGET) {
                    torpedoTargets_TargetWait = -30;
                }
            }
            Hu3DMotionTimeSet(obj->model[7], work->torpedoTime);
            Hu3DModelPosSet(obj->model[6], torpedoTargets_TorpedoPos[work->no].x, torpedoTargets_TorpedoPos[work->no].y, torpedoTargets_TorpedoPos[work->no].z);
            Hu3DModelRotSet(obj->model[6], work->torpedoRotX, work->torpedoRotY, 0.0f);
            Hu3DModelPosSet(obj->model[7], torpedoTargets_TorpedoPos[work->no].x, torpedoTargets_TorpedoPos[work->no].y, torpedoTargets_TorpedoPos[work->no].z);
            Hu3DModelRotSet(obj->model[7], work->torpedoRotX, work->torpedoRotY, 0.0f);
            HuMtxRotXYZF(HmfModelData[obj->model[7]].mtx, 0.0f, 0.0f, -work->torpedoRotZ);
            work->torpedoAccel *= 1.075f;
            work->torpedoSpeed += work->torpedoAccel;
            work->torpedoRotZ = HuAngleWrap(work->torpedoAccel * 10.0f + work->torpedoRotZ);
            work->torpedoTime += 0.6f;
            if (work->torpedoAccel > 20.0f) {
                work->torpedoAccel = 20.0f;
            }
            if (work->torpedoSpeed > 70.0f) {
                work->torpedoSpeed = 70.0f;
            }
            if (work->torpedoTime > 30.0f) {
                work->torpedoTime = 30.0f;
            }
            break;
        default:
            Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[4], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[7], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DMotionTimeSet(obj->model[7], 0.0f);
            torpedoTargets_TorpedoPos[work->no].x = obj->trans.x;
            torpedoTargets_TorpedoPos[work->no].y = obj->trans.y - (torpedoTargets_torpedoState[work->no] * 3 + TORPEDO_OFS_Y);
            torpedoTargets_TorpedoPos[work->no].z = obj->trans.z;
            HuMtxRotXYZF(HmfModelData[obj->model[7]].mtx, 0.0f, 0.0f, -work->roll);
            torpedoTargets_torpedoState[work->no]++;
            break;
    }
    return torpedoTargets_torpedoState[work->no];
}

/* average of the last turns */
f32 torpedoTargets_TurnAverage(SubWork *work, f32 turn) {
    f32 sum = 0.0f;
    u8 i;

    work->turnHistory[work->turnNo++] = turn;
    if (work->turnNo >= HISTORY_NUM) {
        work->turnNo = 0;
    }
    for (i = 0; i < HISTORY_NUM; i++) {
        sum += work->turnHistory[i];
    }
    return sum / HISTORY_NUM;
}

/* average of the last pitches */
f32 torpedoTargets_PitchAverage(SubWork *work, f32 pitch) {
    f32 sum = 0.0f;
    u8 i;

    work->pitchHistory[work->pitchNo++] = pitch;
    if (work->pitchNo >= HISTORY_NUM) {
        work->pitchNo = 0;
    }
    for (i = 0; i < HISTORY_NUM; i++) {
        sum += work->pitchHistory[i];
    }
    return sum / HISTORY_NUM;
}

/* roll a submarine to the side it turns to */
void torpedoTargets_SubRoll(omObjData *obj, f32 turn) {
    SubWork *work = obj->data;
    f32 goal = turn * 10.0f;

    if (goal > 10.0f) {
        goal = 10.0f;
    }
    if (goal < -10.0f) {
        goal = -10.0f;
    }
    if (goal != 0.0f) {
        work->roll += goal * 0.05f;
        if (work->roll > 0.0f) {
            if (work->roll > goal) {
                work->roll *= 0.9f;
            }
        } else {
            if (work->roll < goal) {
                work->roll *= 0.9f;
            }
        }
    } else {
        work->roll *= 0.9f;
    }
    if (mgPlayStat == PHASE_START || mgPlayStat == PHASE_PLAY) {
        work->rudderTime = 10.0f - work->roll;
    }
    Hu3DMotionTimeSet(obj->model[1], work->rudderTime);
}

/* move the elevator of a submarine */
void torpedoTargets_SubElevator(omObjData *obj, f32 pitch) {
    SubWork *work = obj->data;
    f32 goal = pitch * 20.0f;

    if (goal > 10.0f) {
        goal = 10.0f;
    }
    if (goal < -10.0f) {
        goal = -10.0f;
    }
    if (goal != 0.0f) {
        work->pitch += goal * 0.075f;
        if (work->pitch > 0.0f) {
            if (work->pitch > goal) {
                work->pitch *= 0.9f;
            }
        } else {
            if (work->pitch < goal) {
                work->pitch *= 0.9f;
            }
        }
    } else {
        work->pitch *= 0.9f;
    }
    Hu3DMotionTimeSet(obj->model[2], 10.0f - work->pitch);
}

/* keep a submarine between the floor and the surface */
void torpedoTargets_SubLimitHeight(omObjData *obj, f32 pitch) {
    SubWork *work = obj->data;

    if (obj->trans.y > 1000.0f) {
        obj->trans.y = 1000.0f;
        work->rotX *= 0.9f;
    }
    if (obj->trans.y < -3000.0f) {
        obj->trans.y = -3000.0f;
        work->rotX *= 0.9f;
    }
    if (pitch == 0.0f) {
        work->rotX *= 0.95f;
    }
}

/* speed a submarine up or slow it down */
void torpedoTargets_SubSpeed(omObjData *obj) {
    SubWork *work = obj->data;
    f32 speed = work->speed;
    f32 time;
    f32 rate;

    if (work->button & A_BUTTON) {
        work->accel += 0.1f;
        if (work->accel > 5.0f) {
            work->accel = 5.0f;
        }
        work->screwSpeed += 0.02f;
        if (work->screwSpeed > 1.2f) {
            work->screwSpeed = 1.2f;
        }
    } else if (work->button & B_BUTTON) {
        work->accel -= 0.1f;
        if (work->accel < -5.0f) {
            work->accel = -5.0f;
        }
        work->screwSpeed -= 0.02f;
        if (work->screwSpeed < -1.2f) {
            work->screwSpeed = -1.2f;
        }
    } else {
        work->accel *= 0.9f;
        work->screwSpeed *= 0.9f;
    }
    speed += work->accel;
    speed *= 0.95f;
    if (speed > 20.0f) {
        speed = 20.0f;
    } else if (speed < -20.0f) {
        speed = -20.0f;
    }
    work->speed = speed;
    if (work->accel > 0.5f) {
        Hu3DMotionAttrChange(obj->model[5], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    } else {
        Hu3DMotionAttrChange(obj->model[5], HU3D_MOTATTR_LOOP, 0);
    }
    if (work->screwSpeed > 0.0f) {
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP);
    } else {
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
    }
    rate = 0.5f;
    if (work->accel > 1.5f) {
        time = Hu3DMotionTimeGet(obj->model[5]);
        if (time > 70.0f) {
            time += 30.0f;
            Hu3DMotionTimeSet(obj->model[5], time - 70.0f);
        }
        rate = work->accel * 0.5f;
        if (rate < 0.5f) {
            rate = 0.5f;
        }
    }
    Hu3DMotionSpeedSet(obj->model[0], fabsf(work->screwSpeed));
    Hu3DMotionSpeedSet(obj->model[5], rate);
}

/* move a submarine */
void torpedoTargets_SubMain(omObjData *obj) {
    SubWork *work = obj->data;
    f32 turn;
    f32 pitch;
    f32 turnRate;
    f32 pitchRate;
    f32 speed;

    if (mgPlayStat == PHASE_PLAY) {
        torpedoTargets_ComDriver(obj);
        torpedoTargets_ComGunner(obj);
    }
    turn = -work->stickX / 64.0f;
    pitch = work->stickY / 120.0f;
    torpedoTargets_SubSpeed(obj);
    speed = work->speed;
    if (work->isHit == 1) {
        turn = pitch = 0.0f;
        speed -= work->hitSpeed;
        work->hitSpeed -= 1.2f;
        work->hitRotX -= 14.4f;
        if (work->hitRotX < 0.0f) {
            work->hitSpeed = 0.0f;
            work->isHit = 0;
            work->hitRotX = 0.0f;
        }
    }
    torpedoTargets_SubRoll(obj, turn);
    turnRate = torpedoTargets_TurnAverage(work, turn);
    work->rotY += turnRate;
    torpedoTargets_SubLean[work->no] = turnRate * 5.0f * work->speed * -0.025f;
    torpedoTargets_SubElevator(obj, pitch);
    pitchRate = torpedoTargets_PitchAverage(work, pitch);
    work->rotX += pitchRate;
    if (work->rotX > 20.0f) {
        work->rotX = 20.0f;
    }
    if (work->rotX < -15.0f) {
        work->rotX = -15.0f;
    }
    torpedoTargets_SubLimitHeight(obj, pitch);
    obj->trans.x += sindf(work->rotY) * speed;
    obj->trans.z += cosdf(work->rotY) * speed;
    obj->trans.y -= work->rotX * 0.75f;
    torpedoTargets_HitAll(obj, obj->trans.x, obj->trans.y, obj->trans.z);
    obj->trans.x += torpedoTargets_PushX;
    obj->trans.y += torpedoTargets_PushY;
    obj->trans.z += torpedoTargets_PushZ;
    obj->rot.y = work->rotY;
    obj->rot.x = work->rotX + work->hitRotX;
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, work->turn, -work->roll);
    HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx, 0.0f, work->turn, -work->roll);
    HuMtxRotXYZF(HmfModelData[obj->model[2]].mtx, 0.0f, work->turn, -work->roll);
    HuMtxRotXYZF(HmfModelData[obj->model[3]].mtx, 0.0f, work->turn, -work->roll);
    HuMtxRotXYZF(HmfModelData[obj->model[4]].mtx, 0.0f, work->turn, -work->roll);
    HuMtxRotXYZF(HmfModelData[obj->model[5]].mtx, 0.0f, work->turn, -work->roll);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[3], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[4], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[5], obj->rot.x, obj->rot.y, obj->rot.z);
    torpedoTargets_TorpedoMain(obj);
    torpedoTargets_CameraFollow(obj, turnRate, work->rotY, pitchRate, work->rotX);
}

/* load the pictures of the score */
void torpedoTargets_ScoreLoad(void) {
    void *data;

    data = DataRead(0x43);
    torpedoTargets_ScoreDigitAnim[0] = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x43);
    torpedoTargets_ScoreDigitAnim[1] = SprAnimRead(data);
    DataClose(data);
    torpedoTargets_ScoreIconAnim = espFileLoad(0x4A000D);
    torpedoTargets_ScoreTimesAnim = espFileLoad(0x4A000E);
    torpedoTargets_HitPicAnim = espFileLoad(0x4A000F);
}

// Creates the picture that flashes when a pair hits the target.
void torpedoTargets_HitPicCreate(s32 no, s16 x, s16 y) {
    torpedoTargets_HitPicSprite[no] = InitEspriteSlot(torpedoTargets_HitPicAnim, 0, 1);
    espPosSet(torpedoTargets_HitPicSprite[no], x, y);
    espPriSet(torpedoTargets_HitPicSprite[no], 6);
}

/* flash the picture that is shown when a pair hits the target */
void torpedoTargets_HitPicFlash(s16 no, s32 isStart) {
    if (isStart) {
        torpedoTargets_HitPicTime[no] = 1;
    } else if (torpedoTargets_HitPicTime[no] != 0) {
        espDispOn(torpedoTargets_HitPicSprite[no]);
        espTPLvlSet(torpedoTargets_HitPicSprite[no], (torpedoTargets_HitPicTime[no] * 25) & 0xFF);
        if (++torpedoTargets_HitPicTime[no] > 50) {
            torpedoTargets_HitPicTime[no] = 0;
        }
    } else {
        espDispOff(torpedoTargets_HitPicSprite[no]);
        torpedoTargets_HitPicTime[no] = 0;
    }
}

/* create the score of a pair */
s16 torpedoTargets_ScoreCreate(s32 no, s16 x, s16 y) {
    s16 group;

    torpedoTargets_ScoreIconSprite[no] = InitEspriteSlot(torpedoTargets_ScoreIconAnim, 0, 1);
    espPosSet(torpedoTargets_ScoreIconSprite[no], x, y);
    espPriSet(torpedoTargets_ScoreIconSprite[no], 6);
    torpedoTargets_ScoreTimesSprite[no] = InitEspriteSlot(torpedoTargets_ScoreTimesAnim, 0, 1);
    espPosSet(torpedoTargets_ScoreTimesSprite[no], x + 14, y);
    espPriSet(torpedoTargets_ScoreTimesSprite[no], 6);
    x += 24;
    group = torpedoTargets_ScoreDigitGroup[no] = SprCreate(2, 5);
    SprAnimSet(group, 0, torpedoTargets_ScoreDigitAnim[no], 0);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 0, x, y);
    SprPrioSet(group, 0, 6);
    SprPrioSet(group, 1, 6);
    SprAnimSet(group, 1, torpedoTargets_ScoreDigitAnim[no], 0);
    SprPosSet(group, 1, 10, 0);
    SprAttrReset(group, 1, 0xFFFF);
    SprAttrSet(group, 1, HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 1, 0);
    SprAttrReset(group, 1, HUSPR_ATTR_DISPOFF);
    return group;
}

/* show the score of a pair */
void torpedoTargets_ScoreShow(s16 no, s16 score) {
    f32 scale = 1.0f;
    s16 group = torpedoTargets_ScoreDigitGroup[no];
    s16 tens;

    espDispOn(torpedoTargets_ScoreIconSprite[no]);
    if (torpedoTargets_ScoreScaleAngle[no] != 0.0f) {
        scale = sindf(torpedoTargets_ScoreScaleAngle[no]) * 0.8f + 1.0f;
        torpedoTargets_ScoreScaleAngle[no] += 12.0f;
        if (torpedoTargets_ScoreScaleAngle[no] > 180.0f) {
            torpedoTargets_ScoreScaleAngle[no] = 0.0f;
        }
    }
    espScaleSet(torpedoTargets_ScoreIconSprite[no], scale, scale);
    if (score >= 10) {
        SprAttrReset(group, 0, HUSPR_ATTR_DISPOFF);
        tens = score / 10;
        HuSprAnmSet(group, 0, tens, 0);
        HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
        score -= tens * 10;
        SprAttrReset(group, 1, HUSPR_ATTR_DISPOFF);
        HuSprAnmSet(group, 1, score, 0);
        HuSprAnmModeSet(group, 1, HUSPR_ANM_FRAMES);
    } else {
        SprAttrReset(group, 0, HUSPR_ATTR_DISPOFF);
        HuSprAnmSet(group, 0, score, 0);
        HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
        SprAttrSet(group, 1, HUSPR_ATTR_DISPOFF);
    }
}
