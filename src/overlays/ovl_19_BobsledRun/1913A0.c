/*
 * Bobsled Run, two against two: rules, course and display.
 * Two sleds with a driver and a partner race down a slope, each in its own half of the screen. Phases: start, race,
 * end, exit.
 * Objects: the five parts of the course, three signs, the two sleds with their players, the time and the record, and
 * snow. How the sleds move is in 1960F0.c.
 */
#include "common.h"
#include "game/mgobj.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "game/mgplayer.h"
#include "game/sprite.h"
#include "engine/mallocblock.h"
#include "overlays/ovl_19.h"
#include "gcc/string.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

extern f32 bobsledRun_StartCameraRotX;
extern u8 bobsledRun_SignAlpha[3];
extern u8 bobsledRun_SignAlphaStep[3];
extern f32 bobsledRun_SignRotY[3];
extern f32 bobsledRun_SignRotStep[3];
extern s8 bobsledRun_Teams[4];
extern s16 bobsledRun_time; // time of the race
extern f32 bobsledRun_LayerStart[6];
extern f32 bobsledRun_LayerEnd[6];
extern u32 bobsledRun_IntroTimer;
extern s32 bobsledRun_RaceTimer;
extern s32 bobsledRun_ResultTimer;
extern s32 bobsledRun_ExitTimer;
extern s32 bobsledRun_WinnerTimer; // frames since the winner is known
extern s32 bobsledRun_Result; // which sled won; 3: both
extern s32 bobsledRun_IsMusicStarted;
extern s32 bobsledRun_EndCameraHeight;
extern u16 bobsledRun_MapLineSprite;
extern u16 bobsledRun_MapGoalSprite1;
extern u16 bobsledRun_MapGoalSprite2;
extern u8 bobsledRun_SignModel[3];
extern u16 bobsledRun_TimerSprite[];
extern s16 bobsledRun_TimerAnim;
extern s16 bobsledRun_RecordAnim;
extern u16 bobsledRun_RecordSprite[];

void bobsledRun_SledPush(MgPlayerData *work, f32 x, f32 z, f32 otherX, f32 otherZ);
void bobsledRun_GameMain(omObjData *obj);
void bobsledRun_SledPlayerInit(omObjData *obj, s32 dir, s32 file, u16 team, u16 attr1, u16 attr2);
void bobsledRun_SignMain(omObjData *obj);
void bobsledRun_SignInit(omObjData *obj);
void bobsledRun_Course0Init(omObjData *obj);
void bobsledRun_Course1Init(omObjData *obj);
void bobsledRun_Course2Init(omObjData *obj);
void bobsledRun_Course3Init(omObjData *obj);
void bobsledRun_Course4Init(omObjData *obj);
void bobsledRun_DriverInit(omObjData *obj, u32 dir, s32 file, u16 team, s32 character);
void bobsledRun_PartnerInit(omObjData *obj, u32 dir, s32 file, u16 player, u16 team);
void bobsledRun_Driver0Init(omObjData *obj);
void bobsledRun_Driver1Init(omObjData *obj);
void bobsledRun_Partner0Init(omObjData *obj);
void bobsledRun_Partner1Init(omObjData *obj);
void bobsledRun_TeamInit(void);
void bobsledRun_TurnClear(void);
void bobsledRun_CourseLayerSet(void);
void bobsledRun_RecordAnimLoad(void);
void bobsledRun_TimerAnimLoad(void);
s16 bobsledRun_RecordSprCreate(s32 x, s32 y);
s16 bobsledRun_TimerSprCreate(s32 x, s32 y);
void bobsledRun_ExitAfterFade(omObjData *);
void bobsledRun_TimerDigitsSet(s16, s16);

// Starts the minigame.
void bobsledRun_OvlEntry(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omCameraInit(2);
    omCameraViewAddMulti(2);
    Hu3DBackClearSet(1);
    Hu3DBGColorSet(0, 0, 50);
    ScissorSet(0, 8.0f, 8.0f, 312.0f, 112.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 240.0f, 511.0f);
    Hu3DCamSetPerspective(0, bobsledRun_ViewFov[0], 20.0f, 12000.0f);
    ScissorSet(1, 8.0f, 128.0f, 312.0f, 232.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(1, bobsledRun_ViewFov[1], 20.0f, 12000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 5, 0, -1, bobsledRun_SignInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, bobsledRun_Course0Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, bobsledRun_Course1Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, bobsledRun_Course2Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, bobsledRun_Course3Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, bobsledRun_Course4Init);
    bobsledRun_TeamInit();
    bobsledRun_RecordAnimLoad();
    bobsledRun_TimerAnimLoad();
    bobsledRun_RecordSprCreate(246, 24);
    bobsledRun_TimerSprCreate(246, 36);
    bobsledRun_TimerDigitsSet(1, GWMgRecordGet(1));
    bobsledRun_TimerDigitsSet(0, bobsledRun_time);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 10, 60, -1, bobsledRun_Driver0Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 10, 60, -1, bobsledRun_Driver1Init);
    omAddObj(2, 10, 60, -1, bobsledRun_Partner0Init);
    omAddObj(2, 10, 60, -1, bobsledRun_Partner1Init);
    obj = omAddObj(0x7FDA, 0, 0, -1, bobsledRun_CameraMain);
    obj->work[0] = 2;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgAccelDiv = 10.0f;
    MgGravity = 0.06f;
    MgAirStickDiv = 5.0f;
    MgSpeedMax = 80.0f;
    Hu3DFogSet(990, 997, 0, 0, 50);
    Hu3DClipRatioSet(4);
    GMesPreload("\x82\x71\x82\x64\x82\x60\x82\x63\x82\x78\x82\x66\x82\x6e\x82\x76\x82\x6b\x81\x49", 1); // "READYGOWL!" in full width letters (Shift-JIS)
    HmfLightColorSet(0, 0x80, 0x80, 0xB0);
    HmfLightColorSet(1, 0x80, 0x80, 0xC8);
    HuAudSeqVolSet(0x7F);
    HuAudFXVolSetAll(0x7F);
}

