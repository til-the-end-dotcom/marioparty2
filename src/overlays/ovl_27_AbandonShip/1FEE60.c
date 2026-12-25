/*
 * Abandon Ship, everyone for themselves: the rules, the ship and the sea.
 * The ship hits a rock and sinks while each player climbs a mast. The first player at the top wins; chance decides
 * between two at the same time. abandonShip_Phase has the steps of the opening (rock, break, barrel), then the ship
 * sinks until somebody wins or all are in the water.
 * Objects: rock, deck, four masts with spars and coins, waves, two dolphins that fetch swimmers, jumping fish,
 * background. The players are in 2032A0.c.
 */
#include "common.h"
#include "game/careffect.h"
#include "overlays/ovl_27.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define ABSF(x) (((x) > 0.0f) ? (x) : (0.0f - (x)))

/* work[1] of a dolphin */
enum { DOLPHIN_WAIT, DOLPHIN_FETCH_OUTER, DOLPHIN_FETCH_INNER, DOLPHIN_PICK_UP, DOLPHIN_CARRY };

/* place of a vertex in the grid of the sea */
typedef struct WavePoint {
    /* 0x00 */ s16 isMoving;
    /* 0x02 */ s16 column;
    /* 0x04 */ s16 row;
} WavePoint; // sizeof 0x6

extern s32 abandonShip_TimeLimit;
extern s8 abandonShip_DolphinNum;
extern s8 abandonShip_FishNum;
extern s32 abandonShip_PlayTimer;
extern u32 abandonShip_EndTimer;
extern s32 abandonShip_TimeLeft;
extern s32 abandonShip_IntroTimer;
extern s8 abandonShip_IsStartShown;
extern s8 abandonShip_IsResultShown;
extern s8 abandonShip_ExitState;
extern s8 abandonShip_IsFinishShown;
extern f32 abandonShip_DolphinBlend[2]; // 0 to 1: from the old direction to the new one
extern f32 abandonShip_FishJumpY[];
extern s8 abandonShip_SparPlaces[][MAST_SPAR_NUM];
extern u16 abandonShip_WaveTime;
extern f32 abandonShip_SeaScrollX;
extern f32 abandonShip_SeaScrollY;
extern s8 abandonShip_RockShakeDir;
extern f32 abandonShip_BarrelAngle;
extern s8 abandonShip_IsDeckUnder;
extern s16 abandonShip_WindSound;
extern omObjData *abandonShip_DolphinGoalObj[2];
extern omObjData *abandonShip_DolphinPlayerObj[4];
extern s16 abandonShip_DolphinTimer[2];
extern Vec abandonShip_DolphinGoal[2];
extern Vec abandonShip_DolphinPos;
extern Vec abandonShip_DolphinDir;
extern s8 abandonShip_FishTimer[2][2]; // [0]: frames of the jump of each fish, [1]: frames until it jumps back
extern s8 abandonShip_FishStep[2][2]; // [0]: jumps that each fish has done, [1]: side that it jumps to
extern f32 abandonShip_SwayAngle;
extern Vec abandonShip_BackPos;
extern Vec abandonShip_BackGoal;
extern Vec abandonShip_BackDir;
extern s16 abandonShip_RockTimer;
extern s8 abandonShip_MastState[MAST_NUM];
extern s8 abandonShip_MastCoinNum[MAST_NUM];
extern s8 abandonShip_MastInitNo;
extern s16 abandonShip_MastModel;
extern s16 abandonShip_SparModel;
extern s16 abandonShip_BackSprite;
extern s16 abandonShip_SwaySprite1;
extern s16 abandonShip_SwaySprite2;
extern WavePoint *abandonShip_WavePoints;
extern u32 abandonShip_SeaSize[2];
extern Vec abandonShip_BarrelPos; // the barrel that falls over the deck
extern s16 abandonShip_MastSprite[MAST_NUM];

int abs(int);
void abandonShip_FishInit(omObjData *);
void abandonShip_DolphinInit(omObjData *);
void abandonShip_GameMain(omObjData *obj);
void abandonShip_CameraInit(void);
void abandonShip_StageCreate(void);
void abandonShip_DolphinCreate(void);
void abandonShip_FishCreate(void);
void abandonShip_DolphinMain(omObjData *obj);
void abandonShip_FishMain(omObjData *obj);
void abandonShip_DeckInit(omObjData *obj);
void abandonShip_BackgroundInit(omObjData *obj);
void abandonShip_RockInit(omObjData *obj);
void abandonShip_SeaInit(omObjData *obj);
void abandonShip_MastInit(omObjData *obj);
void abandonShip_BackgroundMain(omObjData *obj);
void abandonShip_SeaMain(omObjData *obj);
void abandonShip_SeaVtxFind(s16 modelId);
void abandonShip_SeaVtxMove(s16 modelId, s32 angle);
void abandonShip_NumberSort(s16 *values, u16 count);
void abandonShip_RockMain(omObjData *obj);
void abandonShip_DeckMain(omObjData *obj);
void abandonShip_DeckSink(omObjData *obj);
void abandonShip_MastMain(omObjData *obj);
void abandonShip_MastSink(omObjData *obj);

