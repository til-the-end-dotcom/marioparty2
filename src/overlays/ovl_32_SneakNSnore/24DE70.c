/*
 * Sneak 'n' Snore, everyone for themselves: the rules and the chain chomp.
 * The players sneak past a sleeping chain chomp, press the switch of their door and leave. The chain chomp wakes up
 * now and then and catches everyone who is not hidden in a barrel.
 * Phases of the game: start, play, finish, exit. The field is in 251680.c, the players in 252450.c.
 */
#include "common.h"
#include "game/gamework_data.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "overlays/ovl_32.h"
#include "game/effect.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define SEGMENTS 10
#define SEGMENT_LENGTH 80.0f
#define GROUND_Y 30.0f
#define TURN_ABS(x) ((x) > 0.0f ? (x) : 0.0f - (x))
/* nobody is a target of the chain chomp */
#define NO_TARGETS (sneakNSnore_ChompTargets[0] == -1 && sneakNSnore_ChompTargets[1] == -1 && sneakNSnore_ChompTargets[2] == -1 && sneakNSnore_ChompTargets[3] == -1)
#define IS_RUNNING (omPauseChk() + omAllPauseF == 0)
/* where the chain is tied up */
#define POLE_X 0.0f
#define POLE_Y 20.0f
#define POLE_Z 500.0f

/* flags in work[0] of the chain chomp */
enum { CHOMP_AWAKE = 1, CHOMP_JUMPS = 2, CHOMP_BITES = 4, CHOMP_RETURNS = 8 };

/* one part of the chain */
typedef struct ChainPart {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec oldPos;
    /* 0x18 */ Vec rot;
    /* 0x24 */ f32 range;
} ChainPart; // sizeof 0x28

extern u8 sneakNSnore_ChompFaceTex;
extern u8 sneakNSnore_ChompFaceNo;
extern s32 sneakNSnore_GameSeconds; // seconds of the game
extern u32 sneakNSnore_IntroTime;
extern u32 sneakNSnore_ResultTime;
extern s32 sneakNSnore_PlayTime;
extern s32 sneakNSnore_SecondsLeft; // seconds left
extern s32 sneakNSnore_WinnerTime;
extern s32 sneakNSnore_ResultWait;
extern s8 sneakNSnore_WinCameraState; // state of the camera at the end
extern s8 sneakNSnore_ResultType; // how the game ended
extern s8 sneakNSnore_Winner; // the winner
extern s8 sneakNSnore_IsResultMusicOn;
extern s8 sneakNSnore_ResultMessStep;
extern s8 sneakNSnore_GameStep;
extern s32 sneakNSnore_WakeTime; // frames until the chain chomp wakes up
extern s8 sneakNSnore_IsGoalSet;
extern s8 sneakNSnore_IsWaking;
extern s8 sneakNSnore_ChompTargets[4]; // targets of the chain chomp
extern f32 sneakNSnore_ChainStep;
extern f32 sneakNSnore_WinMotionFrame;
extern f32 sneakNSnore_BreathScale;
extern f32 sneakNSnore_BreathAngle;
extern f32 sneakNSnore_BreathSize;
extern s32 sneakNSnore_SleepTime;
extern s32 sneakNSnore_WakingTime;
extern s32 sneakNSnore_LookTime;
extern Vec sneakNSnore_ChompGoal; // where the chain chomp goes
extern s8 sneakNSnore_ChompTargetNo; // the player that is chased
extern u8 sneakNSnore_SleepKind;
extern u8 sneakNSnore_LastSleepKind;
extern u8 sneakNSnore_IsFastTurn;
extern ChainPart *sneakNSnore_ChainParts[SEGMENTS]; // the ten parts of the chain
extern s16 sneakNSnore_ChompFaceAwake;
extern s16 sneakNSnore_ChompFaceAsleep;

void sneakNSnore_DirectionGet(Vec *out, Vec *from, Vec *to);
void sneakNSnore_GameMain(omObjData *obj);
void sneakNSnore_ChompInit(omObjData *obj);
void sneakNSnore_ChompMain(omObjData *obj);
s8 sneakNSnore_PressedSwitchCount(void);
void sneakNSnore_ChainMove(omObjData *obj);
f32 sneakNSnore_AngleWrap(f32 angle);
f32 sneakNSnore_AngleStep(f32 from, f32 to, f32 step);
void sneakNSnore_CameraInit(void);