// Leaves the minigame after the fade.
void bobsledRun_ExitAfterFade(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

/* let two sleds that touch push each other */
void bobsledRun_SledPush(MgPlayerData *work, f32 x, f32 z, f32 otherX, f32 otherZ) {
    f32 dx = x - otherX;
    f32 dz = z - otherZ;
    f32 distance = kmc_sqrtf(dx * dx + dz * dz);
    f32 angle = work->angle;

    angle = MgDirDot(dx, dz, sindf(angle), cosdf(angle));
    if (distance != 0.0f) {
        if (distance < work->speed * 0.4f) {
            distance *= 0.05f;
        } else if (distance < work->speed * 0.8f) {
            distance *= 0.1f;
        } else {
            distance *= 0.02f;
        }
        work->speed += distance * angle;
    }
}

/* the phases of the game: start, race, end, exit */
void bobsledRun_GameMain(omObjData *obj) {
    MgPlayerData *winner;
    omObjData **sled;
    s16 state0;
    s16 state1;
    s32 isFirst;
    s32 isSecond;
    f32 x0;
    f32 x1;

    if (omPauseChk() + omAllPauseF == 0) {
        MgPlayStatUpdate();
        if (mgPlayStat == 1) {
            bobsledRun_time += 2;
            if (bobsledRun_time > 18000) {
                bobsledRun_time = 18000;
            }
        }
        switch (mgPlayStat) {
            case 0:
                if (bobsledRun_IntroTimer == 5) {
                    InitFadeIn(0, 16);
                }
                if (bobsledRun_IntroTimer > 5) {
                    if (WipeStatGet() != 0) {
                        return;
                    }
                    if (bobsledRun_IsMusicStarted == 0) {
                        PlayMusic(0x24);
                        bobsledRun_IsMusicStarted++;
                    }
                    if (bobsledRun_IntroTimer == 30) {
                        GMesCreate(GMES_MES_READY_GO);
                    }
                    if (bobsledRun_IntroTimer > 80) {
                        MgPlayStatGameSet();
                    }
                }
                bobsledRun_IntroTimer++;
                break;
            case 1:
                state0 = bobsledRun_sleds[0].state;
                state1 = bobsledRun_sleds[1].state;
                if (bobsledRun_time == 18000) {
                    bobsledRun_fellTeam = TIME_OVER;
                    MgPlayStatFinishSet();
                } else if (bobsledRun_winnerTeam == -1 && bobsledRun_fellTeam != FELL_BOTH) {
                    isFirst = state0 == SLED_GOAL;
                    isSecond = state1 == SLED_GOAL;
                    if (isFirst | isSecond) {
                        if (isFirst & isSecond) {
                            if (MgPlayerObjs[0]->trans.x < MgPlayerObjs[1]->trans.x) {
                                sled = &MgPlayerObjs[0];
                                winner = (*sled)->data;
                                winner->speed = MgSpeedMax;
                                bobsledRun_winnerTeam = winner->playerNo;
                                sled++;
                                ((MgPlayerData *)(*sled)->data)->speed = MgSpeedMax * 0.8f;
                            } else {
                                sled = &MgPlayerObjs[1];
                                winner = (*sled)->data;
                                winner->speed = MgSpeedMax;
                                bobsledRun_winnerTeam = winner->playerNo;
                                sled--;
                                ((MgPlayerData *)(*sled)->data)->speed = MgSpeedMax * 0.8f;
                            }
                        } else if (state0 == SLED_GOAL) {
                            winner = MgPlayerObjs[0]->data;
                            winner->speed = MgSpeedMax;
                            bobsledRun_winnerTeam = winner->playerNo;
                        } else if (state1 == SLED_GOAL) {
                            winner = MgPlayerObjs[1]->data;
                            winner->speed = MgSpeedMax;
                            bobsledRun_winnerTeam = winner->playerNo;
                        }
                        MgPlayStatFinishSet();
                    }
                    if (_CheckFlag(FLAG_COASTER) != 0 && bobsledRun_sleds[0].state == SLED_FELL) {
                        bobsledRun_winnerTeam = ((MgPlayerData *)MgPlayerObjs[1]->data)->playerNo;
                        MgPlayStatFinishSet();
                    }
                } else {
                    MgPlayStatFinishSet();
                }
                bobsledRun_RaceTimer -= 2;
                break;
            case 2:
                if (bobsledRun_ResultTimer == 0) {
                    HuAudSeqFadeOut(60);
                    if (bobsledRun_SnowSound1 != -1) {
                        HuAudFXStop((s16)bobsledRun_SnowSound1);
                    }
                    if (bobsledRun_SnowSound2 != -1) {
                        HuAudFXStop((s16)bobsledRun_SnowSound2);
                    }
                    if (bobsledRun_sleds[0].seNo != -1) {
                        HuAudFXStop(bobsledRun_sleds[0].seNo);
                    }
                    if (bobsledRun_sleds[1].seNo != -1) {
                        HuAudFXStop(bobsledRun_sleds[1].seNo);
                    }
                    if (_CheckFlag(FLAG_COASTER) != 0) {
                        GMesCreate(GMES_MES_FINISH_A);
                    } else if (bobsledRun_fellTeam == FELL_BOTH) {
                        GMesCreate(GMES_MES_FINISH_A);
                    } else if (bobsledRun_fellTeam == TIME_OVER) {
                        GMesCreate(GMES_MES_TIME_UP);
                    } else {
                        GMesCreate(GMES_MES_GOAL);
                    }
                }
                if (bobsledRun_WinnerTimer == 0) {
                    if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                        if (bobsledRun_fellTeam >= FELL_NONE) {
                            gPlayers[bobsledRun_sleds[bobsledRun_winnerTeam].player].coins_mg_bonus += 10;
                            gPlayers[bobsledRun_sleds[bobsledRun_winnerTeam].partner].coins_mg_bonus += 10;
                            if (GWMgRecordGet(1) > bobsledRun_time) {
                                if (_CheckFlag(FLAG_COASTER) == 0 || bobsledRun_sleds[0].state != SLED_FELL) {
                                    GWMgRecordSet(1, bobsledRun_time);
                                }
                            } else {
                                bobsledRun_Result = 1;
                            }
                        } else {
                            bobsledRun_Result = 2;
                            if (_CheckFlag(FLAG_COASTER) == 0) {
                                GMesCreate(GMES_MES_DRAW);
                                bobsledRun_Result = 3;
                                PlayMusic(0x57);
                            }
                        }
                        bobsledRun_WinnerTimer++;
                    }
                } else {
                    if (_CheckFlag(FLAG_COASTER) != 0) {
                        if (bobsledRun_Result == 0) {
                            if (bobsledRun_WinnerTimer == 10) {
                                if (bobsledRun_sleds[0].state != SLED_FELL) {
                                    GMesCreate(GMES_MES_RECORD);
                                }
                            }
                            if (bobsledRun_WinnerTimer == 70) {
                                MgPlayStatExitSet();
                            }
                        } else {
                            if (bobsledRun_WinnerTimer == 30) {
                                MgPlayStatExitSet();
                            }
                        }
                    } else {
                        switch (bobsledRun_Result) {
                            case 0:
                                if (bobsledRun_WinnerTimer == 30) {
                                    GMesCreate(GMES_MES_RECORD);
                                }
                                if (bobsledRun_WinnerTimer == 90) {
                                    GMesCreate(GMES_MES_WINNERS_2, gPlayers[bobsledRun_sleds[bobsledRun_winnerTeam].player].character,
                                                  gPlayers[bobsledRun_sleds[bobsledRun_winnerTeam].partner].character);
                                    PlayMusic(0x55);
                                }
                                if (bobsledRun_WinnerTimer == 250) {
                                    MgPlayStatExitSet();
                                }
                                break;
                            case 1:
                                if (bobsledRun_WinnerTimer == 30) {
                                    GMesCreate(GMES_MES_WINNERS_2, gPlayers[bobsledRun_sleds[bobsledRun_winnerTeam].player].character,
                                                  gPlayers[bobsledRun_sleds[bobsledRun_winnerTeam].partner].character);
                                    PlayMusic(0x52);
                                }
                                if (bobsledRun_WinnerTimer == 195) {
                                    MgPlayStatExitSet();
                                }
                                break;
                            case 2:
                                if (bobsledRun_WinnerTimer == 120) {
                                    MgPlayStatExitSet();
                                }
                                break;
                            case 3:
                                if (bobsledRun_WinnerTimer == 120) {
                                    MgPlayStatExitSet();
                                }
                                break;
                        }
                    }
                    bobsledRun_WinnerTimer++;
                }
                bobsledRun_ResultTimer += 2;
                break;
            case 3:
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(40);
                HuAudFXFadeOutAll(40);
                obj->func = bobsledRun_ExitAfterFade;
                bobsledRun_ExitTimer += 2;
                break;
        }
    }
    x0 = bobsledRun_sleds[0].progress * 262.0f + 20.0f;
    x1 = bobsledRun_sleds[1].progress * 262.0f + 20.0f;
    espPosSet(bobsledRun_MarkSprite2, x0 - 2.0f, 111);
    espPosSet(bobsledRun_MarkSprite1, x1 - 2.0f, 115);
    espPosSet(bobsledRun_sleds[0].sprite, x0 - 2.0f, 97);
    espPosSet(bobsledRun_sleds[1].sprite, x1 - 2.0f, 101);
    espPosSet(bobsledRun_sleds[0].partnerSprite, x0 - 12.0f, 97);
    espPosSet(bobsledRun_sleds[1].partnerSprite, x1 - 12.0f, 101);
    if (bobsledRun_sleds[0].progress > bobsledRun_sleds[1].progress) {
        bobsledRun_sleds[0].isAhead = 1;
        bobsledRun_sleds[1].isAhead = 0;
    } else {
        bobsledRun_sleds[0].isAhead = 0;
        bobsledRun_sleds[1].isAhead = 1;
    }
    bobsledRun_TimerDigitsSet(0, bobsledRun_time);
    bobsledRun_CourseLayerSet();
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
        obj->func = bobsledRun_ExitAfterFade;
    }
}