/* sets up the game */
void abandonShip_OvlEntry(void) {
    omObjData *obj;

    Hu3DAnimInit(0x20);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(0x20, 0);
    omSysObjInit();
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omSetStatBit(omAddObj(1, 0, 0, -1, abandonShip_GameMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj = omAddObj(32730, 0, 0, -1, omOutView);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgPlayStatInitSet();
    HmfLightColorSet(1, 64, 64, 64);
    abandonShip_CameraInit();
    omOutView(obj);
    abandonShip_PlayerCreate();
    abandonShip_StageCreate();
    abandonShip_DolphinCreate();
    abandonShip_FishCreate();
    Hu3DBGColorSet(0x28, 0x2B, 0x82);
    InitFadeIn(0, 16);
}

/* places the camera */
void abandonShip_CameraInit(void) {
    s32 camIndex;

    Center.x = 0.0f;
    Center.y = 200.0f;
    Center.z = -250.0f;
    CRot.x = -10.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2500.0f;
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(camIndex, 30.0f, 80.0f, 8000.0f);
}

/* course of the minigame */
void abandonShip_GameMain(omObjData *obj) {
    switch (abandonShip_ExitState) {
        case 0:
            if (omSysExitReq == 1) {
                HuAudFXStopAll();
                HuAudSeqFadeOut(40);
                InitFadeOut(0, 20);
                abandonShip_ExitState = 1;
            }
            break;
        case 1:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
                abandonShip_ExitState = 2;
            }
            break;
    }
    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case 0:
            if (abandonShip_IntroTimer == 16) {
                abandonShip_WindSound = HuAudFXPlay(0x4A2);
            }
            abandonShip_IntroTimer++;
            if (abandonShip_Phase == SHIP_READY) {
                if (abandonShip_IsStartShown == 0) {
                    HuAudFXFadeOut(abandonShip_WindSound, 30);
                    GMesCreate(GMES_MES_START_A);
                    abandonShip_IsStartShown++;
                }
                if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                    abandonShip_IntroTimer = 0;
                    abandonShip_Phase = SHIP_SINK;
                    MgPlayStatGameSet();
                }
            }
            break;
        case 1:
            if (abandonShip_PlayTimer == 0) {
                GMesCreate(GMES_MES_TIMER, abandonShip_TimeLimit, 160, 32);
                if (GMesStatGet() != 0) {
                    GMesStatGet();
                }
            } else if (abandonShip_PlayTimer == abandonShip_TimeLimit * 30) {
                MgPlayStatFinishSet();
            }
            if (omPauseChk() + omAllPauseF == 0) {
                abandonShip_TimeLeft = (abandonShip_TimeLimit * 30 - abandonShip_PlayTimer) / 30;
                abandonShip_PlayTimer++;
            }
            if (abandonShip_TimeLeft < 0) {
                MgPlayStatFinishSet();
            } else {
                GMesTimerValueSet(abandonShip_TimeLeft);
            }
            break;
        case 2:
            if (abandonShip_EndTimer == 0) {
                HuAudSeqFadeOut(40);
                MgSeStopAll();
                GMesTimerEnd();
                if (abandonShip_IsFinishShown == 0) {
                    GMesCreate(GMES_MES_FINISH_A);
                    abandonShip_IsFinishShown = 1;
                }
            } else if (abandonShip_EndTimer >= 10) {
                if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                    if (_CheckFlag(FLAG_COASTER) == 0) {
                        if (abandonShip_IsResultShown == 0) {
                            if (abandonShip_Result == ABANDON_NOBODY) {
                                PlayMusic(0x57);
                                GMesCreate(GMES_MES_DRAW);
                                abandonShip_IsResultShown = 1;
                            } else if (abandonShip_CameraState == 2) {
                                GMesPosSet(GMesCreate(GMES_MES_WINNER, gPlayers[abandonShip_Leader].character), 160.0f, 160.0f);
                                abandonShip_IsResultShown = 1;
                            }
                        }
                    } else if (abandonShip_EndTimer == 90) {
                        InitFadeOut(0, 20);
                        MgPlayStatExitSet();
                    }
                }
                if (abandonShip_IsResultShown == 1) {
                    if (abandonShip_Result == ABANDON_NOBODY && abandonShip_IntroTimer == 120) {
                        InitFadeOut(0, 20);
                        MgPlayStatExitSet();
                    }
                    abandonShip_IntroTimer++;
                }
            }
            if (omPauseChk() + omAllPauseF == 0) {
                abandonShip_EndTimer++;
            }
            break;
        case 3:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
            }
            break;
    }
}