/* starts the minigame */
void sneakNSnore_OvlEntry(void) {
    Hu3DAnimInit(0x20);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(0x20, 0);
    omSysObjInit();
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omSetStatBit(omAddObj(1, 0, 0, -1, sneakNSnore_GameMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgPlayStatInitSet();
    HmfLightColorSet(1, 0x40, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
    sneakNSnore_CameraInit();
    sneakNSnore_ChompObj = omAddObj(1, 24, 3, -1, sneakNSnore_ChompInit);
    sneakNSnore_PlayerCreate();
    sneakNSnore_StageCreate();
    Hu3DBGColorSet(100, 100, 100);
    InitFadeIn(0, 0x10);
}

// Sets the start position and the lens of the camera.
void sneakNSnore_CameraInit(void) {
    s32 camIndex;

    Center.x = 0.0f;
    Center.y = -100.0f;
    Center.z = -100.0f;
    CRot.x = -25.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1600.0f;
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(camIndex, 30.0f, 80.0f, 8000.0f);
}

/* the rules of the game */
void sneakNSnore_GameMain(omObjData *obj) {
    switch (sneakNSnore_GameStep) {
        case 0:
            if (omSysExitReq == 1) {
                HuAudFXStopAll();
                if (!(HuAudStat & 4)) {
                    HuAudSeqFadeOut(40);
                } else {
                    HuAudSeqStop();
                }
                InitFadeOut(0, 20);
                sneakNSnore_GameStep = 1;
            }
            break;
        case 1:
            if (WipeStatGet() == 0 && !(HuAudStat & 4)) {
                omOvlReturnEx(1);
                sneakNSnore_GameStep = 2;
            }
            break;
    }
    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case 0:
            if (sneakNSnore_IntroTime == 60) {
                if (sneakNSnore_SwitchState[0] == 1) {
                    GMesCreate(GMES_MES_START_A);
                }
            } else if (sneakNSnore_IntroTime > 60) {
                if (GMesStatGet() == 0 || GMesStatGet() & 2) {
                    MgPlayStatGameSet();
                }
            }
            if (IS_RUNNING) {
                sneakNSnore_IntroTime++;
            }
            break;
        case 1:
            if (sneakNSnore_PlayTime == 0) {
                GMesCreate(GMES_MES_TIMER, sneakNSnore_GameSeconds, 160, 32);
                // Unused in the game: the ROM makes both calls and does nothing with the result.
                if (GMesStatGet() == 0 || GMesStatGet() & 2) {
                }
            } else if (sneakNSnore_PlayTime == sneakNSnore_GameSeconds * 30) {
                MgPlayStatFinishSet();
            }
            if (IS_RUNNING) {
                sneakNSnore_SecondsLeft = (sneakNSnore_GameSeconds * 30 - sneakNSnore_PlayTime) / 30;
                sneakNSnore_PlayTime++;
            }
            if (sneakNSnore_SecondsLeft < 0) {
                MgPlayStatFinishSet();
            } else {
                GMesTimerValueSet(sneakNSnore_SecondsLeft);
            }
            break;
        case 2:
            if (sneakNSnore_ResultTime == 0) {
                if (HuAudStat & 4) {
                    HuAudStat &= ~4;
                    HuAudSeqStop();
                } else {
                    HuAudSeqFadeOut(40);
                }
                MgSeStopAll();
                GMesTimerEnd();
            } else if (sneakNSnore_ResultTime == 30) {
                if (sneakNSnore_ResultMessStep == 0) {
                    GMesCreate(GMES_MES_FINISH_A);
                    sneakNSnore_ResultMessStep = 1;
                }
                if (_CheckFlag(FLAG_COASTER)) {
                    if (sneakNSnore_SecondsLeft <= 0) {
                        sneakNSnore_ResultType = 3;
                    } else {
                        s32 i;

                        for (i = 0; i < 4; i++) {
                            if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
                                if (MgPlayerObjs[i]->work[0] & PLAYER_SEEN) {
                                    sneakNSnore_ResultType = 3;
                                    break;
                                }
                                if (MgPlayerObjs[i]->work[0] & PLAYER_AWAY) {
                                    sneakNSnore_ResultType = 2;
                                    break;
                                }
                            } else if (MgPlayerObjs[i]->work[0] & PLAYER_AWAY) {
                                sneakNSnore_ResultType = 2;
                                break;
                            }
                        }
                    }
                } else {
                    if (MgPlayerObjs[0]->work[0] & PLAYER_SEEN && MgPlayerObjs[1]->work[0] & PLAYER_SEEN &&
                        MgPlayerObjs[2]->work[0] & PLAYER_SEEN && MgPlayerObjs[3]->work[0] & PLAYER_SEEN) {
                        sneakNSnore_ResultType = 1;
                    } else if (sneakNSnore_SecondsLeft <= 0) {
                        sneakNSnore_ResultType = 1;
                    } else {
                        sneakNSnore_ResultType = 2;
                    }
                }
                if (sneakNSnore_ResultType == 2) {
                    sneakNSnore_WinCameraState = 1;
                    if (sneakNSnore_Winner == -1) {
                        s32 winner;

                        do {
                            winner = rand8() >> 6;
                        } while (!(MgPlayerObjs[winner]->work[0] & PLAYER_AWAY));
                        sneakNSnore_Winner = winner;
                    }
                }
            } else if (sneakNSnore_ResultTime > 30) {
                if (GMesStatGet() == 0 || GMesStatGet() & 2) {
                    if (sneakNSnore_ResultType == 3 || sneakNSnore_ResultType == 1) {
                        if (sneakNSnore_IsResultMusicOn == 0) {
                            if (!_CheckFlag(FLAG_COASTER)) {
                                PlayMusic(87);
                                if (sneakNSnore_ResultMessStep == 1) {
                                    GMesCreate(GMES_MES_DRAW);
                                    sneakNSnore_ResultMessStep = 2;
                                }
                            }
                            sneakNSnore_IsResultMusicOn = 1;
                        }
                    }
                }
            }
            if (sneakNSnore_WinCameraState == 1) {
                if (IS_RUNNING) {
                    Vec to;
                    Vec from;
                    Vec dir;

                    CRot.x += 1.0f;
                    if (CRot.x > 0.0f) {
                        CRot.x = 0.0f;
                    }
                    CZoom -= 30.0f;
                    if (CZoom < 700.0f) {
                        CZoom = 700.0f;
                    }
                    if (MgPlayerObjs[sneakNSnore_Winner]->work[1] == 0) {
                        to.x = -225.0f;
                    } else if (MgPlayerObjs[sneakNSnore_Winner]->work[1] == 1) {
                        to.x = -80.0f;
                    } else if (MgPlayerObjs[sneakNSnore_Winner]->work[1] == 2) {
                        to.x = 80.0f;
                    } else if (MgPlayerObjs[sneakNSnore_Winner]->work[1] == 3) {
                        to.x = 225.0f;
                    }
                    to.y = 85.0f;
                    to.z = -700.0f;
                    from.x = Center.x;
                    from.y = Center.y;
                    from.z = Center.z;
                    sneakNSnore_DirectionGet(&dir, &from, &to);
                    Center.x += dir.x * 20.0f;
                    if (dir.x > 0.0f && Center.x > to.x) {
                        Center.x = to.x;
                    } else if (dir.x < 0.0f && Center.x < to.x) {
                        Center.x = to.x;
                    }
                    Center.y += dir.y * 20.0f;
                    if (dir.y > 0.0f && Center.y > to.y) {
                        Center.y = to.y;
                    } else if (dir.y < 0.0f && Center.y < to.y) {
                        Center.y = to.y;
                    }
                    Center.z += dir.z * 20.0f;
                    if (Center.z < to.z) {
                        Center.z = to.z;
                    }
                }
                if (CZoom == 700.0f && Center.z == -700.0f) {
                    sneakNSnore_WinCameraState = 2;
                }
            } else if (sneakNSnore_WinCameraState == 2 && sneakNSnore_ResultType == 2) {
                MgPlayerData *data;
                f32 end;

                if (sneakNSnore_IsResultMusicOn == 0) {
                    if (!_CheckFlag(FLAG_COASTER)) {
                        PlayMusic(81);
                        if (sneakNSnore_ResultMessStep == 1) {
                            GMesPosSet(GMesCreate(GMES_MES_WINNER, gPlayers[sneakNSnore_Winner].character), 160.0f, 160.0f);
                            sneakNSnore_ResultMessStep = 2;
                        }
                    }
                    sneakNSnore_IsResultMusicOn = 1;
                }
                data = MgPlayerObjs[sneakNSnore_Winner]->data;
                if (IS_RUNNING) {
                    sneakNSnore_WinMotionFrame += 1.0f;
                    Hu3DModelExplodeSet(MgPlayerObjs[sneakNSnore_Winner]->model[10], 0.5f, sneakNSnore_WinMotionFrame, 2);
                    Hu3DModelAttrChange(MgPlayerObjs[sneakNSnore_Winner]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(MgPlayerObjs[sneakNSnore_Winner]->model[9], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelPosSet(MgPlayerObjs[sneakNSnore_Winner]->model[9], MgPlayerObjs[sneakNSnore_Winner]->trans.x,
                                  MgPlayerObjs[sneakNSnore_Winner]->trans.y, MgPlayerObjs[sneakNSnore_Winner]->trans.z);
                }
                end = 118.0f;
                if (sneakNSnore_WinnerTime == 0) {
                    u32 dir;

                    data->texAnimModelNo = MgPlayerObjs[sneakNSnore_Winner]->model[9];
                    data->texAnimMotionNo = 2;
                    dir = CharFileNoTbl[gPlayers[data->playerNo].character].motionDir;
                    HuCharTexAnimLoad(data->texAnimModelNo, 2, gPlayers[data->playerNo].character, dir | 0xE0);
                    if (!_CheckFlag(FLAG_COASTER)) {
                        Hu3DMotionShiftSet(MgPlayerObjs[sneakNSnore_Winner]->model[9], Hu3DModelMotionGet(MgPlayerObjs[sneakNSnore_Winner]->motion[13]), 0, 1, 2);
                        if ((dir >> 16) == 6) {
                            CharVoicePlay(dir | 0x4F);
                        } else {
                            CharVoicePlay(dir | 0x4E);
                        }
                    } else {
                        Hu3DMotionShiftSet(MgPlayerObjs[sneakNSnore_Winner]->model[9], Hu3DModelMotionGet(MgPlayerObjs[sneakNSnore_Winner]->motion[0]), 0, 1, 2);
                    }
                    gPlayers[sneakNSnore_Winner].coins_mg_bonus += 10;
                } else if (!_CheckFlag(FLAG_COASTER) && Hu3DMotionTimeGet(MgPlayerObjs[sneakNSnore_Winner]->model[9]) >= end) {
                    Hu3DMotionAttrChange(MgPlayerObjs[sneakNSnore_Winner]->model[9], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                }
                if (sneakNSnore_IsResultMusicOn == 1 && !_CheckFlag(FLAG_COASTER)) {
                    if (sneakNSnore_ResultWait >= 90) {
                        InitFadeOut(0, 20);
                        MgPlayStatExitSet();
                    }
                    sneakNSnore_ResultWait++;
                }
                if (IS_RUNNING) {
                    sneakNSnore_WinnerTime++;
                }
            }
            if (_CheckFlag(FLAG_COASTER) && sneakNSnore_ResultTime == 90) {
                InitFadeOut(0, 20);
                MgPlayStatExitSet();
            }
            if (sneakNSnore_ResultType == 1 && sneakNSnore_IsResultMusicOn == 1 && !_CheckFlag(FLAG_COASTER)) {
                if (sneakNSnore_ResultWait >= 120) {
                    InitFadeOut(0, 20);
                    MgPlayStatExitSet();
                }
                sneakNSnore_ResultWait++;
            }
            if (IS_RUNNING) {
                sneakNSnore_ResultTime++;
            }
            break;
        case 3:
            if (WipeStatGet() == 0 && !(HuAudStat & 4)) {
                omOvlReturnEx(1);
            }
            break;
    }
}

// Loads a texture animation of the chain chomp and returns its motion.
s16 sneakNSnore_ChompFaceLoad(s16 model, s32 dirAndFile) {
    void *data;
    s32 anim;
    s16 motion;
    s16 idx;

    if (sneakNSnore_ChompFaceTex != 0xFF) {
        HmfAnimKill(sneakNSnore_ChompFaceTex);
        HmfAnimKill(sneakNSnore_ChompFaceNo);
    }
    data = DataRead(dirAndFile);
    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, "c165n_4_DEF");
    sneakNSnore_ChompFaceNo = anim;
    idx = anim;
    HmfAnimFlagSet(idx, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    DataClose(data);
    motion = HmfAnimTbl[idx].dataNo;
    sneakNSnore_ChompFaceTex = HmfAnimLink(HmfModelData[model].hmf, anim, 0, "c165n_4_DEF");
    Hu3DModelRemakeStatic(model);
    return motion;
}

// Switches the chain chomp to another texture animation.
void sneakNSnore_ChompFaceSet(s16 model, s16 motion) {
    HmfAnimPlayer *work;

    if (sneakNSnore_ChompFaceTex != 0xFF) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[sneakNSnore_ChompFaceTex];
            work->dataNo = motion;
            work->bankNo = 0;
            work->attr = 0;
            work->time = 0;
            work->frameNo = 0;
        }
    }
}

/* loads the chain chomp and its chain */
void sneakNSnore_ChompInit(omObjData *obj) {
    u16 attr = 0xAC9;
    s32 dir = 0x420000;
    MgPlayerData *data;
    s32 i;
    s32 part;

    sneakNSnore_ChompFaceTex = 0xFF;
    obj->func = sneakNSnore_ChompMain;
    obj->trans.x = 100.0f;
    obj->trans.y = 30.0f;
    obj->trans.z = 550.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 350.0f;
    obj->rot.z = 20.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
    obj->work[0] = 0;
    obj->model[0] = ModelRead3(0x420015, 0xAC9);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
    obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgPlayerData));
    data = obj->data;
    data->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    data->texAnimModelNo = obj->model[0];
    data->texAnimMotionNo = 0;
    obj->model[1] = ModelRead3(0xD, 0xAC9);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 30.0f, obj->trans.z);
    obj->model[2] = ModelRead3(0x420014, 0xA09);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + 20.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelLightCreate(obj->model[2], 1);
    Hu3DModelLightDirSet(obj->model[2], 0.0f, 69.0f, 100.0f);
    Hu3DModelLightColorSet(obj->model[2], 0x20, 0x40, 0x40);
    obj->model[3] = ModelRead3(0x42001A, 0xA0D);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y + 20.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[3], 1.5f, 1.5f, 1.5f);
    Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
    sneakNSnore_ChompFaceAwake = HuSprAnimDataLoad(0x420018);
    sneakNSnore_ChompFaceAsleep = HuSprAnimDataLoad(0x420019);
    MotionRead(obj, 0, 0x420015);
    data->motions[0].texAnimNo = sneakNSnore_ChompFaceAwake;
    MotionRead(obj, 2, 0x420017);
    data->motions[2].texAnimNo = sneakNSnore_ChompFaceAwake;
    MotionRead(obj, 1, 0x420016);
    data->motions[1].texAnimNo = sneakNSnore_ChompFaceAsleep;
    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[1]), 0, 80, 2);
    sneakNSnore_ChompFaceLoad(obj->model[0], 0x420019);
    for (i = 4, part = 0; i < 14; i++, part++) {
        obj->model[i] = ModelRead3(dir | 0x10, attr);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        sneakNSnore_ChainParts[part] = HuMemAllocTag(sizeof(ChainPart), OM_OBJ_TAG);
        obj->model[i + 10] = ModelRead3(0xD, 0x2D9);
    }
    for (i = 0; i < SEGMENTS; i++) {
        if (i == 0) {
            f32 x = sindf(obj->rot.y) * 50.0f;
            f32 z = cosdf(obj->rot.y) * 50.0f;

            sneakNSnore_ChainParts[i]->pos.x = sneakNSnore_ChainParts[i]->oldPos.x = obj->trans.x - x;
            sneakNSnore_ChainParts[i]->pos.y = sneakNSnore_ChainParts[i]->oldPos.y = 60.0f;
            sneakNSnore_ChainParts[i]->pos.z = sneakNSnore_ChainParts[i]->oldPos.z = obj->trans.z - z;
            sneakNSnore_ChainParts[i]->rot.x = obj->rot.x;
            sneakNSnore_ChainParts[i]->rot.y = obj->rot.y;
            sneakNSnore_ChainParts[i]->rot.z = obj->rot.z;
            sneakNSnore_ChainParts[i]->range = 880.0f;
        } else {
            ChainPart *prev = sneakNSnore_ChainParts[i - 1];
            f32 angle;

            if (prev->pos.y - 20.0f > GROUND_Y) {
                sneakNSnore_ChainParts[i]->pos.y = prev->pos.y - 20.0f;
            } else {
                sneakNSnore_ChainParts[i]->pos.y = GROUND_Y;
            }
            angle = i * 36 + 90;
            sneakNSnore_ChainParts[i]->pos.x = sindf(angle) * 70.0f + -60.0f;
            sneakNSnore_ChainParts[i]->pos.z = cosdf(angle) * 70.0f + 450.0f;
            sneakNSnore_ChainParts[i]->rot.y = atan2df(prev->pos.x - sneakNSnore_ChainParts[i]->pos.x, prev->pos.z - sneakNSnore_ChainParts[i]->pos.z);
            sneakNSnore_ChainParts[i]->oldPos.x = sneakNSnore_ChainParts[i]->pos.x;
            sneakNSnore_ChainParts[i]->oldPos.y = sneakNSnore_ChainParts[i]->pos.y;
            sneakNSnore_ChainParts[i]->oldPos.z = sneakNSnore_ChainParts[i]->pos.z;
            sneakNSnore_ChainParts[i]->range = (SEGMENTS - i) * SEGMENT_LENGTH;
        }
        Hu3DModelPosSet(obj->model[i + 4], sneakNSnore_ChainParts[i]->pos.x, sneakNSnore_ChainParts[i]->pos.y, sneakNSnore_ChainParts[i]->pos.z);
        Hu3DModelPosSet(obj->model[i + 14], sneakNSnore_ChainParts[i]->pos.x, 20.0f, sneakNSnore_ChainParts[i]->pos.z);
        Hu3DModelScaleSet(obj->model[i + 14], 0.5f, 0.5f, 0.5f);
    }
}