/* lets a sled push the other one when they touch */
s32 bobsledRun_SledHit(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *work = obj->data;
    MgPlayerData *other;
    omObjData *otherObj;
    f32 speed = work->speed;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    u16 i;

    if (work->stateFlags & 6) {
        speed *= 0.6f;
    }
    if (work->velY != VEL_Y_GROUNDED) {
        speed *= work->airSpeedScale * work->speedScale;
    } else {
        speed *= work->speedScale;
    }
    x += sindf(work->angle) * speed;
    z += cosdf(work->angle) * speed;
    y += work->radius;
    for (i = 0; i < 2; i++) {
        otherObj = MgPlayerObjs[i];
        other = otherObj->data;
        if (work != other) {
            dx = otherObj->trans.x - (x + MgFloorPushX);
            dy = otherObj->trans.y + other->radius - y;
            dz = otherObj->trans.z - (z + MgFloorPushZ);
            // the first two results are not used, as in the game
            distance = kmc_sqrtf(dx * dx + dz * dz);
            distance = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            distance = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (other->radius + work->radius);
            if (distance < 0.0f) {
                if (other->velY != VEL_Y_GROUNDED && work->velY == VEL_Y_GROUNDED) {
                    continue;
                }
                MgPlayerPushAdd(dx, dz, distance);
                bobsledRun_SledPush(work, x, z, otherObj->trans.x, otherObj->trans.z);
                work->hitObjNo = i;
            }
        }
    }
    return 0;
}

// Data and models of a player on a sled.
void bobsledRun_SledPlayerInit(omObjData *obj, s32 dir, s32 file, u16 team, u16 attr1, u16 attr2) {
    MgPlayerData *work;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    work = obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgPlayerData));
    work = obj->data;
    work->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    obj->model[0] = ModelRead3(dir | file, attr1);
    obj->model[1] = ModelRead2((MgShadowType != 0) ? 13 : 1, attr2);
    MgModelVtxBufCopy(obj->model[1]);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->motions[i].attr = 0;
        work->motions[i].loopStart = 0;
        work->motions[i].texAnimNo = -1;
        work->motions[i].dataNum = -1;
    }
    work->padNo = gPlayers[bobsledRun_sleds[team].player].port;
    obj->func = MgPlayerMain;
    work->motionLockF = 0;
    work->speedScale = 1.0f;
    work->loopCount = 0xFFFF;
    work->airSpeedScale = 0.5f;
    work->throwScale = 1.0f;
    work->cameraYaw = 0.0f;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerHitReachSet(obj, 30.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    work->tiltX = work->tiltY = work->tiltZ = 0.0f;
    work->playerNo = team;
    work->hitPlayerNo = -1;
    work->soundState = -1;
}

/* let the three signs turn and blink */
void bobsledRun_SignMain(omObjData *obj) {
    s32 i;

    for (i = 0; i < 3; i++) {
        bobsledRun_SignRotY[i] = HuAngleWrap(bobsledRun_SignRotY[i] + bobsledRun_SignRotStep[i]);
        Hu3DModelRotSet(bobsledRun_SignModel[i], 0.0f, bobsledRun_SignRotY[i], 0.0f);
        bobsledRun_SignAlpha[i] += bobsledRun_SignAlphaStep[i];
        if (bobsledRun_SignAlpha[i] > 160) {
            bobsledRun_SignAlphaStep[i] = -4;
        }
        if (bobsledRun_SignAlpha[i] < 96) {
            bobsledRun_SignAlphaStep[i] = 4;
        }
        Hu3DModelTPLvlSet(bobsledRun_SignModel[i], bobsledRun_SignAlpha[i]);
    }
}