/* makes the two dolphins */
void abandonShip_DolphinCreate(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omSetStatBit(omAddObj(2, 2, 0, -1, abandonShip_DolphinInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
}

/* create a dolphin; one waits on each side */
void abandonShip_DolphinInit(omObjData *obj) {
    s32 dir = 0x80000;

    obj->func = abandonShip_DolphinMain;
    obj->work[0] = abandonShip_DolphinNum;
    obj->work[1] = 0;
    obj->model[0] = ModelRead(dir | 0xC4, 0x2BD);
    obj->model[1] = ModelRead(abandonShip_DolphinNum == 0 ? (dir | 0xC6) : (dir | 0xC8), 0x2BD);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    if (abandonShip_DolphinNum == 0) {
        obj->trans.x = -900.0f;
    } else {
        obj->trans.x = 900.0f;
    }
    obj->trans.y = -100.0f;
    obj->trans.z = 900.0f;
    abandonShip_DolphinNum++;
}

/* a dolphin fetches a player who is in the water */
void abandonShip_DolphinMain(omObjData *obj) {
    s32 i;
    omObjData *player;
    f32 moveX;
    f32 moveZ;
    s8 mast = 0;

    switch (abandonShip_Phase) {
        case SHIP_SINK:
        case SHIP_FINISH:
        case SHIP_RESULT:
        case SHIP_WINNER:
            if (omPauseChk() + omAllPauseF == 0) {
                obj->trans.y = abandonShip_SeaHeight / 2.0f + 0.0f - 100.0f;
            }
            Hu3DModelVtxBlend(obj->model[0], obj->model[1], abandonShip_DolphinBlend[obj->work[0]]);
            if (obj->work[1] == DOLPHIN_WAIT) {
                for (i = 0; i < 4; i++) {
                    if (MgPlayerObjs[i]->work[0] == 0) {
                        abandonShip_DolphinPlayerObj[0] = MgPlayerObjs[i];
                    } else if (MgPlayerObjs[i]->work[0] == 3) {
                        abandonShip_DolphinPlayerObj[1] = MgPlayerObjs[i];
                    } else if (MgPlayerObjs[i]->work[0] == 1) {
                        abandonShip_DolphinPlayerObj[2] = MgPlayerObjs[i];
                    } else {
                        abandonShip_DolphinPlayerObj[3] = MgPlayerObjs[i];
                    }
                }
                for (i = 0; i < 4; i++) {
                    player = abandonShip_DolphinPlayerObj[i];
                    if (player->work[1] == CLIMBER_SWIM) {
                        if (player->work[0] < 2 && obj->work[0] == 1) {
                            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                            if (player->work[0] == 0) {
                                obj->work[1] = DOLPHIN_FETCH_OUTER;
                            } else if (player->work[0] == 1) {
                                obj->work[1] = DOLPHIN_FETCH_INNER;
                            }
                            if (player->work[2] != 0) {
                                abandonShip_DolphinGoal[obj->work[0]].x = player->trans.x + 200.0f;
                            } else {
                                abandonShip_DolphinGoal[obj->work[0]].x = player->trans.x;
                            }
                            abandonShip_DolphinGoal[obj->work[0]].y = player->trans.y;
                            abandonShip_DolphinGoal[obj->work[0]].z = player->trans.z - 50.0f;
                            break;
                        } else if (player->work[0] >= 2 && obj->work[0] == 0) {
                            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                            if (player->work[0] == 3) {
                                obj->work[1] = DOLPHIN_FETCH_OUTER;
                            } else if (player->work[0] == 2) {
                                obj->work[1] = DOLPHIN_FETCH_INNER;
                            }
                            if (player->work[2] == 0) {
                                abandonShip_DolphinGoal[obj->work[0]].x = player->trans.x - 200.0f;
                            } else {
                                abandonShip_DolphinGoal[obj->work[0]].x = player->trans.x;
                            }
                            abandonShip_DolphinGoal[obj->work[0]].y = player->trans.y;
                            abandonShip_DolphinGoal[obj->work[0]].z = player->trans.z - 50.0f;
                            break;
                        }
                    }
                }
            } else if (obj->work[1] == DOLPHIN_FETCH_OUTER || obj->work[1] == DOLPHIN_FETCH_INNER) {
                if (obj->work[0] == 0) {
                abandonShip_DolphinPos.x = -900.0f;
            } else {
                abandonShip_DolphinPos.x = 900.0f;
            }
                abandonShip_DolphinPos.y = -100.0f;
                abandonShip_DolphinPos.z = 900.0f;
                abandonShip_DirectionGet(&abandonShip_DolphinDir, &abandonShip_DolphinPos, &abandonShip_DolphinGoal[obj->work[0]]);
                if (omPauseChk() + omAllPauseF == 0) {
                    obj->trans.x += abandonShip_DolphinDir.x * 13.0f;
                    obj->trans.z += abandonShip_DolphinDir.z * 13.0f;
                }
                if (obj->work[0] == 0) {
                    if (obj->work[1] == DOLPHIN_FETCH_OUTER) {
                        mast = 3;
                    } else if (obj->work[1] == DOLPHIN_FETCH_INNER) {
                        mast = 2;
                    }
                } else if (obj->work[0] == 1) {
                    if (obj->work[1] == DOLPHIN_FETCH_OUTER) {
                        mast = 0;
                    } else if (obj->work[1] == DOLPHIN_FETCH_INNER) {
                        mast = 1;
                    }
                }
                for (i = 0; i < 4; i++) {
                    abandonShip_DolphinGoalObj[obj->work[0]] = MgPlayerObjs[i];
                    if (abandonShip_DolphinGoalObj[obj->work[0]]->work[0] == mast) {
                        break;
                    }
                }
                if ((obj->work[0] == 0 && obj->trans.x >= abandonShip_DolphinGoal[0].x)
                    || (obj->work[0] == 1 && obj->trans.x <= abandonShip_DolphinGoal[1].x)) {
                    obj->trans.z = abandonShip_DolphinGoal[obj->work[0]].z;
                    obj->work[1] = DOLPHIN_PICK_UP;
                    abandonShip_DolphinGoalObj[obj->work[0]]->work[1] = CLIMBER_FETCHED;
                }
            } else {
                if (obj->work[1] == DOLPHIN_PICK_UP) {
                    if (abandonShip_DolphinTimer[obj->work[0]] < 15) {
                        if (omPauseChk() + omAllPauseF == 0) {
                            abandonShip_DolphinBlend[obj->work[0]] -= 0.1f;
                        }
                        if (abandonShip_DolphinBlend[obj->work[0]] < 0.0f) {
                            abandonShip_DolphinBlend[obj->work[0]] = 0.0f;
                        }
                        if (omPauseChk() + omAllPauseF == 0) {
                            abandonShip_DolphinTimer[obj->work[0]]++;
                        }
                    } else {
                        obj->work[1] = DOLPHIN_CARRY;
                        abandonShip_DolphinTimer[obj->work[0]] = 0;
                    }
                } else if (obj->work[1] == DOLPHIN_CARRY) {
                    abandonShip_DolphinPos.x = obj->trans.x;
                    abandonShip_DolphinPos.y = obj->trans.y;
                    abandonShip_DolphinPos.z = obj->trans.z;
                    if (obj->work[0] == 0) {
                        abandonShip_DolphinGoal[0].x = -900.0f;
                    } else if (obj->work[0] == 1) {
                        abandonShip_DolphinGoal[1].x = 900.0f;
                    }
                    abandonShip_DolphinGoal[obj->work[0]].y = -100.0f;
                    abandonShip_DolphinGoal[obj->work[0]].z = 900.0f;
                    abandonShip_DirectionGet(&abandonShip_DolphinDir, &abandonShip_DolphinPos, &abandonShip_DolphinGoal[obj->work[0]]);
                    if (omPauseChk() + omAllPauseF == 0) {
                        moveX = abandonShip_DolphinDir.x * 13.0f;
                        moveZ = abandonShip_DolphinDir.z * 13.0f;
                        obj->trans.x += moveX;
                        obj->trans.z += moveZ;
                        abandonShip_DolphinGoalObj[obj->work[0]]->trans.x += moveX;
                        abandonShip_DolphinGoalObj[obj->work[0]]->trans.z += moveZ;
                    }
                    if ((obj->work[0] == 0 && obj->trans.x <= -900.0f)
                        || (obj->work[0] == 1 && obj->trans.x >= 900.0f)) {
                        obj->work[1] = DOLPHIN_WAIT;
                        abandonShip_DolphinGoalObj[obj->work[0]]->work[1] = CLIMBER_GONE;
                        abandonShip_DolphinBlend[obj->work[0]] = 1.0f;
                    }
                } else {
                    return;
                }
                if (omPauseChk() + omAllPauseF == 0) {
                    abandonShip_DolphinGoalObj[obj->work[0]]->trans.y -= 10.0f;
                }
                if (abandonShip_DolphinGoalObj[obj->work[0]]->trans.y < obj->trans.y) {
                    abandonShip_DolphinGoalObj[obj->work[0]]->trans.y = obj->trans.y;
                }
            }
            break;
    }
}

/* makes the two fish */
void abandonShip_FishCreate(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omAddObj(2, 2, 2, -1, abandonShip_FishInit);
    }
}

/* create a jumping fish */
void abandonShip_FishInit(omObjData *obj) {
    s32 charDir = 0x80000;
    s32 dir = 0x370000;

    obj->func = abandonShip_FishMain;
    obj->work[0] = abandonShip_FishNum;
    obj->work[1] = 0;
    obj->model[0] = ModelRead(charDir | 0xCB, 0x2BD);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.x = 90.0f;
    obj->rot.y = 270.0f;
    obj->rot.z = 180.0f;
    if (abandonShip_FishNum == 0) {
        obj->trans.x = -20.0f;
    } else {
        obj->trans.x = 700.0f;
    }
    obj->trans.y = 0.0f;
    obj->trans.z = 100.0f;
    obj->model[1] = ModelRead(dir | 8, 0x2BD);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z + 50.0f);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    MotionRead(obj, 0, charDir | 0xCB);
    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 30, 2);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
    abandonShip_FishNum++;
}

