/*
 * Sky Pilots, two against two: the game itself.
 * One player of a team steers the plane, the other moves its wings to make it faster. Two planes race through rings,
 * which start a quick roll; balloons, towers and the bullets of cannons get in the way. The time is compared with a record.
 * Objects: planes, rings, balloons, towers, cannons, bullets, the progress bar and the displays. The start, the end
 * and the computer players are in 1B39D0.c.
 */
#include "common.h"
#include "types.h"
#include "engine/mallocblock.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/sprite.h"
#include "math.h"
#include "overlays/ovl_1C.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

extern s8 skyPilots_RaceResult;
extern s8 skyPilots_Leader;
extern f32 skyPilots_CameraRoll[2];
extern s16 skyPilots_GoalPlane; // plane that reached the goal first
extern f32 skyPilots_BalloonAngle[5];
extern u8 skyPilots_CannonHits[2][4]; // how often each cannon hit each plane
extern u8 skyPilots_IsBalloonGone[5];
extern CoursePos skyPilots_TowerPlaces[2];
extern CoursePos skyPilots_RingPlaces[6];
extern CoursePos skyPilots_BalloonPlaces[5];
extern s8 skyPilots_BulletTimer[4];
extern Vec skyPilots_BulletSpeed[4];
extern Vec skyPilots_BulletPos[4];
extern s16 skyPilots_RaceTime;
extern u32 skyPilots_IntroTimer;
extern s32 skyPilots_RaceTimer;
extern s32 skyPilots_ResultTimer;
extern s32 skyPilots_ExitTimer;
extern s32 skyPilots_IsRecord;
extern s32 skyPilots_IsIntroStarted;
extern f32 skyPilots_SpinSteps[11];
extern f32 skyPilots_PlaneStepY;
extern u16 skyPilots_BarMarkSprite[2];
extern u16 skyPilots_SpeedUnitSprite[2];
extern u16 skyPilots_SpeedMaxSprite[2];
extern s16 skyPilots_SpeedMaxAnim;
extern s16 skyPilots_SpeedUnitAnim;
extern s32 skyPilots_WinnerPilot;
extern s32 skyPilots_WinnerWingman;
extern s16 skyPilots_SpeedAnim[2];
extern u16 skyPilots_SpeedSprite[2];
extern u8 skyPilots_SkyModel[2];
extern f32 skyPilots_RingMtx[4][4];
extern f32 skyPilots_RingMtxInv[4][4];
extern f32 skyPilots_BackBalloonPhaseIn[];
extern f32 skyPilots_BackBalloonPhaseOut[];
extern u8 skyPilots_BackBalloonKindIn[];
extern u8 skyPilots_BackBalloonKindOut[];
extern f32 skyPilots_BackBalloonTime;
extern s32 skyPilots_PilotFiles[6];
extern s32 skyPilots_WingmanFiles[6];
extern s32 skyPilots_CannonModel[4];
extern s32 skyPilots_BulletModel[4];
extern s32 skyPilots_BulletBlastModel[4];
extern s32 skyPilots_BalloonModel[5];
extern s32 skyPilots_BalloonBlastModel[5];
extern u8 skyPilots_MiddleInModel[2][6];
extern u8 skyPilots_MiddleOutModel[2][6];
extern u8 skyPilots_SmallInModel[2][3];
extern u8 skyPilots_SmallOutModel[2][3];
extern u8 skyPilots_BigInModel[2][2];
extern u8 skyPilots_BigOutModel[2][2];
extern u16 skyPilots_TimeSprite[]; // the record comes next, so skyPilots_TimeSet(1, ...) shows it
extern s16 skyPilots_TimeAnim;
extern s16 skyPilots_RecordAnim;
extern f32 skyPilots_PlaneStepX;
extern f32 skyPilots_PlaneStepZ;
extern u16 skyPilots_RecordSprite[];

f32 skyPilots_TurnAverageGet(Plane *plane, f32 turn);
f32 skyPilots_ClimbAverageGet(Plane *plane, f32 climb);
s16 skyPilots_SpeedCreate(s32 no, s16 x, s16 y);
void skyPilots_SpeedSet(s16 no, s16 speed);
/* move a plane in a direction */
void skyPilots_PlaneMove(f32 x, f32 y, f32 z, f32 speed);
void skyPilots_RecordDigitsLoad(void);
void skyPilots_TimeDigitsLoad(void);
void skyPilots_SpeedLoad(void);
s16 skyPilots_RecordCreate(s32 x, s32 y);
s16 skyPilots_TimeCreate(s32 x, s32 y);
void skyPilots_Plane1Init(omObjData *obj);
void skyPilots_Plane2Init(omObjData *obj);
void skyPilots_CameraMain(omObjData *obj);
void skyPilots_RingPosGet(Vec *pos, s32 no);
void skyPilots_BalloonShow(omObjData *obj);
void skyPilots_StageInit(omObjData *obj);
void skyPilots_TowerMain(omObjData *obj);
void skyPilots_CannonShoot(s32 no);
void skyPilots_BulletExplode(s32 no);
void skyPilots_BalloonExplode(s32 no);
void skyPilots_BulletMove(s32 no);
void skyPilots_CannonMain(omObjData *obj);
void skyPilots_RingMain(omObjData *obj);
void skyPilots_BalloonMain(omObjData *obj);
void skyPilots_TowerInit(omObjData *obj);
void skyPilots_CannonInit(omObjData *obj);
void skyPilots_RingInit(omObjData *obj);
void skyPilots_BalloonInit(omObjData *obj);
void skyPilots_GoalInit(omObjData *obj);
void skyPilots_PlayersInit(omObjData *obj);
void skyPilots_Player2Init(omObjData *obj);
void skyPilots_Player3Init(omObjData *obj);
void skyPilots_Player4Init(omObjData *obj);
void skyPilots_PlanePush(omObjData *obj, f32 x, f32 y, f32 z);
/* leave after the picture is dark */
void skyPilots_GameExit(omObjData *);
void skyPilots_TimeSet(); // called without a prototype: the arguments are not cut to s16

// Starts the minigame.
void skyPilots_OvlEntry(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omCameraInit(2);
    omCameraViewAddMulti(2);
    Hu3DBackClearSet(0);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 115.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 240.0f, 511.0f);
    Hu3DCamSetPerspective(0, 80.0f, 80.0f, 5000.0f);
    ScissorSet(1, 0.0f, 124.0f, 320.0f, 232.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(1, 80.0f, 80.0f, 5000.0f);
    skyPilots_RecordDigitsLoad();
    skyPilots_TimeDigitsLoad();
    skyPilots_SpeedLoad();
    skyPilots_RecordCreate(246, 24);
    skyPilots_TimeCreate(246, 36);
    skyPilots_SpeedCreate(0, 32, 24);
    skyPilots_SpeedCreate(1, 32, 140);
    skyPilots_TimeSet(1, GWMgRecordGet(3));
    skyPilots_TimeSet(0, skyPilots_RaceTime);
    skyPilots_SpeedSet(0, 0);
    skyPilots_SpeedSet(1, 0);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 0, 0, -1, skyPilots_StageInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 4, 0, -1, skyPilots_TowerInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 8, 0, -1, skyPilots_CannonInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 6, 0, -1, skyPilots_RingInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 0, 0, -1, skyPilots_BalloonInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, skyPilots_GoalInit);
    omAddObj(2, 4, 60, -1, skyPilots_Plane1Init);
    omAddObj(2, 4, 60, -1, skyPilots_Plane2Init);
    omAddObj(2, 10, 60, -1, skyPilots_PlayersInit);
    omAddObj(2, 10, 60, -1, skyPilots_Player2Init);
    omAddObj(2, 10, 60, -1, skyPilots_Player3Init);
    omAddObj(2, 10, 60, -1, skyPilots_Player4Init);
    obj = omAddObj(0x7FDA, 0, 0, -1, skyPilots_CameraMain);
    obj->work[0] = 2;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    Hu3DFogSet(990, 998, 120, 200, 230);
    Hu3DClipRatioSet(4);
    GMesPreload("\x82\x71\x82\x64\x82\x60\x82\x63\x82\x78\x82\x66\x82\x6e\x82\x76\x82\x6b\x81\x49", 1); // "READYGOWL!" in full width letters (Shift-JIS)
    HmfLightColorSet(0, 0x80, 0x80, 0xB0);
    HmfLightColorSet(1, 0xC8, 0xC8, 0xF0);
    HmfLightDirSet(1, 0.0f, 62.0f, 102.0f);
    HuAudSeqVolSet(0x7F);
    HuAudFXVolSetAll(0x7F);
    CZoomM[0] = 700.0f;
    CZoomM[1] = 700.0f;
}