// Loads the three signs.
void bobsledRun_SignInit(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = -1;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func = bobsledRun_SignMain;
    work->type = 1;
    MgObjFlagSet(obj, 2, -18000.0f);
    work->no = 0;
    bobsledRun_SignModel[0] = ModelRead(0x290009, 0xAC9);
    Hu3DModelColorChangeInit(bobsledRun_SignModel[0]);
    Hu3DModelTPLvlSet(bobsledRun_SignModel[0], 0x80);
    bobsledRun_SignModel[1] = Hu3DModelLink(bobsledRun_SignModel[0]);
    bobsledRun_SignModel[2] = Hu3DModelLink(bobsledRun_SignModel[0]);
    Hu3DModelCameraSet(bobsledRun_SignModel[0], 3);
    Hu3DModelCameraSet(bobsledRun_SignModel[1], 3);
    Hu3DModelCameraSet(bobsledRun_SignModel[2], 3);
    Hu3DModelPosSet(bobsledRun_SignModel[0], bobsledRun_SignPos[0].x, bobsledRun_SignPos[0].y, bobsledRun_SignPos[0].z);
    Hu3DModelPosSet(bobsledRun_SignModel[1], bobsledRun_SignPos[1].x, bobsledRun_SignPos[1].y, bobsledRun_SignPos[1].z);
    Hu3DModelPosSet(bobsledRun_SignModel[2], bobsledRun_SignPos[2].x, bobsledRun_SignPos[2].y, bobsledRun_SignPos[2].z);
}

// First part of the course and the sprites.
void bobsledRun_Course0Init(omObjData *obj) {
    MgObjWork *work;
    s16 anim;
    s16 x;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x290007, 0x220D9);
    Hu3DMatColScale = Hu3DAmbColScale = 1.0f;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func = bobsledRun_GameMain;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.2f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 1;
    CenterM[0].x = -200.0f;
    CenterM[0].y = 13500.0f;
    CenterM[0].z = -1000.0f;
    CRotM[0].x = bobsledRun_StartCameraRotX;
    CZoomM[0] = 600.0f;
    CenterM[1].x = 200.0f;
    CenterM[1].y = 13500.0f;
    CenterM[1].z = -1000.0f;
    CRotM[1].x = bobsledRun_StartCameraRotX;
    CZoomM[1] = 600.0f;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    Hu3DModelCameraSet(obj->model[0], 3);
    anim = espFileLoad(0x29000A);
    for (x = 8; x < 288; x += 16) {
        bobsledRun_MapLineSprite = InitEspriteSlot(anim, 0, 1);
        espPosSet(bobsledRun_MapLineSprite, x, 120);
        espPriSet(bobsledRun_MapLineSprite, 16);
    }
    bobsledRun_MapLineSprite = InitEspriteSlot(anim, 0, 1);
    espPosSet(bobsledRun_MapLineSprite, 304, 120);
    espPriSet(bobsledRun_MapLineSprite, 16);
    anim = espFileLoad(0x29000B);
    bobsledRun_MapGoalSprite1 = InitEspriteSlot(anim, 0, 1);
    espPosSet(bobsledRun_MapGoalSprite1, 288, 120);
    espPriSet(bobsledRun_MapGoalSprite1, 16);
    anim = espFileLoad(0x29000C);
    bobsledRun_MapGoalSprite2 = InitEspriteSlot(anim, 0, 1);
    espPosSet(bobsledRun_MapGoalSprite2, 288, 104);
    espPriSet(bobsledRun_MapGoalSprite2, 16);
    anim = espFileLoad(0x290013);
    bobsledRun_MarkSprite2 = InitEspriteSlot(anim, 0, 1);
    espScaleSet(bobsledRun_MarkSprite2, 1.0f, 1.0f);
    espPriSet(bobsledRun_MarkSprite2, 8);
    anim = espFileLoad(0x290014);
    bobsledRun_MarkSprite1 = InitEspriteSlot(anim, 0, 1);
    espScaleSet(bobsledRun_MarkSprite1, 1.0f, 1.0f);
    espPriSet(bobsledRun_MarkSprite1, 6);
    espPosSet(bobsledRun_MarkSprite2, 18, 112);
    espPosSet(bobsledRun_MarkSprite1, 18, 116);
    anim = espFileLoad(0x290015);
    bobsledRun_DarkSprite = InitEspriteSlot(anim, 0, 1);
    espScaleSet(bobsledRun_DarkSprite, 40.0f, 14.0f);
    espPriSet(bobsledRun_DarkSprite, 32);
    espDispOff(bobsledRun_DarkSprite);
}

// Second part of the course.
void bobsledRun_Course1Init(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x290004, 0x220D9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 2;
    MgObjNoBounceSet(obj);
}

// Third part of the course.
void bobsledRun_Course2Init(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x290005, 0x220D9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 3;
    MgObjNoBounceSet(obj);
}

// Fourth part of the course.
void bobsledRun_Course3Init(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x290006, 0x220D9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 4;
    MgObjNoBounceSet(obj);
}

// Fifth part of the course.
void bobsledRun_Course4Init(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x290008, 0x99);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 5;
}

/* set up the player that steers a sled */
void bobsledRun_DriverInit(omObjData *obj, u32 dir, s32 file, u16 team, s32 character) {
    MgPlayerData *work;
    s32 attr = 0x22A99;
    s32 modelFile;
    s32 motionFile;
    s32 spriteFile;
    s16 shape;
    u16 model;
    s32 seFile;

    switch (dir >> 16) {
        case 2:
            modelFile = 0x17;
            motionFile = 0x1D;
            spriteFile = 0xD;
            shape = 0;
            break;
        case 3:
            modelFile = 0x18;
            motionFile = 0x22;
            spriteFile = 0xE;
            shape = 1;
            break;
        case 7:
            modelFile = 0x19;
            motionFile = 0x27;
            spriteFile = 0xF;
            shape = 2;
            break;
        case 4:
            modelFile = 0x1A;
            motionFile = 0x2C;
            spriteFile = 0x10;
            shape = 3;
            break;
        case 5:
            modelFile = 0x1B;
            motionFile = 0x31;
            spriteFile = 0x11;
            shape = 4;
            break;
        default:
            modelFile = 0x1C;
            motionFile = 0x36;
            spriteFile = 0x12;
            shape = 5;
            break;
    }
    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    bobsledRun_SledPlayerInit(obj, 0x290000, modelFile, team, attr | 4, attr);
    work = obj->data;
    bobsledRun_sleds[team].rideModel = obj->model[0];
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    model = ModelRead3(dir | file, 0x2AC9);
    obj->model[0] = model;
    bobsledRun_sleds[team].playerModel = model;
    work->texAnimModelNo = model;
    work->texAnimMotionNo = 2;
    HuCharTexAnimLoad(bobsledRun_sleds[team].playerModel, 2, shape, dir | HuCharFaceDataNo2Get(shape, 2, 0));
    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    work->playerNo = bobsledRun_sleds[team].player;
    MgPlayerMotionRegisterData(obj, 0x26, motionFile | 0x290000, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x27, dir | 4, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 6, dir | 0x3A, 0, 0);
    MgPlayerMotionRegisterData(obj, 0, dir | 0x3B, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 0x3C, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x15, dir | 0x2E, 2, 0);
    seFile = dir | 0x4E;
    MgPlayerMotionRegisterChrData(obj, 0xD, seFile, 1, 0x78, 1);
    bobsledRun_WinVoice[work->playerNo] = seFile;
    work->playerNo = team;
    obj->func = bobsledRun_DriverMain;
    MgPlayerRadiusSet(obj, 100.0f);
    work->angle = 0.0f;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 2);
    MgPlayerHitFlagSet(obj, 5, 2);
    bobsledRun_TurnClear();
    bobsledRun_sleds[team].snowModel = obj->model[3] = ModelRead3(0x290016, 0x889);
    bobsledRun_sleds[team].sprite = InitEspriteSlot(espFileLoad(spriteFile | 0x290000), 0, 1);
}