/* a fish jumps from one side to the other and makes a splash */
void abandonShip_FishMain(omObjData *obj) {
    s32 i;
    f32 ratio;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    Vec2f head;
    Vec2f screen;
    Vec pos;

    switch (abandonShip_Phase) {
        case SHIP_SINK:
        case SHIP_FINISH:
        case SHIP_RESULT:
        case SHIP_WINNER:
            if (abandonShip_FishStep[0][obj->work[0]] < 4 && abandonShip_DeckHeight <= abandonShip_FishJumpY[abandonShip_FishStep[0][obj->work[0]]]) {
                obj->work[1] = 1;
                abandonShip_FishStep[0][obj->work[0]]++;
            }
            if (obj->work[1] != 0) {
                ratio = abandonShip_FishTimer[0][obj->work[0]] / 30.0f;
                if (abandonShip_FishTimer[0][obj->work[0]] < 15
                    || (abandonShip_FishTimer[0][obj->work[0]] >= 30 && abandonShip_FishTimer[0][obj->work[0]] < 45)) {
                    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
                } else {
                    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DMotionTimeSet(obj->model[1], 0.0f);
                }
                y = abandonShip_SeaHeight / 2.0f + 0.0f;
                if (abandonShip_FishTimer[0][obj->work[0]] == 0) {
                    if (abandonShip_FishStep[1][obj->work[0]] == 0) {
                        x = obj->work[0] == 0 ? -20.0f : 700.0f;
                    } else {
                        x = obj->work[0] == 0 ? -720.0f : 0.0f;
                    }
                    Hu3DModelPosSet(obj->model[1], x, y, obj->trans.z + 50.0f);
                } else if (abandonShip_FishTimer[0][obj->work[0]] == 30) {
                    if (abandonShip_FishStep[1][obj->work[0]] == 0) {
                        x = obj->work[0] == 0 ? -820.0f : -100.0f;
                    } else {
                        x = obj->work[0] == 0 ? 80.0f : 800.0f;
                    }
                    Hu3DModelPosSet(obj->model[1], x, y, obj->trans.z + 50.0f);
                }
                if (abandonShip_FishTimer[0][obj->work[0]] >= 55) {
                    abandonShip_FishTimer[0][obj->work[0]] = 0;
                    if (abandonShip_FishStep[1][obj->work[0]] == 0) {
                        obj->rot.x = 90.0f;
                        obj->rot.y = 90.0f;
                        obj->rot.z = 180.0f;
                        if (obj->work[0] == 0) {
                            obj->trans.x = -720.0f;
                        } else {
                            obj->trans.x = 0.0f;
                        }
                    } else {
                        obj->rot.x = 90.0f;
                        obj->rot.y = 270.0f;
                        obj->rot.z = 180.0f;
                        if (obj->work[0] == 0) {
                            obj->trans.x = -20.0f;
                        } else {
                            obj->trans.x = 700.0f;
                        }
                    }
                    obj->trans.y = 0.0f;
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    obj->work[1] = 0;
                    abandonShip_FishStep[1][obj->work[0]] ^= 1;
                } else {
                    if (abandonShip_FishTimer[0][obj->work[0]] <= 30) {
                        if (abandonShip_FishTimer[1][obj->work[0]] == 0) {
                            if (abandonShip_FishStep[1][obj->work[0]] == 0) {
                                obj->trans.x -= 23.333334f;
                                obj->rot.z = ratio * 180.0f + 180.0f;
                            } else {
                                obj->trans.x += 23.333334f;
                                obj->rot.z = 180.0f - ratio * 180.0f;
                            }
                            obj->trans.y = sindf(ratio * 180.0f) * 750.0f + 0.0f;
                        }
                        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                    } else {
                        if (abandonShip_FishStep[1][obj->work[0]] == 0) {
                            obj->trans.x -= 10.0f;
                        } else {
                            obj->trans.x += 10.0f;
                        }
                        obj->trans.y -= 30.0f;
                    }
                    if (abandonShip_FishTimer[0][obj->work[0]] == 1) {
                        abandonShip_FishTimer[1][obj->work[0]]++;
                        if (abandonShip_FishTimer[1][obj->work[0]] > 8) {
                            abandonShip_FishTimer[1][obj->work[0]] = 0;
                            if (obj->work[0] == 0) {
                                HuAudFXPlay(0x282);
                            }
                        }
                    }
                    if (abandonShip_FishTimer[1][obj->work[0]] == 0) {
                        abandonShip_FishTimer[0][obj->work[0]]++;
                    }
                }
                for (i = 0; i < 4; i++) {
                    if (MgPlayerObjs[i]->work[1] < CLIMBER_SWIM) {
                        if (abandonShip_FishStep[1][obj->work[0]] == 0) {
                            head.x = obj->trans.x - sindf(obj->rot.z + 45.0f) * 100.0f;
                            head.y = cosdf(obj->rot.z + 45.0f) * 100.0f + obj->trans.y;
                        } else {
                            head.x = obj->trans.x - sindf(obj->rot.z - 45.0f) * 100.0f;
                            head.y = cosdf(obj->rot.z - 45.0f) * 100.0f + obj->trans.y;
                        }
                        dx = MgPlayerObjs[i]->trans.x + 50.0f - head.x;
                        dy = MgPlayerObjs[i]->trans.y + 50.0f - head.y;
                        if (kmc_sqrtf(dx * dx + dy * dy) < 170.0f) {
                            pos.x = obj->trans.x;
                            pos.y = obj->trans.y;
                            pos.z = obj->trans.z;
                            Hu3DCam3DToScreen(0, &pos, &screen);
                            if (screen.y < 100.0f) {
                                if (MgPlayerObjs[i]->work[3] != 2) {
                                    CharFXPlayPlayer(0x111, i);
                                }
                                MgPlayerObjs[i]->work[3] = 2;
                            }
                        }
                    }
                }
            }
            break;
    }
}

