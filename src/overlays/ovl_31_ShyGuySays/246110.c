/*
 * Shy Guy Says, everyone for themselves: the whole minigame.
 * The captain raises one of two flags, and the players have to raise the same one. Who picks the wrong flag or none in
 * time is out; the last player wins.
 * Objects: captain, players, clouds, sparks. Also a list of sounds that play after a delay, and motions that blend
 * into each other. The computer players watch the captain and get better or worse with their level.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_31.h"
#include "engine/mallocblock.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/mgplayer.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "math.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define IS_PAUSED() (omPauseChk() + omAllPauseF != 0)

const s16 shyGuySays_StartMess[] = { 0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0 };

void shyGuySays_OvlEntry(void);
void shyGuySays_GameInit(omObjData *obj);
void shyGuySays_GameMain(omObjData *obj);
void shyGuySays_GameExit(void);
void shyGuySays_EndMain(omObjData *obj);
void shyGuySays_CoasterEndMain(omObjData *obj);
void shyGuySays_StopCheck(omObjData *obj);
void shyGuySays_CameraInit(void);
void shyGuySays_CameraWinnerMove(omObjData *obj, f32 rate);
void shyGuySays_SoundClear(void);
void shyGuySays_SoundAdd(s16 seNo, s16 delay, s16 player);
void shyGuySays_SoundMain(void);
void shyGuySays_InverseTableCreate(void);
void shyGuySays_InverseTableKill(void);
u16 shyGuySays_Random(u16 max);
void shyGuySays_RandomSeedSet(u16 seed);
f32 shyGuySays_AngleStep(f32 target, f32 current, f32 speed);
f32 shyGuySays_AngleGet(f32 x, f32 z);
void shyGuySays_MotionStart(s16 modelId, ShyMotion *motion, s16 direction);
void shyGuySays_MotionEndHold(s16 modelId);
void shyGuySays_MotionSwap(s16 modelId);
s32 shyGuySays_MotionChangeCheck(s16 modelId);
void shyGuySays_ModelPosSet(s16 modelId, omObjData *obj);
void shyGuySays_PlayerMotionLoad(omObjData *obj, ShyPlayer *player, u16 no, s32 file);
void shyGuySays_ModelPartSet(s16 srcModel, s16 dstModel, u16 srcNo, u16 dstNo);
s32 shyGuySays_ModelPartFind(s16 model, char *name);
void shyGuySays_PlayerCreate(void);
void shyGuySays_PlayerInit(omObjData *obj);
void shyGuySays_PlayerMain(omObjData *obj);
void shyGuySays_ComMain(omObjData *obj);
void shyGuySays_PlayerActionStart(omObjData *obj, s16 action);
void shyGuySays_ComAnswer(s32 answer);
void shyGuySays_PlayerLateAnswer(void);
void shyGuySays_PlayerStop(void);
s16 shyGuySays_FlagsDownCheck(void);
s16 shyGuySays_PlayerMotionCheck(void);
void shyGuySays_PlayerRestart(void);
s16 shyGuySays_PlayerOutCheck(void);
s16 shyGuySays_PlayerAnswerCheck(u16 player, s16 answer);
void shyGuySays_PlayerHit(s16 playerNo);
void shyGuySays_RankGet(s16 *rank);
void shyGuySays_RankSet(s16 rank);
void shyGuySays_PlayerClear(ShyPlayer *player, u8 no);
s32 shyGuySays_ComChanceGet(ShyPlayer *player);
s32 shyGuySays_HumanLeftCheck(void);
void shyGuySays_PlayerShadowMain(omObjData *obj);
void shyGuySays_StageInit(omObjData *obj);
void shyGuySays_CloudMain(omObjData *obj);
void shyGuySays_StageKill(void);
s32 shyGuySays_AnimLoad(s32);
void shyGuySays_SparkCreate(void);
void shyGuySays_SparkMain(void);
s16 shyGuySays_SparkAdd(f32 x, f32 y, f32 z, s16 anim, u16 flags, u16 time);
void shyGuySays_CaptainInit(omObjData *obj);
void shyGuySays_CaptainMain(omObjData *obj);
void shyGuySays_CaptainPoseMain(omObjData *obj, u16 action);
s16 shyGuySays_CaptainMotionCheck(omObjData *obj);
f32 shyGuySays_CaptainFrameGet(void);
s16 shyGuySays_CaptainFlagGet(void);
s16 shyGuySays_CannonReadyCheck(void);
void shyGuySays_FlagWave(s16 modelId, s16 objNo, f32 amount, ShyFlagPoint *front, ShyFlagPoint *back, f32 scaleX, f32 scaleY, f32 scaleZ);
void shyGuySays_TimeMarkCreate(void);
void shyGuySays_TimeMarkSet(s32 limit, s32 time);
void shyGuySays_BallCreate(void);
void shyGuySays_BallMain(omObjData *obj);
void shyGuySays_BallShoot(omObjData *target, f32 x, f32 y, f32 z);
s32 shyGuySays_BallHitCheck(omObjData *target, ShyBall *ball);
f32 shyGuySays_VecNormalize(Vec *v, Vec *out);
s32 shyGuySays_BallNoneCheck(void);
s32 shyGuySays_BallTargetCheck(s32 player);
s32 shyGuySays_PictureModelCreate(HuSprRes *anim, s32 type);
s32 shyGuySays_PictureVtxCreate(HuSprRes *anim, HmfData *hmf, f32 scale, s16 x, s16 y);
int strcmp(const u8 *a, const u8 *b);

/* sets up the game */
void shyGuySays_OvlEntry(void) {
    s16 camIndex;

    Hu3DAnimInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfSprInit(0x40);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -56.0f, 50.0f, 56.0f);
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 4000.0f);
    shyGuySays_CameraInit();
    shyGuySays_RandomSeedSet(rand16());
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgObjNum = 0;
    shyGuySays_PlayersLeft = 0;
    shyGuySays_LastPlayersLeft = 0;
    shyGuySays_RoundNo = 0;
    shyGuySays_CaptainTime = 0;
    shyGuySays_GameState = SHY_GAME_LOAD;
    shyGuySays_IsEndMotionOn = 0;
    shyGuySays_IsCoaster = 0;
    shyGuySays_Winner = 0;
    shyGuySays_CaptainObj = 0;
    shyGuySays_GameObj = omAddObj(32, 0, 0, -1, shyGuySays_GameInit);
    GMesPreload(shyGuySays_StartMess, 1);
}