/* set up the player that sits at the back of a sled */
void bobsledRun_PartnerInit(omObjData *obj, u32 dir, s32 file, u16 player, u16 team) {
    MgPlayerData *work;
    s32 attr = 0x22A99;
    s32 modelFile;
    s32 motionFile;
    s32 spriteFile;
    s16 character;
    u16 model;
    s32 seFile;

    switch (dir >> 16) {
        case 2:
            modelFile = 0x17;
            motionFile = 0x1D;
            spriteFile = 0xD;
            break;
        case 3:
            modelFile = 0x18;
            motionFile = 0x22;
            spriteFile = 0xE;
            break;
        case 7:
            modelFile = 0x19;
            motionFile = 0x27;
            spriteFile = 0xF;
            break;
        case 4:
            modelFile = 0x1A;
            motionFile = 0x2C;
            spriteFile = 0x10;
            break;
        case 5:
            modelFile = 0x1B;
            motionFile = 0x31;
            spriteFile = 0x11;
            break;
        default:
            modelFile = 0x1C;
            motionFile = 0x36;
            spriteFile = 0x12;
            break;
    }
    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    MgPlayerCreate(obj, 0x290000, modelFile, player, attr | 4, attr | 4);
    bobsledRun_sleds[team].partnerRideModel = obj->model[0];
    work = obj->data;
    model = ModelRead3(dir | file, 0x2AC9);
    obj->model[0] = model;
    bobsledRun_sleds[team].partnerModel = model;
    character = gPlayers[player].character;
    work->texAnimModelNo = model;
    work->texAnimMotionNo = 2;
    HuCharTexAnimLoad(bobsledRun_sleds[team].partnerModel, 2, character, dir | HuCharFaceDataNo2Get(character, 2, 0));
    MgPlayerMotionRegisterData(obj, 0x26, motionFile | 0x290000, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x27, dir | 4, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 6, dir | 0x3A, 2, 0);
    MgPlayerMotionRegisterData(obj, 0, dir | 0x3B, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 0x3C, 0, 0);
    seFile = dir | 0x4E;
    MgPlayerMotionRegisterChrData(obj, 0xD, seFile, 1, 0x78, 1);
    bobsledRun_WinVoice[player] = seFile;
    obj->func = bobsledRun_PartnerMain;
    work->playerNo = team;
    bobsledRun_sleds[team].partnerSprite = InitEspriteSlot(espFileLoad(spriteFile | 0x290000), 0, 1);
}