/* makes the ship, the sea, the rock and the masts */
void abandonShip_StageCreate(void) {
    s32 i;

    abandonShip_MastModel = ModelRead(0x370003, 0x2AD);
    abandonShip_SparModel = ModelRead(0x370006, 0x2AD);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 6, 0, -1, abandonShip_DeckInit);
    omSetStatBit(MgFloorObjs[0], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omAddObj(1, 0, 0, -1, abandonShip_BackgroundInit);
    omAddObj(1, 1, 0, -1, abandonShip_RockInit);
    omSetStatBit(omAddObj(1, 2, 0, -1, abandonShip_SeaInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    abandonShip_Layout = (rand8() * 3) >> 8;
    for (i = 0; i < MAST_NUM; i++) {
        abandonShip_MastObjs[i] = omAddObj(1, 15, 0, -1, abandonShip_MastInit);
    }
}

/* create the background sprites */
void abandonShip_BackgroundInit(omObjData *obj) {
    Vec pos;
    Vec2f screen;

    obj->func = abandonShip_BackgroundMain;
    abandonShip_BackSprite = InitEspriteSlot(espFileLoad(0x37000B), 0, 1);
    SprAttrSet(abandonShip_BackSprite, 0, HUSPR_ATTR_BACK);
    pos.x = 0.0f;
    pos.y = 400.0f;
    pos.z = -7700.0f;
    Hu3DCam3DToScreen(0, &pos, &screen);
    espPosSet(abandonShip_BackSprite, screen.x, screen.y);
    abandonShip_SwaySprite1 = InitEspriteSlot(espFileLoad(0x370009), 0, 1);
    SprAttrSet(abandonShip_SwaySprite1, 0, HUSPR_ATTR_BACK);
    espPosSet(abandonShip_SwaySprite1, 90, 30);
    espScaleSet(abandonShip_SwaySprite1, 0.5f, 0.5f);
    abandonShip_SwaySprite2 = InitEspriteSlot(espFileLoad(0x37000A), 0, 1);
    SprAttrSet(abandonShip_SwaySprite2, 0, HUSPR_ATTR_BACK);
    espPosSet(abandonShip_SwaySprite1, 80, 40);
    espScaleSet(abandonShip_SwaySprite2, 0.5f, 0.5f);
}

/* move the background sprites */
void abandonShip_BackgroundMain(omObjData *obj) {
    Vec2f screen;

    switch (abandonShip_Phase) {
        case SHIP_SAIL:
        case SHIP_HIT_ROCK:
            abandonShip_BackPos.x = 0.0f;
            abandonShip_BackPos.y = 400.0f;
            abandonShip_BackPos.z = -7700.0f;
            break;
        default:
            if (abandonShip_CameraState == 0) {
                abandonShip_BackPos.x = 0.0f;
                abandonShip_BackPos.y = -200.0f;
                abandonShip_BackPos.z = -7700.0f;
            } else {
                if (MgPlayerObjs[abandonShip_Leader]->work[0] == 0) {
                    abandonShip_BackGoal.x = 750.0f;
                } else if (MgPlayerObjs[abandonShip_Leader]->work[0] == 3) {
                    abandonShip_BackGoal.x = -750.0f;
                } else {
                    abandonShip_BackGoal.x = 0.0f;
                }
                abandonShip_BackGoal.y = -900.0f - MgPlayerObjs[abandonShip_Leader]->trans.y * 2.9f;
                abandonShip_BackGoal.z = -18000.0f;
                abandonShip_DirectionGet(&abandonShip_BackDir, &abandonShip_BackPos, &abandonShip_BackGoal);
                abandonShip_BackPos.x += abandonShip_BackDir.x * 200.0f;
                if (MgPlayerObjs[abandonShip_Leader]->work[0] == 0) {
                    if (abandonShip_BackPos.x > abandonShip_BackGoal.x) {
                        abandonShip_BackPos.x = abandonShip_BackGoal.x;
                    }
                } else if (MgPlayerObjs[abandonShip_Leader]->work[0] == 3) {
                    if (abandonShip_BackPos.x < abandonShip_BackGoal.x) {
                        abandonShip_BackPos.x = abandonShip_BackGoal.x;
                    }
                }
                abandonShip_BackPos.y += abandonShip_BackDir.y * 200.0f;
                if (abandonShip_BackPos.y < abandonShip_BackGoal.y) {
                    abandonShip_BackPos.y = abandonShip_BackGoal.y;
                }
                abandonShip_BackPos.z += abandonShip_BackDir.z * 200.0f;
                if (abandonShip_BackPos.z < abandonShip_BackGoal.z) {
                    abandonShip_BackPos.z = abandonShip_BackGoal.z;
                }
            }
            break;
    }
    Hu3DCam3DToScreen(0, &abandonShip_BackPos, &screen);
    espPosSet(abandonShip_BackSprite, screen.x, screen.y);
    espPosSet(abandonShip_SwaySprite1, sindf(abandonShip_SwayAngle) * 15.0f + 90.0f, 30);
    espPosSet(abandonShip_SwaySprite2, 80.0f - sindf(abandonShip_SwayAngle) * 15.0f, 40);
    abandonShip_SwayAngle += 1.0f;
    if (abandonShip_SwayAngle >= 180.0f) {
        abandonShip_SwayAngle = 0.0f;
    }
}

/* create the sea */
void abandonShip_SeaInit(omObjData *obj) {
    obj->func = abandonShip_SeaMain;
    obj->model[0] = ModelRead(0x370004, 0x2A9);
    obj->scale.x = 1.5f;
    obj->scale.y = obj->scale.z = 1.0f;
    obj->trans.x = 100.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    obj->model[1] = ModelRead(0x370005, 0x2B9);
    Hu3DModelPosSet(obj->model[1], 600.0f, 0.0f, -200.0f);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    abandonShip_SeaVtxFind(obj->model[0]);
}

/* one step of the sea */
void abandonShip_SeaMain(omObjData *obj) {
    abandonShip_SeaVtxMove(obj->model[0], abandonShip_WaveTime % 361);
    if (omPauseChk() + omAllPauseF == 0) {
        abandonShip_WaveTime++;
        abandonShip_SeaScrollX += 0.3f;
        abandonShip_SeaScrollY += 0.3f;
    }
    if (abandonShip_Phase == SHIP_BREAK) {
        obj->trans.y = 0.0f;
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

/* find the column and the row of every vertex of the sea */
void abandonShip_SeaVtxFind(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *vtx = hmf->vtx;
    s16 rowNum = 0;
    s16 columnNum = 0;
    s16 i;
    s16 j;
    s16 count = hmf->vtxNum;
    s16 columns[32];
    s16 rows[32];

    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < columnNum; j++) {
            if (columns[j] == vtx->ob[0]) {
                break;
            }
        }
        if (j >= columnNum) {
            columns[columnNum] = vtx->ob[0];
            columnNum++;
        }
        for (j = 0; j < rowNum; j++) {
            if (rows[j] == vtx->ob[2]) {
                break;
            }
        }
        if (j >= rowNum) {
            rows[rowNum] = vtx->ob[2];
            rowNum++;
        }
    }
    abandonShip_NumberSort(columns, columnNum);
    abandonShip_NumberSort(rows, rowNum);
    abandonShip_WavePoints = HuMemAllocTag(count * sizeof(WavePoint), OM_OBJ_TAG);
    for (i = 0; i < count; i++) {
        abandonShip_WavePoints[i].isMoving = 1;
    }
    vtx = hmf->vtx;
    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < columnNum; j++) {
            if (columns[j] == vtx->ob[0]) {
                break;
            }
        }
        if (j >= columnNum) {
            j = columnNum - 1;
        }
        abandonShip_WavePoints[i].column = j;
        if (j == 0 || j == columnNum - 1) {
            abandonShip_WavePoints[i].isMoving = 0;
        }
    }
    vtx = hmf->vtx;
    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < rowNum; j++) {
            if (rows[j] == vtx->ob[2]) {
                break;
            }
        }
        if (j >= rowNum) {
            j = rowNum - 1;
        }
        abandonShip_WavePoints[i].row = j;
        if (j == 0 || j == rowNum - 1) {
            abandonShip_WavePoints[i].isMoving = 0;
        }
    }
    abandonShip_SeaSize[0] = abs(columns[0] - columns[1]);
    abandonShip_SeaSize[1] = abs(rows[0] - rows[1]);
}