/* the chain chomp: sleeps, wakes up, and catches who is not in a barrel */
void sneakNSnore_ChompMain(omObjData *obj) {
    s16 least;
    s16 most;
    s32 i;

    Hu3DModelPosSet(obj->model[1], obj->trans.x, 30.0f, obj->trans.z);
    switch (sneakNSnore_PressedSwitchCount()) {
        case 0:
            least = 60;
            most = 150;
            break;
        case 1:
        case 2:
            least = 50;
            most = 120;
            break;
        default:
            least = 30;
            most = 90;
            break;
    }
    if (sneakNSnore_BreathAngle == 0.0f) {
        if (sneakNSnore_SleepTime >= least - 180) {
            sneakNSnore_BreathSize = 5.0f;
        } else {
            sneakNSnore_BreathSize = (rand8() * 5 >> 8) + 1;
        }
    }
    if (mgPlayStat == 1 && sneakNSnore_IsWaking == 0 && sneakNSnore_SleepTime >= sneakNSnore_WakeTime && sneakNSnore_BreathAngle == 90.0f && sneakNSnore_BreathSize == 5.0f) {
        sneakNSnore_IsWaking = 1;
        sneakNSnore_IsFastTurn = rand8() >> 7;
    }
    if (sneakNSnore_IsWaking != 0) {
        s32 frames;

        Hu3DModelScaleSet(obj->model[2], 0.0f, 0.0f, 0.0f);
        frames = Hu3DModelMotionMaxTimeGet(obj->model[3]);
        if (sneakNSnore_WakingTime == 0) {
            sneakNSnore_ChompWaking = 1;
            Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y + 20.0f, obj->trans.z);
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
            HuAudFXPlay(0x2D1);
            HuAudSubSeqPlay(90);
            HuAudStat |= 4;
        } else if (sneakNSnore_WakingTime == frames / 2) {
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            sneakNSnore_ChompFaceSet(obj->model[0], sneakNSnore_ChompFaceAwake);
        } else if (sneakNSnore_WakingTime == 30) {
            HuAudStat &= ~4;
        } else if (sneakNSnore_WakingTime >= 36) {
            obj->work[0] |= CHOMP_AWAKE;
            sneakNSnore_WakingTime = 0;
            sneakNSnore_SleepTime = 0;
            sneakNSnore_BreathAngle = 0.0f;
            sneakNSnore_WakeTime = most * rand8() >> 8;
            if (sneakNSnore_WakeTime < least) {
                sneakNSnore_WakeTime = least;
            }
            sneakNSnore_IsWaking = 0;
            sneakNSnore_ChompWaking = 0;
        }
        if (sneakNSnore_IsWaking != 0) {
            sneakNSnore_WakingTime++;
        }
    } else {
        if (obj->work[0] == 0 && (mgPlayStat == 0 || mgPlayStat == 1)) {
            if (sneakNSnore_BreathAngle == 0.0f) {
                HuAudFXPlay(0x2BA);
            } else if (sneakNSnore_BreathAngle == 90.0f) {
                HuAudFXPlay(0x2BB);
            }
        }
        sneakNSnore_BreathScale = sindf(sneakNSnore_BreathAngle) * sneakNSnore_BreathSize / 5.0f + 0.5f;
        sneakNSnore_BreathScale *= obj->scale.x;
        Hu3DModelScaleSet(obj->model[2], sneakNSnore_BreathScale, sneakNSnore_BreathScale, sneakNSnore_BreathScale);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + 20.0f, obj->trans.z);
    }
    if (obj->work[0] == 0) {
        if (mgPlayStat == 1) {
            sneakNSnore_SleepTime++;
        }
        if (sneakNSnore_BreathAngle == 0.0f) {
            sneakNSnore_SleepKind = rand8() * 3 >> 8;
            if (sneakNSnore_SleepKind == sneakNSnore_LastSleepKind) {
                if (sneakNSnore_SleepKind == 0) {
                    sneakNSnore_SleepKind = 1;
                } else if (sneakNSnore_SleepKind == 1) {
                    sneakNSnore_SleepKind = 2;
                } else {
                    sneakNSnore_SleepKind = 0;
                }
            }
        }
        switch (sneakNSnore_SleepKind) {
            case 0:
                sneakNSnore_BreathAngle += 2.0f;
                sneakNSnore_LastSleepKind = 0;
                break;
            case 1:
                sneakNSnore_BreathAngle += 3.0f;
                sneakNSnore_LastSleepKind = 1;
                break;
            case 2:
                sneakNSnore_BreathAngle += 5.0f;
                sneakNSnore_LastSleepKind = 2;
                break;
        }
        if (sneakNSnore_BreathAngle >= 180.0f) {
            sneakNSnore_BreathAngle = 0.0f;
        }
    }
    if (mgPlayStat != 1 && NO_TARGETS) {
        obj->work[0] = 0;
    }
    if (obj->work[0] == CHOMP_AWAKE) {
        for (i = 0; i < 4; i++) {
            if (MgPlayerObjs[i]->work[0] == 0) {
                if (sneakNSnore_HasWalked[i] == 0 || MgPlayerStateGet(MgPlayerObjs[i]) != 2) {
                    sneakNSnore_ChompTargets[i] = ((MgPlayerData *) MgPlayerObjs[i]->data)->playerNo;
                } else if (Hu3DMotionTimeGet(MgPlayerObjs[i]->model[0]) <= 36.0f) {
                    sneakNSnore_ChompTargets[i] = ((MgPlayerData *) MgPlayerObjs[i]->data)->playerNo;
                }
                if (MgPlayerObjs[i]->trans.z <= -450.0f) {
                    sneakNSnore_ChompTargets[i] = -1;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (sneakNSnore_ChompTargets[i] != -1) {
            if (Hu3DMotionTimeGet(MgPlayerObjs[i]->model[0]) >= 36.0f) {
                Hu3DMotionTimeSet(MgPlayerObjs[i]->model[0], 36.0f);
            }
        }
    }
    if (NO_TARGETS) {
        obj->rot.y = sneakNSnore_AngleWrap(obj->rot.y);
        if (TURN_ABS(350.0f - obj->rot.y) > 20.0f) {
            obj->rot.y = sneakNSnore_AngleStep(obj->rot.y, 350.0f, 20.0f);
        } else {
            obj->rot.y = 350.0f;
        }
        if (sneakNSnore_LookTime > 60) {
            obj->work[0] = 0;
            sneakNSnore_ChompFaceSet(obj->model[0], sneakNSnore_ChompFaceAsleep);
            sneakNSnore_LookTime = 0;
        } else {
            sneakNSnore_LookTime++;
        }
        if (obj->work[0] != 0) {
            Hu3DModelScaleSet(obj->model[2], 0.0f, 0.0f, 0.0f);
            sneakNSnore_ChompFaceSet(obj->model[0], sneakNSnore_ChompFaceAwake);
        }
        if (_CheckFlag(FLAG_COASTER)) {
            s32 player;

            for (player = 0; player < 4; player++) {
                if (mgPlayStat == 1 && !(gPlayers[player].flags & PLAYER_IS_CPU) && MgPlayerObjs[player]->work[0] & PLAYER_CAUGHT) {
                    MgPlayStatFinishSet();
                    break;
                }
            }
        }
        if (mgPlayStat == 1 && MgPlayerObjs[0]->work[0] & PLAYER_CAUGHT && MgPlayerObjs[1]->work[0] & PLAYER_CAUGHT &&
            MgPlayerObjs[2]->work[0] & PLAYER_CAUGHT && MgPlayerObjs[3]->work[0] & PLAYER_CAUGHT) {
            MgPlayStatFinishSet();
        }
        if (MgPlayerObjs[0]->work[0] & PLAYER_CAUGHT || MgPlayerObjs[1]->work[0] & PLAYER_CAUGHT ||
            MgPlayerObjs[2]->work[0] & PLAYER_CAUGHT || MgPlayerObjs[3]->work[0] & PLAYER_CAUGHT) {
            sneakNSnore_ChainMove(obj);
        }
    } else {
        f32 best;
        f32 dist;
        f32 angle;

        if (obj->work[0] != 0) {
            Hu3DModelScaleSet(obj->model[2], 0.0f, 0.0f, 0.0f);
            sneakNSnore_ChompFaceSet(obj->model[0], sneakNSnore_ChompFaceAwake);
        }
        best = 1500000.0f;
        for (i = 0; i < 4; i++) {
            if (sneakNSnore_ChompTargets[i] != -1) {
                dist = (MgPlayerObjs[i]->trans.x - obj->trans.x) * (MgPlayerObjs[i]->trans.x - obj->trans.x) +
                       (MgPlayerObjs[i]->trans.z - obj->trans.z) * (MgPlayerObjs[i]->trans.z - obj->trans.z);
                if (dist < best) {
                    best = dist;
                    sneakNSnore_ChompTargetNo = i;
                }
            }
        }
        if (obj->work[0] == CHOMP_AWAKE) {
            if (sneakNSnore_IsGoalSet == 0) {
                sneakNSnore_ChompGoal.x = MgPlayerObjs[sneakNSnore_ChompTargetNo]->trans.x;
                sneakNSnore_ChompGoal.z = MgPlayerObjs[sneakNSnore_ChompTargetNo]->trans.z;
                sneakNSnore_IsGoalSet = 1;
            }
            angle = sneakNSnore_AngleWrap(atan2df(sneakNSnore_ChompGoal.x - obj->trans.x, sneakNSnore_ChompGoal.z - obj->trans.z));
            obj->rot.y = sneakNSnore_AngleWrap(obj->rot.y);
            if (TURN_ABS(angle - obj->rot.y) > 10.0f) {
                if (sneakNSnore_IsFastTurn == 0) {
                    obj->rot.y = sneakNSnore_AngleStep(obj->rot.y, angle, 10.0f);
                } else {
                    obj->rot.y = sneakNSnore_AngleStep(obj->rot.y, angle, 20.0f);
                }
            } else {
                dist = (sneakNSnore_ChompGoal.x - obj->trans.x) * (sneakNSnore_ChompGoal.x - obj->trans.x) +
                       (sneakNSnore_ChompGoal.z - obj->trans.z) * (sneakNSnore_ChompGoal.z - obj->trans.z);
                if (dist <= 900.0f) {
                    MgPlayerObjs[sneakNSnore_ChompTargetNo]->work[0] |= PLAYER_SEEN;
                    obj->work[0] |= CHOMP_JUMPS;
                    HuAudFXPlay(0x2C0);
                } else {
                    obj->trans.x += sindf(obj->rot.y) * 30.0f;
                    obj->trans.z += cosdf(obj->rot.y) * 30.0f;
                }
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[2]), 0, 50, 2);
            }
        } else if (obj->work[0] & CHOMP_JUMPS) {
            sneakNSnore_ChompGoal.x = 250.0f;
            sneakNSnore_ChompGoal.y = 150.0f;
            sneakNSnore_ChompGoal.z = 450.0f;
            angle = sneakNSnore_AngleWrap(atan2df(sneakNSnore_ChompGoal.x - obj->trans.x, sneakNSnore_ChompGoal.z - obj->trans.z));
            obj->rot.y = sneakNSnore_AngleWrap(obj->rot.y);
            if (TURN_ABS(angle - obj->rot.y) > 20.0f && obj->trans.z < 450.0f) {
                obj->rot.y = sneakNSnore_AngleStep(obj->rot.y, angle, 20.0f);
            } else {
                f32 distZ;

                dist = (sneakNSnore_ChompGoal.x - obj->trans.x) * (sneakNSnore_ChompGoal.x - obj->trans.x);
                distZ = (sneakNSnore_ChompGoal.z - obj->trans.z) * (sneakNSnore_ChompGoal.z - obj->trans.z);
                obj->rot.x = atan2df((sneakNSnore_ChompGoal.y - obj->trans.y) * (sneakNSnore_ChompGoal.y - obj->trans.y), dist + distZ);
                if (obj->trans.z >= 450.0f) {
                    obj->rot.y = 0.0f;
                    obj->work[0] = (obj->work[0] | CHOMP_BITES) & ~CHOMP_JUMPS;
                } else {
                    obj->trans.x += sindf(obj->rot.y) * 30.0f;
                    if (obj->trans.x > 250.0f) {
                        obj->trans.x = 250.0f;
                    }
                    obj->trans.y += sindf(obj->rot.x) * 30.0f;
                    if (obj->trans.y > 150.0f) {
                        obj->trans.y = 150.0f;
                    }
                    obj->trans.z += cosdf(obj->rot.y) * 30.0f;
                }
            }
        } else if (obj->work[0] & CHOMP_BITES) {
            MgPlayerObjs[sneakNSnore_ChompTargetNo]->work[0] |= PLAYER_CAUGHT;
            if (MgPlayerObjs[sneakNSnore_ChompTargetNo]->trans.y <= 0.0f) {
                obj->work[0] = (obj->work[0] | CHOMP_RETURNS) & ~CHOMP_BITES;
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 49, 2);
            }
        } else if (obj->work[0] & CHOMP_RETURNS) {
            sneakNSnore_ChompGoal.x = 100.0f;
            sneakNSnore_ChompGoal.y = 30.0f;
            sneakNSnore_ChompGoal.z = 550.0f;
            dist = (sneakNSnore_ChompGoal.x - obj->trans.x) * (sneakNSnore_ChompGoal.x - obj->trans.x) +
                   (sneakNSnore_ChompGoal.z - obj->trans.z) * (sneakNSnore_ChompGoal.z - obj->trans.z);
            if (dist <= 100.0f) {
                obj->rot.x = sneakNSnore_AngleStep(obj->rot.x, 0.0f, 10.0f);
                if (obj->rot.x == 0.0f && obj->rot.z == 20.0f) {
                    sneakNSnore_ChompTargets[sneakNSnore_ChompTargetNo] = -1;
                    sneakNSnore_IsGoalSet = 0;
                    if (!NO_TARGETS) {
                        obj->work[0] = CHOMP_AWAKE;
                    }
                }
                if (NO_TARGETS) {
                    obj->rot.y = sneakNSnore_AngleStep(obj->rot.y, 350.0f, 20.0f);
                    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[1]), 0, 80, 2);
                }
            } else {
                angle = sneakNSnore_AngleWrap(atan2df(sneakNSnore_ChompGoal.x - obj->trans.x, sneakNSnore_ChompGoal.z - obj->trans.z));
                obj->rot.y = sneakNSnore_AngleWrap(obj->rot.y);
                obj->rot.y = sneakNSnore_AngleStep(obj->rot.y, angle, 20.0f);
                obj->rot.x = atan2df((sneakNSnore_ChompGoal.y - obj->trans.y) * (sneakNSnore_ChompGoal.y - obj->trans.y), dist);
                obj->trans.x += sindf(obj->rot.y) * 10.0f;
                obj->trans.y -= sindf(obj->rot.x) * 10.0f;
                obj->trans.z += cosdf(obj->rot.y) * 10.0f;
            }
        }
        sneakNSnore_ChainMove(obj);
    }
}