/* show a sled in the other half of the screen only when it is near */
void bobsledRun_SledLayerSet(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 layer;
    s32 sledLayer;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;

    if (work->playerNo == 0) {
        layer = 1;
        sledLayer = 1;
        dx = obj->trans.x - CenterM[1].x;
        dy = obj->trans.y - CenterM[1].y;
        dz = obj->trans.z - CenterM[1].z;
        distance = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
        if (distance < 5000.0f) {
            layer = 3;
            if (distance < 1350.0f) {
                sledLayer = 3;
                Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, 0);
            }
        }
        if (bobsledRun_sleds[1].mode == RIDER_GONE) {
            Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(bobsledRun_sleds[1].shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    } else {
        layer = 2;
        sledLayer = 2;
        dx = obj->trans.x - CenterM[0].x;
        dy = obj->trans.y - CenterM[0].y;
        dz = obj->trans.z - CenterM[0].z;
        distance = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
        if (distance < 5000.0f) {
            layer = 3;
            if (distance < 1350.0f) {
                sledLayer = 3;
                Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, 0);
            }
        }
        if (bobsledRun_sleds[0].mode == RIDER_GONE) {
            Hu3DModelAttrChange(obj->model[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(bobsledRun_sleds[0].shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelCameraSet(obj->model[0], layer);
    Hu3DModelCameraSet(obj->model[1], layer);
    Hu3DModelCameraSet(obj->model[5], sledLayer);
}

// The same for the player at the back.
void bobsledRun_PartnerLayerSet(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s16 layer;
    f32 dx;
    f32 dy;
    f32 dz;

    if (work->playerNo == 0) {
        layer = 1;
        dx = obj->trans.x - CenterM[1].x;
        dy = obj->trans.y - CenterM[1].y;
        dz = obj->trans.z - CenterM[1].z;
    } else {
        layer = 2;
        dx = obj->trans.x - CenterM[0].x;
        dy = obj->trans.y - CenterM[0].y;
        dz = obj->trans.z - CenterM[0].z;
    }
    if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < 5000.0f) {
        layer = 3;
    }
    Hu3DModelCameraSet(obj->model[0], layer);
}

// Driver of the first sled.
void bobsledRun_Driver0Init(omObjData *obj) {
    s32 character = gPlayers[bobsledRun_sleds[0].player].character;
    s32 file = CharFileNoTbl[character].model[1];
    u32 dir = CharFileNoTbl[character].motionDir;

    bobsledRun_DriverInit(obj, dir, file, 0, character);
    bobsledRun_sleds[0].sledModel = obj->model[5] = ModelRead3(0x290000, 0x2C9);
    Hu3DMatColScale = Hu3DAmbColScale = 0.7f;
    bobsledRun_sleds[0].shadowModel = obj->model[6] = ModelRead3(0x290002, 0xAC9);
    MgPlayerMotionSet(obj, 0);
    obj->trans.x = -200.0f;
    obj->trans.y = 13500.0f;
    obj->trans.z = -1000.0f;
    Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[6], obj->trans.x, obj->trans.y, obj->trans.z);
    espPriSet(bobsledRun_sleds[0].sprite, 9);
    espPosSet(bobsledRun_sleds[0].sprite, 32, 90);
    Hu3DModelCameraSet(obj->model[6], 2);
    Hu3DMotionAttrChange(obj->model[5], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
}

// Driver of the second sled.
void bobsledRun_Driver1Init(omObjData *obj) {
    s32 character = gPlayers[bobsledRun_sleds[1].player].character;
    s32 file = CharFileNoTbl[character].model[1];
    u32 dir = CharFileNoTbl[character].motionDir;

    bobsledRun_DriverInit(obj, dir, file, 1, character);
    bobsledRun_sleds[1].sledModel = obj->model[5] = ModelRead3(0x290001, 0x2C9);
    Hu3DMatColScale = Hu3DAmbColScale = 0.7f;
    bobsledRun_sleds[1].shadowModel = obj->model[6] = ModelRead3(0x290003, 0xAC9);
    MgPlayerMotionSet(obj, 0);
    obj->trans.x = 200.0f;
    obj->trans.y = 13500.0f;
    obj->trans.z = -1000.0f;
    Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[6], obj->trans.x, obj->trans.y, obj->trans.z);
    espPriSet(bobsledRun_sleds[1].sprite, 7);
    espPosSet(bobsledRun_sleds[1].sprite, 32, 94);
    Hu3DModelCameraSet(obj->model[6], 1);
    Hu3DMotionAttrChange(obj->model[5], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
}

// Second player of the first sled.
void bobsledRun_Partner0Init(omObjData *obj) {
    s32 character = gPlayers[bobsledRun_sleds[0].partner].character;
    s32 file = CharFileNoTbl[character].model[1];
    u32 dir = CharFileNoTbl[character].motionDir;

    bobsledRun_PartnerInit(obj, dir, file, bobsledRun_sleds[0].partner, 0);
    MgPlayerMotionSet(obj, 0);
    espPriSet(bobsledRun_sleds[0].partnerSprite, 9);
    espPosSet(bobsledRun_sleds[0].partnerSprite, 22, 90);
}

// Second player of the second sled.
void bobsledRun_Partner1Init(omObjData *obj) {
    s32 character = gPlayers[bobsledRun_sleds[1].partner].character;
    s32 file = CharFileNoTbl[character].model[1];
    u32 dir = CharFileNoTbl[character].motionDir;

    bobsledRun_PartnerInit(obj, dir, file, bobsledRun_sleds[1].partner, 1);
    MgPlayerMotionSet(obj, 0);
    espPriSet(bobsledRun_sleds[1].partnerSprite, 7);
    espPosSet(bobsledRun_sleds[1].partnerSprite, 22, 94);
}

/* put the players of each team on a sled */
void bobsledRun_TeamInit(void) {
    s32 team;
    s32 i;

    for (team = 0; team < 2; team++) {
        for (i = 0; i < 4; i++) {
            if (team == gPlayers[i].group) {
                if (bobsledRun_sleds[team].player < 0) {
                    bobsledRun_sleds[team].player = i;
                    bobsledRun_sleds[team].playerPort = gPlayers[i].port;
                } else if (bobsledRun_sleds[team].partner < 0) {
                    bobsledRun_sleds[team].partner = i;
                    bobsledRun_sleds[team].partnerPort = gPlayers[i].port;
                }
                bobsledRun_Teams[i] = team;
            }
        }
    }
}

// Clears the last turns of the cameras.
void bobsledRun_TurnClear(void) {
    s32 i;

    bobsledRun_Turns1.next = 0;
    bobsledRun_Turns2.next = 0;
    for (i = 0; i < 20; i++) {
        bobsledRun_Turns1.turn[i] = bobsledRun_Turns2.turn[i] = 0.0f;
    }
}

/* show the parts of the course in the half of the screen whose sled is near */
void bobsledRun_CourseLayerSet(void) {
    s32 masks[2] = { 1, 2 };
    omObjData *course;
    omObjData *sled;
    f32 start;
    f32 end;

    f32 position;
    s32 isAfter;
    s32 isBefore;
    s16 layer;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        course = MgFloorObjs[i];
        layer = 0;
        start = bobsledRun_LayerStart[i];
        end = bobsledRun_LayerEnd[i];
        for (j = 0; j < 2; j++) {
            sled = MgPlayerObjs[j];
            position = bobsledRun_sleds[j].progress;
            isAfter = position >= start;
            isBefore = position < end;
            if (isAfter & isBefore) {
                // always true: the progress is between 0 and 1
                if (bobsledRun_sleds[j].progress < 50.0f) {
                    MgPlayerHitFlagSet(sled, i, 2);
                    layer |= masks[j];
                }
            } else {
                MgPlayerHitFlagSet(sled, i, 1);
            }
        }
        Hu3DModelCameraSet(course->model[0], layer);
    }
    for (i = 0; i < 3; i++) {
        layer = 0;
        for (j = 0; j < 2; j++) {
            sled = MgPlayerObjs[j];
            position = sled->trans.y;
            if (bobsledRun_sleds[j].mode != RIDER_GONE) {
                if (position >= bobsledRun_SignPos[i].y - 100.0f && position < bobsledRun_SignPos[i].y + 500.0f) {
                    layer |= masks[j];
                }
            }
        }
        Hu3DModelCameraSet(bobsledRun_SignModel[i], layer);
    }
}

/* shows a time: minutes, seconds and hundredths */
void bobsledRun_TimerDigitsSet(s16 index, s16 time) {
    s16 grp = bobsledRun_TimerSprite[index];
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

// Loads the digits.
void bobsledRun_TimerAnimLoad(void) {
    void *data;

    data = DataRead(0x43);
    bobsledRun_TimerAnim = SprAnimRead(data);
    DataClose(data);
}

// Loads the green digits for the record.
void bobsledRun_RecordAnimLoad(void) {
    void *data;

    data = DataRead(0x43);
    bobsledRun_RecordAnim = SprAnimRead(data);
    DataClose(data);
    espFilePaletteScale(bobsledRun_RecordAnim, 0.0f, 1.0f, 0.0f);
}

// Makes the sprites of the time.
s16 bobsledRun_TimerSprCreate(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = bobsledRun_TimerSprite[0] = SprCreate(7, 5);
    SprAnimSet(grp, 0, bobsledRun_TimerAnim, 0);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(grp, 0, x - 16, y);
    SprPrioSet(grp, 0, 1);
    pos = 4;
    for (i = 1; i < 7; i++) {
        SprPrioSet(grp, i, 1);
        SprAnimSet(grp, i, bobsledRun_TimerAnim, 0);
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

// Makes the sprites of the record.
s16 bobsledRun_RecordSprCreate(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = bobsledRun_RecordSprite[0] = SprCreate(7, 5);
    SprAnimSet(grp, 0, bobsledRun_RecordAnim, 0);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(grp, 0, x - 16, y);
    SprPrioSet(grp, 0, 1);
    pos = 4;
    for (i = 1; i < 7; i++) {
        SprPrioSet(grp, i, 1);
        SprAnimSet(grp, i, bobsledRun_RecordAnim, 0);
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

/* let snow fly up behind a sled */
void bobsledRun_SnowSet(omObjData *obj, s16 power, f32 minSpeed, f32 angle, f32 x, f32 y, f32 z) {
    MgPlayerData *work = obj->data;
    s32 model = obj->model[3];
    f32 scale;
    f32 rate;

    if (power > 20 && work->speed > minSpeed) {
        x += bobsledRun_SledBack[work->playerNo].x * 220.0f;
        y += bobsledRun_SledBack[work->playerNo].y * 220.0f;
        z += bobsledRun_SledBack[work->playerNo].z * 220.0f;
        scale = work->speed / 100.0f * 0.6f;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        rate = 2.0f * power / 60.0f;
        if (rate > 2.0f) {
            rate = 2.0f;
        }
        HmfModelData[model].motionSpeed = rate;
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(model, x, y + 30.0f, z);
        Hu3DModelRotSet(model, 0.0f, angle, 0.0f);
        Hu3DModelScaleSet(model, scale, scale, scale);
        if (work->playerNo == 0) {
            if (bobsledRun_SnowSound1 == -1) {
                bobsledRun_SnowSound1 = HuAudFXPlayPlayerChecked(0x1F9, bobsledRun_sleds[work->playerNo].player);
            }
        } else {
            if (bobsledRun_SnowSound2 == -1) {
                bobsledRun_SnowSound2 = HuAudFXPlayPlayerChecked(0x1F9, bobsledRun_sleds[work->playerNo].player);
            }
        }
    } else {
        if (Hu3DMotionTimeGet(model) > 32.0f) {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DMotionTimeSet(model, 0.0f);
            if (HmfModelData[model].hmf->colorMotion != NULL) {
                HmfModelData[model].hmf->colorMotion->time = 0.0f;
            }
        }
        if (work->playerNo == 0) {
            if (bobsledRun_SnowSound1 != -1) {
                HuAudFXStop((s16)bobsledRun_SnowSound1);
                bobsledRun_SnowSound1 = -1;
            }
        } else {
            if (bobsledRun_SnowSound2 != -1) {
                HuAudFXStop((s16)bobsledRun_SnowSound2);
                bobsledRun_SnowSound2 = -1;
            }
        }
    }
}

// Lets the snow start again.
void bobsledRun_SnowLoop(s32 unused, u8 model) {
    if (model != 0) {
        if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
            Hu3DMotionTimeSet(model, 32.0f);
            if (HmfModelData[model].hmf->colorMotion != NULL) {
                HmfModelData[model].hmf->colorMotion->time = HmfModelData[model].hmf->colorMotion->length * 0.6f;
            }
        }
    }
}

// A sled after the race.
void bobsledRun_SledEnd(omObjData *obj) {
    MgPlayerData *work = obj->data;
    omObjData *other;
    s32 team = work->playerNo;
    f32 x = obj->trans.x;
    f32 modelX = x;
    f32 y = obj->trans.y;
    f32 modelY = y;
    f32 z = obj->trans.z;
    f32 modelZ = z;
    f32 turn;
    f32 speed;
    f32 velY;
    f32 cameraY;
    f32 height;
    f32 distance;

    MgFloorPushX = MgFloorPushZ = 0.0f;
    turn = 0.0f;
    if (bobsledRun_winnerTeam == team) {
        speed = work->speed;
        switch (bobsledRun_sleds[team].mode) {
            case RIDER_WIN_JUMP:
                if (work->velY == VEL_Y_GROUNDED) {
                    work->velY = -MgJumpSpeed * 0.8f;
                }
                if (_CheckFlag(FLAG_COASTER) == 0) {
                    velY = work->velY;
                    if (velY > MgFallTimeMax) {
                        velY = MgFallTimeMax;
                    }
                    velY = FALL_STEP(work, velY);
                    modelY += velY;
                    work->angle += -10.0f;
                    if (work->angle < 120.0f) {
                        work->angle = 120.0f;
                    }
                    work->velY += MgGravity * 1.5f;
                    if (modelY < -8315.0f) {
                        modelY = -8315.0f;
                        bobsledRun_sleds[team].mode = RIDER_WIN;
                        work->angle = 120.0f;
                    }
                    modelX += sindf(CRotM[team].y) * 6.0f;
                    modelZ += cosdf(CRotM[team].y) * 6.0f;
                }
                MgObjTransSet(obj, modelX, modelY, modelZ);
                break;
            case RIDER_WIN:
                if (_CheckFlag(FLAG_COASTER) == 0) {
                    MgPlayerMotionSet(obj, 13);
                    CharVoicePlay(bobsledRun_WinVoice[bobsledRun_sleds[team].player]);
                    bobsledRun_WinVoice[bobsledRun_sleds[team].player] = -1;
                }
                break;
            default:
                turn = -bobsledRun_sleds[team].turn * 3.0f;
                if (speed != MgSpeedStop) {
                    speed -= bobsledRun_sleds[team].turn * 0.08f;
                    if (speed < 1.0f) {
                        speed = work->speed = MgSpeedStop;
                        bobsledRun_sleds[team].mode = RIDER_WIN_JUMP;
                        if (_CheckFlag(FLAG_COASTER) == 0) {
                            Hu3DModelAttrChange(bobsledRun_sleds[team].rideModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrChange(bobsledRun_sleds[team].playerModel, HU3D_ATTR_DISPOFF, 0);
                            obj->model[0] = bobsledRun_sleds[team].playerModel;
                            MgPlayerMotionSwap(obj, 0x27, 6);
                            MgPlayerMotionSet(obj, 6);
                            Hu3DModelAttrChange(bobsledRun_sleds[team].partnerRideModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrChange(bobsledRun_sleds[team].partnerModel, HU3D_ATTR_DISPOFF, 0);
                            modelY += 10.0f;
                        }
                    }
                    work->speed = speed;
                    sindf(work->angle);
                    cosdf(work->angle);
                    x += sindf(work->angle) * speed;
                    z += cosdf(work->angle) * speed;
                    height = MgFloorStandCheck(obj, work->angle, x, y, z);
                    if (height != 65536.0f) {
                        y = height;
                        bobsledRun_SnowSet(obj, 100, 60.0f, turn + work->angle, x, y, z);
                    }
                    x += MgFloorPushX;
                    z += MgFloorPushZ;
                    MgObjTransSet(obj, x, modelY, z);
                    Hu3DModelPosSet(obj->model[5], x, y, z);
                    Hu3DModelPosSet(obj->model[6], x, y, z);
                }
                height = y + (200.0f - (bobsledRun_sleds[team].turn * 5.0f + work->speed));
                distance = work->speed * 2.0f;
                bobsledRun_EndCameraHeight += 0.5f;
                if (bobsledRun_EndCameraHeight < 25.0f) {
                    bobsledRun_EndCameraHeight = 25;
                }
                CRotM[team].y = work->angle + bobsledRun_sleds[team].turn + 180.0f;
                CenterM[team].x = x - sindf(work->angle) * distance;
                CenterM[team].z = z - cosdf(work->angle) * distance;
                if (distance != 0.0f) {
                    CenterM[team].y = height + bobsledRun_EndCameraHeight;
                    CZoomM[team] = work->speed + 350.0f + bobsledRun_sleds[team].turn;
                }
                HuMtxRotXYZF(HmfModelData[obj->model[5]].mtx, 0.0f, turn + work->angle, 0.0f);
                HuMtxRotXYZF(HmfModelData[obj->model[6]].mtx, 0.0f, turn + work->angle, 0.0f);
                Hu3DModelRotSet(obj->model[5], obj->rot.x, obj->rot.y, obj->rot.z);
                Hu3DModelRotSet(obj->model[6], obj->rot.x, obj->rot.y, obj->rot.z);
                break;
        }
        HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, turn + work->angle, 0.0f);
        bobsledRun_SledBack[team].x = sindf(work->angle + 180.0f - turn);
        bobsledRun_SledBack[team].y = 0.0f;
        bobsledRun_SledBack[team].z = cosdf(work->angle + 180.0f - turn);
        HuVecNormalizeCheck(&bobsledRun_SledBack[team]);
        bobsledRun_sleds[team].turn *= 1.15f;
        if (bobsledRun_sleds[team].turn > 30.0f) {
            bobsledRun_sleds[team].turn = 30.0f;
        }
    } else {
        speed = work->speed;
        switch (bobsledRun_sleds[team].mode) {
            case RIDER_LOSE_FALL:
                velY = work->velY;
                if (velY > MgFallTimeMax) {
                    velY = MgFallTimeMax;
                }
                y += FALL_STEP(work, velY);
                work->speed = speed * 0.98f;
                work->velY += MgGravity * 2.0f;
                if (y < -9500.0f) {
                    y = -9500.0f;
                }
                break;
            case RIDER_LOSE:
                break;
            default:
                turn = -bobsledRun_sleds[team].turn;
                if (speed != MgSpeedStop) {
                    if (bobsledRun_sleds[team].turn < 8.0f) {
                        if (bobsledRun_winnerTeam != -1) {
                            other = MgPlayerObjs[bobsledRun_winnerTeam];
                        } else if (team != 0) {
                            other = MgPlayerObjs[0];
                        } else {
                            other = MgPlayerObjs[1];
                        }
                        if (other->trans.z < obj->trans.z) {
                            work->angle += bobsledRun_sleds[team].turn;
                        } else {
                            work->angle -= bobsledRun_sleds[team].turn;
                        }
                    }
                    speed -= bobsledRun_sleds[team].turn * 0.02f;
                    if (speed < 1.0f) {
                        speed = work->speed = MgSpeedStop;
                    }
                    work->speed = speed;
                }
                height = MgFloorStandCheck(obj, work->angle, x, y, z);
                if (height != 65536.0f) {
                    y = height;
                } else if (work->velY != VEL_Y_GROUNDED && bobsledRun_winnerTeam != work->playerNo) {
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    obj->model[0] = bobsledRun_sleds[team].playerModel;
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                    work->velY = -MgJumpSpeed * 0.4f;
                    bobsledRun_sleds[team].mode = RIDER_LOSE_FALL;
                    MgPlayerMotionSwap(obj, 0x27, 6);
                }
                break;
        }
        bobsledRun_SnowSet(obj, 30, 50.0f, work->angle - turn, x, y, z);
        x += sindf(work->angle) * speed + MgFloorPushX;
        z += cosdf(work->angle) * speed + MgFloorPushZ;
        HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, work->angle, 0.0f);
        bobsledRun_SledBack[team].x = sindf(work->angle + 180.0f);
        bobsledRun_SledBack[team].y = 0.0f;
        bobsledRun_SledBack[team].z = cosdf(work->angle + 180.0f);
        HuVecNormalizeCheck(&bobsledRun_SledBack[team]);
        MgObjTransSet(obj, x, y, z);
        if (bobsledRun_sleds[team].mode == RIDER_RIDE) {
            HuMtxRotXYZF(HmfModelData[obj->model[5]].mtx, 0.0f, work->angle, 0.0f);
            Hu3DModelRotSet(obj->model[5], obj->rot.x, obj->rot.y, obj->rot.z);
            Hu3DModelPosSet(obj->model[5], x, y, z);
            HuMtxRotXYZF(HmfModelData[obj->model[6]].mtx, 0.0f, work->angle, 0.0f);
            Hu3DModelRotSet(obj->model[6], obj->rot.x, obj->rot.y, obj->rot.z);
            Hu3DModelPosSet(obj->model[6], x, y, z);
            cameraY = obj->trans.y + (200.0f - (bobsledRun_sleds[team].turn * 3.0f + work->speed));
            distance = work->speed * 2.0f;
            CRotM[team].y = work->angle + 180.0f;
            CenterM[team].x = obj->trans.x - sindf(work->angle) * distance;
            CenterM[team].z = obj->trans.z - cosdf(work->angle) * distance;
            if (distance != 0.0f) {
                CenterM[team].y = cameraY;
                CZoomM[team] = work->speed + 300.0f + bobsledRun_sleds[team].turn * 3.0f;
            }
        } else if (bobsledRun_sleds[team].mode == RIDER_LOSE_FALL) {
            Hu3DModelPosSet(obj->model[5], x, y, z);
            Hu3DModelPosSet(obj->model[6], x, y, z);
        }
        bobsledRun_sleds[team].turn *= 1.07;
        if (bobsledRun_sleds[team].turn > 40.0f) {
            bobsledRun_sleds[team].turn = 40.0f;
        }
    }
    bobsledRun_PlayerMotionUpdate(obj, bobsledRun_sleds[work->playerNo].player);
    bobsledRun_SnowLoop(team, obj->model[3]);
    bobsledRun_SledLayerSet(obj);
}