/* move the waves of the sea */
void abandonShip_SeaVtxMove(s16 modelId, s32 angle) {
    u16 isStart = 0;
    HmfData *hmf = HmfModelData[modelId].hmf;
    WavePoint *point = abandonShip_WavePoints;
    Vtx_t *src = hmf->vtx;
    Vtx_t *dst = (Vtx_t *)hmf->vtxBuf[Hu3DBufNo];
    u16 count = hmf->vtxNum;
    u16 i;
    f32 waveX = sindf(angle);
    f32 waveY = sindf(angle * 2);
    f32 sizeX;
    f32 sizeY;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; without it, 3 plain rewrites do not match either.
    // Mark accepted this one for the review.
    Vtx_t vtx;

    sindf(angle);
    sizeX = abandonShip_SeaSize[0] / 6 * HmfModelData[modelId].scale.x;
    sizeY = abandonShip_SeaSize[0] / 10 * HmfModelData[modelId].scale.y;
    if (angle == 0) {
        isStart++;
    }
    for (i = 0; i < count; i++, point++) {
        if (point->isMoving != 0) {
            if (point->row & 1) {
                dst->ob[0] = src->ob[0] + waveX * sizeX;
            } else {
                dst->ob[0] = src->ob[0] - waveX * sizeX;
            }
            if (isStart & 1) {
                if ((point->column & 1) && (point->row & 1)) {
                    dst->ob[1] = src->ob[1] + waveY * sizeY;
                } else if ((point->column + point->row) & 1) {
                    dst->ob[1] = src->ob[1] - waveY * sizeY;
                } else {
                    dst->ob[1] = src->ob[1];
                }
            } else {
                if (!(point->column & 1) && !(point->row & 1)) {
                    dst->ob[1] = src->ob[1] + waveY * sizeY;
                } else if ((point->column & 1) && (point->row & 1)) {
                    dst->ob[1] = src->ob[1] - waveY * sizeY;
                } else {
                    dst->ob[1] = src->ob[1];
                }
            }
            if (omPauseChk() + omAllPauseF == 0) {
                abandonShip_SeaHeight = dst->ob[1];
            }
        } else {
            dst->ob[0] = src->ob[0];
            dst->ob[1] = src->ob[1];
            dst->ob[2] = src->ob[2];
        }
        src++;
        dst++;
    }
}

/* sort the numbers, smallest first */
void abandonShip_NumberSort(s16 *values, u16 count) {
    s32 i;
    s32 j;
    s16 temp;

    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (values[i] > values[j]) {
                temp = values[i];
                values[i] = values[j];
                values[j] = temp;
            }
        }
    }
}

/* create the rock */
void abandonShip_RockInit(omObjData *obj) {
    obj->func = abandonShip_RockMain;
    obj->model[0] = ModelRead(0x370000, 0x2B9);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->trans.x = -1000.0f;
    obj->trans.y = -120.0f;
    obj->trans.z = -500.0f;
}

/* shake the camera */
void abandonShip_CameraShake(s8 *isUp) {
    if (*isUp == 0) {
        Center.y += 20.0f;
    } else {
        Center.y -= 20.0f;
    }
    *isUp ^= 1;
}

/* the ship hits the rock */
void abandonShip_RockMain(omObjData *obj) {
    switch (abandonShip_Phase) {
        case SHIP_SAIL:
            obj->trans.x += 10.0f;
            if (obj->trans.x > -150.0f) {
                obj->trans.x = -150.0f;
                abandonShip_Phase = SHIP_HIT_ROCK;
            }
            obj->trans.y = abandonShip_SeaHeight + -120.0f;
            break;
        case SHIP_HIT_ROCK:
            if (abandonShip_RockTimer > 10) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                abandonShip_Phase = SHIP_BREAK;
            } else if (abandonShip_RockTimer == 0) {
                HuAudFXPlay(0x27D);
            }
            abandonShip_CameraShake(&abandonShip_RockShakeDir);
            abandonShip_RockTimer++;
            break;
        case SHIP_BREAK:
            CRot.x = -20.0f;
            Center.y = 250.0f;
            abandonShip_Phase = SHIP_BARREL;
            abandonShip_RockTimer = 0;
            HuAudFXPlay(0x280);
            PlayMusic(0x1E);
            break;
        case SHIP_BARREL:
            abandonShip_CameraShake(&abandonShip_RockShakeDir);
            break;
        case SHIP_READY:
        case SHIP_SINK:
            break;
    }
}

/* create the deck and the things on it */
void abandonShip_DeckInit(omObjData *obj) {
    s32 dir = 0x370000;
    u16 attr = 0x2B9;
    s32 i;
    s32 no;
    MgObjWork *work;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    MgObjFlagSet(obj, 2, 5.0f);
    obj->func = abandonShip_DeckMain;
    obj->model[0] = ModelRead(0x370007, 0x2BD);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->trans.x = 0.0f;
    obj->trans.y = 5.0f;
    obj->trans.z = 0.0f;
    no = 1;
    for (i = 0; i < 1; i++) {
        obj->model[no] = ModelRead(dir | 2, attr | 4);
        Hu3DModelPosSet(obj->model[no], obj->trans.x - 650.0f, obj->trans.y + 40.0f, obj->trans.z + 30.0f);
        Hu3DModelRotSet(obj->model[no], 0.0f, 90.0f, 0.0f);
        no++;
    }
    for (i = 0; i < 4; i++) {
        obj->model[no] = ModelRead(dir | 1, attr | 4);
        if (i == 0) {
            Hu3DModelPosSet(obj->model[no], obj->trans.x + 580.0f + 180.0f, obj->trans.y, obj->trans.z - 280.0f);
        } else if (i == 3) {
            abandonShip_BarrelPos.x = obj->trans.x + 1000.0f;
            abandonShip_BarrelPos.y = obj->trans.y + 200.0f;
            abandonShip_BarrelPos.z = obj->trans.z + 500.0f;
            Hu3DModelPosSet(obj->model[no], abandonShip_BarrelPos.x, abandonShip_BarrelPos.y, abandonShip_BarrelPos.z);
            Hu3DModelRotSet(obj->model[no], 90.0f, 0.0f, 0.0f);
        } else {
            Hu3DModelPosSet(obj->model[no], obj->trans.x + 580.0f + i * 120.0f, obj->trans.y, obj->trans.z - 400.0f);
        }
        no++;
    }
}