/* leave after the picture is dark */
void skyPilots_GameExit(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

/* move the pictures on the progress bar */
void skyPilots_ProgressBarMain(void) {
    s32 offsetY[2] = { -9, -5 };
    Plane *plane;
    f32 best = -1.0f;
    s32 x;
    s32 i;

    for (i = 0; i < 2; i++) {
        plane = skyPilots_PlaneObjs[i]->data;
        x = plane->progress * 262.0f + 18.0f;
        if (x < 18) {
            x = 18;
        }
        if (x > 280) {
            x = 280;
        }
        espPosSet(skyPilots_BarMarkSprite[i], x, offsetY[i] + 120);
        espPosSet(plane->sprite, x, offsetY[i] + 112);
        espPosSet(plane->partnerSprite, x - 8, offsetY[i] + 112);
        if (best < plane->progress) {
            skyPilots_Leader = i;
            best = plane->progress;
        }
    }
}

/* the state of the whole game */
void skyPilots_GameMain(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0) {
        MgPlayStatUpdate();
        if (mgPlayStat == SKY_GAME_RACE) {
            skyPilots_RaceTime += 2;
            if (skyPilots_RaceTime > 18000) {
                skyPilots_RaceTime = 18000;
                skyPilots_RaceResult = RACE_TIME_UP;
            }
        }
        switch (mgPlayStat) {
            case SKY_GAME_INTRO:
                if (skyPilots_IntroTimer == 5) {
                    InitFadeIn(0, 16);
                    HuAudFXPlay(0x4B0);
                }
                if (skyPilots_IntroTimer > 5) {
                    if (WipeStatGet() != 0) {
                        return;
                    }
                    if (skyPilots_IsIntroStarted == 0) {
                        skyPilots_IsIntroStarted++;
                    }
                    if (skyPilots_IntroTimer == 120) {
                        PlayMusic(0x24);
                    }
                    if (skyPilots_IntroTimer == 140) {
                        GMesCreate(GMES_MES_READY_GO);
                    }
                    if (skyPilots_IntroTimer > 180) {
                        skyPilots_PlanesStart();
                        MgPlayStatGameSet();
                    }
                }
                skyPilots_IntroTimer++;
                break;
            case SKY_GAME_RACE:
                if (skyPilots_RaceTime == 18000) {
                    skyPilots_RaceResult = RACE_TIME_UP;
                    MgPlayStatFinishSet();
                } else {
                    skyPilots_RaceTimer -= 2;
                }
                break;
            case SKY_GAME_RESULT:
                if (skyPilots_ResultTimer == 0) {
                    HuAudSeqFadeOut(90);
                    if (_CheckFlag(FLAG_COASTER) != 0) {
                        GMesCreate(GMES_MES_FINISH_A);
                    } else if (skyPilots_RaceResult == RACE_TIME_UP) {
                        GMesCreate(GMES_MES_TIME_UP);
                    } else {
                        GMesCreate(GMES_MES_GOAL);
                        CharFXPlayPlayer(0x103, skyPilots_WinnerPilot);
                        CharFXPlayPlayer(0x103, skyPilots_WinnerWingman);
                    }
                } else {
                    if (_CheckFlag(FLAG_COASTER) != 0) {
                        espDispOff(skyPilots_SpeedUnitSprite[0]);
                        espDispOff(skyPilots_SpeedUnitSprite[1]);
                        espDispOff(skyPilots_SpeedMaxSprite[0]);
                        espDispOff(skyPilots_SpeedMaxSprite[1]);
                        SprAttrSet(skyPilots_SpeedSprite[0], 0, HUSPR_ATTR_DISPOFF);
                        SprAttrSet(skyPilots_SpeedSprite[0], 1, HUSPR_ATTR_DISPOFF);
                        SprAttrSet(skyPilots_SpeedSprite[0], 2, HUSPR_ATTR_DISPOFF);
                        SprAttrSet(skyPilots_SpeedSprite[1], 0, HUSPR_ATTR_DISPOFF);
                        SprAttrSet(skyPilots_SpeedSprite[1], 1, HUSPR_ATTR_DISPOFF);
                        SprAttrSet(skyPilots_SpeedSprite[1], 2, HUSPR_ATTR_DISPOFF);
                        if (skyPilots_ResultTimer == 30) {
                            if (GWMgRecordGet(3) > skyPilots_RaceTime) {
                                GMesCreate(GMES_MES_RECORD);
                                GWMgRecordSet(3, skyPilots_RaceTime);
                                skyPilots_IsRecord = 1;
                            }
                            if (skyPilots_WinnerPilot == 0) {
                                gPlayers[skyPilots_WinnerPilot].coins_mg_bonus += 10;
                            }
                        }
                        if (skyPilots_IsRecord == 0) {
                            if (skyPilots_ResultTimer == 60) {
                                MgPlayStatExitSet();
                            }
                        } else if (skyPilots_ResultTimer == 90) {
                            MgPlayStatExitSet();
                        }
                    } else if (skyPilots_RaceResult == RACE_TIME_UP) {
                        if (skyPilots_ResultTimer == 60) {
                            GMesCreate(GMES_MES_DRAW);
                            PlayMusic(0x57);
                        }
                        if (skyPilots_ResultTimer == 180) {
                            MgPlayStatExitSet();
                        }
                    } else {
                        espDispOff(skyPilots_SpeedUnitSprite[0]);
                        espDispOff(skyPilots_SpeedUnitSprite[1]);
                        espDispOff(skyPilots_SpeedMaxSprite[0]);
                        espDispOff(skyPilots_SpeedMaxSprite[1]);
                        SprAttrSet(skyPilots_SpeedSprite[0], 0, HUSPR_ATTR_DISPOFF);
                        SprAttrSet(skyPilots_SpeedSprite[0], 1, HUSPR_ATTR_DISPOFF);
                        SprAttrSet(skyPilots_SpeedSprite[0], 2, HUSPR_ATTR_DISPOFF);
                        SprAttrSet(skyPilots_SpeedSprite[1], 0, HUSPR_ATTR_DISPOFF);
                        SprAttrSet(skyPilots_SpeedSprite[1], 1, HUSPR_ATTR_DISPOFF);
                        SprAttrSet(skyPilots_SpeedSprite[1], 2, HUSPR_ATTR_DISPOFF);
                        if (skyPilots_ResultTimer == 30) {
                            if (GWMgRecordGet(3) > skyPilots_RaceTime) {
                                GMesCreate(GMES_MES_RECORD);
                                _CheckFlag(FLAG_COASTER);
                                GWMgRecordSet(3, skyPilots_RaceTime);
                                skyPilots_IsRecord = 1;
                            }
                        }
                        if (skyPilots_IsRecord == 0) {
                            if (skyPilots_ResultTimer == 60) {
                                GMesCreate(GMES_MES_WINNERS_2, gPlayers[skyPilots_WinnerPilot].character, gPlayers[skyPilots_WinnerWingman].character);
                                gPlayers[skyPilots_WinnerPilot].coins_mg_bonus += 10;
                                gPlayers[skyPilots_WinnerWingman].coins_mg_bonus += 10;
                                PlayMusic(0x52);
                            }
                            if (skyPilots_ResultTimer == 225) {
                                MgPlayStatExitSet();
                            }
                        } else {
                            if (skyPilots_ResultTimer == 90) {
                                GMesCreate(GMES_MES_WINNERS_2, gPlayers[skyPilots_WinnerPilot].character, gPlayers[skyPilots_WinnerWingman].character);
                                gPlayers[skyPilots_WinnerPilot].coins_mg_bonus += 10;
                                gPlayers[skyPilots_WinnerWingman].coins_mg_bonus += 10;
                                PlayMusic(0x55);
                            }
                            if (skyPilots_ResultTimer == 250) {
                                MgPlayStatExitSet();
                            }
                        }
                    }
                }
                skyPilots_ResultTimer++;
                break;
            case SKY_GAME_EXIT:
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(40);
                HuAudFXFadeOutAll(40);
                obj->func = skyPilots_GameExit;
                skyPilots_ExitTimer += 2;
                break;
        }
    }
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
        obj->func = skyPilots_GameExit;
    }
    skyPilots_TimeSet(0, skyPilots_RaceTime);
    skyPilots_BalloonShow(obj);
    skyPilots_ProgressBarMain();
}

/* turn a plane that rolls around its long axis */
void skyPilots_PlaneSpinTurn(omObjData *obj) {
    Plane *plane = obj->data;
    u32 step;

    switch (plane->spinMode) {
        case SPIN_NORMAL:
            step = plane->spinTimer;
            if (step > 10) {
                if (step >= 50) {
                    step = 60 - step;
                } else {
                    step = 10;
                }
            }
            plane->smokeFrame++;
            if (plane->smokeFrame > 30) {
                plane->smokeFrame = 30;
            }
            plane->spinTotal += skyPilots_SpinSteps[step];
            Hu3DMotionTimeSet(obj->model[3], plane->smokeFrame);
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
            plane->spinRotZ = HuAngleWrap(plane->spinRotZ + skyPilots_SpinSteps[step]);
            plane->spinTimer++;
            if (plane->spinTotal > 1080.0f) {
                plane->spinMode = SPIN_NONE;
                plane->spinTimer = 0;
                plane->spinTotal = 0.0f;
                plane->spinRotZ = 0.0f;
                plane->smokeFrame -= 10;
            }
            break;
        case SPIN_LONG:
            if (plane->spinTimer != 0) {
                plane->longSpinTimer = 60 - plane->spinTimer;
                plane->spinTimer = 0;
                plane->spinTotal = 0.0f;
                plane->spinRotZ = 0.0f;
            }
            plane->smokeFrame++;
            if (plane->smokeFrame > 30) {
                plane->smokeFrame = 30;
            }
            step = plane->longSpinTimer;
            if (step > 10) {
                if (step >= 80) {
                    step = 90 - step;
                } else {
                    step = 10;
                }
            }
            plane->spinTotal += skyPilots_SpinSteps[step];
            Hu3DMotionTimeSet(obj->model[3], plane->smokeFrame);
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
            plane->spinRotZ = HuAngleWrap(plane->spinRotZ + skyPilots_SpinSteps[step]);
            plane->longSpinTimer++;
            if (plane->spinTotal > 1440.0f) {
                plane->spinTotal = 0.0f;
                plane->spinMode = SPIN_NONE;
                plane->longSpinTimer = 0;
                plane->spinRotZ = 0.0f;
                plane->smokeFrame -= 10;
            }
            break;
        default:
            Hu3DMotionTimeSet(obj->model[3], plane->smokeFrame);
            plane->smokeFrame -= 5;
            if (plane->smokeFrame < 0) {
                plane->smokeFrame = 0;
                Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            break;
    }
}

/* the player that steers */
void skyPilots_PilotMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    omObjData *planeObj = skyPilots_PlaneObjs[(gPlayers[work->playerNo].group >> 1) & 1];
    Plane *plane = planeObj->data;

    plane->stickX = HuPadStkX[work->padNo];
    plane->stickY = HuPadStkY[work->padNo];
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, 0.0f, -plane->turnTilt - plane->spinRotZ);
    obj->trans.x = planeObj->trans.x;
    obj->trans.y = planeObj->trans.y;
    obj->trans.z = planeObj->trans.z;
    obj->rot.x = planeObj->rot.x;
    obj->rot.y = planeObj->rot.y;
    obj->rot.z = planeObj->rot.z;
    Hu3DMotionTimeSet(obj->model[0], plane->turnFrame);
}

/* the player that moves the wings */
void skyPilots_WingmanMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    omObjData *planeObj = skyPilots_PlaneObjs[(gPlayers[work->playerNo].group >> 1) & 1];
    Plane *plane = planeObj->data;

    plane->partnerStickY = HuPadStkY[work->padNo];
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0f) {
        Hu3DMotionTimeGet(obj->model[0]);
    }
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, 0.0f, -plane->turnTilt - plane->spinRotZ);
    obj->trans.x = planeObj->trans.x;
    obj->trans.y = planeObj->trans.y;
    obj->trans.z = planeObj->trans.z;
    obj->rot.x = planeObj->rot.x;
    obj->rot.y = planeObj->rot.y;
    obj->rot.z = planeObj->rot.z;
    Hu3DMotionTimeSet(obj->model[0], plane->wingFrame);
}

/* matrix that turns around an axis */
void skyPilots_AxisMtxGet(f32 mtx[4][4], Vec *pos, Vec *axis, f32 angle) {
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;
    f32 z;
    f32 rest;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 xx;
    f32 yy;
    f32 xs;
    f32 ys;
    f32 zs;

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
    xs = x * sine;
    ys = y * sine;
    zs = z * sine;
    mtx[0][0] = rest * xx + cosine;
    mtx[0][1] = rest * xy + zs;
    mtx[0][2] = rest * zx - ys;
    mtx[1][0] = rest * xy - zs;
    mtx[1][1] = rest * yy + cosine;
    mtx[1][2] = rest * yz + xs;
}

/* place the sky behind a plane */
void skyPilots_SkySet(s32 no, f32 rotX, f32 rotY, f32 rotZ) {
    Plane *plane = skyPilots_PlaneObjs[no]->data;
    f32 x;
    f32 y;
    f32 z;

    x = CenterM[no].x + sindf(rotY) * cosdf(rotX) * (CZoomM[no] - 200.0f);
    y = -sindf(rotX) * (CZoomM[no] - 200.0f) + CenterM[no].y;
    z = cosdf(rotY) * cosdf(rotX) * (CZoomM[no] - 200.0f) + CenterM[no].z;
    Hu3DModelPosSet(skyPilots_SkyModel[no], x, y + plane->rotX * 3.0f, z);
    Hu3DModelRotSet(skyPilots_SkyModel[no], 0.0f, CRotM[no].y, 0.0f);
}

