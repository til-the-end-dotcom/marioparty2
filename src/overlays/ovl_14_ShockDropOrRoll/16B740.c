/*
 * Shock, Drop, or Roll, one against three: the game itself.
 * The lone player turns a wheel with the stick, which rolls the cylinder that the three others stand on. Who falls off
 * gets a shock. The team wins when somebody is left after 30 seconds.
 * shockDropOrRoll_GameState: demo, start, play, camera, finish, winner. There are five kinds of computer players on
 * the cylinder. The cylinder is in 16EF10.c.
 */
#include "common.h"
#include "math.h"
#include "engine/graphics.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/pause.h"
#include "game/util.h"
#include "overlays/ovl_14.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define RUNNER_NUM 3
#define DELAY_NUM 32
#define STICK_NUM 8
#define CAMERA_Z_NUM 16
#define CAMERA_KEY_NUM 7
#define ABS(x) (((x) > 0.0f) ? (x) : -(x))
#define GET_PLAYER_WORK(data) ((ShockPlayerWork *)(data)->gameWork)

typedef enum ShockGameState {
    SHOCK_STATE_INIT,
    SHOCK_STATE_WAIT,
    SHOCK_STATE_DEMO,
    SHOCK_STATE_GATHER,
    SHOCK_STATE_START,
    SHOCK_STATE_PLAY,
    SHOCK_STATE_CAMERA,
    SHOCK_STATE_FINISH,
    SHOCK_STATE_WINNER,
    SHOCK_STATE_RESULT,
    SHOCK_STATE_FADE,
    SHOCK_STATE_END,
    SHOCK_STATE_COASTER_RESULT,
    SHOCK_STATE_COASTER_WAIT
} ShockGameState;

/* what this minigame adds to the work data of a player on the cylinder */
typedef struct ShockPlayerWork {
    /* 0x00 */ s8 fallen;
    /* 0x01 */ s8 shocked;
    /* 0x02 */ s8 posed;
    /* 0x03 */ s8 turning;
    /* 0x04 */ s8 voicePlayed;
    /* 0x05 */ u8 aiType;
    /* 0x06 */ s16 shockModel;
    /* 0x08 */ s16 jumpTimer;
    /* 0x0A */ s16 aiTimer;
    /* 0x0C */ s16 speedTimer;
    /* 0x10 */ f32 lastSpeed;
    /* 0x14 */ f32 aiOffset;
    /* 0x18 */ f32 velY;
    /* 0x1C */ f32 rot[3];
    /* 0x28 */ f32 pos[3];
    /* 0x34 */ u8 delayPos;
    /* 0x36 */ s16 stick[DELAY_NUM];
    /* 0x76 */ s16 button[DELAY_NUM];
    /* 0xB6 */ s16 trigger[DELAY_NUM];
} ShockPlayerWork; // sizeof 0xF8

/* how a computer player on the cylinder moves; there are five types */
typedef struct ShockAiParam {
    /* 0x00 */ f32 walkLimit;
    /* 0x04 */ f32 jumpLimit;
    /* 0x08 */ s16 jumpWait;
    /* 0x0A */ s8 stickFar;
    /* 0x0B */ s8 stickNear;
} ShockAiParam; // sizeof 0xC

extern s8 shockDropOrRoll_IsPlaying;
extern s8 shockDropOrRoll_StartCheck; // 1 once the players may move
extern s8 shockDropOrRoll_GameState; // state of the rules
extern s8 shockDropOrRoll_IsCameraEnd;
extern s8 shockDropOrRoll_IsCameraReady;
extern s8 shockDropOrRoll_IsWon; // the winners start to cheer
extern f32 shockDropOrRoll_StickSum[STICK_NUM]; // the last sums of the stick, for its average
extern u32 shockDropOrRoll_DemoTime; // frames since the start of the demonstration
extern u32 shockDropOrRoll_DemoTimer;
extern s32 shockDropOrRoll_DemoStep;
extern s8 shockDropOrRoll_StickSumNo;
extern s8 shockDropOrRoll_WheelSoundDir;
extern f32 shockDropOrRoll_LastStick;
extern s8 shockDropOrRoll_IsLoneComReady;
extern u32 shockDropOrRoll_TimeLeft; // frames that are left
extern f32 shockDropOrRoll_CameraZ[CAMERA_Z_NUM]; // the last middle places of the players, for their average
extern s8 shockDropOrRoll_CameraZNo;
extern s16 shockDropOrRoll_CameraTimer;
extern s8 shockDropOrRoll_IsExiting;
extern s8 shockDropOrRoll_LoneAiDir;
extern s16 shockDropOrRoll_LoneAiEdgeTimer;
extern s16 shockDropOrRoll_LoneAiTimer;
extern s16 shockDropOrRoll_LoneAiTurnTime;
extern u32 shockDropOrRoll_IntroTimer;
extern s16 shockDropOrRoll_EndTimer;
extern s16 shockDropOrRoll_ResultTimer;
extern s16 shockDropOrRoll_ResultWait;
extern f32 shockDropOrRoll_CameraKeyNow[4];
extern f32 shockDropOrRoll_CameraNow[CAMERA_KEY_NUM];
extern omObjData *shockDropOrRoll_LoneObj; // object of the lone player
extern s8 shockDropOrRoll_PlayerOrder[MAX_PLAYERS]; // player numbers: the lone player first, then the runners
extern u8 shockDropOrRoll_AiTypes[5]; // the five types of computer players in a random order
extern omObjData *shockDropOrRoll_SparkObj; // object of the lamps and the sparks

/* "START" in the characters of the game font */
const s16 shockDropOrRoll_StartText[] = { 0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0 };