/* makes the objects of the game */
void shyGuySays_GameInit(omObjData *obj) {
    obj->func = shyGuySays_GameMain;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    shyGuySays_InverseTableCreate();
    shyGuySays_CaptainObj = omAddObj(1, 32, 0, -1, shyGuySays_CaptainInit);
    omSetStatBit(shyGuySays_CaptainObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    shyGuySays_BallCreate();
    shyGuySays_TimeMarkCreate();
    shyGuySays_PlayerCreate();
    MgFloorObjs[MgFloorObjNum] = omAddObj(0, 0, 0, -1, shyGuySays_StageInit);
    MgFloorObjNum++;
    shyGuySays_SparkCreate();
    shyGuySays_SoundClear();
    shyGuySays_GameState = SHY_GAME_START;
    if (_CheckFlag(FLAG_COASTER) != 0) {
        shyGuySays_IsCoaster = 1;
    }
}

/* one step of the game */
void shyGuySays_GameMain(omObjData *obj) {
    shyGuySays_StopCheck(obj);
    if (IS_PAUSED()) {
        return;
    }
    shyGuySays_SoundMain();
    switch (shyGuySays_GameStep) {
    case 0:
        if (WipeStatGet() == 0) {
            GMesCreate(GMES_MES_START_A);
            PlayMusic(0x20);
            HuAudFXPlay(0x4B0);
            shyGuySays_GameStep = 1;
        }
        break;
    case 1:
        if (GMesStatGet() == 0) {
            shyGuySays_GameState = SHY_GAME_PLAY;
            shyGuySays_GameStep = 2;
        }
        break;
    case 2:
        shyGuySays_SparkMain();
        break;
    }
}

/* leaves the game */
void shyGuySays_GameExit(void) {
    shyGuySays_InverseTableKill();
    shyGuySays_StageKill();
    HuAudSeqStop();
    omOvlReturnEx(1);
}

/* the end of the game */
void shyGuySays_EndMain(omObjData *obj) {
    s16 seNo[6] = { 0x103, 0x104, 0x105, 0x106, 0x107, 0x108 };
    s16 rank[SHY_PLAYER_MAX];
    s16 i;

    shyGuySays_StopCheck(obj);
    if (IS_PAUSED()) {
        return;
    }
    shyGuySays_SoundMain();
    shyGuySays_SparkMain();
    if (shyGuySays_IsWinnerCamera != 0) {
        if (shyGuySays_PlayersLeft == 1) {
            f32 rate = (f32)shyGuySays_WinnerCameraTime / 30.0;

            if (rate > 1.0) {
                rate = 1.0f;
                shyGuySays_IsWinnerCamera = 0;
            }
            shyGuySays_RankGet(rank);
            for (i = 0; i < SHY_PLAYER_MAX; i++) {
                if (rank[i] == 1) {
                    break;
                }
            }
            shyGuySays_CameraWinnerMove(MgPlayerObjs[i], rate);
        }
        shyGuySays_WinnerCameraTime++;
    }
    switch (shyGuySays_EndStep) {
    case 0:
        GMesCreate(GMES_MES_FINISH_A);
        HuAudSeqFadeOut(40);
        shyGuySays_EndWait = 0;
        shyGuySays_EndStep++;
        break;
    case 1:
        if (GMesStatGet() == 2) {
            if (shyGuySays_PlayersLeft != 0) {
                shyGuySays_RankGet(rank);
                for (i = 0; i < SHY_PLAYER_MAX; i++) {
                    if (rank[i] == 1) {
                        break;
                    }
                }
                HuAudFXPlay(seNo[shyGuySays_Characters[i]]);
                gPlayers[i].coins_mg_bonus += 10;
                shyGuySays_IsEndMotionOn = 1;
                GMesCreate(GMES_MES_WINNER, shyGuySays_Characters[i]);
                PlayMusic(0x51);
            } else {
                GMesCreate(GMES_MES_DRAW);
                PlayMusic(0x57);
            }
            shyGuySays_EndWait = 120;
            shyGuySays_EndStep++;
        }
        break;
    case 2:
        if (shyGuySays_EndWait <= 0) {
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(40);
            shyGuySays_EndStep++;
        } else {
            shyGuySays_EndWait--;
        }
        break;
    case 3:
        if (WipeStatGet() == 0) {
            obj->func = (omObjFunc)shyGuySays_GameExit;
        }
        break;
    }
}

/* the end of a game in the Mini-Game Coaster */
void shyGuySays_CoasterEndMain(omObjData *obj) {
    ShyPlayer *player;

    shyGuySays_StopCheck(obj);
    if (IS_PAUSED()) {
        return;
    }
    shyGuySays_SoundMain();
    shyGuySays_SparkMain();
    switch (shyGuySays_CoasterEndStep) {
    case 0:
        GMesCreate(GMES_MES_FINISH_A);
        HuAudSeqFadeOut(40);
        player = &shyGuySays_Players[shyGuySays_Winner];
        if (player->inGame && player->answer != SHY_ANSWER_OUT) {
            gPlayers[shyGuySays_Winner].coins_mg_bonus += 10;
        }
        shyGuySays_CoasterEndWait = 60;
        shyGuySays_CoasterEndStep++;
        break;
    case 1:
        if (shyGuySays_CoasterEndWait <= 0) {
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(40);
            shyGuySays_CoasterEndStep++;
        } else {
            shyGuySays_CoasterEndWait--;
        }
        break;
    case 2:
        if (WipeStatGet() == 0) {
            obj->func = (omObjFunc)shyGuySays_GameExit;
        }
        break;
    }
}

/* leaves when the game is stopped */
void shyGuySays_StopCheck(omObjData *obj) {
    if (shyGuySays_ExitStep != 0) {
        if (shyGuySays_ExitStep == 1) {
            obj->func = (void (*)(omObjData *))shyGuySays_GameExit;
        }
        shyGuySays_ExitStep--;
        return;
    }
    if (omSysExitReq == 1 && WipeStatGet() == 0) {
        shyGuySays_ExitStep = 20;
        InitFadeOut(0, shyGuySays_ExitStep);
        HuAudSeqFadeOut(shyGuySays_ExitStep);
        HuAudFXFadeOutAll(shyGuySays_ExitStep);
    }
}

/* places the camera */
void shyGuySays_CameraInit(void) {
    CRot.x = -14.5f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 241.2f;
    Center.z = 0.2f;
    CZoom = 1069.0f;
}

/* moves the camera to the winner; rate goes from 0 to 1 */
void shyGuySays_CameraWinnerMove(omObjData *obj, f32 rate) {
    s16 group = (MgFloorObjs[0]->work[0] << 8) | MgFloorObjs[0]->work[1];

    if (rate == 0.0) {
        shyGuySays_WinnerCameraEnd.x = obj->trans.x;
        shyGuySays_WinnerCameraEnd.y = 100.0f;
        shyGuySays_WinnerCameraEnd.z = obj->trans.z;
        shyGuySays_WinnerCameraStart.x = Center.x;
        shyGuySays_WinnerCameraStart.y = Center.y;
        shyGuySays_WinnerCameraStart.z = Center.z;
    } else {
        Center.x = shyGuySays_WinnerCameraStart.x + rate * (shyGuySays_WinnerCameraEnd.x - shyGuySays_WinnerCameraStart.x);
        Center.y = shyGuySays_WinnerCameraStart.y + rate * (shyGuySays_WinnerCameraEnd.y - shyGuySays_WinnerCameraStart.y);
        Center.z = shyGuySays_WinnerCameraStart.z + rate * (shyGuySays_WinnerCameraEnd.z - shyGuySays_WinnerCameraStart.z);
        CZoom = 1069.0 - rate * 400.0;
        SprPosSet(group, 0, shyGuySays_InverseTable[2] * 320.0f, 60.0 - rate * 4.0 + 2.0 * sindf(rate * 180.0));
    }
}

/* clears the list of delayed sounds */
void shyGuySays_SoundClear(void) {
    s16 i;

    for (i = 0; i < SHY_SOUND_MAX; i++) {
        shyGuySays_Sounds[i].seNo = -1;
        shyGuySays_Sounds[i].delay = shyGuySays_Sounds[i].player = 0;
    }
}

/* plays a sound after a delay */
void shyGuySays_SoundAdd(s16 seNo, s16 delay, s16 player) {
    s16 i;

    for (i = 0; i < SHY_SOUND_MAX; i++) {
        if (shyGuySays_Sounds[i].seNo == -1) {
            shyGuySays_Sounds[i].seNo = seNo;
            shyGuySays_Sounds[i].delay = delay;
            shyGuySays_Sounds[i].player = player;
            break;
        }
    }
}

/* plays the delayed sounds */
void shyGuySays_SoundMain(void) {
    s16 i;

    for (i = 0; i < SHY_SOUND_MAX; i++) {
        if (shyGuySays_Sounds[i].seNo != -1) {
            if ((shyGuySays_Sounds[i].delay = shyGuySays_Sounds[i].delay - 1) <= 0) {
                s16 handle;

                if (shyGuySays_Sounds[i].player < 0) {
                    handle = HuAudFXPlay(shyGuySays_Sounds[i].seNo);
                } else {
                    handle = HuAudFXPlayPlayerChecked(shyGuySays_Sounds[i].seNo, shyGuySays_Sounds[i].player);
                }
                if (handle >= 0) {
                    shyGuySays_Sounds[i].delay = -1;
                    shyGuySays_Sounds[i].seNo = -1;
                } else {
                    shyGuySays_Sounds[i].delay = shyGuySays_Sounds[i].delay + 1;
                }
            }
        }
    }
}

/* makes a table of 1 / i */
void shyGuySays_InverseTableCreate(void) {
    u16 i;

    shyGuySays_InverseTable = HuMemMemoryAllocPerm(100 * sizeof(f32));
    shyGuySays_InverseTable[0] = 1.0f;
    for (i = 1; i < 100; i++) {
        shyGuySays_InverseTable[i] = 1.0 / (f32)i;
    }
}

/* frees the table of 1 / i */
void shyGuySays_InverseTableKill(void) {
    HuMemMemoryFreePerm(shyGuySays_InverseTable);
}

/* a random number below max (0: no limit) */
u16 shyGuySays_Random(u16 max) {
    shyGuySays_RandomSeed = (shyGuySays_RandomSeed * 0x19971204 + 0x19760831) >> 16;
    if (max == 0) {
        return shyGuySays_RandomSeed;
    }
    return shyGuySays_RandomSeed % max;
}

/* changes the seed of the random numbers */
void shyGuySays_RandomSeedSet(u16 seed) {
    shyGuySays_RandomSeed = seed + seed * shyGuySays_RandomSeed;
}

/* the step from one angle to another, at most speed degrees */
f32 shyGuySays_AngleStep(f32 target, f32 current, f32 speed) {
    f32 diff;

    if (target >= 360.0) {
        target -= 360.0;
    } else if (target < 0.0) {
        target += 360.0;
    }
    if (current >= 360.0) {
        current -= 360.0;
    } else if (current < 0.0) {
        current += 360.0;
    }
    diff = fmod(target - current + 360.0, 360.0);
    if (diff < 180.0) {
        return (diff <= speed) ? diff : speed;
    }
    return !(360.0 - diff <= speed) ? -speed : -(360.0 - diff);
}

/* returns a direction in degrees, 0 to 360 */
f32 shyGuySays_AngleGet(f32 x, f32 z) {
    f32 angle = atan2df(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

/* starts a motion: 1 forward, -1 backward, 0 stop at the start */
void shyGuySays_MotionStart(s16 modelId, ShyMotion *motion, s16 direction) {
    HmfModelData[modelId].motionNo = motion->motion;
    HmfModelData[modelId].motionSpeed = 1.0f;
    if (direction == 0) {
        HmfModelData[modelId].motionAttr = 0;
        HmfModelData[modelId].motionTime = 0.0f;
        HmfModelData[modelId].motionStart = 0.0f;
    } else if (direction > 0) {
        HmfModelData[modelId].motionAttr = 0;
        HmfModelData[modelId].motionTime = 0.0f;
        HmfModelData[modelId].motionStart = motion->length;
    } else {
        HmfModelData[modelId].motionAttr = 4;
        HmfModelData[modelId].motionTime = motion->length;
        HmfModelData[modelId].motionStart = 0.0f;
    }
}

/* keeps a finished motion at its end */
void shyGuySays_MotionEndHold(s16 modelId) {
    if (HmfModelData[modelId].motionNo != 0xFF &&
        HmfModelData[modelId].motionTime >= Hu3DMotionData[HmfModelData[modelId].motionNo].length) {
        HmfModelData[modelId].motionTime = HmfModelData[modelId].motionStart;
    }
}

/* swaps the two motions that a model blends */
void shyGuySays_MotionSwap(s16 modelId) {
    HmfModel *model = &HmfModelData[modelId];
    u8 motion;
    f32 frame;

    if (model->motionNo != 0xFF && model->nextMotionNo != 0xFF) {
        motion = model->motionNo;
        model->motionNo = model->nextMotionNo;
        model->nextMotionNo = motion;
        frame = model->motionTime;
        model->motionTime = model->nextMotionTime;
        model->nextMotionTime = frame;
        model->blendTime = model->blendLength - model->blendTime;
    }
}

/* has the model nearly finished the change to another motion? */
s32 shyGuySays_MotionChangeCheck(s16 modelId) {
    HmfModel *model = &HmfModelData[modelId];

    if (model->motionNo == 0xFF || model->nextMotionNo == 0xFF) {
        return 1;
    }
    if (model->blendTime > model->blendLength * 0.7f) {
        return 1;
    }
    return 0;
}

/* places a model at its object */
void shyGuySays_ModelPosSet(s16 modelId, omObjData *obj) {
    Hu3DModelPosSet(modelId, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(modelId, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(modelId, obj->scale.x, obj->scale.y, obj->scale.z);
}

/* loads a motion of a player */
void shyGuySays_PlayerMotionLoad(omObjData *obj, ShyPlayer *player, u16 no, s32 file) {
    obj->motion[no] = MotionModelRead(file);
    player->motion[no].motion = Hu3DModelMotionGet(obj->motion[no]);
    player->motion[no].length = Hu3DModelMotionMaxTimeGet(obj->motion[no]);
}

/* puts an object of a model in the place of an object of another model */
void shyGuySays_ModelPartSet(s16 srcModel, s16 dstModel, u16 srcNo, u16 dstNo) {
    HmfData *src = HmfModelData[srcModel].hmf;
    HmfData *dst = HmfModelData[dstModel].hmf;
    u16 no = srcNo;
    s16 i;
    s16 j;

    if ((s16)srcNo >= src->objNum) {
        osSyncPrintf("NONE OBJ %d \n", no);
        return;
    }
    if ((s16)dstNo >= dst->objNum) {
        osSyncPrintf("NONE OBJ %d \n", dstNo);
        return;
    }
    if ((s32)dst->nodes == -1) {
        for (i = 0; i < dst->hierNum; i++) {
            HmfHierNode *part = &dst->hier[i];

            if (part->objNo == (s16)dstNo) {
                part->hmf = src;
                part->objNo = no;
                break;
            }
        }
    } else {
        for (i = 0; i < dst->nodeNum; i++) {
            HmfNodeData *skin = &dst->nodes[i];

            for (j = 0; j < skin->childNum; j++) {
                if (skin->children[j] == (s16)dstNo) {
                    skin->hmf = src;
                    skin->children[j] = no;
                    break;
                }
            }
        }
    }
}

/* finds a part of a model by its name; -1 if there is none */
s32 shyGuySays_ModelPartFind(s16 model, char *name) {
    HmfData *hmf = HmfModelData[model].hmf;
    s16 id = HmfStringHash(name);
    s16 i;

    for (i = 0; i < hmf->objNum; i++) {
        if (hmf->objs[i].nameHash == id && strcmp(hmf->objs[i].name, &name) != 0) {
            break;
        }
    }
    if (i == hmf->objNum) {
        osSyncPrintf("Hmf %d > Can't find ObjName %s\n", model, name);
        return -1;
    }
    return i;
}

/* makes the players */
void shyGuySays_PlayerCreate(void) {
    u16 i;

    for (i = 0; i < 5; i++) {
        shyGuySays_Characters[i] = 0;
    }
    for (i = 0; i < SHY_PLAYER_MAX; i++) {
        omObjData *obj;

        MgPlayerObjs[MgPlayerNum] = obj = omAddObj(3, 6, 6, -1, shyGuySays_PlayerInit);
        obj->work[0] = i;
        omSetStatBit(MgPlayerObjs[MgPlayerNum], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        MgPlayerNum++;
        shyGuySays_PlayersLeft++;
        shyGuySays_LastPlayersLeft++;
    }
}

/* sets up a player */
void shyGuySays_PlayerInit(omObjData *obj) {
    u16 hand[2];
    s32 no;
    s32 character;
    s32 file;
    s32 motion;
    s32 loseMotion;
    s32 i;
    ShyPlayer *player;

    obj->func = shyGuySays_PlayerMain;
    no = 0;
    switch (obj->work[0]) {
    case 0:
        no = 0;
        break;
    case 1:
        no = 1;
        break;
    case 2:
        no = 2;
        break;
    case 3:
        no = 3;
        break;
    }
    shyGuySays_Characters[obj->work[0]] = character = gPlayers[no].character;
    file = CharFileNoTbl[character].motionDir;
    obj->model[0] = ModelRead3(file | CharFileNoTbl[character].model[0], 0xABD);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
    for (i = 1; i < 5; i++) {
        obj->model[i] = ModelRead3(shyGuySays_PlayerFiles[character][i - 1] | 0x410000, 0xABD);
    }
    hand[0] = shyGuySays_ModelPartFind(obj->model[0], shyGuySays_HandNames[character][0]);
    hand[1] = shyGuySays_ModelPartFind(obj->model[0], shyGuySays_HandNames[character][1]);
    shyGuySays_ModelPartSet(obj->model[1], obj->model[0], 0, hand[0]);
    shyGuySays_ModelPartSet(obj->model[2], obj->model[0], 0, hand[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[2]);
    obj->model[5] = ModelRead3(shyGuySays_ShadowFiles[character] | 0x410000, 0x206A9);
    HmfModelObjAttrSet(obj->model[5], 0x22000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[5]);
    Hu3DModelVtxBufferCopy(obj->model[5]);
    player = &shyGuySays_Players[obj->work[0]];
    shyGuySays_PlayerClear(player, obj->work[0]);
    switch (gPlayers[no].cpu_difficulty) {
    case 0:
        player->mistakes = 4;
        break;
    case 1:
        player->mistakes = 3;
        break;
    case 2:
        player->mistakes = 2;
        break;
    case 3:
        player->mistakes = 1;
        break;
    default:
        player->mistakes = 3;
        break;
    }
    player->port = gPlayers[no].port;
    if (gPlayers[no].flags & PLAYER_IS_CPU) {
        player->port = -1;
    }
    if (gPlayers[no].group == 0) {
        shyGuySays_Winner = no;
    }
    shyGuySays_PlayerMotionLoad(obj, player, SHY_MOTION_A, file | 0x4C);
    shyGuySays_PlayerMotionLoad(obj, player, SHY_MOTION_B, file | 0x4D);
    motion = file | 0x6C;
    shyGuySays_PlayerMotionLoad(obj, player, SHY_MOTION_WIN, motion);
    shyGuySays_EndMotions[no].win = motion;
    loseMotion = file | 0x6D;
    shyGuySays_PlayerMotionLoad(obj, player, SHY_MOTION_LOSE, loseMotion);
    shyGuySays_EndMotions[no].lose = loseMotion;
    shyGuySays_PlayerMotionLoad(obj, player, SHY_MOTION_IDLE, file | 0x4B);
    shyGuySays_MotionStart(obj->model[0], &player->motion[SHY_MOTION_IDLE], 0);
    HmfModelData[obj->model[0]].motionTime = 0.0f;
    obj->work[1] = 1;
    obj->trans.x = player->baseX = obj->work[0] * 300.0 + -450.0;
    obj->trans.y = 0.0f;
    obj->trans.z = -1000.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
}

/* one step of a player */
void shyGuySays_PlayerMain(omObjData *obj) {
    ShyPlayer *player = &shyGuySays_Players[obj->work[0]];
    f32 swing;

    if (!IS_PAUSED()) {
        player->angleFlag += 10;
        if (player->angleFlag >= 180) {
            player->angleFlag -= 180;
        }
    }
    swing = sindf(player->angleFlag);
    Hu3DModelVtxBlend(obj->model[1], obj->model[3], swing);
    Hu3DModelVtxBlend(obj->model[2], obj->model[4], swing);
    if (!(player->answer & SHY_ANSWER_OUT) && !IS_PAUSED()) {
        player->angleY += shyGuySays_Random(0) & 3;
        // The original turns back angleX here, not angleY.
        if (player->angleY >= 360) {
            player->angleX -= 360;
        }
        obj->trans.y = sindf(player->angleY) * 20.0 + 0.0;
        player->angleX += shyGuySays_Random(0) & 7;
        if (player->angleX >= 360) {
            player->angleX -= 360;
        }
        obj->trans.x = player->baseX + sindf(player->angleX) * 20.0;
    }
    shyGuySays_PlayerShadowMain(obj);
    if (IS_PAUSED() || !player->inGame) {
        return;
    }
    if (player->answer != SHY_ANSWER_OUT && shyGuySays_IsAnswerOpen != 0 && player->flagA == SHY_FLAG_DOWN &&
        player->flagB == SHY_FLAG_DOWN) {
        player->answer = SHY_ANSWER_NONE;
        if (player->port != -1) {
            if (HuPadBtnDown[player->port] & B_BUTTON) {
                shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_A);
                player->answer = SHY_ANSWER_A;
            } else if (HuPadBtnDown[player->port] & A_BUTTON) {
                shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_B);
                player->answer = SHY_ANSWER_B;
            }
        } else {
            shyGuySays_ComMain(obj);
        }
    } else if (shyGuySays_CaptainState == CAPTAIN_LOWER) {
        shyGuySays_PlayerActionStart(obj, SHY_ACT_LOWER);
    }
    if ((player->answer & SHY_ANSWER_OUT) && player->time != 0) {
        shyGuySays_PlayerActionStart(obj, SHY_ACT_LOSE);
        if (player->time < 90.0) {
            obj->scale.x = obj->scale.y = obj->scale.z = obj->scale.x - 1.0 / 30.0;
            obj->trans.y -= 24.0;
            if (obj->scale.x < 0.01) {
                obj->scale.x = obj->scale.y = obj->scale.z = 0.01f;
            }
        }
        if (--player->time == 0) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            player->inGame = 0;
        }
    } else if (shyGuySays_GameState == SHY_GAME_OVER && shyGuySays_IsEndMotionOn == 1) {
        shyGuySays_PlayerActionStart(obj, SHY_ACT_WIN);
    }
    shyGuySays_MotionEndHold(obj->model[0]);
}

/* a computer player watches the captain and picks a flag */
void shyGuySays_ComMain(omObjData *obj) {
    ShyPlayer *player = &shyGuySays_Players[obj->work[0]];
    s16 chance;

    if (player->deciding == 0) {
        s32 delay;

        player->deciding = 1;
        player->waited = 0;
        if (shyGuySays_AnswerLimit > 20.0f) {
            delay = 20;
        } else {
            delay = shyGuySays_AnswerLimit;
        }
        player->time = player->delay + shyGuySays_Random(delay + 5);
    }
    switch (shyGuySays_CaptainFlagGet()) {
    case 0:
        break;
    case 1:
        if (shyGuySays_CaptainState < CAPTAIN_RAISE || (shyGuySays_CaptainState == CAPTAIN_RAISE && shyGuySays_CaptainFrameGet() < 20.0)) {
            return;
        }
        player->waited++;
        if (player->waited < player->time) {
            return;
        }
        chance = shyGuySays_ComChanceGet(player);
        if (shyGuySays_Random(100) >= chance) {
            shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_A);
            player->answer = SHY_ANSWER_A;
        } else {
            shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_B);
            player->answer = SHY_ANSWER_B;
        }
        player->deciding = 0;
        break;
    case 2:
        if (shyGuySays_CaptainState < CAPTAIN_RAISE || (shyGuySays_CaptainState == CAPTAIN_RAISE && shyGuySays_CaptainFrameGet() < 20.0)) {
            return;
        }
        player->waited++;
        if (player->waited < player->time) {
            return;
        }
        chance = shyGuySays_ComChanceGet(player);
        if (shyGuySays_Random(100) < chance) {
            shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_A);
            player->answer = SHY_ANSWER_A;
        } else {
            shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_B);
            player->answer = SHY_ANSWER_B;
        }
        player->deciding = 0;
        break;
    case 3:
        if (shyGuySays_CaptainState < CAPTAIN_RAISE_BOTH || shyGuySays_CaptainTime < 10) {
            return;
        }
        if (player->delay > 3 && (shyGuySays_Random(0) & 3) == 0 && player->mistakes != 1) {
            if (shyGuySays_Random(0) & 1) {
                shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_A);
                player->answer = SHY_ANSWER_A;
            } else {
                shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_B);
                player->answer = SHY_ANSWER_B;
            }
            player->deciding = 0;
        }
        break;
    }
    if (player->time >= shyGuySays_AnswerLimit + 4.0f) {
        player->time = shyGuySays_AnswerLimit + 4.0f;
    }
}