/* one step of the deck; a barrel rolls over it before the ship sinks */
void abandonShip_DeckMain(omObjData *obj) {
    s32 i;

    switch (abandonShip_Phase) {
        case SHIP_HIT_ROCK:
            break;
        case SHIP_BREAK:
            for (i = 0; i < 6; i++) {
                Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, 0);
            }
            HuAudFXPlay(0x27E);
            break;
        case SHIP_BARREL:
            if (omPauseChk() + omAllPauseF == 0) {
                abandonShip_BarrelPos.x -= 30.0f;
                abandonShip_BarrelAngle += 20.0f;
            }
            Hu3DModelPosSet(obj->model[5], abandonShip_BarrelPos.x, abandonShip_BarrelPos.y, abandonShip_BarrelPos.z);
            Hu3DModelRotSet(obj->model[5], 90.0f, 0.0f, abandonShip_BarrelAngle);
            if (abandonShip_BarrelPos.x < -800.0f) {
                abandonShip_Phase = SHIP_READY;
            }
            break;
        case SHIP_READY:
            Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            break;
        case SHIP_SINK:
            abandonShip_DeckSink(obj);
            if (abandonShip_IsDeckUnder == 0 && obj->trans.y < -45.0f) {
                HuAudFXPlay(0x27F);
                abandonShip_IsDeckUnder = 1;
            }
            break;
        case SHIP_FINISH:
        case SHIP_RESULT:
            if (abandonShip_Result == ABANDON_NOBODY) {
                abandonShip_DeckSink(obj);
            }
            break;
    }
}

/* the deck sinks with the things on it */
void abandonShip_DeckSink(omObjData *obj) {
    s32 i;
    s32 no;

    if (omPauseChk() + omAllPauseF == 0) {
        obj->trans.y -= 7.5f;
    }
    no = 1;
    for (i = 0; i < 1; i++) {
        Hu3DModelPosSet(obj->model[no], obj->trans.x - 650.0f, obj->trans.y + 40.0f, obj->trans.z + 30.0f);
        no++;
    }
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            Hu3DModelPosSet(obj->model[no], obj->trans.x + 580.0f + 180.0f, obj->trans.y, obj->trans.z - 280.0f);
        } else if (i == 3) {
            abandonShip_BarrelPos.x = obj->trans.x + 1000.0f;
            abandonShip_BarrelPos.y = obj->trans.y + 200.0f;
            abandonShip_BarrelPos.z = obj->trans.z + 500.0f;
            Hu3DModelPosSet(obj->model[no], abandonShip_BarrelPos.x, abandonShip_BarrelPos.y, abandonShip_BarrelPos.z);
        } else {
            Hu3DModelPosSet(obj->model[no], obj->trans.x + 580.0f + i * 120.0f, obj->trans.y, obj->trans.z - 400.0f);
        }
        no++;
    }
}

/* clears the data of a mast */
void abandonShip_MastClear(MgItemWork *item) {
    item->lifeTime = 0;
    item->timer = 0;
    item->rotY = 0.0f;
    item->active = 0;
    item->unk44 = 0.1f;
    item->radius = 30.0f;
    item->height = 500.0f;
    item->speed = MgSpeedWalk;
    item->velY = 0.0f;
    item->unk4C = 0.5f;
    item->flags = 0;
    item->holdSpeedScale = 0.5f;
}