/* number of switches that were pressed */
s8 sneakNSnore_PressedSwitchCount(void) {
    s8 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (sneakNSnore_SwitchState[i] == 2) {
            count++;
        }
    }
    return count;
}

/* pulls the chain behind the chain chomp */
void sneakNSnore_ChainMove(omObjData *obj) {
    f32 speed;
    ChainPart *prev;
    ChainPart *next;
    s32 i;

    speed = (sneakNSnore_ChainParts[0]->oldPos.x - sneakNSnore_ChainParts[0]->pos.x) * (sneakNSnore_ChainParts[0]->oldPos.x - sneakNSnore_ChainParts[0]->pos.x) +
            (sneakNSnore_ChainParts[0]->oldPos.y - sneakNSnore_ChainParts[0]->pos.y) * (sneakNSnore_ChainParts[0]->oldPos.y - sneakNSnore_ChainParts[0]->pos.y);
    speed = kmc_sqrtf(speed + (sneakNSnore_ChainParts[0]->oldPos.z - sneakNSnore_ChainParts[0]->pos.z) * (sneakNSnore_ChainParts[0]->oldPos.z - sneakNSnore_ChainParts[0]->pos.z));
    sneakNSnore_ChainStep += speed;
    for (i = 0; i < SEGMENTS; i++) {
        f32 dist;

        dist = kmc_sqrtf((POLE_X - sneakNSnore_ChainParts[i]->pos.x) * (POLE_X - sneakNSnore_ChainParts[i]->pos.x) +
               (POLE_Y - sneakNSnore_ChainParts[i]->pos.y) * (POLE_Y - sneakNSnore_ChainParts[i]->pos.y) +
                             (POLE_Z - sneakNSnore_ChainParts[i]->pos.z) * (POLE_Z - sneakNSnore_ChainParts[i]->pos.z));
        if (i == 0) {
            if (sneakNSnore_ChainStep >= SEGMENT_LENGTH) {
                sneakNSnore_ChainParts[0]->oldPos.x = sneakNSnore_ChainParts[0]->pos.x;
                sneakNSnore_ChainParts[0]->oldPos.y = sneakNSnore_ChainParts[0]->pos.y;
                sneakNSnore_ChainParts[0]->oldPos.z = sneakNSnore_ChainParts[0]->pos.z;
            }
            sneakNSnore_ChainParts[0]->rot.x = obj->rot.x;
            sneakNSnore_ChainParts[0]->rot.y = obj->rot.y;
            sneakNSnore_ChainParts[0]->pos.x = obj->trans.x - sindf(obj->rot.y) * 10.0f;
            sneakNSnore_ChainParts[0]->pos.y = obj->trans.y - sindf(obj->rot.x) * 10.0f;
            if (sneakNSnore_ChainParts[i]->pos.y < GROUND_Y) {
                sneakNSnore_ChainParts[i]->pos.y = GROUND_Y;
            }
            sneakNSnore_ChainParts[0]->pos.z = obj->trans.z - cosdf(obj->rot.y) * 10.0f;
        } else {
            Vec from;
            Vec to;
            Vec dir;
            f32 length;

            if (sneakNSnore_ChainStep >= SEGMENT_LENGTH) {
                sneakNSnore_ChainParts[i]->oldPos.x = sneakNSnore_ChainParts[i]->pos.x;
                sneakNSnore_ChainParts[i]->oldPos.y = sneakNSnore_ChainParts[i]->pos.y;
                sneakNSnore_ChainParts[i]->oldPos.z = sneakNSnore_ChainParts[i]->pos.z;
                if (i == SEGMENTS - 1 && sneakNSnore_ChainStep >= SEGMENT_LENGTH) {
                    sneakNSnore_ChainStep -= SEGMENT_LENGTH;
                }
            }
            prev = sneakNSnore_ChainParts[i - 1];
            // Unused in the game: next is not used in this loop, but the ROM still calculates the index a second time.
            if (i < SEGMENTS - 1) {
                next = sneakNSnore_ChainParts[i + 1];
            }
            if (dist >= sneakNSnore_ChainParts[i]->range) {
                from.x = sneakNSnore_ChainParts[i]->pos.x;
                from.y = sneakNSnore_ChainParts[i]->pos.y;
                from.z = sneakNSnore_ChainParts[i]->pos.z;
                length = (prev->oldPos.x - sneakNSnore_ChainParts[i]->pos.x) * (prev->oldPos.x - sneakNSnore_ChainParts[i]->pos.x);
                length += (prev->oldPos.y - sneakNSnore_ChainParts[i]->pos.y) * (prev->oldPos.y - sneakNSnore_ChainParts[i]->pos.y);
                length += (prev->oldPos.z - sneakNSnore_ChainParts[i]->pos.z) * (prev->oldPos.z - sneakNSnore_ChainParts[i]->pos.z);
                length = kmc_sqrtf(length);
                if (length > SEGMENT_LENGTH) {
                    f32 angle = atan2df(prev->oldPos.x - POLE_X, prev->oldPos.z - POLE_Z);
                    to.x = sindf(angle) * sneakNSnore_ChainParts[i]->range + POLE_X;
                    to.y = prev->pos.y;
                    to.z = cosdf(angle) * sneakNSnore_ChainParts[i]->range + POLE_Z;
                } else {
                    to.x = (POLE_X - obj->trans.x) * i / 10.0f + obj->trans.x;
                    to.y = (POLE_Y - obj->trans.y) * i / 10.0f + obj->trans.y;
                    to.z = (POLE_Z - obj->trans.z) * i / 10.0f + obj->trans.z;
                }
            } else {
                from.x = sneakNSnore_ChainParts[i]->pos.x;
                from.y = sneakNSnore_ChainParts[i]->pos.y;
                from.z = sneakNSnore_ChainParts[i]->pos.z;
                to.x = prev->oldPos.x;
                to.y = prev->oldPos.y;
                to.z = prev->oldPos.z;
            }
            sneakNSnore_DirectionGet(&dir, &from, &to);
            sneakNSnore_ChainParts[i]->pos.x += speed * dir.x;
            sneakNSnore_ChainParts[i]->pos.z += speed * dir.z;
            if (dir.x > 0.0f && sneakNSnore_ChainParts[i]->pos.x > to.x) {
                sneakNSnore_ChainParts[i]->pos.x = to.x;
            } else if (dir.x < 0.0f && sneakNSnore_ChainParts[i]->pos.x < to.x) {
                sneakNSnore_ChainParts[i]->pos.x = to.x;
            }
            if (dir.y > 0.0f && sneakNSnore_ChainParts[i]->pos.y > to.y) {
                sneakNSnore_ChainParts[i]->pos.y = to.y;
            } else if (dir.y < 0.0f && sneakNSnore_ChainParts[i]->pos.y < to.y) {
                sneakNSnore_ChainParts[i]->pos.y = to.y;
            }
            if (dir.z > 0.0f && sneakNSnore_ChainParts[i]->pos.z > to.z) {
                sneakNSnore_ChainParts[i]->pos.z = to.z;
            } else if (dir.z < 0.0f && sneakNSnore_ChainParts[i]->pos.z < to.z) {
                sneakNSnore_ChainParts[i]->pos.z = to.z;
            }
            sneakNSnore_ChainParts[i]->pos.y += speed * dir.y;
        }
        Hu3DModelPosSet(obj->model[i + 4], sneakNSnore_ChainParts[i]->pos.x, sneakNSnore_ChainParts[i]->pos.y, sneakNSnore_ChainParts[i]->pos.z);
        Hu3DModelPosSet(obj->model[i + 14], sneakNSnore_ChainParts[i]->pos.x, POLE_Y, sneakNSnore_ChainParts[i]->pos.z);
    }
    for (i = 1; i < SEGMENTS - 1; i++) {
        prev = sneakNSnore_ChainParts[i - 1];
        next = sneakNSnore_ChainParts[i + 1];
        if (obj->work[0] != 0) {
            sneakNSnore_ChainParts[i]->pos.x = (prev->oldPos.x + next->pos.x) / 2.0f;
            sneakNSnore_ChainParts[i]->pos.y = (prev->oldPos.y + next->pos.y) / 2.0f;
            sneakNSnore_ChainParts[i]->pos.z = (prev->oldPos.z + next->pos.z) / 2.0f;
        }
        if (obj->work[0] & CHOMP_RETURNS || obj->work[0] == 0) {
            sneakNSnore_ChainParts[i]->pos.y -= 8.0f;
        }
        if (sneakNSnore_ChainParts[i]->pos.y < GROUND_Y) {
            sneakNSnore_ChainParts[i]->pos.y = GROUND_Y;
        }
        Hu3DModelPosSet(obj->model[i + 4], sneakNSnore_ChainParts[i]->pos.x, sneakNSnore_ChainParts[i]->pos.y, sneakNSnore_ChainParts[i]->pos.z);
        Hu3DModelPosSet(obj->model[i + 14], sneakNSnore_ChainParts[i]->pos.x, POLE_Y, sneakNSnore_ChainParts[i]->pos.z);
    }
}