/* starts an action of a player */
void shyGuySays_PlayerActionStart(omObjData *obj, s16 action) {
    HmfModel *model = &HmfModelData[obj->model[0]];
    ShyPlayer *player = &shyGuySays_Players[obj->work[0]];
    s16 handle;

    // The second part is always true.
    if (model->motionTime < model->motionStart && (action != SHY_ACT_WIN || action != SHY_ACT_LOSE)) {
        return;
    }
    switch (action) {
    case SHY_ACT_RAISE_A:
        if (player->flagA == SHY_FLAG_DOWN && player->flagB == SHY_FLAG_DOWN) {
            handle = HuAudFXPlayPlayerChecked(0x2B8, obj->work[0]);
            if (handle != -1) {
                HuAudFXPanSet(handle, shyGuySays_VoicePans[obj->work[0]]);
            }
            player->flagA = SHY_FLAG_UP;
            Hu3DMotionShiftSet(obj->model[0], player->motion[SHY_MOTION_A].motion, 0, 2, 0);
            model->nextMotionStart = player->motion[SHY_MOTION_A].length;
        }
        break;
    case SHY_ACT_RAISE_B:
        if (player->flagA == SHY_FLAG_DOWN && player->flagB == SHY_FLAG_DOWN) {
            handle = HuAudFXPlayPlayerChecked(0x2B9, obj->work[0]);
            if (handle != -1) {
                HuAudFXPanSet(handle, shyGuySays_VoicePans[obj->work[0]]);
            }
            player->flagB = SHY_FLAG_UP;
            Hu3DMotionShiftSet(obj->model[0], player->motion[SHY_MOTION_B].motion, 0, 2, 0);
            model->nextMotionStart = player->motion[SHY_MOTION_B].length;
        }
        break;
    case SHY_ACT_LOWER:
        if (player->flagA == SHY_FLAG_UP || player->flagB == SHY_FLAG_UP) {
            player->flagA = player->flagB = SHY_FLAG_DOWN;
            Hu3DMotionShiftSet(obj->model[0], player->motion[SHY_MOTION_IDLE].motion, 0, 20, 0);
        }
        break;
    case SHY_ACT_WIN:
        if (model->nextMotionNo == 0xFF && model->motionNo != player->motion[SHY_MOTION_WIN].motion) {
            Hu3DMotionShiftSet(obj->model[0], player->motion[SHY_MOTION_WIN].motion, 0, 10, 0);
            model->nextMotionStart = player->motion[SHY_MOTION_WIN].length;
            if (shyGuySays_EndMotions[obj->work[0]].win != -1) {
                CharVoicePlay(shyGuySays_EndMotions[obj->work[0]].win);
                shyGuySays_EndMotions[obj->work[0]].win = -1;
            }
        }
        break;
    case SHY_ACT_LOSE:
        if (model->nextMotionNo == 0xFF && model->motionNo != player->motion[SHY_MOTION_LOSE].motion) {
            Hu3DMotionShiftSet(obj->model[0], player->motion[SHY_MOTION_LOSE].motion, 0, 10, 0);
        }
        break;
    }
}

/* the computer players that have not picked a flag yet do it now */
void shyGuySays_ComAnswer(s32 answer) {
    ShyPlayer *player = shyGuySays_Players;
    u16 i;

    for (i = 0; i < SHY_PLAYER_MAX; i++, player++) {
        omObjData *obj = MgPlayerObjs[i];

        if (player->inGame && player->answer != SHY_ANSWER_OUT && player->port == -1 &&
            player->flagA == SHY_FLAG_DOWN && player->flagB == SHY_FLAG_DOWN) {
            u16 chance = shyGuySays_ComChanceGet(player);

            switch (answer) {
            case SHY_ANSWER_B:
                if (shyGuySays_Random(100) < chance) {
                    shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_B);
                    player->answer = SHY_ANSWER_B;
                } else {
                    shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_A);
                    player->answer = SHY_ANSWER_A;
                }
                break;
            case SHY_ANSWER_A:
                if (shyGuySays_Random(100) < chance) {
                    shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_A);
                    player->answer = SHY_ANSWER_A;
                } else {
                    shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_B);
                    player->answer = SHY_ANSWER_B;
                }
                break;
            }
            player->deciding = 0;
        }
    }
}