void shockDropOrRoll_OvlEntry(void);
void shockDropOrRoll_LoneInit(omObjData *obj);
void shockDropOrRoll_Runner1Init(omObjData *obj);
void shockDropOrRoll_Runner2Init(omObjData *obj);
void shockDropOrRoll_Runner3Init(omObjData *obj);
void shockDropOrRoll_RunnerMain(omObjData *obj);
void shockDropOrRoll_RunnerCom(omObjData *obj);
void shockDropOrRoll_RunnerLoad(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z, u16 no);
void shockDropOrRoll_LoneMain(omObjData *obj);
void shockDropOrRoll_LoneCom(omObjData *obj);
void shockDropOrRoll_LoneLoad(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z);
void shockDropOrRoll_GameMain(omObjData *obj);
void shockDropOrRoll_CameraMain(omObjData *obj);
void shockDropOrRoll_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void shockDropOrRoll_ExitRequestCheck(omObjData *obj);
void shockDropOrRoll_ShadowUpdate(omObjData *obj);

// Starts the minigame and shuffles the runners and the computer types.
void shockDropOrRoll_OvlEntry(void) {
    s16 i;
    s8 no;
    s8 other;
    s8 swap;
    s16 player;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            shockDropOrRoll_PlayerOrder[0] = 1;
            break;
        case 2:
            shockDropOrRoll_PlayerOrder[0] = 2;
            break;
        case 3:
            shockDropOrRoll_PlayerOrder[0] = 3;
            break;
        case 0:
        default:
            shockDropOrRoll_PlayerOrder[0] = 0;
            break;
    }
    for (i = 1, player = 0; i < MAX_PLAYERS; i++, player++) {
        if (shockDropOrRoll_PlayerOrder[0] == player) {
            player++;
        }
        shockDropOrRoll_PlayerOrder[i] = player;
    }
    for (i = 0; i < 10; i++) {
        no = guRandom() % 3 + 1;
        other = guRandom() % 3 + 1;
        swap = shockDropOrRoll_PlayerOrder[no];
        shockDropOrRoll_PlayerOrder[no] = shockDropOrRoll_PlayerOrder[other];
        shockDropOrRoll_PlayerOrder[other] = swap;
    }
    Hu3DAnimInit(10);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x40);
    omInitObjMan(30, 0);
    omSysObjInit();
    MgPhysicsInit();
    MgShadowTypeSet(1);
    Hu3DCamInit(1);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    Hu3DFogSet(0x800, 0x990, 0x40, 0x40, 0x40);
    shockDropOrRoll_CameraSet(1000.0f, 329.0f, -50.0f, 0.0f, -777.0f, 570.0f, 847.0f);
    HmfLightColorSet(1, 0x60, 0x40, 0x40);
    HmfLightDirSet(1, 0.0f, 93.0f, 74.0f);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    GMesPreload(shockDropOrRoll_StartText, 1);
    MgObjNum = 0;
    MgPlayerNum = 0;
    for (i = 0; i < 5; i++) {
        shockDropOrRoll_AiTypes[i] = i;
    }
    for (i = 0; i < 10; i++) {
        no = guRandom() % 5;
        other = guRandom() % 5;
        swap = shockDropOrRoll_AiTypes[no];
        shockDropOrRoll_AiTypes[no] = shockDropOrRoll_AiTypes[other];
        shockDropOrRoll_AiTypes[other] = swap;
    }
    shockDropOrRoll_LoneObj = omAddObj(2, 12, 45, -1, shockDropOrRoll_LoneInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(5, 12, 45, -1, shockDropOrRoll_Runner1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(5, 12, 45, -1, shockDropOrRoll_Runner2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(5, 12, 45, -1, shockDropOrRoll_Runner3Init);
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(3, 6, 0, -1, shockDropOrRoll_CylinderInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(3, 6, 0, -1, shockDropOrRoll_FieldInit);
    shockDropOrRoll_SparkObj = omAddObj(3, 22, 0, -1, shockDropOrRoll_SparkInit);
    omAddObj(0, 0, 0, -1, shockDropOrRoll_ExitRequestCheck);
    omAddObj(20, 0, 0, -1, shockDropOrRoll_GameMain);
    omAddObj(50, 0, 0, -1, shockDropOrRoll_CameraMain);
    InitFadeIn(0, 16);
}

// Loads the lone player who turns the cylinder.
void shockDropOrRoll_LoneInit(omObjData *obj) {
    s8 player = shockDropOrRoll_PlayerOrder[0];
    s32 dir = CharFileNoTbl[gPlayers[player].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[player].character].model[0];

    shockDropOrRoll_LoneLoad(obj, dir, file, player, 0.0f, 200.0f, 600.0f);
}

// Loads the first player on the cylinder.
void shockDropOrRoll_Runner1Init(omObjData *obj) {
    s8 player = shockDropOrRoll_PlayerOrder[1];
    s32 dir = CharFileNoTbl[gPlayers[player].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[player].character].model[0];

    shockDropOrRoll_RunnerLoad(obj, dir, file, player, -200.0f, 450.0f, 0.0f, 0);
}

// Loads the second player on the cylinder.
void shockDropOrRoll_Runner2Init(omObjData *obj) {
    s8 player = shockDropOrRoll_PlayerOrder[2];
    s32 dir = CharFileNoTbl[gPlayers[player].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[player].character].model[0];

    shockDropOrRoll_RunnerLoad(obj, dir, file, player, 0.0f, 450.0f, 0.0f, 1);
}

// Loads the third player on the cylinder.
void shockDropOrRoll_Runner3Init(omObjData *obj) {
    s8 player = shockDropOrRoll_PlayerOrder[3];
    s32 dir = CharFileNoTbl[gPlayers[player].character].motionDir;
    s32 file = CharFileNoTbl[gPlayers[player].character].model[0];

    shockDropOrRoll_RunnerLoad(obj, dir, file, player, 200.0f, 450.0f, 0.0f, 2);
}

// Moves a player on the cylinder, and shows the shock after a fall.
void shockDropOrRoll_RunnerMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    ShockPlayerWork *work = GET_PLAYER_WORK(data);

    if (shockDropOrRoll_GameState >= SHOCK_STATE_PLAY && shockDropOrRoll_GameState <= SHOCK_STATE_WINNER) {
        HuPadStkY[data->padNo] = -HuPadStkX[data->padNo];
    } else {
        HuPadStkY[data->padNo] = 0;
        HuPadBtn[data->padNo] = 0;
    }
    HuPadStkX[data->padNo] = 0;
    if (work->fallen == 0 && obj->trans.y <= 0.0f) {
        work->fallen = 1;
    }
    if (work->fallen == 1) {
        HuPadStkY[data->padNo] = 0;
        HuPadBtnDown[data->padNo] = 0;
        HuPadBtn[data->padNo] = 0;
    }
    if (shockDropOrRoll_OverCheck == 0 && data->velY == VEL_Y_GROUNDED && work->fallen == 0) {
        obj->trans.z += shockDropOrRoll_PushSpeed;
    }
    work->pos[0] = obj->trans.x;
    work->pos[1] = obj->trans.y;
    work->pos[2] = obj->trans.z;
    if (shockDropOrRoll_IsPlaying == 1 && shockDropOrRoll_StartCheck == 0) {
        HuPadBtn[data->padNo] = 0xFFFF;
        HuPadBtnDown[data->padNo] = 0;
        if (ABS(obj->trans.z) >= 100.0f) {
            if (obj->trans.z < 0.0f) {
                HuPadStkY[data->padNo] = -60;
            } else {
                HuPadStkY[data->padNo] = 60;
            }
        } else {
            if (obj->trans.z < 0.0f) {
                HuPadStkY[data->padNo] = -45;
            } else {
                HuPadStkY[data->padNo] = 45;
            }
        }
        if (ABS(obj->trans.z) >= 175.0f && work->jumpTimer >= 30) {
            HuPadBtn[data->padNo] = 0x7FFF;
            HuPadBtnDown[data->padNo] = A_BUTTON;
            work->jumpTimer = 0;
        }
        work->jumpTimer++;
    }
    if (work->shocked == 0) {
        MgPlayerMain(obj);
    } else {
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    if (work->fallen == 1 && (shockDropOrRoll_Winner != 0 || work->shocked == 1)) {
        if (work->shocked == 0) {
            MgPlayerHitFlagSet(obj, 0, 1);
            MgPlayerHitFlagSet(obj, 1, 1);
            if (work->voicePlayed == 0) {
                CharFXPlayPlayer(0x111, data->playerNo);
                work->voicePlayed = 1;
            }
            Hu3DMotionCopy(obj->model[0], obj->motion[38]);
            HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, 0.0f, 0.0f);
            obj->rot.y = -90.0f;
            work->shocked = 1;
        } else if (obj->trans.x > -1000.0f) {
            if (obj->trans.y < -250.0f) {
                obj->trans.y = -250.0f;
                work->velY = 50.0f;
                HuAudFXPlayPlayerChecked(0x1C9, data->playerNo);
                omVibrate(data->playerNo, 20, 0, 20);
            }
            obj->trans.y += work->velY;
            work->velY -= 3.5f;
            obj->trans.x -= 20.0f;
        } else {
            obj->trans.x = -2300.0f;
            obj->trans.y = 500.0f;
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        if (obj->trans.z < 0.0f) {
            if (obj->trans.z > -325.0f) {
                obj->trans.z -= 10.0f;
                if (obj->trans.z < -325.0f) {
                    obj->trans.z = -325.0f;
                }
            }
        } else {
            if (obj->trans.z < 325.0f) {
                obj->trans.z += 10.0f;
                if (obj->trans.z > 325.0f) {
                    obj->trans.z = 325.0f;
                }
            }
        }
        Hu3DModelAttrChange(work->shockModel, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(work->shockModel, obj->trans.x, obj->trans.y + 75.0f, obj->trans.z);
        Hu3DModelRotSet(work->shockModel, work->rot[0], work->rot[1], work->rot[2]);
        work->rot[0] += 23.0f;
        work->rot[1] += 33.0f;
    }
    if (shockDropOrRoll_OverCheck == 1 && work->shocked == 0) {
        if (data->velY == VEL_Y_GROUNDED && shockDropOrRoll_IsWon == 1 && work->posed == 0) {
            if (_CheckFlag(FLAG_COASTER) == 0) {
                if (shockDropOrRoll_Winner == 0) {
                    MgPlayerMotionSet(obj, 13);
                    CharVoicePlay(CharFileNoTbl[gPlayers[data->playerNo].character].motionDir | 0x4F);
                } else {
                    MgPlayerMotionSet(obj, 14);
                    CharVoicePlay(CharFileNoTbl[gPlayers[data->playerNo].character].motionDir | 0x56);
                }
            }
            work->posed = 1;
        }
        data->angle = -atan2df(obj->trans.x - Center.x, -(obj->trans.z - Center.z));
    }
}

const ShockAiParam shockDropOrRoll_RunnerAi[5] = {
    { 100.0f, 175.0f, 30, 50, 35 },
    { 120.0f, 125.0f, 30, 50, 30 },
    { 100.0f, 325.0f, 30, 50, 35 },
    { 150.0f, 175.0f, 30, 50, 35 },
    { 100.0f, 50.0f, 30, 60, 40 }
};
const s32 shockDropOrRoll_RunnerAiOffset[4] = { 100, 50, 25, 10 };
const s16 shockDropOrRoll_RunnerAiTurnRate[4] = { 10, 8, 6, 4 };

// Stick and buttons of a computer player on the cylinder.
void shockDropOrRoll_RunnerCom(omObjData *obj) {
    MgPlayerData *data = obj->data;
    ShockPlayerWork *work = GET_PLAYER_WORK(data);
    u8 aiType = work->aiType;
    s16 delay = 0;
    s16 stick;
    s16 button;
    u16 trigger;
    s16 pos;
    f32 offset;
    f32 limit;

    if (shockDropOrRoll_StartCheck == 1 && shockDropOrRoll_OverCheck == 0 && (gPlayers[data->playerNo].flags & PLAYER_IS_CPU)) {
        button = 0;
        stick = 0;
        HuPadStkY[data->padNo] = 0;
        trigger = 0;
        if (work->aiTimer++ > 10) {
            work->aiOffset = guRandom() % shockDropOrRoll_RunnerAiOffset[gPlayers[data->playerNo].cpu_difficulty];
            work->aiOffset -= shockDropOrRoll_RunnerAiOffset[gPlayers[data->playerNo].cpu_difficulty];
            work->aiTimer = 0;
        }
        offset = work->aiOffset;
        offset *= shockDropOrRoll_PushSpeed / 89.0f;
        if (ABS(obj->trans.z) >= 30.0f) {
            if (ABS(obj->trans.z) + offset >= shockDropOrRoll_RunnerAi[aiType].walkLimit) {
                if (offset + obj->trans.z < 0.0f) {
                    stick = shockDropOrRoll_RunnerAi[aiType].stickFar;
                } else {
                    stick = -shockDropOrRoll_RunnerAi[aiType].stickFar;
                }
            } else {
                if (offset + obj->trans.z < 0.0f) {
                    stick = shockDropOrRoll_RunnerAi[aiType].stickNear;
                } else {
                    stick = -shockDropOrRoll_RunnerAi[aiType].stickNear;
                }
            }
            if (work->turning == 0 && guRandom() % 100 < shockDropOrRoll_RunnerAiTurnRate[gPlayers[data->playerNo].cpu_difficulty]) {
                if (work->lastSpeed < 0.0f && work->lastSpeed < shockDropOrRoll_SpinSpeed) {
                    work->turning = 1;
                }
                if (work->lastSpeed > 0.0f && work->lastSpeed > shockDropOrRoll_SpinSpeed) {
                    work->turning = 1;
                }
            }
        }
        if (work->turning == 1) {
            if (work->aiTimer++ < 10) {
                if (obj->trans.z < 0.0f) {
                    stick = -shockDropOrRoll_RunnerAi[aiType].stickFar;
                } else {
                    stick = shockDropOrRoll_RunnerAi[aiType].stickFar;
                }
            } else {
                work->aiTimer = 0;
                work->turning = 0;
            }
        }
        limit = shockDropOrRoll_RunnerAi[aiType].jumpLimit;
        if (ABS(obj->trans.z) >= limit && work->jumpTimer >= shockDropOrRoll_RunnerAi[aiType].jumpWait) {
            button = 0x7FFF;
            trigger = A_BUTTON;
            work->jumpTimer = 0;
        }
        work->jumpTimer++;
        if (work->speedTimer++ > 10) {
            work->lastSpeed = shockDropOrRoll_SpinSpeed;
            work->speedTimer = 0;
        }
        work->stick[work->delayPos] = stick;
        work->button[work->delayPos] = button;
        work->trigger[work->delayPos] = trigger;
        switch (gPlayers[data->playerNo].cpu_difficulty) {
            case 0:
                delay = 8;
                break;
            case 1:
                delay = 5;
                break;
            case 2:
                delay = 3;
                break;
            case 3:
                delay = 2;
                break;
        }
        pos = work->delayPos - delay;
        if (pos < 0) {
            pos += DELAY_NUM;
        }
        HuPadStkX[data->padNo] = work->stick[pos];
        HuPadBtn[data->padNo] = work->button[pos];
        HuPadBtnDown[data->padNo] = work->trigger[pos];
        work->delayPos++;
        if (work->delayPos >= DELAY_NUM) {
            work->delayPos = 0;
        }
    }
    shockDropOrRoll_RunnerMain(obj);
}

// Loads a player on the cylinder with the motions.
void shockDropOrRoll_RunnerLoad(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z, u16 no) {
    MgPlayerData *data;
    ShockPlayerWork *work;
    s8 i;

    MgPlayerCreate(obj, dir, file, player, 0xAB9, 0xAB9);
    data = obj->data;
    data->gameWork = (s32)HuMemAllocTag(sizeof(ShockPlayerWork), OM_OBJ_TAG);
    memset((void *)data->gameWork, 0, sizeof(ShockPlayerWork));
    work = GET_PLAYER_WORK(data);
    work->fallen = 0;
    work->shocked = 0;
    work->posed = 0;
    work->shockModel = shockDropOrRoll_SparkObj->model[no + 17];
    work->velY = -50.0f;
    work->jumpTimer = 30;
    work->aiType = shockDropOrRoll_AiTypes[no];
    work->aiTimer = 0;
    work->aiOffset = 0.0f;
    work->speedTimer = 0;
    work->lastSpeed = 0.0f;
    work->turning = 0;
    work->voicePlayed = 0;
    for (i = 0; i < 3; i++) {
        work->pos[i] = 0.0f;
        work->rot[i] = 0.0f;
    }
    work->delayPos = 0;
    for (i = 0; i < DELAY_NUM; i++) {
        work->stick[i] = 0;
        work->button[i] = 0;
        work->trigger[i] = 0;
    }
    data->angle = 0.0f;
    MgPlayerSettingTbl[data->playerNo].unk00 = 0x2D2;
    MgPlayerSettingTbl[data->playerNo].unk0A = 0x2D2;
    MgPlayerSettingTbl[data->playerNo].unk06 = 0x2D2;
    obj->model[3] = ModelRead3(7, 0x88D);
    obj->model[4] = ModelRead3(8, 0x88D);
    obj->model[6] = ModelRead3(9, 0x88D);
    obj->model[5] = ModelRead3(10, 0x88D);
    obj->model[7] = ModelRead3(12, 0x88D);
    obj->model[8] = ModelRead3(11, 0x88D);
    MgPlayerMotionRegisterChrData(obj, 0, dir, 1, 0, 0);
    MgPlayerMotionRegisterChrData(obj, 1, dir | 1, 1, 0, 2);
    MgPlayerMotionRegisterChrData(obj, 2, dir | 2, 1, 0, 3);
    MgPlayerMotionRegisterData(obj, 6, dir | 4, 1, 19);
    MgPlayerMotionRegisterData(obj, 9, dir | 7, 1, 39);
    MgPlayerMotionRegisterData(obj, 16, dir | 0xE, 1, 0);
    MgPlayerMotionRegisterData(obj, 17, dir | 0xF, 1, 15);
    MgPlayerMotionRegisterData(obj, 18, dir | 0x10, 2, 0);
    MgPlayerMotionRegisterData(obj, 19, dir | 0x11, 2, 0);
    MgPlayerMotionRegisterData(obj, 10, dir | 0x12, 1, 39);
    MgPlayerMotionRegister(obj, 21, dir | 0x2E, 0, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x2C, 1, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x2D, 1, 0);
    MgPlayerMotionRegister(obj, 30, dir | 0x2F, 2, 0);
    MgPlayerMotionRegister(obj, 31, dir | 0x30, 2, 0);
    MgPlayerMotionRegister(obj, 32, dir | 0x31, 0, 0);
    MgPlayerMotionRegister(obj, 33, dir | 0x32, 2, 0);
    MgPlayerMotionRegister(obj, 34, dir | 0x33, 2, 0);
    MgPlayerMotionRegister(obj, 38, dir | 0x1C, 1, 0);
    MgPlayerMotionRegister(obj, 13, dir | 0x4F, 1, 120);
    MgPlayerMotionRegister(obj, 14, dir | 0x56, 1, 120);
    MgObjTiltStandSet(obj);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    obj->func = shockDropOrRoll_RunnerCom;
}

const s8 shockDropOrRoll_DemoWait[8] = { 20, 40, 40, 40, 40, 40, 40, 40 };
const s8 shockDropOrRoll_DemoStick[8] = { -45, 45, -45, 45, -45, 45, -45, 45 };

// Turns the wheel with the stick of the lone player.
void shockDropOrRoll_LoneMain(omObjData *obj) {
    MgPlayerData *data = obj->data;
    s8 i;
    s8 stick;
    f32 sum;

    if (shockDropOrRoll_IsPlaying == 1 && shockDropOrRoll_DemoOverCheck == 0) {
        if (shockDropOrRoll_DemoTimer++ > shockDropOrRoll_DemoWait[shockDropOrRoll_DemoStep]) {
            shockDropOrRoll_DemoTimer = 0;
            shockDropOrRoll_DemoStep++;
        }
        shockDropOrRoll_WheelStick = shockDropOrRoll_DemoStick[shockDropOrRoll_DemoStep];
        if (++shockDropOrRoll_DemoTime >= 96) {
            shockDropOrRoll_DemoOverCheck = 1;
        }
    }
    if (shockDropOrRoll_GameState >= SHOCK_STATE_PLAY && shockDropOrRoll_GameState <= SHOCK_STATE_WINNER) {
        stick = HuPadStkX[data->padNo];
        if (stick < -45) {
            stick = -45;
        } else if (stick > 45) {
            stick = 45;
        }
        shockDropOrRoll_WheelStick = stick;
    } else if (shockDropOrRoll_DemoOverCheck == 1) {
        shockDropOrRoll_WheelStick = 0;
    }
    sum = (shockDropOrRoll_WheelStick + 45) / 90.0f * 60.0f;
    shockDropOrRoll_StickSum[shockDropOrRoll_StickSumNo] = sum;
    shockDropOrRoll_StickSumNo = (shockDropOrRoll_StickSumNo + 1) & (STICK_NUM - 1);
    sum = 0.0f;
    for (i = 0; i < STICK_NUM; i++) {
        sum += shockDropOrRoll_StickSum[i];
    }
    sum /= STICK_NUM;
    if (sum < 30.0f && shockDropOrRoll_WheelSoundDir != 1) {
        HuAudFXPlay(0x1C8);
        shockDropOrRoll_WheelSoundDir = 1;
    }
    if (sum > 30.0f && shockDropOrRoll_WheelSoundDir != 2) {
        HuAudFXPlay(0x1C8);
        shockDropOrRoll_WheelSoundDir = 2;
    }
    shockDropOrRoll_LastStick = sum;
    if (shockDropOrRoll_GameState >= SHOCK_STATE_WAIT && shockDropOrRoll_GameState <= SHOCK_STATE_WINNER) {
        Hu3DMotionTimeSet(obj->model[0], sum);
        Hu3DMotionTimeSet(obj->model[2], sum);
    }
}

const s16 shockDropOrRoll_LoneAiWait[4][8] = {
    { 50, 100, 150, 50, 120, 50, 100, 50 },
    { 50, 150, 40, 150, 40, 30, 150, 50 },
    { 40, 150, 40, 30, 40, 30, 150, 40 },
    { 30, 200, 20, 100, 20, 20, 30, 200 }
};

// Stick of the lone player as a computer player.
void shockDropOrRoll_LoneCom(omObjData *obj) {
    MgPlayerData *data = obj->data;
    MgPlayerData *playerData[MAX_PLAYERS];
    ShockPlayerWork *playerWork[MAX_PLAYERS];
    s8 i;

    for (i = 0; i < RUNNER_NUM; i++) {
        playerData[i] = MgPlayerObjs[i]->data;
        playerWork[i] = GET_PLAYER_WORK(playerData[i]);
    }
    if (shockDropOrRoll_IsLoneComReady == 0) {
        if (guRandom() & 1) {
            shockDropOrRoll_LoneAiDir = 1;
        } else {
            shockDropOrRoll_LoneAiDir = -1;
        }
        shockDropOrRoll_LoneAiEdgeTimer = 0;
        shockDropOrRoll_LoneAiTimer = 0;
        shockDropOrRoll_LoneAiTurnTime = shockDropOrRoll_LoneAiWait[gPlayers[data->playerNo].cpu_difficulty][0];
        shockDropOrRoll_IsLoneComReady = 1;
    }
    if (shockDropOrRoll_StartCheck == 1 && shockDropOrRoll_OverCheck == 0 && (gPlayers[data->playerNo].flags & PLAYER_IS_CPU)) {
        HuPadBtn[data->padNo] = 0;
        HuPadStkX[data->padNo] = 0;
        HuPadStkY[data->padNo] = 0;
        HuPadBtnDown[data->padNo] = 0;
        for (i = 0; i < RUNNER_NUM; i++) {
            if (playerWork[i]->fallen != 1 && shockDropOrRoll_LoneAiTimer++ > shockDropOrRoll_LoneAiTurnTime) {
                if (ABS(MgPlayerObjs[i]->trans.z) < 25.0f) {
                    // Bug in the game: this can never be over 175, because the test above asks for less than 25.
                    if (shockDropOrRoll_LoneAiEdgeTimer++ < 3 && ABS(MgPlayerObjs[i]->trans.z) > 175.0f) {
                        if (MgPlayerObjs[i]->trans.z < 0.0f) {
                            shockDropOrRoll_LoneAiDir = -1;
                        } else {
                            shockDropOrRoll_LoneAiDir = 1;
                        }
                    } else {
                        shockDropOrRoll_LoneAiDir *= -1;
                    }
                } else {
                    shockDropOrRoll_LoneAiDir *= -1;
                    shockDropOrRoll_LoneAiEdgeTimer = 0;
                }
                shockDropOrRoll_LoneAiTurnTime = shockDropOrRoll_LoneAiWait[gPlayers[data->playerNo].cpu_difficulty][guRandom() & 7];
                shockDropOrRoll_LoneAiTimer = 0;
                break;
            }
        }
        if (shockDropOrRoll_LoneAiDir < 0) {
            HuPadStkX[data->padNo] = -60;
        } else {
            HuPadStkX[data->padNo] = 60;
        }
    }
    shockDropOrRoll_LoneMain(obj);
}

// Loads the lone player with the wheel.
void shockDropOrRoll_LoneLoad(omObjData *obj, s32 dir, s32 file, u16 player, f32 x, f32 y, f32 z) {
    MgPlayerData *data;

    OBJ_WORK_ALLOC(obj, MgPlayerData);
    data = obj->data;
    data->padNo = gPlayers[player].port;
    obj->model[0] = ModelRead3(dir | file, 0xAB9);
    obj->model[1] = ModelRead3(1, 0xAB9);
    obj->model[2] = ModelRead3(0x240006, 0xAB9);
    data->playerNo = player;
    data->motionLockF = 0;
    data->speedScale = 1.0f;
    data->loopCount = 0xFFFF;
    data->velY = VEL_Y_GROUNDED;
    data->stateFlags = 0;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerHitFlagSet(obj, 0, 1);
    MotionRead(obj, 0, dir);
    MotionRead(obj, 13, dir | 0x4F);
    MotionRead(obj, 14, dir | 0x56);
    MotionRead(obj, 38, dir | 0x80);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    MgObjRotSet(obj, 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(obj->model[1], x, y, z);
    Hu3DModelPosSet(obj->model[2], x, y, z);
    Hu3DMotionCopy(obj->model[0], obj->motion[38]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(obj->model[0], 30.0f);
    Hu3DMotionTimeSet(obj->model[2], 30.0f);
    obj->func = shockDropOrRoll_LoneCom;
}

// The rules: demo, start, time limit, winners and end.
void shockDropOrRoll_GameMain(omObjData *obj) {
    MgPlayerData *data;
    MgPlayerData *playerData[MAX_PLAYERS];
    ShockPlayerWork *playerWork[MAX_PLAYERS];
    s8 i;
    s8 num;
    f32 x;
    f32 z;

    MgPlayStatUpdate();
    data = shockDropOrRoll_LoneObj->data;
    for (i = 0; i < RUNNER_NUM; i++) {
        playerData[i] = MgPlayerObjs[i]->data;
        playerWork[i] = GET_PLAYER_WORK(playerData[i]);
    }
    switch (shockDropOrRoll_GameState) {
        case SHOCK_STATE_INIT:
            MgPlayStatInitSet();
            shockDropOrRoll_IntroTimer = 0;
            shockDropOrRoll_GameState++;
            break;
        case SHOCK_STATE_WAIT:
            if (shockDropOrRoll_IntroTimer == 10) {
                PlayMusic(0x1D);
            }
            if (shockDropOrRoll_IntroTimer++ > 30) {
                shockDropOrRoll_IsPlaying = 1;
                MgPlayStatGameSet();
                shockDropOrRoll_GameState++;
            }
            break;
        case SHOCK_STATE_DEMO:
            if (shockDropOrRoll_DemoOverCheck == 1) {
                shockDropOrRoll_IntroTimer = 0;
                shockDropOrRoll_SpinSpeed = 0.0f;
                shockDropOrRoll_GameState++;
            }
            break;
        case SHOCK_STATE_GATHER:
            if (shockDropOrRoll_IntroTimer++ > 30) {
                GMesCreate(GMES_MES_START_A);
                shockDropOrRoll_StartCheck = 1;
                shockDropOrRoll_GameState++;
                break;
            }
            for (i = 0; i < RUNNER_NUM; i++) {
                if (MgPlayerObjs[i]->trans.z != 0.0f) {
                    if (MgPlayerObjs[i]->trans.z < 0.0f) {
                        MgPlayerObjs[i]->trans.z += 5.0f;
                        if (MgPlayerObjs[i]->trans.z > 0.0f) {
                            MgPlayerObjs[i]->trans.z = 0.0f;
                        }
                    } else {
                        MgPlayerObjs[i]->trans.z -= 5.0f;
                        if (MgPlayerObjs[i]->trans.z < 0.0f) {
                            MgPlayerObjs[i]->trans.z = 0.0f;
                        }
                    }
                }
            }
            break;
        case SHOCK_STATE_START:
            for (i = 0; i < RUNNER_NUM; i++) {
                playerData[i]->angle = 0.0f;
            }
            if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                GMesCreate(GMES_MES_TIMER, 30, 160, 24);
                GMesTimerValueSet(30);
                PlayMusic(0x1D);
                shockDropOrRoll_GameState++;
            }
            break;
        case SHOCK_STATE_PLAY:
            if (shockDropOrRoll_OverCheck == 1) {
                HuAudSeqFadeOut(60);
                MgPlayStatFinishSet();
                shockDropOrRoll_GameState++;
                break;
            }
            GMesTimerValueSet(shockDropOrRoll_TimeLeft / 30);
            if (shockDropOrRoll_TimeLeft == 0) {
                shockDropOrRoll_OverCheck = 1;
                shockDropOrRoll_Winner = 0;
                GMesTimerEnd();
            } else {
                shockDropOrRoll_TimeLeft--;
            }
            if (_CheckFlag(FLAG_COASTER) != 0) {
                for (i = 0; i < RUNNER_NUM; i++) {
                    if (!(gPlayers[playerData[i]->playerNo].flags & PLAYER_IS_CPU) && playerWork[i]->fallen == 1) {
                        shockDropOrRoll_OverCheck = 1;
                        shockDropOrRoll_Winner = 1;
                        GMesTimerEnd();
                    }
                }
            } else {
                for (i = 0, num = 0; i < RUNNER_NUM; i++) {
                    if (playerWork[i]->fallen == 1) {
                        num++;
                    }
                }
                if (num >= RUNNER_NUM) {
                    shockDropOrRoll_OverCheck = 1;
                    shockDropOrRoll_Winner = 1;
                    GMesTimerEnd();
                }
            }
            break;
        case SHOCK_STATE_CAMERA:
            shockDropOrRoll_IsCameraEnd = 1;
            if (shockDropOrRoll_IsCameraReady == 1) {
                shockDropOrRoll_GameState++;
            }
            break;
        case SHOCK_STATE_FINISH:
            GMesCreate(GMES_MES_FINISH_A);
            if (_CheckFlag(FLAG_COASTER) == 0) {
                shockDropOrRoll_GameState++;
            } else {
                shockDropOrRoll_GameState = SHOCK_STATE_COASTER_RESULT;
            }
            break;
        case SHOCK_STATE_WINNER:
            if (GMesStatGet() == 0 || (GMesStatGet() & 2)) {
                MgPlayStatExitSet();
                shockDropOrRoll_IsWon = 1;
                switch (shockDropOrRoll_Winner) {
                    case 0:
                        PlayMusic(0x52);
                        GMesCreate(GMES_MES_WINNERS_3, gPlayers[shockDropOrRoll_PlayerOrder[1]].character, gPlayers[shockDropOrRoll_PlayerOrder[2]].character, gPlayers[shockDropOrRoll_PlayerOrder[3]].character);
                        Hu3DMotionCopy(shockDropOrRoll_LoneObj->model[0], shockDropOrRoll_LoneObj->motion[14]);
                        CharVoicePlay(CharFileNoTbl[gPlayers[shockDropOrRoll_PlayerOrder[0]].character].motionDir | 0x56);
                        gPlayers[shockDropOrRoll_PlayerOrder[1]].coins_mg_bonus += 10;
                        gPlayers[shockDropOrRoll_PlayerOrder[2]].coins_mg_bonus += 10;
                        gPlayers[shockDropOrRoll_PlayerOrder[3]].coins_mg_bonus += 10;
                        shockDropOrRoll_ResultWait = 168;
                        break;
                    case 1:
                        PlayMusic(0x51);
                        GMesCreate(GMES_MES_WINNER, gPlayers[shockDropOrRoll_PlayerOrder[0]].character);
                        Hu3DMotionCopy(shockDropOrRoll_LoneObj->model[0], shockDropOrRoll_LoneObj->motion[13]);
                        CharVoicePlay(CharFileNoTbl[gPlayers[shockDropOrRoll_PlayerOrder[0]].character].motionDir | 0x4F);
                        gPlayers[shockDropOrRoll_PlayerOrder[0]].coins_mg_bonus += 10;
                        x = shockDropOrRoll_LoneObj->trans.x - Center.x;
                        z = shockDropOrRoll_LoneObj->trans.z - Center.z;
                        data->angle = -atan2df(x, -z);
                        shockDropOrRoll_LoneObj->rot.y = data->angle;
                        shockDropOrRoll_ResultWait = 120;
                        break;
                }
                shockDropOrRoll_ResultTimer = 0;
                shockDropOrRoll_GameState++;
            }
            break;
        case SHOCK_STATE_RESULT:
            if (shockDropOrRoll_ResultTimer++ > shockDropOrRoll_ResultWait) {
                HuAudSeqFadeOut(40);
                InitFadeOut(0, 20);
                HuAudFXStopAll();
                MgPlayStatFinishSet();
                shockDropOrRoll_GameState = SHOCK_STATE_END;
            }
            break;
        case SHOCK_STATE_FADE:
            HuAudSeqFadeOut(40);
            InitFadeOut(0, 20);
            HuAudFXStopAll();
            MgPlayStatFinishSet();
            shockDropOrRoll_GameState++;
            break;
        case SHOCK_STATE_END:
            if (WipeStatGet() == 0) {
                GMesGlyphKill();
                omOvlReturnEx(1);
            }
            break;
        case SHOCK_STATE_COASTER_RESULT:
            MgPlayStatExitSet();
            shockDropOrRoll_IsWon = 1;
            switch (shockDropOrRoll_Winner) {
                case 0:
                    Hu3DMotionCopy(shockDropOrRoll_LoneObj->model[0], shockDropOrRoll_LoneObj->motion[0]);
                    for (i = 0; i < RUNNER_NUM; i++) {
                        if (playerWork[i]->fallen == 0) {
                            gPlayers[shockDropOrRoll_PlayerOrder[i + 1]].coins_mg_bonus += 10;
                        }
                    }
                    break;
                case 1:
                    Hu3DMotionCopy(shockDropOrRoll_LoneObj->model[0], shockDropOrRoll_LoneObj->motion[0]);
                    gPlayers[shockDropOrRoll_PlayerOrder[0]].coins_mg_bonus += 10;
                    for (i = 0; i < RUNNER_NUM; i++) {
                        if (playerWork[i]->fallen == 0) {
                            gPlayers[shockDropOrRoll_PlayerOrder[i + 1]].coins_mg_bonus += 10;
                        }
                    }
                    x = shockDropOrRoll_LoneObj->trans.x - Center.x;
                    z = shockDropOrRoll_LoneObj->trans.z - Center.z;
                    data->angle = -atan2df(x, -z);
                    shockDropOrRoll_LoneObj->rot.y = data->angle;
                    break;
            }
            shockDropOrRoll_EndTimer = 60;
            shockDropOrRoll_GameState++;
            break;
        case SHOCK_STATE_COASTER_WAIT:
            if (shockDropOrRoll_EndTimer-- < 0) {
                shockDropOrRoll_GameState = SHOCK_STATE_FADE;
            }
            break;
    }
}

/* camera values for each position: zoom, rotation, center */
const f32 shockDropOrRoll_CameraKey[CAMERA_KEY_NUM][3] = {
    { 1000.0f, 1000.0f, 1000.0f },
    { 329.0f, 329.0f, 329.0f },
    { -141.0f, -90.0f, -50.0f },
    { 0.0f, 0.0f, 0.0f },
    { -594.0f, -865.0f, -777.0f },
    { 570.0f, 570.0f, 570.0f },
    { -585.0f, 240.0f, 847.0f }
};
const s8 shockDropOrRoll_CameraKeyNo[8] = { 2, 0, 1, 2, 0, 1, 0, 0 };
const f32 shockDropOrRoll_CameraKeyTime[6] = { 0.0f, 60.0f, 90.0f, 120.0f, 180.0f, 210.0f };
const f32 shockDropOrRoll_CameraEnd[2][CAMERA_KEY_NUM] = {
    { 174.0f, 326.0f, -142.0f, 0.0f, -557.0f, 790.0f, -33.0f },
    { 174.0f, 321.0f, -93.0f, 0.0f, -1317.0f, 1060.0f, -53.0f }
};

// The camera follows the runners, and moves to the winner at the end.
void shockDropOrRoll_CameraMain(omObjData *obj) {
    MgPlayerData *playerData[MAX_PLAYERS];
    ShockPlayerWork *playerWork[MAX_PLAYERS];
    s8 i;
    s8 j;
    s8 no = 0;
    s8 segment;
    f32 sum;
    f32 num;
    f32 time;
    f32 rate;

    for (i = 0; i < RUNNER_NUM; i++) {
        playerData[i] = MgPlayerObjs[i]->data;
        playerWork[i] = GET_PLAYER_WORK(playerData[i]);
    }
    if (shockDropOrRoll_IsCameraEnd == 0) {
        sum = 0.0f;
        num = 0.0f;
        for (i = 0; i < RUNNER_NUM; i++) {
            if (playerWork[i]->fallen == 0) {
                if (MgPlayerObjs[i]->trans.z < -225.0f) {
                    sum -= 225.0f;
                } else if (MgPlayerObjs[i]->trans.z > 225.0f) {
                    sum += 225.0f;
                } else {
                    sum += MgPlayerObjs[i]->trans.z;
                }
                num += 1.0f;
            }
        }
        if (num != 0.0f) {
            sum /= num;
        } else {
            sum = 0.0f;
        }
        shockDropOrRoll_CameraZ[shockDropOrRoll_CameraZNo++] = sum;
        shockDropOrRoll_CameraZNo &= CAMERA_Z_NUM - 1;
        sum = 0.0f;
        for (i = 0; i < CAMERA_Z_NUM; i++) {
            sum += shockDropOrRoll_CameraZ[i];
        }
        sum /= CAMERA_Z_NUM;
        rate = (sum + 225.0f) / 450.0f;
        time = rate * 60.0f + 60.0f;
        for (i = 0; i < 6; i++) {
            segment = i;
            if (shockDropOrRoll_CameraKeyTime[i] > time - 60.0f) {
                break;
            }
        }
        for (i = 0; i < CAMERA_KEY_NUM; i++) {
            for (j = 0; j < 4; j++) {
                shockDropOrRoll_CameraKeyNow[j] = shockDropOrRoll_CameraKey[i][shockDropOrRoll_CameraKeyNo[j + segment]];
            }
            shockDropOrRoll_CameraNow[i] = HuCurveInterp(shockDropOrRoll_CameraKeyNow, &shockDropOrRoll_CameraKeyTime[segment], time);
        }
        CZoom = shockDropOrRoll_CameraNow[0];
        CRot.x = shockDropOrRoll_CameraNow[1];
        CRot.y = shockDropOrRoll_CameraNow[2];
        CRot.z = shockDropOrRoll_CameraNow[3];
        Center.x = shockDropOrRoll_CameraNow[4];
        Center.y = shockDropOrRoll_CameraNow[5];
        Center.z = shockDropOrRoll_CameraNow[6];
    } else if (++shockDropOrRoll_CameraTimer < 60) {
        switch (shockDropOrRoll_Winner) {
            case 0:
                no = 1;
                break;
            case 1:
                no = 0;
                break;
        }
        CZoom += (shockDropOrRoll_CameraEnd[no][0] - shockDropOrRoll_CameraNow[0]) / 60.0f;
        CRot.x += (shockDropOrRoll_CameraEnd[no][1] - shockDropOrRoll_CameraNow[1]) / 60.0f;
        CRot.y += (shockDropOrRoll_CameraEnd[no][2] - shockDropOrRoll_CameraNow[2]) / 60.0f;
        CRot.z += (shockDropOrRoll_CameraEnd[no][3] - shockDropOrRoll_CameraNow[3]) / 60.0f;
        Center.x += (shockDropOrRoll_CameraEnd[no][4] - shockDropOrRoll_CameraNow[4]) / 60.0f;
        Center.y += (shockDropOrRoll_CameraEnd[no][5] - shockDropOrRoll_CameraNow[5]) / 60.0f;
        Center.z += (shockDropOrRoll_CameraEnd[no][6] - shockDropOrRoll_CameraNow[6]) / 60.0f;
        shockDropOrRoll_IsCameraReady = 1;
    }
}

// Sets the camera.
void shockDropOrRoll_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
}

// Ends the game when the pause menu asks for it.
void shockDropOrRoll_ExitRequestCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        if (shockDropOrRoll_IsExiting == 0) {
            InitFadeOut(0, 20);
            shockDropOrRoll_IsExiting = 1;
        } else if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(40);
            GMesGlyphKill();
            omOvlReturnEx(1);
        }
    }
}

// Size of a shadow for the height of its player, not called in this file.
void shockDropOrRoll_ShadowUpdate(omObjData *obj) {
    f32 scale = 0.4f - obj->trans.y * 0.0015f;

    Hu3DModelScaleSet(obj->model[1], scale, 0.0f, scale);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.4f, obj->trans.z);
}