/* set the cameras behind the planes */
void skyPilots_CameraMain(omObjData *obj) {
    Vec eye;
    Vec at;
    Vec up;
    f32 mtx[4][4];
    Vec dir;
    f32 baseY = 1.0f;
    f32 baseX = 0.0f;
    f32 rotX;
    f32 rotY;
    u8 i;

    for (i = 0; i < obj->work[0]; i++) {
        rotX = CRotM[i].x;
        rotY = CRotM[i].y;
        skyPilots_SkySet(i, rotX, rotY, CRotM[i].z);
        eye.x = sindf(rotY) * cosdf(rotX) * CZoomM[i] + CenterM[i].x;
        eye.y = -sindf(rotX) * CZoomM[i] + CenterM[i].y;
        eye.z = cosdf(rotY) * cosdf(rotX) * CZoomM[i] + CenterM[i].z;
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        dir.x = at.x - eye.x;
        dir.y = at.y - eye.y;
        dir.z = at.z - eye.z;
        HuVecNormalizeCheck(&dir);
        skyPilots_AxisMtxGet(mtx, &at, &dir, skyPilots_CameraRoll[i]);
        up.x = baseX * mtx[0][0] + baseY * mtx[1][0];
        up.y = baseX * mtx[0][1] + baseY * mtx[1][1];
        up.z = baseX * mtx[0][2] + baseY * mtx[1][2];
        HuVecNormalizeCheck(&up);
        omOutViewData[i].x = eye.x;
        omOutViewData[i].z = eye.z;
        omOutViewData[i].rot = CRotM[i].y;
        omOutViewData[i].fov = 80.0f;
        omOutViewData[i].len = 19000.0f;
        omOutViewData[i].dist = 2000.0f;
        Hu3DCamSetPositionOrientation(i, &eye, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

/* let the camera follow a plane */
void skyPilots_CameraFollow(omObjData *obj, f32 turn, f32 rotY, f32 climb, f32 rotX) {
    Plane *plane = obj->data;
    s32 no = plane->no;

    if (turn != 0.0f) {
        CRotM[no].y = turn * 0.4f + CRotM[no].y;
    } else {
        turn = plane->rotY + 180.0f;
        turn -= CRotM[no].y;
        turn /= 100.0f;
        CRotM[no].y = turn + CRotM[no].y;
    }
    if (CRotM[no].y > plane->rotY + 180.0f + 25.0f) {
        CRotM[no].y = plane->rotY + 180.0f + 25.0f;
    }
    if (CRotM[no].y < plane->rotY + 180.0f - 25.0f) {
        CRotM[no].y = plane->rotY + 180.0f - 25.0f;
    }
    if (climb != 0.0f) {
        CRotM[no].x -= climb * 0.3f;
    } else {
        climb = CRotM[no].x - -10.0f;
        climb /= 100.0f;
        CRotM[no].x -= climb;
    }
    if (CRotM[no].x > 0.0f) {
        CRotM[no].x = 0.0f;
    }
    if (CRotM[no].x < -20.0f) {
        CRotM[no].x = -20.0f;
    }
    CenterM[no].x = obj->trans.x;
    CenterM[no].y = obj->trans.y - (CRotM[no].x * 5.0f - 20.0f);
    CenterM[no].z = obj->trans.z;
    CZoomM[no] = plane->speed * 5.0f + 500.0f;
}

/* move a plane in a direction */
void skyPilots_PlaneMove(f32 x, f32 y, f32 z, f32 speed) {
    Vec dir;

    dir.x = x;
    dir.y = y;
    dir.z = z;
    HuVecNormalizeCheck(&dir);
    skyPilots_PlaneStepX += speed * dir.x;
    // The original adds the height to x here, not to y.
    skyPilots_PlaneStepX += speed * dir.y;
    skyPilots_PlaneStepZ += speed * dir.z;
}

/* a plane always has its normal size */
void skyPilots_PlaneScaleReset(omObjData *obj) {
    Plane *plane = obj->data;

    plane->scale = 1.0f;
}

/* start to roll when a plane flies through a ring */
void skyPilots_PlaneSpinStart(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    Plane *plane = obj->data;
    Vec pos;
    f32 dx;
    f32 dy;
    s32 i;

    if (mgPlayStat == SKY_GAME_RACE) {
        for (i = 0; i < 6; i++) {
            if (angle < skyPilots_RingPlaces[i].angle + 5.0f && skyPilots_RingPlaces[i].angle - 5.0f < angle) {
                pos.x = x;
                pos.y = y;
                pos.z = z;
                skyPilots_RingPosGet(&pos, i);
                dx = pos.x;
                dy = pos.y;
                if (fabs(pos.z) < 50.0 && kmc_sqrtf(dx * dx + dy * dy) < 400.0f) {
                    if (plane->spinMode == SPIN_NONE) {
                        plane->spinTimer = 0;
                        plane->ring = i;
                        plane->spinMode = SPIN_NORMAL;
                    } else if (plane->ring != i) {
                        plane->longSpinTimer = 0;
                        plane->ring = i;
                        plane->spinMode = SPIN_LONG;
                    }
                    HuAudFXPlayPlayerChecked(0x214, plane->player);
                }
                break;
            }
        }
    }
}

/* change a position to one that is relative to a ring */
void skyPilots_RingPosGet(Vec *pos, s32 no) {
    f32 angle = skyPilots_RingPlaces[no].angle;
    f32 x = sindf(angle) * (skyPilots_RingPlaces[no].offset + COURSE_RADIUS);
    f32 y = 0.0f;
    f32 z = cosdf(angle) * (skyPilots_RingPlaces[no].offset + COURSE_RADIUS);
    f32 rotY = skyPilots_RingPlaces[no].angle - 90.0f;
    f32 px = pos->x;
    f32 py = pos->y;
    f32 pz = pos->z;

    if (x != 0.0f || y != 0.0f || z != 0.0f) {
        HuMtxTransF(skyPilots_RingMtx, x, y, z);
    } else {
        HuMtxIdentF(skyPilots_RingMtx);
    }
    if (rotY != 0.0f) {
        Hu3DMtxRotApply(skyPilots_RingMtx, 0.0f, rotY, 0.0f);
    }
    HuMtxInverseAffineF(skyPilots_RingMtx, skyPilots_RingMtxInv);
    pos->x = px * skyPilots_RingMtxInv[0][0] + py * skyPilots_RingMtxInv[1][0] + pz * skyPilots_RingMtxInv[2][0] + skyPilots_RingMtxInv[3][0];
    pos->y = px * skyPilots_RingMtxInv[0][1] + py * skyPilots_RingMtxInv[1][1] + pz * skyPilots_RingMtxInv[2][1] + skyPilots_RingMtxInv[3][1];
    pos->z = px * skyPilots_RingMtxInv[0][2] + py * skyPilots_RingMtxInv[1][2] + pz * skyPilots_RingMtxInv[2][2] + skyPilots_RingMtxInv[3][2];
}

/* keep a plane on the course */
void skyPilots_PlaneCourseLimit(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    f32 distance = kmc_sqrtf(x * x + z * z);

    if (distance < COURSE_RADIUS - 1200.0f) {
        skyPilots_PlaneMove(x, 0.0f, z, -(distance - (COURSE_RADIUS - 1200.0f)));
    } else if (distance > COURSE_RADIUS + 1200.0f) {
        skyPilots_PlaneMove(x, 0.0f, z, -(distance - (COURSE_RADIUS + 1200.0f)));
    }
}

/* push planes that touch away from each other */
void skyPilots_PlanePush(omObjData *obj, f32 x, f32 y, f32 z) {
    Plane *plane = obj->data;
    s32 no = plane->no == 0;
    omObjData *other = skyPilots_PlaneObjs[no];
    f32 distance;

    x = other->trans.x - x;
    y = other->trans.y - y;
    z = other->trans.z - z;
    distance = kmc_sqrtf(x * x + y * y + z * z);
    if (distance < 200.0f) {
        skyPilots_PlaneMove(x, y, z, distance - 200.0f);
        if (plane->bumpTimer == 0) {
            omVibrate(plane->player, 10, 0, 10);
            omVibrate(plane->partner, 10, 0, 10);
            plane->bumpTimer = 20;
        }
    }
}

/* push a plane away from the towers */
void skyPilots_PlaneTowerHit(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    Plane *plane = obj->data;
    f32 place;
    f32 px;
    f32 py;
    f32 pz;
    f32 size;
    f32 distance;
    s32 i;

    for (i = 0; i < 2; i++) {
        place = skyPilots_TowerPlaces[i].angle;
        if (angle < place + 5.0f && place - 5.0f < angle) {
            px = sindf(place) * (skyPilots_TowerPlaces[i].offset + COURSE_RADIUS);
            py = 0.0f;
            pz = cosdf(place) * (skyPilots_TowerPlaces[i].offset + COURSE_RADIUS);
            x = px - x;
            z = pz - z;
            size = skyPilots_TowerPlaces[i].param;
            distance = kmc_sqrtf(x * x + z * z);
            size *= 500.0f;
            size += 100.0f;
            if (distance < size) {
                skyPilots_PlaneMove(x, py, z, distance - size);
                if (plane->bumpTimer == 0) {
                    omVibrate(plane->player, 10, 0, 10);
                    omVibrate(plane->partner, 10, 0, 10);
                    plane->bumpTimer = 20;
                }
            }
            break;
        }
    }
}

/* hit a plane with a bullet */
void skyPilots_PlaneBulletHit(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    Plane *plane = obj->data;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (skyPilots_BulletTimer[i] > 0) {
            dx = skyPilots_BulletPos[i].x;
            dy = skyPilots_BulletPos[i].y;
            dz = skyPilots_BulletPos[i].z;
            dx -= x;
            dy -= y;
            dz -= z;
            if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < 150.0f) {
                skyPilots_BulletExplode(i);
                omVibrate(plane->player, 2, 2, 20);
                omVibrate(plane->partner, 2, 2, 20);
                skyPilots_CannonHits[plane->no][i]++;
                plane->isHit = 1;
                plane->hitSpeed = 70.0f;
                plane->hitRotX += 720.0f;
                if (mgPlayStat == SKY_GAME_RACE) {
                    CharFXPlayPlayer(0x111, plane->player);
                    CharFXPlayPlayer(0x111, plane->partner);
                }
                break;
            }
        }
    }
}

/* hit a plane with a balloon */
void skyPilots_PlaneBalloonHit(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    Plane *plane = obj->data;
    f32 place;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (skyPilots_IsBalloonGone[i] == 0) {
            place = skyPilots_BalloonPlaces[i].angle;
            if (angle < place + 2.0f && place - 2.0f < angle) {
                dx = sindf(place) * (skyPilots_BalloonPlaces[i].offset + COURSE_RADIUS);
                dy = skyPilots_BalloonPlaces[i].param;
                dz = cosdf(place) * (skyPilots_BalloonPlaces[i].offset + COURSE_RADIUS);
                dx -= x;
                dy -= y;
                dz -= z;
                if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < 300.0f) {
                    skyPilots_BalloonExplode(i);
                    omVibrate(plane->player, 2, 2, 20);
                    omVibrate(plane->partner, 2, 2, 20);
                    plane->isHit = 1;
                    plane->hitSpeed = 70.0f;
                    plane->hitRotX += 720.0f;
                    skyPilots_IsBalloonGone[i] = 1;
                    if (mgPlayStat == SKY_GAME_RACE) {
                        CharFXPlayPlayer(0x111, plane->player);
                        CharFXPlayPlayer(0x111, plane->partner);
                    }
                    break;
                }
            }
        }
    }
}

/* look for things that a plane touches */
void skyPilots_PlaneHitCheck(omObjData *obj, f32 x, f32 y, f32 z) {
    Plane *plane = obj->data;
    f32 angle = atan2df(x, z);
    s32 i;

    if (angle < 0.0f) {
        angle += 360.0f;
    }
    skyPilots_PlaneStepX = skyPilots_PlaneStepY = skyPilots_PlaneStepZ = 0.0f;
    for (i = 0; i < 6; i++) {
        switch (i) {
            case 0:
                skyPilots_PlanePush(obj, x, y, z);
                break;
            case 1:
                skyPilots_PlaneCourseLimit(obj, angle, x, y, z);
                break;
            case 2:
                skyPilots_PlaneTowerHit(obj, angle, x, y, z);
                break;
            case 3:
                skyPilots_PlaneBulletHit(obj, angle, x, y, z);
                break;
            case 4:
                skyPilots_PlaneSpinStart(obj, angle, x, y, z);
                break;
            case 5:
                skyPilots_PlaneBalloonHit(obj, angle, x, y, z);
                break;
        }
    }
    if (plane->bumpTimer != 0) {
        plane->bumpTimer--;
    }
}

/* average of the last turns */
f32 skyPilots_TurnAverageGet(Plane *plane, f32 turn) {
    f32 sum = 0.0f;
    u8 i;

    plane->turnLog[plane->turnLogNo++] = turn;
    if (plane->turnLogNo >= 20) {
        plane->turnLogNo = 0;
    }
    for (i = 0; i < 20; i++) {
        sum += plane->turnLog[i];
    }
    return sum / 20.0f;
}

/* average of the last climbs */
f32 skyPilots_ClimbAverageGet(Plane *plane, f32 climb) {
    f32 sum = 0.0f;
    u8 i;

    plane->climbLog[plane->climbLogNo++] = climb;
    if (plane->climbLogNo >= 20) {
        plane->climbLogNo = 0;
    }
    for (i = 0; i < 20; i++) {
        sum += plane->climbLog[i];
    }
    return sum / 20.0f;
}