/* create a mast with its spars and coins */
void abandonShip_MastInit(omObjData *obj) {
    u16 attr = 0x2A9;
    MgItemWork *item;
    s32 i;
    s32 no;
    s16 light;

    obj->data = HuMemAllocTag(sizeof(MgItemWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgItemWork));
    item = obj->data;
    abandonShip_MastClear(item);
    obj->func = abandonShip_MastMain;
    obj->model[0] = Hu3DModelLink(abandonShip_MastModel);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->trans.x = abandonShip_MastX[abandonShip_MastInitNo];
    obj->trans.y = 5.0f;
    obj->trans.z = 0.0f;
    obj->work[0] = abandonShip_MastInitNo;
    no = 1;
    for (i = 0; i < MAST_SPAR_NUM; i++) {
        obj->model[no] = Hu3DModelLink(abandonShip_SparModel);
        abandonShip_SparY[i] = abandonShip_SparPlaces[abandonShip_Layout][i] * 145;
        Hu3DModelPosSet(obj->model[no], obj->trans.x, abandonShip_SparY[i], obj->trans.z);
        if (abandonShip_SparSides[abandonShip_Layout][i] == 1) {
            Hu3DModelScaleSet(obj->model[no], -1.0f, 1.0f, 1.0f);
            Hu3DModelFaceReverse(obj->model[no]);
            Hu3DModelRemakeStatic(obj->model[no]);
        }
        no++;
    }
    no = 9;
    for (i = 0; i < MAST_COIN_NUM; i++) {
        light = SprModelRead(14, attr, 8);
        obj->model[no] = HmfSprData[light].model;
        Hu3DModelScaleSet(obj->model[no], 2.0f, 2.0f, 2.0f);
        abandonShip_CoinPos[abandonShip_MastInitNo][i].y = abandonShip_SparY[abandonShip_CoinSpars[abandonShip_Layout][i]] - 100.0f;
        if (abandonShip_SparSides[abandonShip_Layout][abandonShip_CoinSpars[abandonShip_Layout][i]] == 0) {
            abandonShip_CoinPos[abandonShip_MastInitNo][i].x = obj->trans.x - 80.0f;
            Hu3DModelPosSet(obj->model[no], abandonShip_CoinPos[abandonShip_MastInitNo][i].x, abandonShip_CoinPos[abandonShip_MastInitNo][i].y, obj->trans.z);
        } else {
            abandonShip_CoinPos[abandonShip_MastInitNo][i].x = obj->trans.x + 80.0f;
            Hu3DModelPosSet(obj->model[no], abandonShip_CoinPos[abandonShip_MastInitNo][i].x, abandonShip_CoinPos[abandonShip_MastInitNo][i].y, obj->trans.z);
        }
        no++;
    }
    light = SprModelRead(20, attr, 8);
    obj->model[14] = HmfSprData[light].model;
    Hu3DModelAttrChange(obj->model[14], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HmfModelObjAttrSet(obj->model[14], 0x70000000, 0x70000000);
    Hu3DModelScaleSet(obj->model[14], 4.0f, 4.0f, 4.0f);
    Hu3DModelPosSet(obj->model[14], obj->trans.x, obj->trans.y, obj->trans.z);
    item->sprites[0] = light;
    HmfSprColorSet(item->sprites[0], 255, 255, 190);
    HmfSprAlphaSet(item->sprites[0], 240);
    abandonShip_MastSprite[abandonShip_MastInitNo] = InitEspriteSlot(espFileLoad(0x37000C), 0, 1);
    espScaleSet(abandonShip_MastSprite[abandonShip_MastInitNo], 1.0f, 1.0f);
    espDispOff(abandonShip_MastSprite[abandonShip_MastInitNo]);
    abandonShip_MastInitNo++;
}

/* a mast sinks and the player on it takes the coins */
void abandonShip_MastMain(omObjData *obj) {
    s32 i;
    s32 no;
    omObjData *player;
    MgPlayerData *data;
    MgItemWork *item;
    s32 star;

    switch (abandonShip_Phase) {
        case SHIP_BARREL:
            for (i = 0; i < 9; i++) {
                Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, 0);
            }
            for (i = 0; i < 4; i++) {
                if (MgPlayerObjs[i]->work[0] == obj->work[0]) {
                    data = MgPlayerObjs[i]->data;
                    obj->work[1] = data->playerNo;
                }
            }
            break;
        case SHIP_SINK:
            abandonShip_MastSink(obj);
            abandonShip_DeckHeight = obj->trans.y;
            player = MgPlayerObjs[obj->work[1]];
            if (player->work[0] == obj->work[0] && player->work[1] < CLIMBER_SWIM) {
                i = 9;
                star = 14;
                for (no = 0; no < MAST_COIN_NUM; no++) {
                    if (ABSF(player->trans.x - abandonShip_CoinPos[obj->work[0]][no].x) <= 70.0f
                        && ABSF(player->trans.y + 60.0f - abandonShip_CoinPos[obj->work[0]][no].y) <= 70.0f) {
                        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        if (no >= abandonShip_MastCoinNum[obj->work[0]]) {
                            abandonShip_MastCoinNum[obj->work[0]]++;
                            abandonShip_MastState[obj->work[0]] = 1;
                        }
                        Hu3DModelAttrChange(obj->model[star], HU3D_ATTR_DISPOFF, 0);
                        Hu3DModelPosSet(obj->model[star], abandonShip_CoinPos[obj->work[0]][no].x, abandonShip_CoinPos[obj->work[0]][no].y,
                                      obj->trans.z + 100.0f);
                        break;
                    }
                    i++;
                }
                item = obj->data;
                if (abandonShip_MastState[obj->work[0]] == 1) {
                    if (item->timer == 0) {
                        data = player->data;
                        gPlayers[data->playerNo].coins_mg++;
                        HuAudFXPlayPlayerChecked(9, data->playerNo);
                    }
                    HmfSprFrameSet(item->sprites[0], item->timer % 8);
                    item->timer++;
                    if (item->timer >= 8) {
                        item->timer = 0;
                        abandonShip_MastState[obj->work[0]] = 0;
                    }
                }
            }
            if (obj->trans.y < -4400.0f) {
                abandonShip_Phase = SHIP_FINISH;
            }
            break;
        case SHIP_FINISH:
        case SHIP_RESULT:
        case SHIP_WINNER:
            espDispOff(abandonShip_MastSprite[obj->work[0]]);
            if (abandonShip_Result == ABANDON_COASTER_OVER) {
                break;
            }
            if (abandonShip_Result == ABANDON_NOBODY) {
                abandonShip_MastSink(obj);
            } else if (abandonShip_Phase != SHIP_FINISH) {
                player = MgPlayerObjs[obj->work[1]];
                if (player->work[0] == obj->work[0] && player->work[1] < CLIMBER_WIN) {
                    abandonShip_MastSink(obj);
                }
            }
            break;
    }
}

/* move the spars and the coins with their mast */
void abandonShip_MastSink(omObjData *obj) {
    s32 i;
    s32 no;
    Vec pos;
    Vec2f screen;

    obj->trans.y -= 7.5f;
    no = 1;
    for (i = 0; i < MAST_SPAR_NUM; i++) {
        abandonShip_SparY[i] = abandonShip_SparPlaces[abandonShip_Layout][i] * 145 + obj->trans.y;
        Hu3DModelPosSet(obj->model[no], obj->trans.x, abandonShip_SparY[i], obj->trans.z);
        no++;
    }
    no = 9;
    for (i = 0; i < MAST_COIN_NUM; i++) {
        abandonShip_CoinPos[obj->work[0]][i].y = abandonShip_SparY[abandonShip_CoinSpars[abandonShip_Layout][i]] - 100.0f;
        if (abandonShip_SparSides[abandonShip_Layout][abandonShip_CoinSpars[abandonShip_Layout][i]] == 0) {
            abandonShip_CoinPos[obj->work[0]][i].x = obj->trans.x - 100.0f;
            Hu3DModelPosSet(obj->model[no], abandonShip_CoinPos[obj->work[0]][i].x, abandonShip_CoinPos[obj->work[0]][i].y, obj->trans.z);
        } else {
            abandonShip_CoinPos[obj->work[0]][i].x = obj->trans.x + 100.0f;
            Hu3DModelPosSet(obj->model[no], abandonShip_CoinPos[obj->work[0]][i].x, abandonShip_CoinPos[obj->work[0]][i].y, obj->trans.z);
        }
        no++;
    }
    if (obj->trans.y > -4475.0f) {
        pos.x = obj->trans.x;
        pos.y = abandonShip_SeaHeight / 2.0f + 50.0f;
        pos.z = obj->trans.z;
        Hu3DCam3DToScreen(0, &pos, &screen);
        espPosSet(abandonShip_MastSprite[obj->work[0]], screen.x, screen.y);
        espDispOn(abandonShip_MastSprite[obj->work[0]]);
    }
}