static inline u16 GetPlayerPort(ShyPlayer *player) {
    return player->port;
}

static inline u16 GetPressedButtons(s16 port) {
    return HuPadBtnDown[port];
}

/* takes the last buttons of the persons that have not picked a flag yet */
void shyGuySays_PlayerLateAnswer(void) {
    ShyPlayer *player = shyGuySays_Players;
    u16 i;

    for (i = 0; i < SHY_PLAYER_MAX; i++, player++) {
        omObjData *obj = MgPlayerObjs[i];

        if (player->inGame && player->answer != SHY_ANSWER_OUT && player->port != -1 &&
            player->flagA == SHY_FLAG_DOWN && player->flagB == SHY_FLAG_DOWN) {
            if (GetPressedButtons(GetPlayerPort(player)) & B_BUTTON) {
                shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_A);
                player->answer = SHY_ANSWER_A;
            } else if (GetPressedButtons(GetPlayerPort(player)) & A_BUTTON) {
                shyGuySays_PlayerActionStart(obj, SHY_ACT_RAISE_B);
                player->answer = SHY_ANSWER_B;
            }
            player->answered = 1;
            player->deciding = 0;
        }
    }
}

/* stops the flags that came too late */
void shyGuySays_PlayerStop(void) {
    s16 i;

    for (i = 0; i < SHY_PLAYER_MAX; i++) {
        HmfModel *model = &HmfModelData[MgPlayerObjs[i]->model[0]];
        ShyPlayer *player = &shyGuySays_Players[i];

        if (shyGuySays_Players[i].inGame && shyGuySays_Players[i].answer != SHY_ANSWER_OUT && player->answered) {
            model->motionSpeed = 0.0f;
            model->motionStart = model->motionTime;
            player->answer = SHY_ANSWER_NONE;
            player->flagA = SHY_FLAG_DOWN;
            player->flagB = SHY_FLAG_DOWN;
        }
    }
}

/* have all players lowered their flags? */
s16 shyGuySays_FlagsDownCheck(void) {
    ShyPlayer *player = shyGuySays_Players;
    u16 i;

    for (i = 0; i < SHY_PLAYER_MAX; i++, player++) {
        if (player->inGame && shyGuySays_Players[i].answer != SHY_ANSWER_OUT) {
            if (player->flagA != SHY_FLAG_DOWN || player->flagB != SHY_FLAG_DOWN) {
                return 0;
            }
        }
    }
    return 1;
}