/* tilt a plane that turns */
void skyPilots_PlaneRollSet(omObjData *obj, f32 turn) {
    Plane *plane = obj->data;
    f32 tilt = turn * 10.0f;

    if (tilt > 10.0f) {
        tilt = 10.0f;
    }
    if (tilt < -10.0f) {
        tilt = -10.0f;
    }
    if (tilt != 0.0f) {
        plane->turnTilt += tilt * 0.05f;
        if (plane->turnTilt > 0.0f) {
            if (plane->turnTilt > tilt) {
                plane->turnTilt *= 0.9f;
            }
        } else if (plane->turnTilt < tilt) {
            plane->turnTilt *= 0.9f;
        }
    } else {
        plane->turnTilt *= 0.9f;
    }
    plane->turnFrame = 10.0f - plane->turnTilt;
    Hu3DMotionTimeSet(obj->model[1], plane->turnFrame);
}

/* tilt a plane that climbs */
void skyPilots_PlanePitchSet(omObjData *obj, f32 climb) {
    Plane *plane = obj->data;
    f32 tilt = climb * 20.0f;

    if (tilt > 10.0f) {
        tilt = 10.0f;
    }
    if (tilt < -10.0f) {
        tilt = -10.0f;
    }
    if (tilt != 0.0f) {
        plane->climbTilt += tilt * 0.05f;
        if (plane->climbTilt > 0.0f) {
            if (plane->climbTilt > tilt) {
                plane->climbTilt *= 0.9f;
            }
        } else if (plane->climbTilt < tilt) {
            plane->climbTilt *= 0.9f;
        }
    } else {
        plane->climbTilt *= 0.9f;
    }
    Hu3DMotionTimeSet(obj->model[2], 10.0f - plane->climbTilt);
}

/* keep the height of a plane in its limits */
void skyPilots_PlaneHeightLimit(omObjData *obj, f32 climb) {
    Plane *plane = obj->data;

    if (obj->trans.y > 600.0f) {
        obj->trans.y = 600.0f;
        plane->rotX *= 0.9f;
    }
    if (obj->trans.y < -500.0f) {
        obj->trans.y = -500.0f;
        plane->rotX *= 0.9f;
    }
    if (climb == 0.0f) {
        plane->rotX *= 0.95f;
    }
}

/* move the wings and change the speed */
void skyPilots_PlaneWingMain(omObjData *obj) {
    Plane *plane = obj->data;
    f32 speed = plane->speed;
    f32 stick = plane->partnerStickY / 60.0f;
    f32 frame;
    f32 diff;

    if (stick > 1.0f) {
        stick = 1.0f;
    }
    if (stick < -1.0f) {
        stick = -1.0f;
    }
    plane->wingLog[3] = plane->wingLog[2];
    plane->wingLog[2] = plane->wingLog[1];
    plane->wingLog[1] = plane->wingLog[0];
    plane->wingLog[0] = stick;
    frame = Hu3DMotionTimeGet(obj->model[0]);
    diff = (stick + 1.0f) * 10.0f - frame;
    if (diff > 1.0f) {
        frame += 1.5f;
        plane->boost = 0.0f;
    } else if (diff < -1.0f) {
        if (frame > 16.0f && mgPlayStat < 2U) {
            HuAudFXPlayPlayerChecked(0x213, plane->partner);
        }
        frame -= 2.0f;
        speed += plane->boost;
        plane->boost += 0.3f;
    } else {
        plane->boost = 0.0f;
    }
    if (frame < 0.0f) {
        frame = 0.0f;
    }
    if (frame > 20.0f) {
        frame = 20.0f;
    }
    plane->wingFrame = frame;
    Hu3DMotionTimeSet(obj->model[0], frame);
    if (speed > 10.0f) {
        speed -= 0.25f;
    }
    if (speed > 30.0f) {
        speed *= 0.97f;
    }
    if (speed < 10.0f) {
        speed = 10.0f;
    }
    plane->speed = speed;
}

/* speed up a plane that rolls */
void skyPilots_PlaneSpinSpeedSet(omObjData *obj) {
    Plane *plane = obj->data;

    if (plane->speed < 50.0f) {
        plane->boost = 1.0f;
        plane->speed += 1.0f;
        if (plane->speed > 50.0f) {
            plane->speed = 50.0f;
        }
    }
}

/* move a plane */
void skyPilots_PlaneMain(omObjData *obj) {
    Plane *plane = obj->data;
    f32 turnSpeed;
    f32 turn;
    f32 climb;
    f32 speed;

    if (mgPlayStat == SKY_GAME_RACE) {
        skyPilots_PilotCom(obj);
        skyPilots_WingmanCom(obj);
    } else if (mgPlayStat == SKY_GAME_RESULT || mgPlayStat == SKY_GAME_EXIT) {
        if (skyPilots_GoalPlane != plane->no) {
            plane->partnerStickY = 0;
            plane->stickX = 0;
            plane->stickY = 0;
        }
    }
    if (plane->isHit == 1) {
        plane->partnerStickY = 0;
        plane->stickY = 0;
        plane->stickX = 0;
    }
    if (plane->spinMode == SPIN_NONE) {
        turn = -plane->stickX / 60.0f;
        climb = plane->stickY / 120.0f;
        skyPilots_PlaneWingMain(obj);
    } else {
        Hu3DMotionTimeSet(obj->model[0], 10.0f);
        skyPilots_PlaneSpinSpeedSet(obj);
        turn = climb = 0.0f;
    }
    speed = plane->speed;
    if (plane->isHit == 1) {
        plane->partnerStickY = 0;
        plane->stickY = 0;
        plane->stickX = 0;
        speed -= plane->hitSpeed;
        plane->hitSpeed -= 1.2f;
        plane->hitRotX -= 14.4f;
        if (plane->hitRotX < 0.0f) {
            plane->hitSpeed = 0.0f;
            plane->isHit = 0;
            plane->hitRotX = 0.0f;
        }
    }
    skyPilots_PlaneRollSet(obj, turn);
    turnSpeed = skyPilots_TurnAverageGet(plane, turn);
    if (plane->spinMode == SPIN_NONE) {
        plane->rotY += turnSpeed;
    }
    if (plane->rotY > skyPilots_PlaneAngle[plane->no] + 90.0f + 30.0f) {
        plane->rotY = skyPilots_PlaneAngle[plane->no] + 90.0f + 30.0f;
    }
    if (plane->rotY < skyPilots_PlaneAngle[plane->no] + 90.0f - 30.0f) {
        plane->rotY = skyPilots_PlaneAngle[plane->no] + 90.0f - 30.0f;
    }
    skyPilots_CameraRoll[plane->no] = turnSpeed * 3.0f;
    skyPilots_PlanePitchSet(obj, climb);
    {
        f32 average = skyPilots_ClimbAverageGet(plane, climb);

        if (plane->spinMode == SPIN_NONE) {
            plane->rotX += average;
        }
        if (plane->rotX > 20.0f) {
            plane->rotX = 20.0f;
        }
        if (plane->rotX < -10.0f) {
            plane->rotX = -10.0f;
        }
        skyPilots_PlaneHeightLimit(obj, climb);
        skyPilots_PlaneSpinTurn(obj);
        obj->trans.x += sindf(plane->rotY) * speed;
        obj->trans.z += cosdf(plane->rotY) * speed;
        obj->trans.y -= plane->rotX * 0.5f;
        skyPilots_PlaneHitCheck(obj, obj->trans.x, obj->trans.y, obj->trans.z);
        obj->trans.x += skyPilots_PlaneStepX;
        obj->trans.y += skyPilots_PlaneStepY;
        obj->trans.z += skyPilots_PlaneStepZ;
        skyPilots_PlaneScaleReset(obj);
        obj->rot.y = plane->rotY;
        obj->rot.x = plane->rotX + plane->hitRotX;
        HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, 0.0f, -plane->turnTilt - plane->spinRotZ);
        HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, -plane->turnTilt - plane->spinRotZ);
        HuMtxRotXYZF(HmfModelData[obj->model[2]].mtx, 0.0f, 0.0f, -plane->turnTilt - plane->spinRotZ);
        HuMtxRotXYZF(HmfModelData[obj->model[3]].mtx, 0.0f, 0.0f, -plane->turnTilt - plane->spinRotZ);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[3], obj->rot.x, obj->rot.y, obj->rot.z);
        obj->scale.y = plane->scale;
        obj->scale.z = plane->scale;
        Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
        skyPilots_PlaneAngle[plane->no] = atan2df(obj->trans.x, obj->trans.z);
        if (skyPilots_PlaneAngle[plane->no] < 0.0f) {
            skyPilots_PlaneAngle[plane->no] += 360.0f;
        }
        skyPilots_CameraFollow(obj, turnSpeed, plane->rotY, average, plane->rotX);
    }
    if (skyPilots_RaceResult != RACE_GOAL) {
        skyPilots_SpeedSet(plane->no, plane->speed * 2.0f);
    }
    plane->progress = (skyPilots_PlaneAngle[plane->no] - 30.0f) / 216.0f;
    if (mgPlayStat == SKY_GAME_RACE && skyPilots_PlaneAngle[plane->no] >= 246.0f && skyPilots_GoalPlane < 0) {
        skyPilots_WinnerPilot = plane->player;
        skyPilots_WinnerWingman = plane->partner;
        skyPilots_GoalPlane = plane->no;
        skyPilots_RaceResult = RACE_GOAL;
        obj->func = skyPilots_PlaneWinMain;
        MgPlayStatFinishSet();
    }
}