/* an angle between 0 and 360 */
f32 sneakNSnore_AngleWrap(f32 angle) {
    if (angle < 0.0f) {
        while (angle < 0.0f) {
            angle += 360.0f;
        }
    } else if (angle >= 360.0f) {
        while (angle >= 360.0f) {
            angle -= 360.0f;
        }
    }
    return angle;
}

/* turns from one angle to another, the short way around */
f32 sneakNSnore_AngleStep(f32 from, f32 to, f32 step) {
    f32 diff = to - from;
    f32 result;

    if (diff > -step && diff < step) {
        result = to;
    } else if (diff <= -180.0f) {
        result = from + step;
    } else if (diff <= 180.0f && diff >= 0.0f) {
        result = from + step;
    } else if (diff > 180.0f) {
        result = from - step;
    } else if (diff > -180.0f && diff < 0.0f) {
        to = from - step;
        result = to;
    } else {
        result = to;
    }
    return result;
}

// Unit vector from one position to another.
void sneakNSnore_DirectionGet(Vec *out, Vec *from, Vec *to) {
    f32 length;

    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
    length = out->x * out->x + out->y * out->y;
    length = kmc_sqrtf(length + out->z * out->z);
    if (length != 0.0f) {
        out->x /= length;
        out->y /= length;
        out->z /= length;
    }
}