/* have all players finished their motions? */
s16 shyGuySays_PlayerMotionCheck(void) {
    s16 i;

    for (i = 0; i < SHY_PLAYER_MAX; i++) {
        HmfModel *model = &HmfModelData[MgPlayerObjs[i]->model[0]];
        ShyPlayer *player = &shyGuySays_Players[i];

        if (shyGuySays_Players[i].inGame && shyGuySays_Players[i].answer != SHY_ANSWER_OUT) {
            if (model->motionNo != player->motion[SHY_MOTION_IDLE].motion) {
                if (model->nextMotionNo != 0xFF || model->motionTime != model->motionStart) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* lets the players that were stopped go back */
void shyGuySays_PlayerRestart(void) {
    s16 i;

    for (i = 0; i < SHY_PLAYER_MAX; i++) {
        s16 modelId = MgPlayerObjs[i]->model[0];
        HmfModel *model = &HmfModelData[modelId];

        if (shyGuySays_Players[i].inGame && shyGuySays_Players[i].answer != SHY_ANSWER_OUT) {
            if (model->motionSpeed == 0.0f) {
                Hu3DMotionShiftSet(modelId, shyGuySays_Players[i].motion[SHY_MOTION_IDLE].motion, 0, 10, 0);
                model->motionSpeed = 1.0f;
            }
        }
    }
}

/* are the players that are out nearly gone? */
s16 shyGuySays_PlayerOutCheck(void) {
    s16 i;

    for (i = 0; i < SHY_PLAYER_MAX; i++) {
        if (shyGuySays_Players[i].inGame && shyGuySays_Players[i].answer == SHY_ANSWER_OUT) {
            if (shyGuySays_Players[i].time > 60.0) {
                return 0;
            }
        }
    }
    return 1;
}

/* is the player out, hit, or holding up the asked answer? */
s16 shyGuySays_PlayerAnswerCheck(u16 player, s16 answer) {
    if (!shyGuySays_Players[player].inGame || shyGuySays_Players[player].answer == SHY_ANSWER_OUT) {
        return 1;
    }
    if (!shyGuySays_BallTargetCheck(player)) {
        return shyGuySays_Players[player].answer == answer;
    }
    return 1;
}

/* a player is hit and out */
void shyGuySays_PlayerHit(s16 playerNo) {
    u16 no = playerNo;
    s16 seNo[6] = { 0x111, 0x112, 0x113, 0x114, 0x115, 0x116 };
    ShyPlayer *player = &shyGuySays_Players[no];

    if (player->answer != SHY_ANSWER_OUT) {
        player->time = 120;
        player->answer = SHY_ANSWER_OUT;
        HuAudFXPlay(0x2B7);
        if (player->port != -1) {
            omVibrate(playerNo, 2, 2, 20);
        }
        shyGuySays_SoundAdd(seNo[shyGuySays_Characters[no]], 24, no);
    }
}

/* works out the ranks */
void shyGuySays_RankGet(s16 *rank) {
    u16 i;

    shyGuySays_LastPlayersLeft--;
    if (shyGuySays_LastPlayersLeft > 0) {
        for (i = 0; i < SHY_PLAYER_MAX; i++) {
            shyGuySays_Players[i].rank -= shyGuySays_LastPlayersLeft;
        }
    }
    for (i = 0; i < SHY_PLAYER_MAX; i++) {
        rank[i] = shyGuySays_Players[i].rank;
    }
}

/* sets the rank of the players that are still in the game */
void shyGuySays_RankSet(s16 rank) {
    u16 i;

    for (i = 0; i < SHY_PLAYER_MAX; i++) {
        if (shyGuySays_Players[i].inGame && shyGuySays_Players[i].answer != SHY_ANSWER_OUT) {
            shyGuySays_Players[i].rank = rank;
        }
    }
}

/* clears the data of a player */
void shyGuySays_PlayerClear(ShyPlayer *player, u8 no) {
    memset(player, 0, sizeof(ShyPlayer));
    player->inGame = 1;
    player->answer = SHY_ANSWER_NONE;
    player->port = -1;
    player->delay = -1;
    player->mistakes = 0;
    player->rank = 4;
    player->flagA = SHY_FLAG_DOWN;
    player->flagB = SHY_FLAG_DOWN;
    player->outTime = 0;
    player->delay = shyGuySays_Random(5) + 1;
    player->time = player->delay + shyGuySays_Random(25);
    player->baseX = 0.0f;
    player->angleX = shyGuySays_Random(360);
    player->angleY = shyGuySays_Random(360);
    player->waited = 0;
    player->deciding = 0;
    player->answered = 0;
    player->angleFlag = 0;
    player->unkA0 = 0;
}

/* how sure a computer player is, in percent */
s32 shyGuySays_ComChanceGet(ShyPlayer *player) {
    s32 chance = 100 - player->mistakes * (shyGuySays_RoundNo - 4);
    s32 limit;

    if (chance < 0) {
        chance = 0;
    } else if (chance > 100) {
        chance = 100;
    }
    if (shyGuySays_RoundNo < 5) {
        chance = 100;
    }
    if (shyGuySays_HumanLeftCheck() == 0) {
        if (shyGuySays_RoundNo != shyGuySays_ComRoundNo) {
            shyGuySays_ComRoundNo = shyGuySays_RoundNo;
            shyGuySays_ComRoundCount++;
        }
        limit = 100 - shyGuySays_ComRoundCount * 20;
        limit = limit < 0 ? 0 : limit;
        if (chance > limit) {
            chance = limit;
        }
    }
    return chance;
}

/* is a person still in the game? */
s32 shyGuySays_HumanLeftCheck(void) {
    s32 i;

    for (i = 0; i < SHY_PLAYER_MAX; i++) {
        if (shyGuySays_Players[i].port != -1 && shyGuySays_Players[i].inGame) {
            return 1;
        }
    }
    return 0;
}

/* one step of the shadow of a player; it spreads when the player is hit */
void shyGuySays_PlayerShadowMain(omObjData *obj) {
    ShyPlayer *player = &shyGuySays_Players[obj->work[0]];
    HmfModel *model = &HmfModelData[obj->model[5]];

    if (!(player->answer & SHY_ANSWER_OUT)) {
        Hu3DModelPosSet(obj->model[5], obj->trans.x, shyGuySays_ShadowHeights[shyGuySays_Characters[obj->work[0]]], obj->trans.z);
        return;
    }
    if (!IS_PAUSED()) {
        player->outTime++;
    }
    if (player->outTime < 16) {
        f32 rate;

        if (!IS_PAUSED() && (player->outTime == 1 || player->outTime == 2 || player->outTime == 3)) {
            s16 spark = shyGuySays_SparkAdd(model->pos.x + shyGuySays_SparkOffsets[player->outTime - 1].x,
                                      model->pos.y + shyGuySays_SparkOffsets[player->outTime - 1].y,
                                      model->pos.z + shyGuySays_SparkOffsets[player->outTime - 1].z, 2, 3, 15);

            HuSprAnmSpeedSet(shyGuySays_Sparks[spark].group, 0, 1.0f);
        }
        rate = (f32)player->outTime / 15.0;
        if (rate >= 1.0) {
            rate = 1.0f;
        }
        Hu3DModelExplodeSet(obj->model[5], rate, rate * 10.0 + 1.0, 2);
        if (player->outTime == 1) {
            Hu3DExplodeSpinAngle = 0.0f;
        }
        if (!IS_PAUSED()) {
            Hu3DExplodeSpinAngle += 20.0;
            if (Hu3DExplodeSpinAngle >= 360.0) {
                Hu3DExplodeSpinAngle -= 360.0;
            }
        }
    } else {
        Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

/* makes the picture behind the field and the clouds */
void shyGuySays_StageInit(omObjData *obj) {
    ShyCloud *cloud = shyGuySays_Clouds;
    s16 group;
    s16 modelId;
    s16 i;

    obj->func = shyGuySays_CloudMain;
    shyGuySays_StageAnims[0] = shyGuySays_AnimLoad(0x410027);
    group = SprCreate(1, 0);
    SprAnimSet(group, 0, shyGuySays_StageAnims[0], 0);
    SprAttrSet(group, 0, HUSPR_ATTR_BACK);
    SprPosSet(group, 0, 160, 120);
    SprScaleSet(group, 0, 1.0f, 1.0f);
    SprAttrSet(group, 0, 0x503C);
    SprPrioSet(group, 0, 0xFFFF);
    shyGuySays_StageAnims[0] = shyGuySays_AnimLoad(0x410028);
    modelId = shyGuySays_PictureModelCreate(SprAnimGet(shyGuySays_StageAnims[0]), 1);
    Hu3DModelPosSet(modelId, 0.0f, 149.0f, 149.0f);
    obj->work[0] = modelId >> 8;
    obj->work[1] = modelId;
    shyGuySays_StageAnims[0] = shyGuySays_AnimLoad(0x41002B);
    modelId = shyGuySays_PictureModelCreate(SprAnimGet(shyGuySays_StageAnims[0]), 2);
    Hu3DModelPosSet(modelId, 0.0f, 149.0f, 149.0f);
    obj->work[2] = modelId >> 8;
    obj->work[3] = modelId;
    shyGuySays_StageAnims[0] = shyGuySays_AnimLoad(0x410029);
    for (i = 0; i < SHY_CLOUD_MAX; i++, cloud++) {
        cloud->model = modelId = shyGuySays_PictureModelCreate(SprAnimGet(shyGuySays_StageAnims[0]), 0);
        if (modelId != -1) {
            cloud->angle = rand16() % 360;
            cloud->pos.x = shyGuySays_CloudPos[i].x;
            cloud->pos.y = shyGuySays_CloudPos[i].y;
            cloud->pos.z = shyGuySays_CloudPos[i].z;
            cloud->scale = shyGuySays_CloudScales[i];
            Hu3DModelPosSet(modelId, cloud->pos.x, cloud->pos.y, cloud->pos.z);
            Hu3DModelScaleSet(modelId, cloud->scale, cloud->scale, 1.0f);
        }
    }
    InitFadeIn(0, 16);
}

/* lets the clouds swing */
void shyGuySays_CloudMain(omObjData *obj) {
    ShyCloud *cloud = shyGuySays_Clouds;
    s16 i;

    for (i = 0; i < SHY_CLOUD_MAX; i++, cloud++) {
        s16 modelId = cloud->model;

        if (modelId != -1) {
            s16 angle = cloud->angle;
            f32 wave;
            f32 back;
            s16 id = modelId;

            angle += 4;
            if (angle > 360) {
                angle -= 360;
            }
            wave = sindf(angle);
            back = -wave;
            wave = (wave * 0.0375 + 1.0) * cloud->scale;
            back = (back * 0.0375 + 1.0) * cloud->scale;
            Hu3DModelScaleSet(id, wave, back, 1.0f);
            cloud->angle = angle;
        }
    }
}

// Empty in the game: called before the overlay ends.
void shyGuySays_StageKill(void) {
}

/* loads a sprite animation */
s32 shyGuySays_AnimLoad(s32 file) {
    s16 anim;
    void *data;

    data = DataRead(file);
    anim = SprAnimRead(data);
    DataClose(data);
    return anim & 0xFFFF;
}

/* makes the sparks */
void shyGuySays_SparkCreate(void) {
    ShySpark *spark;
    u16 i;

    shyGuySays_StageAnims[2] = shyGuySays_AnimLoad(0x41002C);
    spark = shyGuySays_Sparks;
    for (i = 0; i < SHY_SPARK_MAX; i++, spark++) {
        spark->inUse = 0;
        spark->group = SprCreate(1, 0);
        SprAnimSet(spark->group, 0, shyGuySays_StageAnims[2], 0);
        SprAttrSet(spark->group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(spark->group, 0, 0, 0);
        SprScaleSet(spark->group, 0, 1.0f, 1.0f);
        SprPrioSet(spark->group, 0, i - 16);
        HuSprAnmModeSet(spark->group, 0, HUSPR_ANM_STOP);
        spark->time = 0;
        spark->pos.x = spark->pos.y = spark->pos.z = 0.0f;
        spark->flags = 0;
    }
}

/* moves the sparks */
void shyGuySays_SparkMain(void) {
    ShySpark *spark = shyGuySays_Sparks;
    u16 i;

    for (i = 0; i < SHY_SPARK_MAX; i++, spark++) {
        if (spark->inUse) {
            if (spark->flags & 1) {
                SprPos3DSet(spark->group, 0, 0, spark->pos.x, spark->pos.y, spark->pos.z);
            } else {
                SprPosSet(spark->group, 0, spark->pos.x, spark->pos.y);
            }
            if (spark->time > 0) {
                spark->time--;
                if (spark->time <= 0) {
                    SprAttrSet(spark->group, 0, HUSPR_ATTR_DISPOFF);
                    spark->flags = 0;
                    spark->time = 0;
                    spark->inUse = 0;
                }
            }
        }
    }
}

/* shows a spark; returns its number or -1 */
s16 shyGuySays_SparkAdd(f32 x, f32 y, f32 z, s16 anim, u16 flags, u16 time) {
    ShySpark *spark = shyGuySays_Sparks;
    u16 i;

    for (i = 0; i < SHY_SPARK_MAX; i++, spark++) {
        if (spark->inUse == 0) {
            spark->inUse = 1;
            spark->pos.x = x;
            spark->pos.y = y;
            spark->pos.z = z;
            spark->time = time;
            spark->flags = flags;
            SprAnimSet(spark->group, 0, shyGuySays_StageAnims[anim], 0);
            SprBankSet(spark->group, 0, 0);
            SprAttrReset(spark->group, 0, HUSPR_ATTR_DISPOFF);
            HuSprColorSet(spark->group, 0, 0xFF, 0xFF, 0xFF);
            if (flags & 1) {
                SprPos3DSet(spark->group, 0, 0, x, y, z);
            } else {
                SprPosSet(spark->group, 0, x, y);
            }
            if (flags & 2) {
                HuSprAnmModeSet(spark->group, 0, HUSPR_ANM_LOOP);
            } else if (flags & 4) {
                HuSprAnmModeSet(spark->group, 0, HUSPR_ANM_PINGPONG);
            } else if (flags & 8) {
                HuSprAnmModeSet(spark->group, 0, HUSPR_ANM_FRAMES);
            } else {
                HuSprAnmModeSet(spark->group, 0, HUSPR_ANM_STOP);
            }
            return i;
        }
    }
    return -1;
}

/* sets up the captain */
void shyGuySays_CaptainInit(omObjData *obj) {
    u16 files[7] = { 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20 };
    HmfData *hmf;
    u16 i;
    s16 length;

    obj->func = shyGuySays_CaptainMain;
    obj->model[0] = ModelRead(files[0] | 0x410000, 0x14B9);
    obj->model[1] = MotionModelRead(files[1] | 0x410000);
    obj->model[2] = MotionModelRead(files[2] | 0x410000);
    obj->model[3] = ModelRead(files[3] | 0x410000, 0x14B9);
    obj->model[4] = ModelRead(files[4] | 0x410000, 0x14B9);
    obj->model[5] = ModelRead(files[5] | 0x410000, 0x14B9);
    obj->model[6] = ModelRead(files[6] | 0x410000, 0x14B9);
    for (i = 0; i < 7; i++) {
        if (i != 0) {
            Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        HmfModelData[obj->model[i]].motionSpeed = 0.0f;
        shyGuySays_CaptainMotions[i].motion = Hu3DModelMotionGet(obj->model[i]);
        shyGuySays_CaptainMotions[i].length = Hu3DModelMotionMaxTimeGet(obj->model[i]);
        if (i != 0) {
            HmfModelData[obj->model[i]].motionTime = shyGuySays_CaptainMotions[i].length;
            HmfModelData[obj->model[i]].motionStart = shyGuySays_CaptainMotions[i].length;
        } else {
            HmfModelData[obj->model[i]].motionTime = 0.0f;
            HmfModelData[obj->model[i]].motionStart = 0.0f;
        }
    }
    i = shyGuySays_CaptainMotions[1].motion;
    length = shyGuySays_CaptainMotions[1].length;
    shyGuySays_CaptainMotions[1].motion = shyGuySays_CaptainMotions[0].motion;
    shyGuySays_CaptainMotions[1].length = shyGuySays_CaptainMotions[0].length;
    shyGuySays_CaptainMotions[0].motion = i;
    shyGuySays_CaptainMotions[0].length = length;
    obj->model[7] = ModelRead(0xD, 0x14B9);
    obj->model[8] = ModelRead(0x410018, 0x14B9);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    shyGuySays_CaptainPose.flagB = shyGuySays_CaptainPose.flagA = SHY_FLAG_DOWN;
    shyGuySays_CaptainPose.unk08 = 1;
    shyGuySays_CaptainPose.swapTime = 0;
    shyGuySays_CaptainPose.cannon = CANNON_NONE;
    obj->trans.x = 0.0f;
    obj->trans.y = 100.0f;
    obj->trans.z = 100.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.8f;
    obj->rot.y = 180.0f;
    shyGuySays_CaptainState = CAPTAIN_WAIT;
    shyGuySays_IsAnswerOpen = 0;
    shyGuySays_AnswerLimit = 30.0f;
    obj->work[0] = 3;
    obj->work[1] = 4;
    obj->work[2] = 5;
    obj->work[3] = 6;
    hmf = HmfModelData[obj->model[0]].hmf;
    shyGuySays_CaptainFlagMeshes[0] = Hu3DObjIndexGet(hmf, "h_b-hata_w");
    shyGuySays_CaptainFlagMeshes[1] = Hu3DObjIndexGet(hmf, "h_b-hata_w1");
}

/* one step of the captain */
void shyGuySays_CaptainMain(omObjData *obj) {
    u16 action = SHY_ACT_NONE;
    u16 i;

    if (!IS_PAUSED()) {
        shyGuySays_FlagWaveAngle += 10;
        if (shyGuySays_FlagWaveAngle >= 360) {
            shyGuySays_FlagWaveAngle -= 360;
        }
    }
    shyGuySays_FlagWave(obj->model[0], shyGuySays_CaptainFlagMeshes[0], sindf(shyGuySays_FlagWaveAngle), shyGuySays_FlagTopPoints, shyGuySays_FlagSidePoints, 0.0f, 0.2f,
                  0.3f);
    shyGuySays_FlagWave(obj->model[0], shyGuySays_CaptainFlagMeshes[1], cosdf(shyGuySays_FlagWaveAngle), shyGuySays_FlagTopPoints, shyGuySays_FlagSidePoints, 0.0f, 0.05f,
                  0.3f);
    if (IS_PAUSED()) {
        return;
    }
    if (shyGuySays_GameState == SHY_GAME_PLAY) {
        switch (shyGuySays_CaptainState) {
        case CAPTAIN_WAIT:
            if ((shyGuySays_CaptainTime >= shyGuySays_RoundWait && shyGuySays_PlayerOutCheck() != 0) || shyGuySays_RoundNo == 0) {
                shyGuySays_IsAnswerOpen = 1;
                shyGuySays_AnswerTime = 0;
                shyGuySays_CaptainTime = 0;
                if (shyGuySays_RoundNo < 255) {
                    shyGuySays_RoundNo++;
                }
                action = shyGuySays_Random(2);
                obj->work[shyGuySays_RoundNo % 4] = action;
                if ((*OM_GET_WORK_PTR(obj, u32) >> 8) == (*OM_GET_WORK_PTR(obj, u32) & 0xFFFFFF)) {
                    if (action == 0) {
                        obj->work[shyGuySays_RoundNo % 4] = 1;
                        action = 1;
                    } else {
                        obj->work[shyGuySays_RoundNo % 4] = 0;
                        action = 0;
                    }
                }
                shyGuySays_RoundWait -= 5.0;
                if (shyGuySays_RoundWait < 27.5) {
                    shyGuySays_RoundWait = 27.5f;
                }
                if (shyGuySays_AnswerLimit > 6.0) {
                    shyGuySays_AnswerLimit -= 3.0;
                }
                if (shyGuySays_RoundNo >= 4 && shyGuySays_Random(3) == 0) {
                    action = 2;
                }
                HuAudFXPlay(0x2B3);
                switch (action) {
                case 0:
                    action = SHY_ACT_RAISE_A;
                    shyGuySays_CaptainState = CAPTAIN_RAISE;
                    break;
                case 1:
                    action = SHY_ACT_RAISE_B;
                    shyGuySays_CaptainState = CAPTAIN_RAISE;
                    break;
                default:
                    action = SHY_ACT_RAISE_BOTH;
                    if (rand8() & 1) {
                        shyGuySays_CaptainState = CAPTAIN_RAISE_BOTH;
                    } else {
                        shyGuySays_CaptainState = CAPTAIN_FEINT;
                    }
                    break;
                }
                shyGuySays_ShownAnswer = action;
                shyGuySays_ShownAction = action;
                if (shyGuySays_CaptainState == CAPTAIN_FEINT) {
                    shyGuySays_ShownAction = action + 1;
                }
            }
            break;
        case CAPTAIN_FEINT:
            if (shyGuySays_CaptainMotionCheck(obj)) {
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_FEINT_END;
                action = obj->work[shyGuySays_RoundNo % 4] == 0 ? SHY_ACT_SWAP_TO_A : SHY_ACT_SWAP_TO_B;
            }
            break;
        case CAPTAIN_FEINT_END:
            if (shyGuySays_MotionChangeCheck(obj->model[0]) != 0) {
                shyGuySays_MotionSwap(obj->model[0]);
                shyGuySays_CaptainPose.flagB = shyGuySays_CaptainPose.flagA = SHY_FLAG_UP;
                shyGuySays_CaptainState = CAPTAIN_RAISE_BOTH;
            }
            break;
        case CAPTAIN_RAISE_BOTH:
            if (shyGuySays_CaptainMotionCheck(obj)) {
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_CHOOSE;
            }
            break;
        case CAPTAIN_CHOOSE:
            if (shyGuySays_CaptainTime > 0) {
                if (obj->work[shyGuySays_RoundNo % 4] == 0) {
                    action = SHY_ACT_SWAP_TO_B;
                    shyGuySays_ShownAnswer = SHY_ANSWER_B;
                    obj->work[shyGuySays_RoundNo % 4] = 1;
                } else {
                    action = SHY_ACT_SWAP_TO_A;
                    shyGuySays_ShownAnswer = SHY_ANSWER_A;
                    obj->work[shyGuySays_RoundNo % 4] = 0;
                }
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_RAISE;
            }
            break;
        case CAPTAIN_RAISE:
            if (shyGuySays_CaptainMotionCheck(obj)) {
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_ANSWER;
            }
            break;
        case CAPTAIN_ANSWER:
            if (shyGuySays_CaptainTime >= shyGuySays_AnswerLimit) {
                shyGuySays_ComAnswer(shyGuySays_ShownAnswer);
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_TIME_UP;
                shyGuySays_IsAnswerOpen = 0;
            }
            break;
        case CAPTAIN_TIME_UP:
            if (shyGuySays_CaptainTime >= 8) {
                shyGuySays_PlayerStop();
                shyGuySays_PlayerRestart();
                for (i = 0; i < SHY_PLAYER_MAX; i++) {
                    if (shyGuySays_PlayerAnswerCheck(i, shyGuySays_ShownAnswer) == 0) {
                        break;
                    }
                }
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_LOWER;
            } else if (shyGuySays_CaptainTime < 4) {
                action = SHY_ACT_LOWER;
                shyGuySays_PlayerLateAnswer();
            }
            break;
        case CAPTAIN_LOWER:
            if (shyGuySays_CaptainMotionCheck(obj) && shyGuySays_FlagsDownCheck() && shyGuySays_PlayerMotionCheck()) {
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_JUDGE;
                shyGuySays_ShotNum = 0;
            }
            break;
        case CAPTAIN_JUDGE:
            for (i = 0; i < SHY_PLAYER_MAX; i++) {
                if (shyGuySays_PlayerAnswerCheck(i, shyGuySays_ShownAnswer) == 0) {
                    if (shyGuySays_CaptainPose.cannon == CANNON_READY) {
                        if (fabs(obj->rot.y - shyGuySays_PlayerAngles[i]) < 1.0 && shyGuySays_CannonReadyCheck()) {
                            obj->rot.y = shyGuySays_PlayerAngles[i];
                            HuAudFXPlay(0x2B5);
                            shyGuySays_CaptainState = CAPTAIN_AIMED;
                            shyGuySays_CaptainTime = 0;
                            shyGuySays_TargetNo = i;
                            shyGuySays_ShotNum++;
                            i = 5;
                        } else {
                            if (shyGuySays_ShotNum == 0) {
                                action = SHY_ACT_SHOOT;
                                obj->rot.y += shyGuySays_AngleStep(shyGuySays_PlayerAngles[i], obj->rot.y, 16.0f);
                            } else {
                                obj->rot.y += shyGuySays_AngleStep(shyGuySays_PlayerAngles[i], obj->rot.y, 2.0f);
                            }
                            if (obj->rot.y > 360.0) {
                                obj->rot.y -= 360.0;
                            } else if (obj->rot.y < 0.0) {
                                obj->rot.y += 360.0;
                            }
                            shyGuySays_CaptainTime = 0;
                            i = 5;
                        }
                    } else {
                        action = SHY_ACT_AIM;
                        shyGuySays_CaptainState = CAPTAIN_TAKE_CANNON;
                        shyGuySays_CaptainTime = 0;
                        i = 5;
                    }
                }
            }
            if (i == SHY_PLAYER_MAX) {
                if (shyGuySays_CaptainPose.cannon != CANNON_NONE || fabs(obj->rot.y - shyGuySays_CaptainAngle) > 1.0 || shyGuySays_BallNoneCheck() == 0) {
                    shyGuySays_CaptainTime = 0;
                    action = SHY_ACT_AIM_END;
                    obj->rot.y += shyGuySays_AngleStep(shyGuySays_CaptainAngle, obj->rot.y, 2.0f);
                    if (obj->rot.y > 360.0) {
                        obj->rot.y -= 360.0;
                    } else if (obj->rot.y < 0.0) {
                        obj->rot.y += 360.0;
                    }
                } else {
                    if (shyGuySays_PlayersLeft != 0) {
                        shyGuySays_LastPlayersLeft = shyGuySays_PlayersLeft;
                    }
                    shyGuySays_RankSet(shyGuySays_LastPlayersLeft);
                    if (shyGuySays_IsCoaster == 0) {
                        if (shyGuySays_PlayersLeft < 2) {
                            shyGuySays_GameState = SHY_GAME_OVER;
                            shyGuySays_GameObj->func = shyGuySays_EndMain;
                        }
                    } else if (!shyGuySays_Players[shyGuySays_Winner].inGame || shyGuySays_Players[shyGuySays_Winner].answer == SHY_ANSWER_OUT ||
                               shyGuySays_PlayersLeft < 2) {
                        shyGuySays_GameState = SHY_GAME_OVER;
                        shyGuySays_GameObj->func = shyGuySays_CoasterEndMain;
                    }
                    obj->rot.y = shyGuySays_CaptainAngle;
                    shyGuySays_CaptainTime = 0;
                    shyGuySays_CaptainState = CAPTAIN_WAIT;
                }
            }
            break;
        case CAPTAIN_TAKE_CANNON:
            action = SHY_ACT_AIM;
            if (shyGuySays_CaptainPose.cannon == CANNON_READY) {
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_JUDGE;
            }
            break;
        case CAPTAIN_SHOOT:
            action = SHY_ACT_SHOOT;
            if (shyGuySays_CaptainMotionCheck(obj)) {
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_SHOT;
            }
            break;
        case CAPTAIN_FIRE:
            action = SHY_ACT_RELOAD;
            if (shyGuySays_CaptainTime == 5) {
                shyGuySays_BallShoot(MgPlayerObjs[shyGuySays_TargetNo], obj->trans.x, obj->trans.y, obj->trans.z);
            } else if (shyGuySays_CaptainMotionCheck(obj)) {
                shyGuySays_PlayersLeft--;
                action = SHY_ACT_NONE;
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_JUDGE;
            }
            break;
        case CAPTAIN_PUT_CANNON:
            action = SHY_ACT_AIM_END;
            if (shyGuySays_CaptainMotionCheck(obj)) {
                action = SHY_ACT_NONE;
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_JUDGE;
            }
            break;
        case CAPTAIN_TURN_BACK:
            if (fabs(obj->rot.y - shyGuySays_CaptainAngle) < 5.0) {
                obj->rot.y = shyGuySays_CaptainAngle;
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_SHOOT;
                action = SHY_ACT_SHOOT;
            } else {
                obj->rot.y += shyGuySays_AngleStep(shyGuySays_CaptainAngle, obj->rot.y, 16.0f);
                if (obj->rot.y > 360.0) {
                    obj->rot.y -= 360.0;
                } else if (obj->rot.y < 0.0) {
                    obj->rot.y += 360.0;
                }
            }
            break;
        case CAPTAIN_AIMED:
            if (shyGuySays_CaptainTime > 10) {
                action = SHY_ACT_RELOAD;
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_FIRE;
            }
            break;
        case CAPTAIN_SHOT:
            if (shyGuySays_CaptainTime > 10) {
                shyGuySays_CaptainTime = 0;
                shyGuySays_CaptainState = CAPTAIN_JUDGE;
            }
            break;
        }
        shyGuySays_CaptainPoseMain(obj, action);
        shyGuySays_CaptainTime++;
        shyGuySays_AnswerTime++;
        if (shyGuySays_IsAnswerOpen != 0) {
            s32 limit;

            switch (shyGuySays_ShownAction) {
            case 1:
                limit = shyGuySays_AnswerLimit + 15.0f;
                break;
            case 2:
                limit = shyGuySays_AnswerLimit + 15.0f;
                break;
            case 3:
                limit = shyGuySays_AnswerLimit + 32.0f;
                break;
            default:
                limit = shyGuySays_AnswerLimit + 50.0f;
                break;
            }
            shyGuySays_TimeMarkSet(limit, shyGuySays_AnswerTime);
        } else {
            shyGuySays_TimeMarkSet(-1, -1);
        }
    } else {
        shyGuySays_CaptainPoseMain(obj, SHY_ACT_NONE);
    }
    for (i = 0; i < 7; i++) {
        shyGuySays_ModelPosSet(obj->model[i], obj);
    }
    shyGuySays_ModelPosSet(obj->model[7], obj);
    Hu3DModelPosSet(obj->model[8], obj->trans.x, obj->trans.y, obj->trans.z);
    shyGuySays_FlagWaveTime++;
    // The original compares another variable (the time between two rounds).
    if (shyGuySays_RoundWait > 360.0f) {
        shyGuySays_FlagWaveTime -= 360;
    }
    obj->trans.y = 100.0f;
}

static inline s16 IsModelHidden(HmfModel *model) {
    s16 isHidden = FALSE;

    if (model->attr & 4) {
        isHidden = TRUE;
    }
    return isHidden;
}

/* moves the two flags and the cannon of the captain */
void shyGuySays_CaptainPoseMain(omObjData *obj, u16 action) {
    s16 body = obj->model[0];
    HmfModel *bodyModel = &HmfModelData[body];
    s16 raise = obj->model[3];
    HmfModel *raiseModel = &HmfModelData[raise];
    s16 aim = obj->model[4];
    HmfModel *aimModel = &HmfModelData[aim];
    s16 shoot = obj->model[5];
    HmfModel *shootModel = &HmfModelData[shoot];
    s16 lower = obj->model[6];
    HmfModel *lowerModel = &HmfModelData[lower];

    if (shyGuySays_CaptainPose.cannon == CANNON_NONE) {
        if (shyGuySays_CaptainPose.swapTime != 0) {
            if (--shyGuySays_CaptainPose.swapTime == 0) {
                bodyModel->motionAttr = 0;
                HmfModelData[body].motionTime = shyGuySays_CaptainMotions[1].length;
                HmfModelData[body].motionStart = shyGuySays_CaptainMotions[1].length;
            }
        } else if (bodyModel->motionTime == bodyModel->motionStart) {
            switch (action) {
            case SHY_ACT_RAISE_B:
                if (shyGuySays_CaptainPose.flagB & SHY_FLAG_DOWN) {
                    shyGuySays_CaptainPose.flagB = SHY_FLAG_UP;
                    shyGuySays_MotionStart(body, &shyGuySays_CaptainMotions[0], 1);
                }
                break;
            case SHY_ACT_SWAP_TO_A:
                if ((shyGuySays_CaptainPose.flagB & SHY_FLAG_UP) && (shyGuySays_CaptainPose.flagA & SHY_FLAG_UP)) {
                    shyGuySays_CaptainPose.swapTime = shyGuySays_CaptainMotions[1].length * 0.5;
                    shyGuySays_CaptainPose.flagB = SHY_FLAG_DOWN;
                    shyGuySays_CaptainPose.flagA = SHY_FLAG_UP;
                    Hu3DMotionShiftSet(body, shyGuySays_CaptainMotions[1].motion, shyGuySays_CaptainMotions[1].length * 0.5,
                                        shyGuySays_CaptainMotions[1].length * 0.5, 0);
                } else if (shyGuySays_CaptainPose.flagB & SHY_FLAG_UP) {
                    shyGuySays_CaptainPose.flagB = SHY_FLAG_DOWN;
                    shyGuySays_MotionStart(body, &shyGuySays_CaptainMotions[0], -1);
                }
                break;
            case SHY_ACT_RAISE_A:
                if (shyGuySays_CaptainPose.flagA & SHY_FLAG_DOWN) {
                    shyGuySays_CaptainPose.flagA = SHY_FLAG_UP;
                    shyGuySays_MotionStart(body, &shyGuySays_CaptainMotions[1], 1);
                }
                break;
            case SHY_ACT_SWAP_TO_B:
                if ((shyGuySays_CaptainPose.flagB & SHY_FLAG_UP) && (shyGuySays_CaptainPose.flagA & SHY_FLAG_UP)) {
                    shyGuySays_CaptainPose.swapTime = shyGuySays_CaptainMotions[0].length * 0.5;
                    shyGuySays_CaptainPose.flagA = SHY_FLAG_DOWN;
                    shyGuySays_CaptainPose.flagB = SHY_FLAG_UP;
                    Hu3DMotionShiftSet(body, shyGuySays_CaptainMotions[0].motion, shyGuySays_CaptainMotions[0].length * 0.5,
                                        shyGuySays_CaptainMotions[0].length * 0.5, 0);
                } else if (shyGuySays_CaptainPose.flagA & SHY_FLAG_UP) {
                    shyGuySays_CaptainPose.flagA = SHY_FLAG_DOWN;
                    shyGuySays_MotionStart(body, &shyGuySays_CaptainMotions[1], -1);
                }
                break;
            case SHY_ACT_RAISE_BOTH:
                if ((shyGuySays_CaptainPose.flagB & SHY_FLAG_DOWN) && (shyGuySays_CaptainPose.flagA & SHY_FLAG_DOWN)) {
                    shyGuySays_CaptainPose.flagB = SHY_FLAG_UP;
                    shyGuySays_CaptainPose.flagA = SHY_FLAG_UP;
                    shyGuySays_MotionStart(body, &shyGuySays_CaptainMotions[2], 1);
                }
                break;
            case SHY_ACT_LOWER:
                if ((shyGuySays_CaptainPose.flagB & SHY_FLAG_UP) && (shyGuySays_CaptainPose.flagA & SHY_FLAG_UP)) {
                    shyGuySays_CaptainPose.flagB = SHY_FLAG_DOWN;
                    shyGuySays_CaptainPose.flagA = SHY_FLAG_DOWN;
                    shyGuySays_MotionStart(body, &shyGuySays_CaptainMotions[2], -1);
                } else if (shyGuySays_CaptainPose.flagB & SHY_FLAG_UP) {
                    shyGuySays_CaptainPose.flagB = SHY_FLAG_DOWN;
                    shyGuySays_MotionStart(body, &shyGuySays_CaptainMotions[0], -1);
                } else if (shyGuySays_CaptainPose.flagA & SHY_FLAG_UP) {
                    shyGuySays_CaptainPose.flagA = SHY_FLAG_DOWN;
                    shyGuySays_MotionStart(body, &shyGuySays_CaptainMotions[1], -1);
                }
                break;
            case SHY_ACT_HOLD:
                if ((shyGuySays_CaptainPose.flagB & SHY_FLAG_DOWN) && (shyGuySays_CaptainPose.flagA & SHY_FLAG_DOWN)) {
                    shyGuySays_CaptainPose.cannon = CANNON_TAKE;
                    Hu3DModelAttrChange(body, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(raise, HU3D_ATTR_DISPOFF, 0);
                    shyGuySays_MotionStart(raise, &shyGuySays_CaptainMotions[3], 1);
                }
                break;
            case SHY_ACT_AIM:
                if ((shyGuySays_CaptainPose.flagB & SHY_FLAG_DOWN) && (shyGuySays_CaptainPose.flagA & SHY_FLAG_DOWN)) {
                    shyGuySays_CaptainPose.cannon = CANNON_TAKE;
                    Hu3DModelAttrChange(body, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(raise, HU3D_ATTR_DISPOFF, 0);
                    shyGuySays_MotionStart(raise, &shyGuySays_CaptainMotions[3], 1);
                    raiseModel->motionSpeed = 0.8f;
                }
                break;
            }
        }
    } else {
        switch (action) {
        case SHY_ACT_AIM:
            switch (shyGuySays_CaptainPose.cannon) {
            case CANNON_TAKE:
                if (raiseModel->motionTime >= 30.0) {
                    raiseModel->motionTime = 30.0f;
                    raiseModel->motionSpeed = 0.0f;
                    shyGuySays_CaptainPose.cannon = CANNON_TURN;
                }
                break;
            case CANNON_TURN:
                if (obj->rot.y == 0.0) {
                    raiseModel->motionSpeed = 0.8f;
                    shyGuySays_CaptainPose.cannon = CANNON_RAISE;
                    HuAudFXPlay(0x2B4);
                } else {
                    obj->rot.y += shyGuySays_AngleStep(0.0f, obj->rot.y, 20.0f);
                }
                break;
            case CANNON_RAISE:
                if (shyGuySays_CaptainPose.cannon != CANNON_READY && raiseModel->motionTime >= raiseModel->motionStart) {
                    shyGuySays_CaptainPose.cannon = CANNON_READY;
                }
                break;
            }
            break;
        case SHY_ACT_SHOOT:
            if ((aimModel->attr & 4) && !(raiseModel->attr & 4)) {
                Hu3DModelAttrChange(raise, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(aim, HU3D_ATTR_DISPOFF, 0);
                shyGuySays_MotionStart(aim, &shyGuySays_CaptainMotions[4], 1);
            }
            break;
        case SHY_ACT_RELOAD:
            if (shootModel->motionTime >= shootModel->motionStart) {
                Hu3DModelAttrChange(aim, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(shoot, HU3D_ATTR_DISPOFF, 0);
                shyGuySays_MotionStart(shoot, &shyGuySays_CaptainMotions[5], 1);
            }
            break;
        case SHY_ACT_AIM_END:
            if (IsModelHidden(lowerModel) && !IsModelHidden(shootModel)) {
                Hu3DModelAttrChange(shoot, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(lower, HU3D_ATTR_DISPOFF, 0);
                shyGuySays_MotionStart(lower, &shyGuySays_CaptainMotions[6], 1);
            } else if (lowerModel->motionTime >= lowerModel->motionStart && shyGuySays_CaptainPose.cannon != CANNON_NONE) {
                Hu3DModelAttrChange(body, HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(lower, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                shyGuySays_CaptainPose.cannon = CANNON_NONE;
            }
            break;
        }
    }
}

/* have the captain's models that are shown finished their motions? */
s16 shyGuySays_CaptainMotionCheck(omObjData *obj) {
    HmfModel *body = &HmfModelData[obj->model[0]];
    HmfModel *raise = &HmfModelData[obj->model[3]];
    HmfModel *aim = &HmfModelData[obj->model[4]];
    HmfModel *shoot = &HmfModelData[obj->model[5]];
    HmfModel *lower = &HmfModelData[obj->model[6]];

    if (shyGuySays_CaptainPose.swapTime != 0) {
        return 0;
    }
    if (body->motionTime != body->motionStart && !(body->attr & 4)) {
        return 0;
    }
    if (raise->motionTime != raise->motionStart && !(raise->attr & 4)) {
        return 0;
    }
    if (aim->motionTime != aim->motionStart && !(aim->attr & 4)) {
        return 0;
    }
    if (shoot->motionTime != shoot->motionStart && !(shoot->attr & 4)) {
        return 0;
    }
    if (lower->motionTime == lower->motionStart || (lower->attr & 4)) {
        return 1;
    }
    return 0;
}

/* returns the frame of the motion of the flags */
f32 shyGuySays_CaptainFrameGet(void) {
    HmfModel *model = &HmfModelData[shyGuySays_CaptainObj->model[0]];

    return model->motionTime;
}

/* the flags that the captain has raised: 1 for B, 2 for A, 3 for both */
s16 shyGuySays_CaptainFlagGet(void) {
    if (shyGuySays_CaptainPose.flagB == SHY_FLAG_UP && shyGuySays_CaptainPose.flagA == SHY_FLAG_DOWN) {
        return 1;
    }
    if (shyGuySays_CaptainPose.flagB == SHY_FLAG_DOWN && shyGuySays_CaptainPose.flagA == SHY_FLAG_UP) {
        return 2;
    }
    if (shyGuySays_CaptainPose.flagB == SHY_FLAG_UP && shyGuySays_CaptainPose.flagA == SHY_FLAG_UP) {
        return 3;
    }
    return 0;
}

/* can the captain shoot? */
s16 shyGuySays_CannonReadyCheck(void) {
    HmfModel *aim = &HmfModelData[shyGuySays_CaptainObj->model[4]];
    HmfModel *shoot = &HmfModelData[shyGuySays_CaptainObj->model[5]];

    if (!(aim->attr & 4) && aim->motionTime >= aim->motionStart) {
        return 1;
    }
    if (shoot->attr & 4) {
        return 0;
    }
    return 1;
}

/* lets the captain's flag wave */
void shyGuySays_FlagWave(s16 modelId, s16 objNo, f32 amount, ShyFlagPoint *front, ShyFlagPoint *back, f32 scaleX, f32 scaleY,
                   f32 scaleZ) {
    ShyVertex saved[10];
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx *src;
    Vtx *dst;
    Vtx *verts;
    s16 count;
    s16 num;
    s16 i;
    s16 j;

    num = 0;
    src = (Vtx *)hmf->vtx + hmf->objs[objNo].vtxStart;
    dst = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[objNo].vtxStart];
    count = hmf->objs[objNo].vtxNum;
    for (i = 0; i < count; i++) {
        if (i == front->index) {
            dst->v.ob[0] = src->v.ob[0] + amount * 20.0 * scaleX * front->scale;
            dst->v.ob[1] = src->v.ob[1] + amount * 20.0 * scaleY * front->scale;
            dst->v.ob[2] = src->v.ob[2] - amount * 20.0 * scaleZ * front->scale;
            saved[num].x = src->v.ob[0];
            saved[num].y = src->v.ob[1];
            saved[num].z = src->v.ob[2];
            saved[num].index = i;
            front++;
            num++;
        } else if (i == back->index) {
            dst->v.ob[0] = src->v.ob[0] + amount * 20.0 * scaleX * back->scale;
            dst->v.ob[1] = src->v.ob[1] - amount * 20.0 * scaleY * back->scale;
            dst->v.ob[2] = src->v.ob[2] + amount * 20.0 * scaleZ * back->scale;
            saved[num].x = src->v.ob[0];
            saved[num].y = src->v.ob[1];
            saved[num].z = src->v.ob[2];
            saved[num].index = i;
            back++;
            num++;
        } else {
            dst->v.ob[1] = src->v.ob[1];
        }
        src++;
        dst++;
    }
    for (j = 0; j < num; j++) {
        src = (Vtx *)hmf->vtx + hmf->objs[objNo].vtxStart;
        dst = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[objNo].vtxStart];
        verts = dst;
        for (i = 0; i < count; i++) {
            if (saved[j].x == src->v.ob[0] && saved[j].y == src->v.ob[1] && saved[j].z == src->v.ob[2]) {
                dst->v.ob[0] = verts[saved[j].index].v.ob[0];
                dst->v.ob[1] = verts[saved[j].index].v.ob[1];
                dst->v.ob[2] = verts[saved[j].index].v.ob[2];
            }
            src++;
            dst++;
        }
    }
}

/* makes the mark that shows the time */
void shyGuySays_TimeMarkCreate(void) {
    s32 anim = shyGuySays_AnimLoad(0x41002A) & 0xFFFF;
    s16 group;

    shyGuySays_TimeMarkSprite = group = SprCreate(1, 0);
    SprAnimSet(group, 0, anim, 0);
    SprAttrSet(group, 0, HUSPR_ATTR_BACK | HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 0, 0, 32);
    SprScaleSet(group, 0, 0.6f, 0.6f);
    SprAttrSet(group, 0, 0x503C);
    SprPrioSet(group, 0, 0xFF80);
}

/* moves the mark that shows the time that is left */
void shyGuySays_TimeMarkSet(s32 limit, s32 time) {
    s32 group = shyGuySays_TimeMarkSprite;

    if (limit < 1 || limit < time) {
        SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    } else {
        f32 rate = __builtin_fabsf((f32)time / limit);

        SprPosSet(group, 0, rate * 320.0f, 32);
        SprAttrReset(group, 0, HUSPR_ATTR_DISPOFF);
    }
}

/* makes the balls */
void shyGuySays_BallCreate(void) {
    ShyBall *ball = shyGuySays_Balls;
    s32 i;

    memset(shyGuySays_Balls, 0, SHY_BALL_MAX * sizeof(ShyBall));
    for (i = 0; i < SHY_BALL_MAX; i++, ball++) {
        ball->target = NULL;
        if (i != 0) {
            ball->model = Hu3DModelLink(shyGuySays_Balls[0].model);
        } else {
            ball->model = ModelRead(0x410019, 0x149D);
        }
        Hu3DModelScaleSet(ball->model, 2.0f, 2.0f, 2.0f);
    }
    omAddObj(2, 0, 0, -1, shyGuySays_BallMain);
}

/* moves the balls to their targets */
void shyGuySays_BallMain(omObjData *obj) {
    ShyBall *ball = shyGuySays_Balls;
    Vec diff;
    f32 pitch;
    f32 yaw;
    s32 i;

    for (i = 0; i < SHY_BALL_MAX; i++, ball++) {
        if (ball->target == NULL) {
            continue;
        }
        diff.x = ball->target->trans.x - ball->pos.x;
        diff.y = ball->target->trans.y + 200.0 - ball->pos.y;
        diff.z = ball->target->trans.z - ball->pos.z;
        pitch = shyGuySays_AngleGet(sqrtf(diff.x * diff.x + diff.z * diff.z), diff.y);
        yaw = shyGuySays_AngleGet(diff.z, diff.x);
        ball->rot.x += shyGuySays_AngleStep(pitch, ball->rot.x, 5.0f);
        ball->rot.y += shyGuySays_AngleStep(yaw, ball->rot.y, 5.0f);
        ball->speed.x = cosdf(ball->rot.y) * ball->power;
        ball->speed.y = cosdf(ball->rot.x) * ball->power;
        ball->speed.z = sindf(ball->rot.x) * sindf(ball->rot.y) * ball->power;
        if (shyGuySays_BallHitCheck(ball->target, ball)) {
            shyGuySays_PlayerHit(ball->target->work[0]);
            ball->target = NULL;
            Hu3DModelAttrChange(ball->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            continue;
        }
        ball->pos.x += ball->speed.x;
        ball->pos.y += ball->speed.y;
        ball->pos.z += ball->speed.z;
        if (fabs(ball->pos.x) > 2500.0 || fabs(ball->pos.y) > 2500.0 || fabs(ball->pos.z) > 2500.0 ||
            (HmfModelData[ball->target->model[0]].attr & 4)) {
            ball->target = NULL;
            Hu3DModelAttrChange(ball->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            continue;
        }
        Hu3DModelPosSet(ball->model, ball->pos.x, ball->pos.y, ball->pos.z);
        Hu3DModelRotSet(ball->model, pitch + 90.0, shyGuySays_AngleGet(diff.x, diff.z), 0.0f);
        if ((ball->spin += 30.0) > 360.0) {
            ball->spin -= 360.0;
        }
    }
}

/* shoots a ball at a player */
void shyGuySays_BallShoot(omObjData *target, f32 x, f32 y, f32 z) {
    ShyBall *ball = shyGuySays_Balls;
    Vec diff;
    s32 i;

    for (i = 0; i < SHY_BALL_MAX; i++, ball++) {
        if (ball->target == NULL) {
            HuAudFXPlay(0x2B6);
            ball->target = target;
            ball->spin = rand16() % 360;
            ball->power = 80.0f;
            ball->radius = 200.0f;
            ball->pos.x = x + 20.0;
            ball->pos.y = y + 40.0;
            ball->pos.z = z;
            ball->speed.x = ball->speed.y = ball->speed.z = 0.0f;
            diff.x = ball->target->trans.x - ball->pos.x;
            diff.y = ball->target->trans.y - ball->pos.y;
            diff.z = ball->target->trans.z - ball->pos.z;
            ball->rot.x = shyGuySays_AngleGet(sqrtf(diff.x * diff.x + diff.z * diff.z), diff.y);
            ball->rot.y = shyGuySays_AngleGet(diff.z, diff.x);
            Hu3DModelPosSet(ball->model, ball->pos.x, ball->pos.y, ball->pos.z);
            Hu3DModelRotSet(ball->model, ball->rot.x, ball->rot.y, ball->rot.z);
            Hu3DModelAttrChange(ball->model, HU3D_ATTR_DISPOFF, 0);
            break;
        }
    }
}

/* does the ball reach the player in this step? */
s32 shyGuySays_BallHitCheck(omObjData *target, ShyBall *ball) {
    f32 radius = ball->radius;
    Vec diff;
    Vec next;
    f32 length;
    f32 dist;

    diff.x = target->trans.x - ball->pos.x;
    diff.y = target->trans.y + 200.0 - ball->pos.y;
    diff.z = target->trans.z - ball->pos.z;
    next.x = diff.x + ball->speed.x;
    next.y = diff.y + ball->speed.y;
    next.z = diff.z + ball->speed.z;
    if (next.x * next.x + next.y * next.y + next.z * next.z < radius * radius) {
        return 1;
    }
    length = shyGuySays_VecNormalize(&ball->speed, &next);
    dist = -(diff.x * next.x + diff.y * next.y + diff.z * next.z);
    if (dist > length || dist < 0.0) {
        return 0;
    }
    // The original adds dist here; to find the nearest point it would have to multiply.
    diff.x = dist + next.x + diff.x;
    diff.y = dist + next.y + diff.y;
    diff.z = dist + next.z + diff.z;
    if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < radius * radius) {
        return 1;
    }
    return 0;
}

/* makes a vector of length 1; returns the old length */
f32 shyGuySays_VecNormalize(Vec *v, Vec *out) {
    f32 len;
    f32 inv;

    len = v->x * v->x + v->y * v->y + v->z * v->z;
    len = sqrtf(len);
    if (len != 0.0) {
        inv = 1.0f / len;
        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    } else {
        out->x = out->y = out->z = 0.0f;
    }
    return len;
}

/* are no balls flying? */
s32 shyGuySays_BallNoneCheck(void) {
    ShyBall *ball = shyGuySays_Balls;
    s32 i;

    for (i = 0; i < SHY_BALL_MAX; i++, ball++) {
        if (ball->target != NULL) {
            return 0;
        }
    }
    return 1;
}

/* is a ball flying at the player? */
s32 shyGuySays_BallTargetCheck(s32 player) {
    ShyBall *ball = shyGuySays_Balls;
    s32 i;

    for (i = 0; i < SHY_BALL_MAX; i++, ball++) {
        if (ball->target == MgPlayerObjs[player]) {
            return 1;
        }
    }
    return 0;
}

/* makes a model that shows a picture; type 0 is a cloud */
s32 shyGuySays_PictureModelCreate(HuSprRes *anim, s32 type) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    s32 modelId;
    s32 size;
    u32 num;
    u32 i;

    start = gfx = HuMemAlloc(0x10000);
    modelId = Hu3DDisplayListModelCreate(type == 0 ? 0xC0 : 0x1840, start, 4);
    hmf = HmfModelData[modelId].hmf;
    hmf->objs->attr |= 0x71010000;
    num = shyGuySays_PictureVtxCreate(anim, hmf, shyGuySays_PictureScales[type], shyGuySays_PictureOffsets[type].x, shyGuySays_PictureOffsets[type].y);
    gSPDisplayList(gfx++, osVirtualToPhysical(shyGuySays_PictureDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    if (type == 0) {
        gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
        gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    } else {
        gSPClearGeometryMode(gfx++, G_ZBUFFER | G_CULL_BOTH | G_LIGHTING);
        gSPSetGeometryMode(gfx++, G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    }
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    if (type == 0) {
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
    } else {
        gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_NOOP2);
    }
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, SHADE, 0);
    gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, anim->palette);
    gDPPipeSync(gfx++);
    for (i = 0; i < num; i++) {
        gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->firstPixels + i * 0x800));
        gDPLoadTextureBlock(gfx++, 0x04000000, G_IM_FMT_CI, G_IM_SIZ_8b, (u16)anim->width, (u16)anim->height / num, 0,
                            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x01, osVirtualToPhysical(&hmf->vtxBuf[0][i * 4]));
        gSPVertex(gfx++, 0x01000000, 4, 0);
        gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->dispList[0] = HuMemAllocTag(size, hmf->memTag);
    bcopy(start, hmf->dispList[0], size);
    HuMemFree(start);
    return modelId;
}

/* makes the vertices of a picture; returns the number of its strips */
s32 shyGuySays_PictureVtxCreate(HuSprRes *anim, HmfData *hmf, f32 scale, s16 x, s16 y) {
    Vtx *verts;
    Vtx *vtx;
    Vtx *dst;
    Vtx *src;
    s32 tmem;
    s32 w;
    s32 h;
    s32 width;
    s32 height;
    s32 size;
    s32 num;
    s32 rows;
    s32 step;
    s32 vtxNum;
    s32 i;
    s32 j;

    if (anim->palColorNum >= 2) {
        tmem = 0x800;
    } else {
        tmem = 0x1000;
    }
    w = (u16)anim->width;
    h = (u16)anim->height;
    width = w * 20.0 * scale;
    height = h * 20.0 * scale;
    if (anim->pixelBits == 4) {
        size = ((w + 1) & 0xFFFE) * h * 4;
    } else {
        size = w * h * anim->pixelBits;
    }
    size /= 8;
    num = size / tmem;
    rows = h / num;
    step = height / num;
    vtxNum = num * 4;
    verts = vtx = HuMemMemoryAllocPerm(vtxNum * sizeof(Vtx));
    memset(verts, 0, vtxNum * sizeof(Vtx));
    for (i = 0; i < num; i++, vtx += 4) {
        vtx[0].v.ob[0] = width * 0.5;
        vtx[0].v.ob[1] = height * 0.5 - step * i;
        vtx[0].v.tc[0] = (w - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = width * 0.5;
        vtx[1].v.ob[1] = height * 0.5 - step * (i + 1);
        vtx[1].v.tc[0] = (w - 1) * 64;
        vtx[1].v.tc[1] = (rows - 1) * 64;
        vtx[2].v.ob[0] = - (width * 0.5);
        vtx[2].v.ob[1] = height * 0.5 - step * i;
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = - (width * 0.5);
        vtx[3].v.ob[1] = height * 0.5 - step * (i + 1);
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (rows - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += x;
            vtx[j].v.ob[1] += y;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = verts;
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->vtxBuf[i] = HuMemAllocTag(vtxNum * sizeof(Vtx), hmf->memTag);
        dst = hmf->vtxBuf[i];
        src = vtx;
        for (j = 0; j < vtxNum; j++) {
            (dst++)->v = (src++)->v;
        }
    }
    HuMemMemoryFreePerm(verts);
    return num;
}