/* show a time: minutes, seconds and hundredths */
void skyPilots_TimeSet(index, time)
s16 index;
s16 time;
{
    s16 grp = skyPilots_TimeSprite[index];
    s16 digit;
    s16 rem;

    SprAttrReset(grp, 0, HUSPR_ATTR_DISPOFF);
    digit = time / 3600;
    HuSprAnmSet(grp, 0, digit, 0);
    HuSprAnmModeSet(grp, 0, HUSPR_ANM_FRAMES);
    time = time - digit * 3600;
    SprAttrReset(grp, 1, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(grp, 1, 10, 0);
    HuSprAnmModeSet(grp, 1, HUSPR_ANM_FRAMES);
    SprAttrReset(grp, 2, HUSPR_ATTR_DISPOFF);
    digit = time / 600;
    HuSprAnmSet(grp, 2, digit, 0);
    HuSprAnmModeSet(grp, 2, HUSPR_ANM_FRAMES);
    time -= digit * 600;
    digit = time / 60;
    rem = digit;
    SprAttrReset(grp, 3, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(grp, 3, rem, 0);
    HuSprAnmModeSet(grp, 3, HUSPR_ANM_FRAMES);
    rem = time * 100 / 60 - digit * 100;
    SprAttrReset(grp, 4, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(grp, 4, 11, 0);
    HuSprAnmModeSet(grp, 4, HUSPR_ANM_FRAMES);
    SprAttrReset(grp, 5, HUSPR_ATTR_DISPOFF);
    digit = rem / 10;
    HuSprAnmSet(grp, 5, digit, 0);
    HuSprAnmModeSet(grp, 5, HUSPR_ANM_FRAMES);
    digit = rem % 10;
    SprAttrReset(grp, 6, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(grp, 6, digit, 0);
    HuSprAnmModeSet(grp, 6, HUSPR_ANM_FRAMES);
}

/* load the digits of the time */
void skyPilots_TimeDigitsLoad(void) {
    void *data;

    data = DataRead(0x43);
    skyPilots_TimeAnim = SprAnimRead(data);
    DataClose(data);
}

/* load the green digits of the best time */
void skyPilots_RecordDigitsLoad(void) {
    void *data;

    data = DataRead(0x43);
    skyPilots_RecordAnim = SprAnimRead(data);
    DataClose(data);
    espFilePaletteScale(skyPilots_RecordAnim, 0.0f, 1.0f, 0.0f);
}

/* make the display of the time */
s16 skyPilots_TimeCreate(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = skyPilots_TimeSprite[0] = SprCreate(7, 5);
    SprAnimSet(grp, 0, skyPilots_TimeAnim, 0);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(grp, 0, x - 16, y);
    SprPrioSet(grp, 0, 1);
    pos = 4;
    for (i = 1; i < 7; i++) {
        SprPrioSet(grp, i, 1);
        SprAnimSet(grp, i, skyPilots_TimeAnim, 0);
        SprPosSet(grp, i, pos, 0);
        SprAttrReset(grp, i, 0xFFFF);
        SprAttrSet(grp, i, HUSPR_ATTR_DISPOFF);
        if (i == 3) {
            pos += 8;
        } else {
            pos += 12;
        }
        HuSprParentSet(grp, i, 0);
    }
    SprAttrReset(grp, 2, HUSPR_ATTR_DISPOFF);
    return grp;
}

/* make the display of the best time */
s16 skyPilots_RecordCreate(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = skyPilots_RecordSprite[0] = SprCreate(7, 5);
    SprAnimSet(grp, 0, skyPilots_RecordAnim, 0);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(grp, 0, x - 16, y);
    SprPrioSet(grp, 0, 1);
    pos = 4;
    for (i = 1; i < 7; i++) {
        SprPrioSet(grp, i, 1);
        SprAnimSet(grp, i, skyPilots_RecordAnim, 0);
        SprPosSet(grp, i, pos, 0);
        SprAttrReset(grp, i, 0xFFFF);
        SprAttrSet(grp, i, HUSPR_ATTR_DISPOFF);
        if (i == 3) {
            pos += 8;
        } else {
            pos += 12;
        }
        HuSprParentSet(grp, i, 0);
    }
    SprAttrReset(grp, 2, HUSPR_ATTR_DISPOFF);
    return grp;
}

/* load the pictures of the speed display */
void skyPilots_SpeedLoad(void) {
    void *data;

    data = DataRead(0x43);
    skyPilots_SpeedAnim[0] = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x43);
    skyPilots_SpeedAnim[1] = SprAnimRead(data);
    DataClose(data);
    skyPilots_SpeedMaxAnim = espFileLoad(0x10016);
    skyPilots_SpeedUnitAnim = espFileLoad(0x10015);
}

/* make the speed display of a team */
s16 skyPilots_SpeedCreate(s32 no, s16 x, s16 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = skyPilots_SpeedSprite[no] = SprCreate(3, 5);
    SprAnimSet(grp, 0, skyPilots_SpeedAnim[no], 0);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(grp, 0, x, y);
    SprPrioSet(grp, 0, 6);
    pos = 10;
    for (i = 1; i < 3; i++) {
        SprPrioSet(grp, i, 6);
        SprAnimSet(grp, i, skyPilots_SpeedAnim[no], 0);
        SprPosSet(grp, i, pos, 0);
        SprAttrReset(grp, i, 0xFFFF);
        SprAttrSet(grp, i, HUSPR_ATTR_DISPOFF);
        pos += 10;
        HuSprParentSet(grp, i, 0);
    }
    SprAttrReset(grp, 2, HUSPR_ATTR_DISPOFF);
    skyPilots_SpeedUnitSprite[no] = InitEspriteSlot(skyPilots_SpeedUnitAnim, 0, 1);
    espPosSet(skyPilots_SpeedUnitSprite[no], pos + 40, y);
    espPriSet(skyPilots_SpeedUnitSprite[no], 6);
    skyPilots_SpeedMaxSprite[no] = InitEspriteSlot(skyPilots_SpeedMaxAnim, 0, 1);
    espPosSet(skyPilots_SpeedMaxSprite[no], pos + 20, y);
    espPriSet(skyPilots_SpeedMaxSprite[no], 6);
    espDispOff(skyPilots_SpeedMaxSprite[no]);
    return grp;
}

/* show the speed of a team in miles */
void skyPilots_SpeedSet(s16 no, s16 speed) {
    s16 grp = skyPilots_SpeedSprite[no];
    s16 digit;

    if (speed == 100.0f) {
        espDispOn(skyPilots_SpeedMaxSprite[no]);
        espDispOff(skyPilots_SpeedUnitSprite[no]);
        SprAttrSet(grp, 0, HUSPR_ATTR_DISPOFF);
        SprAttrSet(grp, 1, HUSPR_ATTR_DISPOFF);
        SprAttrSet(grp, 2, HUSPR_ATTR_DISPOFF);
    } else {
        speed = speed / 1.6093f;
        espDispOff(skyPilots_SpeedMaxSprite[no]);
        espDispOn(skyPilots_SpeedUnitSprite[no]);
        SprAttrReset(grp, 0, HUSPR_ATTR_DISPOFF);
        digit = speed / 100;
        HuSprAnmSet(grp, 0, digit, 0);
        HuSprAnmModeSet(grp, 0, HUSPR_ANM_FRAMES);
        speed -= digit * 100;
        SprAttrReset(grp, 1, HUSPR_ATTR_DISPOFF);
        digit = speed / 10;
        HuSprAnmSet(grp, 1, digit, 0);
        HuSprAnmModeSet(grp, 1, HUSPR_ANM_FRAMES);
        speed -= digit * 10;
        SprAttrReset(grp, 2, HUSPR_ATTR_DISPOFF);
        HuSprAnmSet(grp, 2, speed, 0);
        HuSprAnmModeSet(grp, 2, HUSPR_ANM_FRAMES);
    }
}

/* set up the plane of the first team */
void skyPilots_Plane1Init(omObjData *obj) {
    Plane *plane;

    plane = obj->data = HuMemAllocTag(sizeof(Plane), OM_OBJ_TAG);
    memset(plane, 0, sizeof(Plane));
    Hu3DAmbColScale = Hu3DMatColScale = 0.8f;
    obj->model[0] = ModelRead3(0x2C0000, 0x208D9);
    obj->model[1] = ModelRead3(0x2C0002, 0x208D9);
    obj->model[2] = ModelRead3(0x2C0004, 0x208D9);
    obj->model[3] = ModelRead3(0x2C0017, 0x208DD);
    obj->func = skyPilots_PlaneWaitMain;
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    plane->rotY = 90.0f;
    plane->speed = 0.0f;
    plane->player = 0;
    plane->partner = 0;
    plane->playerObj = NULL;
    plane->partnerObj = NULL;
    plane->isHit = 0;
    plane->spinMode = SPIN_NONE;
    plane->ring = 0;
    plane->spinTimer = 0;
    plane->no = 0;
    skyPilots_PlaneObjs[0] = obj;
    obj->trans.x = sindf(0.0f) * (COURSE_RADIUS - 500.0f);
    obj->trans.y = 0.0f;
    obj->trans.z = cosdf(obj->trans.y) * (COURSE_RADIUS - 500.0f);
    Hu3DAmbColScale = Hu3DMatColScale = 1.0f;
}

/* set up the plane of the second team */
void skyPilots_Plane2Init(omObjData *obj) {
    Plane *plane;

    plane = obj->data = HuMemAllocTag(sizeof(Plane), OM_OBJ_TAG);
    memset(plane, 0, sizeof(Plane));
    Hu3DAmbColScale = Hu3DMatColScale = 0.8f;
    obj->model[0] = ModelRead3(0x2C0001, 0x208D9);
    obj->model[1] = ModelRead3(0x2C0003, 0x208D9);
    obj->model[2] = ModelRead3(0x2C0005, 0x208D9);
    obj->model[3] = ModelRead3(0x2C0017, 0x208DD);
    obj->func = skyPilots_PlaneWaitMain;
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    plane->rotY = 90.0f;
    plane->speed = 0.0f;
    plane->player = 0;
    plane->partner = 0;
    plane->playerObj = NULL;
    plane->partnerObj = NULL;
    plane->isHit = 0;
    plane->spinMode = SPIN_NONE;
    plane->ring = 0;
    plane->spinTimer = 0;
    plane->no = 1;
    skyPilots_PlaneObjs[1] = obj;
    obj->trans.x = sindf(2.0f) * (COURSE_RADIUS + 500.0f);
    obj->trans.y = 0.0f;
    obj->trans.z = cosdf(2.0f) * (COURSE_RADIUS + 500.0f);
    Hu3DAmbColScale = Hu3DMatColScale = 1.0f;
}

/* set up the player that steers */
void skyPilots_PilotInit(omObjData *obj, s32 dir, s32 file, s32 team, s32 player) {
    MgPlayerData *work;
    Plane *plane = skyPilots_PlaneObjs[team]->data;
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
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->motions[i].attr = 0;
        work->motions[i].loopStart = 0;
        work->motions[i].texAnimNo = -1;
        work->motions[i].dataNum = -1;
    }
    obj->func = skyPilots_PilotMain;
    work->motionLockF = 0;
    work->speedScale = 1.0f;
    work->loopCount = 0xFFFF;
    work->cameraYaw = 0;
    work->padNo = gPlayers[player].port;
    MgPlayerFallSpeedSet(obj, 1000.0f);
    work->tiltX = work->tiltY = work->tiltZ = 0.0f;
    work->soundState = -1;
    work->playerNo = player;
    plane->player = player;
    plane->playerObj = obj;
    obj->trans.x = skyPilots_PlaneObjs[team]->trans.x;
    obj->trans.y = skyPilots_PlaneObjs[team]->trans.y;
    obj->trans.z = skyPilots_PlaneObjs[team]->trans.z;
    obj->rot.x = skyPilots_PlaneObjs[team]->rot.x;
    obj->rot.y = skyPilots_PlaneObjs[team]->rot.y;
    obj->rot.z = skyPilots_PlaneObjs[team]->rot.z;
    switch (gPlayers[player].character) {
        case 0:
            sprite = 0xD;
            break;
        case 1:
            sprite = 0xE;
            break;
        case 2:
            sprite = 0xF;
            break;
        case 3:
            sprite = 0x10;
            break;
        case 4:
            sprite = 0x11;
            break;
        case 5:
        default:
            sprite = 0x12;
            break;
    }
    plane->sprite = InitEspriteSlot(espFileLoad(sprite | 0x290000), 0, 1);
    espPriSet(plane->sprite, 9 - team * 2);
    Hu3DAmbColScale = Hu3DMatColScale = 1.0f;
}

/* set up the player that moves the wings */
void skyPilots_WingmanInit(omObjData *obj, s32 dir, s32 file, s32 team, s32 player) {
    MgPlayerData *work;
    Plane *plane = skyPilots_PlaneObjs[team]->data;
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
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->motions[i].attr = 0;
        work->motions[i].loopStart = 0;
        work->motions[i].texAnimNo = -1;
        work->motions[i].dataNum = -1;
    }
    obj->func = skyPilots_WingmanMain;
    work->padNo = gPlayers[player].port;
    work->playerNo = player;
    work->motionLockF = 0;
    work->speedScale = 1.0f;
    work->loopCount = 0xFFFF;
    work->cameraYaw = 0;
    MgPlayerFallSpeedSet(obj, 1000.0f);
    work->tiltX = work->tiltY = work->tiltZ = 0.0f;
    work->soundState = -1;
    MgPlayerMotionSet(obj, 0);
    plane->partnerObj = obj;
    plane->partner = player;
    obj->trans.x = skyPilots_PlaneObjs[team]->trans.x;
    obj->trans.y = skyPilots_PlaneObjs[team]->trans.y;
    obj->trans.z = skyPilots_PlaneObjs[team]->trans.z;
    obj->rot.x = skyPilots_PlaneObjs[team]->rot.x;
    obj->rot.y = skyPilots_PlaneObjs[team]->rot.y;
    obj->rot.z = skyPilots_PlaneObjs[team]->rot.z;
    switch (gPlayers[player].character) {
        case 0:
            sprite = 0xD;
            break;
        case 1:
            sprite = 0xE;
            break;
        case 2:
            sprite = 0xF;
            break;
        case 3:
            sprite = 0x10;
            break;
        case 4:
            sprite = 0x11;
            break;
        case 5:
        default:
            sprite = 0x12;
            break;
    }
    plane->partnerSprite = InitEspriteSlot(espFileLoad(sprite | 0x290000), 0, 1);
    espPriSet(plane->partnerSprite, 9 - team * 2);
    Hu3DAmbColScale = Hu3DMatColScale = 1.0f;
}

/* show the balloons that are near to each plane */
void skyPilots_BalloonShow(omObjData *obj) {
    u8 *kind;
    s32 start;
    s32 outNo;
    s32 outSmallNo;
    s32 outBigNo;
    s32 no;
    s32 smallNo;
    s32 bigNo;
    s32 index;
    s32 step;
    s32 i;
    s32 j;
    f32 position;
    f32 scaleX;
    f32 scaleY;
    f32 angle;
    f32 x;
    f32 y;
    f32 z;

    for (i = 0; i < 2; i++) {
        no = 0;
        outNo = 0;
        smallNo = 0;
        outSmallNo = 0;
        bigNo = 0;
        outBigNo = 0;
        position = skyPilots_PlaneAngle[i];
        step = position / 7.0f;
        for (j = 0; j < 6; j++) {
            Hu3DModelAttrChange(skyPilots_MiddleInModel[i][j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(skyPilots_MiddleOutModel[i][j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        for (j = 0; j < 3; j++) {
            Hu3DModelAttrChange(skyPilots_SmallInModel[i][j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(skyPilots_SmallOutModel[i][j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        for (j = 0; j < 2; j++) {
            Hu3DModelAttrChange(skyPilots_BigInModel[i][j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(skyPilots_BigOutModel[i][j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        start = step;
        if (step >= 60) {
            start = step - 60;
        }
        step *= 7;
        for (j = 0; j < 6; j++) {
            index = start + j;
            if (index >= 0) {
                kind = &skyPilots_BackBalloonKindIn[index];
                if (*kind != 0) {
                    scaleX = sindf(skyPilots_BackBalloonPhaseIn[index] + skyPilots_BackBalloonTime) * 0.1f + 1.0f;
                    scaleY = sindf(skyPilots_BackBalloonPhaseIn[index] + skyPilots_BackBalloonTime + 45.0f) * 0.2f + 1.0f;
                    angle = step + j * 7;
                    x = sindf(angle) * (COURSE_RADIUS - 1500.0f);
                    z = cosdf(angle) * (COURSE_RADIUS - 1500.0f);
                    y = cosdf(skyPilots_BackBalloonPhaseIn[index] + skyPilots_BackBalloonTime) * 60.0f;
                    Hu3DModelAttrChange(skyPilots_MiddleInModel[i][no], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelScaleSet(skyPilots_MiddleInModel[i][no], scaleX, scaleY, 1.0f);
                    Hu3DModelRotSet(skyPilots_MiddleInModel[i][no], 0.0f, CRotM[i].y, 0.0f);
                    Hu3DModelPosSet(skyPilots_MiddleInModel[i][no++], x, y, z);
                    switch (*kind) {
                        case 2:
                            Hu3DModelAttrChange(skyPilots_SmallInModel[i][smallNo], HU3D_ATTR_DISPOFF, 0);
                            Hu3DModelRotSet(skyPilots_SmallInModel[i][smallNo], 0.0f, step + j * 7 - 90.0f, 0.0f);
                            Hu3DModelPosSet(skyPilots_SmallInModel[i][smallNo++], x, y, z);
                            break;
                        case 3:
                            Hu3DModelAttrChange(skyPilots_BigInModel[i][bigNo], HU3D_ATTR_DISPOFF, 0);
                            Hu3DModelRotSet(skyPilots_BigInModel[i][bigNo], 0.0f, step + j * 7 - 90.0f, 0.0f);
                            Hu3DModelPosSet(skyPilots_BigInModel[i][bigNo++], x, y, z);
                            break;
                    }
                }
            }
        }
        for (j = 0; j < 6; j++) {
            index = start + j;
            if (index >= 0) {
                kind = &skyPilots_BackBalloonKindOut[index];
                if (*kind != 0) {
                    scaleX = sindf(skyPilots_BackBalloonPhaseOut[index] + skyPilots_BackBalloonTime) * 0.1f + 1.0f;
                    scaleY = cosdf(skyPilots_BackBalloonPhaseOut[index] + skyPilots_BackBalloonTime + 45.0f) * 0.2f + 1.0f;
                    angle = step + j * 7;
                    x = sindf(angle) * (COURSE_RADIUS + 1500.0f);
                    z = cosdf(angle) * (COURSE_RADIUS + 1500.0f);
                    y = sindf(skyPilots_BackBalloonPhaseOut[index] + skyPilots_BackBalloonTime) * 60.0f;
                    Hu3DModelAttrChange(skyPilots_MiddleOutModel[i][outNo], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelScaleSet(skyPilots_MiddleOutModel[i][outNo], scaleX, scaleY, 1.0f);
                    Hu3DModelRotSet(skyPilots_MiddleOutModel[i][outNo], 0.0f, CRotM[i].y, 0.0f);
                    Hu3DModelPosSet(skyPilots_MiddleOutModel[i][outNo++], x, y, z);
                    switch (*kind) {
                        case 2:
                            Hu3DModelAttrChange(skyPilots_SmallOutModel[i][outSmallNo], HU3D_ATTR_DISPOFF, 0);
                            Hu3DModelRotSet(skyPilots_SmallOutModel[i][outSmallNo], 0.0f, step + j * 7 - 90.0f, 0.0f);
                            Hu3DModelPosSet(skyPilots_SmallOutModel[i][outSmallNo++], x, y, z);
                            break;
                        case 3:
                            Hu3DModelAttrChange(skyPilots_BigOutModel[i][outBigNo], HU3D_ATTR_DISPOFF, 0);
                            Hu3DModelRotSet(skyPilots_BigOutModel[i][outBigNo], 0.0f, step + j * 7 - 90.0f, 0.0f);
                            Hu3DModelPosSet(skyPilots_BigOutModel[i][outBigNo++], x, y, z);
                            break;
                    }
                }
            }
        }
    }
    skyPilots_BackBalloonTime = HuAngleWrap(skyPilots_BackBalloonTime + 5.0f);
}

/* load the sky, the balloons and the progress bar */
void skyPilots_StageInit(omObjData *obj) {
    s32 model = -1;
    s32 outSmall = -1;
    s32 small = -1;
    s32 outBig = -1;
    s32 big = -1;
    s16 anim;
    u16 sprite;
    s32 i;
    s32 j;

    skyPilots_SkyModel[0] = ModelRead(0x2C0014, 0x20239);
    skyPilots_SkyModel[1] = Hu3DModelLink(skyPilots_SkyModel[0]);
    Hu3DModelCameraSet(skyPilots_SkyModel[0], 1);
    Hu3DModelCameraSet(skyPilots_SkyModel[1], 2);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            if (model == -1) {
                model = ModelRead(0x2C000D, 0x8D9);
                skyPilots_MiddleInModel[i][0] = model;
            } else {
                skyPilots_MiddleInModel[i][j] = Hu3DModelLink(model);
            }
            Hu3DModelCameraSet(skyPilots_MiddleInModel[i][j], 1 << i);
        }
        for (j = 0; j < 3; j++) {
            if (small == -1) {
                small = ModelRead(0x2C000F, 0x8D9);
                skyPilots_SmallInModel[i][0] = small;
            } else {
                skyPilots_SmallInModel[i][j] = Hu3DModelLink(small);
            }
            Hu3DModelCameraSet(skyPilots_SmallInModel[i][j], 1 << i);
        }
        for (j = 0; j < 2; j++) {
            if (big == -1) {
                big = ModelRead(0x2C0011, 0x8D9);
                skyPilots_BigInModel[i][0] = big;
            } else {
                skyPilots_BigInModel[i][j] = Hu3DModelLink(big);
            }
            Hu3DModelCameraSet(skyPilots_BigInModel[i][j], 1 << i);
        }
        for (j = 0; j < 6; j++) {
            skyPilots_MiddleOutModel[i][j] = Hu3DModelLink(model);
            Hu3DModelCameraSet(skyPilots_MiddleOutModel[i][j], 1 << i);
        }
        for (j = 0; j < 3; j++) {
            if (outSmall == -1) {
                outSmall = ModelRead(0x2C000E, 0x8D9);
                skyPilots_SmallOutModel[i][0] = outSmall;
            } else {
                skyPilots_SmallOutModel[i][j] = Hu3DModelLink(outSmall);
            }
            Hu3DModelCameraSet(skyPilots_SmallOutModel[i][j], 1 << i);
        }
        for (j = 0; j < 2; j++) {
            if (outBig == -1) {
                outBig = ModelRead(0x2C0010, 0x8D9);
                skyPilots_BigOutModel[i][0] = outBig;
            } else {
                skyPilots_BigOutModel[i][j] = Hu3DModelLink(outBig);
            }
            Hu3DModelCameraSet(skyPilots_BigOutModel[i][j], 1 << i);
        }
    }
    anim = espFileLoad(0x2C0024);
    for (j = 8; j < 320; j += 32) {
        sprite = InitEspriteSlot(anim, 0, 1);
        espPosSet(sprite, j, 120);
        espPriSet(sprite, 16);
    }
    sprite = InitEspriteSlot(espFileLoad(0x2C0025), 0, 1);
    espPosSet(sprite, 288, 113);
    espPriSet(sprite, 5);
    skyPilots_BarMarkSprite[0] = InitEspriteSlot(espFileLoad(0x2C0026), 0, 1);
    espScaleSet(skyPilots_BarMarkSprite[0], 1.0f, 1.0f);
    espPriSet(skyPilots_BarMarkSprite[0], 8);
    skyPilots_BarMarkSprite[1] = InitEspriteSlot(espFileLoad(0x2C0027), 0, 1);
    espScaleSet(skyPilots_BarMarkSprite[1], 1.0f, 1.0f);
    espPriSet(skyPilots_BarMarkSprite[1], 6);
    espPosSet(skyPilots_BarMarkSprite[0], 18, 112);
    espPosSet(skyPilots_BarMarkSprite[1], 18, 116);
    obj->func = skyPilots_GameMain;
}

/* show each tower only to the planes that are near */
void skyPilots_TowerMain(omObjData *obj) {
    f32 angle;
    f32 low;
    f32 high;
    s32 mask;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        angle = skyPilots_TowerPlaces[i].angle;
        mask = 0;
        for (j = 0; j < 2; j++) {
            low = skyPilots_PlaneAngle[j] - 5.0f;
            high = skyPilots_PlaneAngle[j] + 25.0f;
            if (low < angle && angle < high) {
                mask |= 1 << j;
            }
        }
        Hu3DModelCameraSet(obj->model[i], mask);
    }
}

/* let a cannon aim at the nearest plane and shoot */
void skyPilots_CannonShoot(s32 no) {
    Vec dir;
    Plane *plane;
    f32 best = 65535.0f;
    f32 x = sindf(skyPilots_CannonPlaces[no].angle) * (skyPilots_CannonPlaces[no].offset + COURSE_RADIUS);
    f32 bestX = x;
    f32 y = 0.0f;
    f32 bestY = y;
    f32 z = cosdf(skyPilots_CannonPlaces[no].angle) * (skyPilots_CannonPlaces[no].offset + COURSE_RADIUS);
    f32 bestZ = z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    f32 angle;
    s32 near;
    s32 i;

    for (i = 0, near = 0; i < 2; i++) {
        dx = skyPilots_PlaneObjs[i]->trans.x;
        dy = skyPilots_PlaneObjs[i]->trans.y;
        dz = skyPilots_PlaneObjs[i]->trans.z;
        dx -= x;
        dy -= y;
        dz -= z;
        distance = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
        if (distance < best) {
            best = distance;
            near = i;
            bestX = dx;
            bestY = dy;
            bestZ = dz;
        }
    }
    angle = bestY / 25.0f;
    if (angle < 0.0f) {
        angle = 0.0f;
    }
    if (angle > 20.0f) {
        angle = 20.0f;
    }
    Hu3DMotionTimeSet(skyPilots_CannonModel[no], angle);
    angle = atan2df(bestX, bestZ);
    Hu3DModelRotSet(skyPilots_CannonModel[no], 0.0f, angle, 0.0f);
    if (skyPilots_BulletTimer[no] == 0 && skyPilots_CannonHits[near][no] < 2) {
        if (mgPlayStat == SKY_GAME_RACE) {
            if (best < 4000.0f && skyPilots_CannonPlaces[no].angle > skyPilots_PlaneAngle[near]) {
                plane = skyPilots_PlaneObjs[near]->data;
                dir.x = bestX + sindf(plane->rotY) * plane->speed * 30.0f;
                dir.y = bestY;
                dir.z = bestZ + cosdf(plane->rotY) * plane->speed * 30.0f;
                HuVecNormalizeCheck(&dir);
                skyPilots_BulletTimer[no] = 1;
                skyPilots_BulletSpeed[no].x = dir.x;
                skyPilots_BulletSpeed[no].y = dir.y;
                skyPilots_BulletSpeed[no].z = dir.z;
                skyPilots_BulletPos[no].x = x + sindf(angle) * 150.0f;
                skyPilots_BulletPos[no].y = y + 77.5;
                skyPilots_BulletPos[no].z = z + cosdf(angle) * 150.0f;
                HuAudFXPlay(0x212);
                Hu3DModelAttrChange(skyPilots_BulletModel[no], HU3D_ATTR_DISPOFF, 0);
            }
        }
    }
}

/* let a bullet explode */
void skyPilots_BulletExplode(s32 no) {
    Hu3DModelAttrChange(skyPilots_BulletModel[no], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(skyPilots_BulletBlastModel[no], HU3D_ATTR_DISPOFF, 0);
    Hu3DMotionTimeSet(skyPilots_BulletBlastModel[no], 0.0f);
    HmfModelData[skyPilots_BulletBlastModel[no]].hmf->colorMotion->time = 0.0f;
    Hu3DModelPosSet(skyPilots_BulletBlastModel[no], skyPilots_BulletPos[no].x, skyPilots_BulletPos[no].y, skyPilots_BulletPos[no].z);
    skyPilots_BulletTimer[no] = -90 - no * 5;
    HuAudFXPlay(0x215);
}

/* let a balloon explode */
void skyPilots_BalloonExplode(s32 no) {
    Hu3DModelAttrChange(skyPilots_BalloonModel[no], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(skyPilots_BalloonBlastModel[no], HU3D_ATTR_DISPOFF, 0);
    Hu3DMotionTimeSet(skyPilots_BalloonBlastModel[no], 0.0f);
    HmfModelData[skyPilots_BalloonBlastModel[no]].hmf->colorMotion->time = 0.0f;
    HuAudFXPlay(0x215);
}

/* move a bullet */
void skyPilots_BulletMove(s32 no) {
    f32 x;
    f32 z;
    f32 distance;

    if (++skyPilots_BulletTimer[no] > 0) {
        skyPilots_BulletPos[no].x += skyPilots_BulletSpeed[no].x * 60.0f;
        skyPilots_BulletPos[no].y += skyPilots_BulletSpeed[no].y * 60.0f;
        skyPilots_BulletPos[no].z += skyPilots_BulletSpeed[no].z * 60.0f;
        Hu3DModelPosSet(skyPilots_BulletModel[no], skyPilots_BulletPos[no].x, skyPilots_BulletPos[no].y, skyPilots_BulletPos[no].z);
        x = skyPilots_BulletPos[no].x;
        z = skyPilots_BulletPos[no].z;
        distance = kmc_sqrtf(x * x + z * z) - COURSE_RADIUS;
        if (skyPilots_BulletTimer[no] > 70 || fabs(distance) > 1500.0) {
            skyPilots_BulletExplode(no);
        }
    }
}

/* run the cannons */
void skyPilots_CannonMain(omObjData *obj) {
    f32 angle;
    f32 low;
    f32 high;
    s32 mask;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        angle = skyPilots_CannonPlaces[i].angle;
        mask = 0;
        for (j = 0; j < 2; j++) {
            low = skyPilots_PlaneAngle[j] - 5.0f;
            high = skyPilots_PlaneAngle[j] + 25.0f + 5.0f;
            if (low < angle && angle < high) {
                mask |= 1 << j;
            }
        }
        Hu3DModelCameraSet(obj->model[i], mask);
        Hu3DModelCameraSet(skyPilots_CannonModel[i], mask);
        skyPilots_CannonShoot(i);
        if (skyPilots_BulletTimer[i] != 0) {
            skyPilots_BulletMove(i);
        }
        if (skyPilots_BulletTimer[i] >= 0) {
            Hu3DModelAttrChange(skyPilots_BulletBlastModel[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

/* show each ring only to the planes that are near */
void skyPilots_RingMain(omObjData *obj) {
    f32 angle;
    f32 low;
    f32 high;
    s32 mask;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        angle = skyPilots_RingPlaces[i].angle;
        mask = 0;
        for (j = 0; j < 2; j++) {
            low = skyPilots_PlaneAngle[j] - 5.0f;
            high = skyPilots_PlaneAngle[j] + 25.0f;
            if (low < angle && angle < high) {
                mask |= 1 << j;
            }
        }
        Hu3DModelCameraSet(obj->model[i], mask);
    }
}

/* let the balloons float up and down */
void skyPilots_BalloonMain(omObjData *obj) {
    f32 angle;
    f32 low;
    f32 high;
    s32 mask;
    s32 i;
    s32 j;
    f32 x;
    f32 y;
    f32 z;

    for (i = 0; i < 5; i++) {
        angle = skyPilots_BalloonPlaces[i].angle;
        mask = 0;
        for (j = 0; j < 2; j++) {
            low = skyPilots_PlaneAngle[j] - 5.0f;
            high = skyPilots_PlaneAngle[j] + 25.0f;
            if (low < angle && angle < high) {
                mask |= 1 << j;
            }
        }
        Hu3DModelCameraSet(skyPilots_BalloonModel[i], mask);
        Hu3DModelCameraSet(skyPilots_BalloonBlastModel[i], mask);
        if (skyPilots_IsBalloonGone[i] != 0) {
            if (skyPilots_IsBalloonGone[i] == 45) {
                Hu3DModelAttrChange(skyPilots_BalloonBlastModel[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            } else {
                skyPilots_IsBalloonGone[i]++;
            }
        } else {
            skyPilots_BalloonPlaces[i].param = sindf(skyPilots_BalloonAngle[i]) * 400.0f;
            skyPilots_BalloonAngle[i] += 2.0f;
            x = sindf(skyPilots_BalloonPlaces[i].angle) * (skyPilots_BalloonPlaces[i].offset + COURSE_RADIUS);
            y = skyPilots_BalloonPlaces[i].param;
            z = cosdf(skyPilots_BalloonPlaces[i].angle) * (skyPilots_BalloonPlaces[i].offset + COURSE_RADIUS);
            Hu3DModelPosSet(skyPilots_BalloonModel[i], x, y, z);
            Hu3DModelPosSet(skyPilots_BalloonBlastModel[i], x, y, z);
        }
    }
}

/* place the two towers */
void skyPilots_TowerInit(omObjData *obj) {
    f32 x;
    f32 z;
    f32 size;

    obj->model[0] = ModelRead(0x2C0007, 0x208D9);
    obj->model[1] = Hu3DModelLink(obj->model[0]);
    obj->trans.x = sindf(skyPilots_TowerPlaces[0].angle) * (skyPilots_TowerPlaces[0].offset + COURSE_RADIUS);
    obj->trans.y = 1000.0f;
    obj->trans.z = cosdf(skyPilots_TowerPlaces[0].angle) * (skyPilots_TowerPlaces[0].offset + COURSE_RADIUS);
    obj->rot.y = skyPilots_TowerPlaces[0].angle - 90.0f;
    obj->scale.x = skyPilots_TowerPlaces[0].param;
    obj->scale.z = skyPilots_TowerPlaces[0].param;
    x = sindf(skyPilots_TowerPlaces[1].angle) * (skyPilots_TowerPlaces[1].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_TowerPlaces[1].angle) * (skyPilots_TowerPlaces[1].offset + COURSE_RADIUS);
    Hu3DModelPosSet(obj->model[1], x, 1000.0f, z);
    Hu3DModelRotSet(obj->model[1], 0.0f, skyPilots_TowerPlaces[1].angle - 90.0f, 0.0f);
    size = skyPilots_TowerPlaces[1].param;
    Hu3DModelScaleSet(obj->model[1], size, 1.0f, size);
    obj->func = skyPilots_TowerMain;
}

/* place the four cannons */
void skyPilots_CannonInit(omObjData *obj) {
    f32 x;
    f32 z;

    obj->model[0] = ModelRead(0x2C0009, 0x899);
    obj->model[1] = Hu3DModelLink(obj->model[0]);
    obj->model[2] = Hu3DModelLink(obj->model[0]);
    obj->model[3] = Hu3DModelLink(obj->model[0]);
    skyPilots_CannonModel[0] = ModelRead(0x2C000A, 0x899);
    skyPilots_CannonModel[1] = Hu3DModelLink(skyPilots_CannonModel[0]);
    skyPilots_CannonModel[2] = Hu3DModelLink(skyPilots_CannonModel[0]);
    skyPilots_CannonModel[3] = Hu3DModelLink(skyPilots_CannonModel[0]);
    skyPilots_BulletModel[0] = ModelRead(0x1F0006, 0x899);
    skyPilots_BulletModel[1] = Hu3DModelLink(skyPilots_BulletModel[0]);
    skyPilots_BulletModel[2] = Hu3DModelLink(skyPilots_BulletModel[0]);
    skyPilots_BulletModel[3] = Hu3DModelLink(skyPilots_BulletModel[0]);
    skyPilots_BulletBlastModel[0] = ModelRead(0x2C0016, 0x89D);
    skyPilots_BulletBlastModel[1] = ModelRead(0x2C0016, 0x89D);
    skyPilots_BulletBlastModel[2] = ModelRead(0x2C0016, 0x89D);
    skyPilots_BulletBlastModel[3] = ModelRead(0x2C0016, 0x89D);
    obj->trans.x = sindf(skyPilots_CannonPlaces[0].angle) * (skyPilots_CannonPlaces[0].offset + COURSE_RADIUS);
    obj->trans.y = 0.0f;
    obj->trans.z = cosdf(skyPilots_CannonPlaces[0].angle) * (skyPilots_CannonPlaces[0].offset + COURSE_RADIUS);
    obj->rot.y = skyPilots_CannonPlaces[0].angle - 90.0f;
    Hu3DModelPosSet(skyPilots_CannonModel[0], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelPosSet(skyPilots_BulletModel[0], obj->trans.x, 0.0f, obj->trans.z);
    x = sindf(skyPilots_CannonPlaces[1].angle) * (skyPilots_CannonPlaces[1].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_CannonPlaces[1].angle) * (skyPilots_CannonPlaces[1].offset + COURSE_RADIUS);
    Hu3DModelPosSet(obj->model[1], x, 0.0f, z);
    Hu3DModelPosSet(skyPilots_CannonModel[1], x, 0.0f, z);
    Hu3DModelPosSet(skyPilots_BulletModel[1], x, 0.0f, z);
    x = sindf(skyPilots_CannonPlaces[2].angle) * (skyPilots_CannonPlaces[2].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_CannonPlaces[2].angle) * (skyPilots_CannonPlaces[2].offset + COURSE_RADIUS);
    Hu3DModelPosSet(obj->model[2], x, 0.0f, z);
    Hu3DModelPosSet(skyPilots_CannonModel[2], x, 0.0f, z);
    Hu3DModelPosSet(skyPilots_BulletModel[2], x, 0.0f, z);
    x = sindf(skyPilots_CannonPlaces[3].angle) * (skyPilots_CannonPlaces[3].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_CannonPlaces[3].angle) * (skyPilots_CannonPlaces[3].offset + COURSE_RADIUS);
    Hu3DModelPosSet(obj->model[3], x, 0.0f, z);
    Hu3DModelPosSet(skyPilots_CannonModel[3], x, 0.0f, z);
    Hu3DModelPosSet(skyPilots_BulletModel[3], x, 0.0f, z);
    Hu3DModelRotSet(obj->model[1], 0.0f, skyPilots_CannonPlaces[1].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(obj->model[2], 0.0f, skyPilots_CannonPlaces[2].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(obj->model[3], 0.0f, skyPilots_CannonPlaces[3].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(skyPilots_CannonModel[0], 0.0f, skyPilots_CannonPlaces[0].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(skyPilots_CannonModel[1], 0.0f, skyPilots_CannonPlaces[1].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(skyPilots_CannonModel[2], 0.0f, skyPilots_CannonPlaces[2].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(skyPilots_CannonModel[3], 0.0f, skyPilots_CannonPlaces[3].angle - 90.0f, 0.0f);
    Hu3DMotionAttrChange(skyPilots_CannonModel[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(skyPilots_CannonModel[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(skyPilots_CannonModel[2], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(skyPilots_CannonModel[3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    HmfModelObjAttrSet(skyPilots_BulletModel[0], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BulletModel[1], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BulletModel[2], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BulletModel[3], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BulletBlastModel[0], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BulletBlastModel[1], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BulletBlastModel[2], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BulletBlastModel[3], 0x70000000, 0x70000000);
    obj->func = skyPilots_CannonMain;
}

/* place the six rings */
void skyPilots_RingInit(omObjData *obj) {
    f32 x;
    f32 z;

    obj->model[0] = ModelRead(0x2C0008, 0x8D9);
    obj->model[1] = Hu3DModelLink(obj->model[0]);
    obj->model[2] = Hu3DModelLink(obj->model[0]);
    obj->model[3] = Hu3DModelLink(obj->model[0]);
    obj->model[4] = Hu3DModelLink(obj->model[0]);
    obj->model[5] = Hu3DModelLink(obj->model[0]);
    obj->func = skyPilots_RingMain;
    obj->trans.x = sindf(skyPilots_RingPlaces[0].angle) * (skyPilots_RingPlaces[0].offset + COURSE_RADIUS);
    obj->trans.y = 0.0f;
    obj->trans.z = cosdf(skyPilots_RingPlaces[0].angle) * (skyPilots_RingPlaces[0].offset + COURSE_RADIUS);
    obj->rot.y = skyPilots_RingPlaces[0].angle - 90.0f;
    x = sindf(skyPilots_RingPlaces[1].angle) * (skyPilots_RingPlaces[1].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_RingPlaces[1].angle) * (skyPilots_RingPlaces[1].offset + COURSE_RADIUS);
    Hu3DModelPosSet(obj->model[1], x, 0.0f, z);
    x = sindf(skyPilots_RingPlaces[2].angle) * (skyPilots_RingPlaces[2].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_RingPlaces[2].angle) * (skyPilots_RingPlaces[2].offset + COURSE_RADIUS);
    Hu3DModelPosSet(obj->model[2], x, 0.0f, z);
    x = sindf(skyPilots_RingPlaces[3].angle) * (skyPilots_RingPlaces[3].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_RingPlaces[3].angle) * (skyPilots_RingPlaces[3].offset + COURSE_RADIUS);
    Hu3DModelPosSet(obj->model[3], x, 0.0f, z);
    x = sindf(skyPilots_RingPlaces[4].angle) * (skyPilots_RingPlaces[4].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_RingPlaces[4].angle) * (skyPilots_RingPlaces[4].offset + COURSE_RADIUS);
    Hu3DModelPosSet(obj->model[4], x, 0.0f, z);
    x = sindf(skyPilots_RingPlaces[5].angle) * (skyPilots_RingPlaces[5].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_RingPlaces[5].angle) * (skyPilots_RingPlaces[5].offset + COURSE_RADIUS);
    Hu3DModelPosSet(obj->model[5], x, 0.0f, z);
    Hu3DModelRotSet(obj->model[1], 0.0f, skyPilots_RingPlaces[1].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(obj->model[2], 0.0f, skyPilots_RingPlaces[2].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(obj->model[3], 0.0f, skyPilots_RingPlaces[3].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(obj->model[4], 0.0f, skyPilots_RingPlaces[4].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(obj->model[5], 0.0f, skyPilots_RingPlaces[5].angle - 90.0f, 0.0f);
}

/* place the five balloons */
void skyPilots_BalloonInit(omObjData *obj) {
    f32 x;
    f32 z;

    skyPilots_BalloonModel[0] = ModelRead(0x2C000B, 0x8D9);
    skyPilots_BalloonModel[1] = Hu3DModelLink(skyPilots_BalloonModel[0]);
    skyPilots_BalloonModel[2] = Hu3DModelLink(skyPilots_BalloonModel[0]);
    skyPilots_BalloonModel[3] = Hu3DModelLink(skyPilots_BalloonModel[0]);
    skyPilots_BalloonModel[4] = Hu3DModelLink(skyPilots_BalloonModel[0]);
    skyPilots_BalloonBlastModel[0] = ModelRead(0x2C0015, 0x8DD);
    skyPilots_BalloonBlastModel[1] = ModelRead(0x2C0015, 0x8DD);
    skyPilots_BalloonBlastModel[2] = ModelRead(0x2C0015, 0x8DD);
    skyPilots_BalloonBlastModel[3] = ModelRead(0x2C0015, 0x8DD);
    skyPilots_BalloonBlastModel[4] = ModelRead(0x2C0015, 0x8DD);
    obj->func = skyPilots_BalloonMain;
    x = sindf(skyPilots_BalloonPlaces[0].angle) * (skyPilots_BalloonPlaces[0].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_BalloonPlaces[0].angle) * (skyPilots_BalloonPlaces[0].offset + COURSE_RADIUS);
    obj->rot.y = skyPilots_BalloonPlaces[0].angle - 90.0f;
    Hu3DModelPosSet(skyPilots_BalloonModel[0], x, skyPilots_BalloonPlaces[0].param, z);
    Hu3DModelPosSet(skyPilots_BalloonBlastModel[0], x, skyPilots_BalloonPlaces[0].param, z);
    x = sindf(skyPilots_BalloonPlaces[1].angle) * (skyPilots_BalloonPlaces[1].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_BalloonPlaces[1].angle) * (skyPilots_BalloonPlaces[1].offset + COURSE_RADIUS);
    Hu3DModelPosSet(skyPilots_BalloonModel[1], x, skyPilots_BalloonPlaces[1].param, z);
    Hu3DModelPosSet(skyPilots_BalloonBlastModel[1], x, skyPilots_BalloonPlaces[1].param, z);
    x = sindf(skyPilots_BalloonPlaces[2].angle) * (skyPilots_BalloonPlaces[2].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_BalloonPlaces[2].angle) * (skyPilots_BalloonPlaces[2].offset + COURSE_RADIUS);
    Hu3DModelPosSet(skyPilots_BalloonModel[2], x, skyPilots_BalloonPlaces[2].param, z);
    Hu3DModelPosSet(skyPilots_BalloonBlastModel[2], x, skyPilots_BalloonPlaces[2].param, z);
    x = sindf(skyPilots_BalloonPlaces[3].angle) * (skyPilots_BalloonPlaces[3].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_BalloonPlaces[3].angle) * (skyPilots_BalloonPlaces[3].offset + COURSE_RADIUS);
    Hu3DModelPosSet(skyPilots_BalloonModel[3], x, skyPilots_BalloonPlaces[3].param, z);
    x = sindf(skyPilots_BalloonPlaces[4].angle) * (skyPilots_BalloonPlaces[4].offset + COURSE_RADIUS);
    z = cosdf(skyPilots_BalloonPlaces[4].angle) * (skyPilots_BalloonPlaces[4].offset + COURSE_RADIUS);
    Hu3DModelPosSet(skyPilots_BalloonModel[4], x, skyPilots_BalloonPlaces[4].param, z);
    Hu3DModelPosSet(skyPilots_BalloonBlastModel[4], x, skyPilots_BalloonPlaces[4].param, z);
    HmfModelObjAttrSet(skyPilots_BalloonModel[0], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BalloonModel[1], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BalloonModel[2], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BalloonModel[3], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BalloonModel[4], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BalloonBlastModel[0], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BalloonBlastModel[1], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BalloonBlastModel[2], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BalloonBlastModel[3], 0x70000000, 0x70000000);
    HmfModelObjAttrSet(skyPilots_BalloonBlastModel[4], 0x70000000, 0x70000000);
    Hu3DModelRotSet(skyPilots_BalloonModel[0], 0.0f, skyPilots_BalloonPlaces[0].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(skyPilots_BalloonModel[1], 0.0f, skyPilots_BalloonPlaces[1].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(skyPilots_BalloonModel[2], 0.0f, skyPilots_BalloonPlaces[2].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(skyPilots_BalloonModel[3], 0.0f, skyPilots_BalloonPlaces[3].angle - 90.0f, 0.0f);
    Hu3DModelRotSet(skyPilots_BalloonModel[4], 0.0f, skyPilots_BalloonPlaces[4].angle - 90.0f, 0.0f);
}

/* place the goal */
void skyPilots_GoalInit(omObjData *obj) {
    obj->model[0] = ModelRead(0x2C0006, 0x8D9);
    obj->func = NULL;
    obj->trans.x = sindf(246.0f) * COURSE_RADIUS;
    obj->trans.y = 0.0f;
    obj->trans.z = cosdf(246.0f) * COURSE_RADIUS;
    obj->rot.y = 156.0f;
}

/* set up the four players: even groups steer, odd ones move the wings */
void skyPilots_PlayersInit(omObjData *obj) {
    u32 group = gPlayers[0].group;
    s32 file = skyPilots_PilotFiles[gPlayers[0].character];
    s32 dir = 0x2C0000;
    s32 team = (group >> 1) & 1;

    switch (group) {
        case 0:
        case 2:
            skyPilots_PilotInit(obj, dir, file, team, 0);
            break;
        case 1:
        case 3:
            file = skyPilots_WingmanFiles[gPlayers[0].character];
            skyPilots_WingmanInit(obj, dir, file, team, 0);
            break;
    }
}

// Sets up the second player as a pilot or a wingman.
void skyPilots_Player2Init(omObjData *obj) {
    u32 group = gPlayers[1].group;
    s32 file = skyPilots_PilotFiles[gPlayers[1].character];
    s32 dir = 0x2C0000;
    s32 team = (group >> 1) & 1;

    switch (group) {
        case 0:
        case 2:
            skyPilots_PilotInit(obj, dir, file, team, 1);
            break;
        case 1:
        case 3:
            file = skyPilots_WingmanFiles[gPlayers[1].character];
            skyPilots_WingmanInit(obj, dir, file, team, 1);
            break;
    }
}

// Sets up the third player as a pilot or a wingman.
void skyPilots_Player3Init(omObjData *obj) {
    u32 group = gPlayers[2].group;
    s32 file = skyPilots_PilotFiles[gPlayers[2].character];
    s32 dir = 0x2C0000;
    s32 team = (group >> 1) & 1;

    switch (group) {
        case 0:
        case 2:
            skyPilots_PilotInit(obj, dir, file, team, 2);
            break;
        case 1:
        case 3:
            file = skyPilots_WingmanFiles[gPlayers[2].character];
            skyPilots_WingmanInit(obj, dir, file, team, 2);
            break;
    }
}

// Sets up the fourth player as a pilot or a wingman.
void skyPilots_Player4Init(omObjData *obj) {
    u32 group = gPlayers[3].group;
    s32 file = skyPilots_PilotFiles[gPlayers[3].character];
    s32 dir = 0x2C0000;
    s32 team = (group >> 1) & 1;

    switch (group) {
        case 0:
        case 2:
            skyPilots_PilotInit(obj, dir, file, team, 3);
            break;
        case 1:
        case 3:
            file = skyPilots_WingmanFiles[gPlayers[3].character];
            skyPilots_WingmanInit(obj, dir, file, team, 3);
            break;
    }
}
