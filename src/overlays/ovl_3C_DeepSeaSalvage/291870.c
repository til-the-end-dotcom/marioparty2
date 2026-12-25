/*
 * Deep Sea Salvage, 4 players. Lakitu throws coins (1), coin bags (5) and spiky mines into the sea. The divers keep
 * the coins that they collect; a mine stops a diver for a second. The game lasts 30 seconds.
 *
 * Every player gets the same 13 treasures in a different order; deepSeaSalvage_DropOrder tells to whom Lakitu goes.
 * This file has the overlay entry, the phases, divers, Lakitu, treasures and the score. The helpers are in 294F20.c,
 * the fish and the water in 296550.c.
 *
 * Mario Party 3 has no such minigame.
 */
#include "common.h"
#include "types.h"
#include "math.h"
#include "engine/graphics.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/careffect.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/mgplayer.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/deep_sea_salvage.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "libfuncs.h"
#include "game/save.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"

#define ABS(x) (((x) >= 0) ? (x) : -(x))
#define TREASURES_PER_PLAYER 13
#define DROP_NUM 23
#define SHUFFLE_NUM 100
#define NUMBER_MEMBER 12

typedef enum SalvageGameState {
    SALVAGE_STATE_INIT,
    SALVAGE_STATE_START = 2,
    SALVAGE_STATE_PLAY,
    SALVAGE_STATE_RESULT,
    SALVAGE_STATE_END
} SalvageGameState;

typedef struct SalvageModelPos {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec scale;
} SalvageModelPos; // sizeof 0x18

typedef struct SalvagePanel {
    /* 0x000 */ char unk000[4];
    /* 0x004 */ s16 group;
    /* 0x006 */ char unk006[0xE0A];
} SalvagePanel; // sizeof 0xE10

typedef struct SalvageScore {
    /* 0x00 */ u16 score;
    /* 0x02 */ u16 shown;
    /* 0x04 */ u16 state;
    /* 0x08 */ f32 angle;
} SalvageScore; // sizeof 0xC

typedef struct SalvagePanelPos {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} SalvagePanelPos; // sizeof 0x4
extern s32 deepSeaSalvage_MusicStartF; // did the music start (at the end of the fade)
extern s32 deepSeaSalvage_StageFile[2]; // models of the water and of the rocks
extern SalvageModelPos deepSeaSalvage_StagePlace[2]; // their places and sizes
extern char *deepSeaSalvage_HeadName[]; // name of the part that is the head in the model of each character
extern u16 deepSeaSalvage_DiverFile[]; // models of the divers
extern f32 deepSeaSalvage_DiverX[MAX_PLAYERS]; // x of the divers at the start
extern s32 deepSeaSalvage_VoicePan; // from which side a voice is heard
extern s32 deepSeaSalvage_LakituTimer; // frames of the floating of Lakitu
extern u8 deepSeaSalvage_TreasureKindTbl[TREASURES_PER_PLAYER]; // what falls for each player: 8 coins, 2 bags, 3 mines
extern u8 deepSeaSalvage_OrderTbl[6][3]; // the six orders of three things
extern f32 deepSeaSalvage_TreasureFallMax[3]; // fastest fall of each type
extern f32 deepSeaSalvage_TreasureScale[3]; // size of each type
extern SalvagePanelPos deepSeaSalvage_PanelPos[16]; // places of the parts of the score
extern s32 deepSeaSalvage_FaceFile[]; // faces of the characters
extern s16 deepSeaSalvage_phase;
extern s16 deepSeaSalvage_PhaseTime; // frames of this phase
extern s16 deepSeaSalvage_WaitF; // the players can't move yet
extern s16 deepSeaSalvage_EndF; // the minigame is over
extern s16 deepSeaSalvage_timer;
extern s16 deepSeaSalvage_CoasterF; // played in the Mini-Game Coaster
extern s16 deepSeaSalvage_DiverCount; // number for the next diver
extern s16 deepSeaSalvage_Unused882E; // cleared at the start
extern s16 deepSeaSalvage_Unused8830; // cleared at the start
extern s16 deepSeaSalvage_Unused8832; // cleared at the start
extern omObjData *deepSeaSalvage_TimerObj; // object of the timer
extern u8 deepSeaSalvage_TreasureOrder[MAX_PLAYERS][TREASURES_PER_PLAYER]; // order of the treasure of each player
extern u8 deepSeaSalvage_DropOrder[DROP_NUM]; // order in which Lakitu goes to the players
extern s16 deepSeaSalvage_TreasureDropCount[MAX_PLAYERS]; // how many each player got
extern s16 deepSeaSalvage_TreasureFree[TREASURE_NUM]; // treasure nobody holds or goes for
extern s16 deepSeaSalvage_TreasureFreeCount; // how many of these there are
extern s16 deepSeaSalvage_TreasureOnRockF[2]; // does something lie on the left (0) or the right (1) rock
extern s16 deepSeaSalvage_PlayerPointF[MAX_PLAYERS]; // how often each player got points
extern Vec deepSeaSalvage_StagePos; // set at the start, never read
extern Vec deepSeaSalvage_StageScale; // set at the start, never read
extern s16 deepSeaSalvage_TreasureSprModel[5]; // sprite models of the treasure and its shine
extern s16 deepSeaSalvage_EffectAnims[]; // pictures of the effects
extern omObjData *deepSeaSalvage_TreasureObj; // object with the treasure
extern SalvagePanel deepSeaSalvage_Panel; // the score at the edge of the screen
extern SalvageEffect deepSeaSalvage_Effects[EFFECT_NUM]; // bubbles and other effects
extern omObjData *deepSeaSalvage_LakituObj; // Lakitu
extern omObjData *deepSeaSalvage_MainObj; // object of the main part
extern SalvageScore deepSeaSalvage_Scores[MAX_PLAYERS]; // points of the players
void deepSeaSalvage_OvlEntry(void);
void deepSeaSalvage_MainInit(omObjData *obj);
void deepSeaSalvage_Main(omObjData *obj);
void deepSeaSalvage_Exit(void);
void deepSeaSalvage_TimerInit(omObjData *obj);
void deepSeaSalvage_TimerMain(omObjData *obj);
void deepSeaSalvage_StageInit(omObjData *obj);
void deepSeaSalvage_StageMain(omObjData *obj);
void deepSeaSalvage_FishInit(omObjData *obj);
void deepSeaSalvage_DiverInit(omObjData *obj);
s16 deepSeaSalvage_VoicePlay(s16 seNo, u8 playerNo);
void deepSeaSalvage_DiverMain(omObjData *obj);
void deepSeaSalvage_LakituInit(omObjData *obj);
void deepSeaSalvage_LakituMain(omObjData *obj);
void deepSeaSalvage_TreasureLoad(void);
void deepSeaSalvage_TreasureOrderSet(void);
void deepSeaSalvage_TreasureInit(omObjData *obj);
void deepSeaSalvage_TreasureMain(omObjData *obj);
void deepSeaSalvage_TreasureListFree(void);
s16 deepSeaSalvage_TreasureAdd(omObjData *obj, s16 type, s16 lane);
void deepSeaSalvage_EffectBubble(s16 no);
void deepSeaSalvage_EffectSplash(s16 no);
void deepSeaSalvage_PanelSprite(SalvagePanel *panel, s16 member, u16 anim, u16 x, u16 y);
void deepSeaSalvage_PanelInit(omObjData *obj);
void deepSeaSalvage_PanelMain(omObjData *obj);
void deepSeaSalvage_ScoreAdd(s32 no, s32 num);

// Overlay entry: creates the objects of the minigame.
void deepSeaSalvage_OvlEntry(void) {
    s16 i;
    u8 camera;

    Hu3DAnimInit(1);
    HmfSprInit(0x60);
    omInitObjMan(0x40, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    camera = omCameraViewAdd();
    ScissorSet(camera, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 10.0f, 2000.0f, 32000.0f);
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    deepSeaSalvage_phase = SALVAGE_STATE_INIT;
    deepSeaSalvage_PhaseTime = 65;
    deepSeaSalvage_EndF = 0;
    deepSeaSalvage_WaitF = 1;
    deepSeaSalvage_timer = 900;
    deepSeaSalvage_CoasterF = _CheckFlag(FLAG_COASTER);
    deepSeaSalvage_Unused8832 = 0;
    deepSeaSalvage_Unused8830 = 0;
    deepSeaSalvage_Unused882E = 0;
    deepSeaSalvage_DiverCount = 0;
    deepSeaSalvage_CameraInit();
    deepSeaSalvage_EffectInit();
    deepSeaSalvage_WorkInit();
    deepSeaSalvage_MainObj = omAddObj(10, 0, 0, -1, deepSeaSalvage_MainInit);
    omSetStatBit(MgFloorObjs[MgFloorObjNum++] = omAddObj(0, 3, 0, -1, deepSeaSalvage_StageInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 6, 0, -1, deepSeaSalvage_FishInit);
    for (i = 0; i < MAX_PLAYERS; i++) {
        MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 2, 50, -1, deepSeaSalvage_DiverInit);
    }
    deepSeaSalvage_LakituObj = omAddObj(4, 2, 3, -1, deepSeaSalvage_LakituInit);
    deepSeaSalvage_TreasureLoad();
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 128.0f, 128.0f);
    omAddObj(9, 0, 0, -1, deepSeaSalvage_PanelInit);
}

// Fades in and starts Main.
void deepSeaSalvage_MainInit(omObjData *obj) {
    obj->func = deepSeaSalvage_Main;
    InitFadeIn(0, 16);
}

// Runs the phases of the minigame.
void deepSeaSalvage_Main(omObjData *obj) {
    s16 i;
    s16 num;

    switch (deepSeaSalvage_phase) {
        case SALVAGE_STATE_INIT:
            if (--deepSeaSalvage_PhaseTime == 0) {
                deepSeaSalvage_phase = SALVAGE_STATE_START;
                deepSeaSalvage_PhaseTime = 60;
                GMesCreate(GMES_MES_START_A);
            }
            if (WipeStatGet() == 0 && deepSeaSalvage_MusicStartF == 0) {
                PlayMusic(0x2A);
                deepSeaSalvage_MusicStartF++;
            }
            break;
        case SALVAGE_STATE_START:
            if (--deepSeaSalvage_PhaseTime == 0) {
                deepSeaSalvage_phase++;
                deepSeaSalvage_WaitF = 0;
                deepSeaSalvage_TimerObj = omAddObj(0, 0, 0, -1, deepSeaSalvage_TimerInit);
            }
            break;
        case SALVAGE_STATE_PLAY:
            if (--deepSeaSalvage_timer == 0) {
                deepSeaSalvage_EndF = 1;
                deepSeaSalvage_WaitF = 1;
                if (deepSeaSalvage_CoasterF == 0) {
                    deepSeaSalvage_phase = SALVAGE_STATE_RESULT;
                } else {
                    deepSeaSalvage_phase = SALVAGE_STATE_END;
                    deepSeaSalvage_PhaseTime = 60;
                }
                GMesCreate(GMES_MES_FINISH_A);
                HuAudSeqFadeOut(45);
            }
            break;
        case SALVAGE_STATE_RESULT:
            if (GMesStatGet() == 2) {
                deepSeaSalvage_phase++;
                for (num = 0, i = 0; i < MAX_PLAYERS; i++) {
                    if (deepSeaSalvage_PlayerPointF[i] != 0) {
                        num++;
                    }
                }
                switch (num) {
                    default:
                        PlayMusic(0x52);
                        deepSeaSalvage_PhaseTime = 168;
                        break;
                    case 1:
                        PlayMusic(0x51);
                        deepSeaSalvage_PhaseTime = 120;
                        break;
                    case 0:
                        PlayMusic(0x56);
                        deepSeaSalvage_PhaseTime = 133;
                        break;
                }
            }
            break;
        case SALVAGE_STATE_END:
            if (--deepSeaSalvage_PhaseTime == 0) {
                deepSeaSalvage_phase = -1;
                deepSeaSalvage_EndF = -1;
                HuAudFXFadeOutAll(40);
                InitFadeOut(0, 20);
            }
            break;
    }
    if (deepSeaSalvage_EndF >= 0 && omSysExitReq != 0) {
        deepSeaSalvage_EndF = -1;
        deepSeaSalvage_phase = -1;
        InitFadeOut(0, 20);
        HuAudFXFadeOutAll(40);
        HuAudSeqFadeOut(40);
    }
    deepSeaSalvage_TreasureListFree();
    deepSeaSalvage_EffectMain();
    deepSeaSalvage_Exit();
}

// Leaves the overlay when the fade is over.
void deepSeaSalvage_Exit(void) {
    if (deepSeaSalvage_EndF < 0 && WipeStatGet() == 0) {
        deepSeaSalvage_WorkFree();
        HuAudSeqStop();
        omOvlReturnEx(1);
    }
}

// Shows the timer.
void deepSeaSalvage_TimerInit(omObjData *obj) {
    GMesCreate(GMES_MES_TIMER, deepSeaSalvage_timer / 30, 160, 24);
    obj->func = deepSeaSalvage_TimerMain;
}

// Updates the timer.
void deepSeaSalvage_TimerMain(omObjData *obj) {
    GMesTimerValueSet((deepSeaSalvage_timer + 29) / 30);
    if (deepSeaSalvage_timer == 0 || deepSeaSalvage_EndF != 0) {
        obj->func = NULL;
        GMesTimerEnd();
    }
}

// Loads the models of the sea floor.
void deepSeaSalvage_StageInit(omObjData *obj) {
    s16 i;

    for (i = 0; i < sizeof(deepSeaSalvage_StageFile) / sizeof(deepSeaSalvage_StageFile[0]); i++) {
        obj->model[i] = ModelRead(deepSeaSalvage_StageFile[i], 0x2D9);
        if (i == 0) {
            obj->trans.x = deepSeaSalvage_StagePlace[i].pos.x;
            obj->trans.y = deepSeaSalvage_StagePlace[i].pos.y;
            obj->trans.z = deepSeaSalvage_StagePlace[i].pos.z;
            obj->scale.x = deepSeaSalvage_StagePlace[i].scale.x;
            obj->scale.y = deepSeaSalvage_StagePlace[i].scale.y;
            obj->scale.z = deepSeaSalvage_StagePlace[i].scale.z;
        } else {
            Hu3DModelPosSet(obj->model[i], deepSeaSalvage_StagePlace[i].pos.x, deepSeaSalvage_StagePlace[i].pos.y, deepSeaSalvage_StagePlace[i].pos.z);
            Hu3DModelScaleSet(obj->model[i], deepSeaSalvage_StagePlace[i].scale.x, deepSeaSalvage_StagePlace[i].scale.y, deepSeaSalvage_StagePlace[i].scale.z);
        }
    }
    deepSeaSalvage_WaterInit(obj);
    obj->func = deepSeaSalvage_StageMain;
    deepSeaSalvage_StagePos.x = deepSeaSalvage_StagePos.y = deepSeaSalvage_StagePos.z = 0.0f;
    deepSeaSalvage_StageScale.x = deepSeaSalvage_StageScale.y = deepSeaSalvage_StageScale.z = 1.0f;
}

// Moves the surface of the water.
void deepSeaSalvage_StageMain(omObjData *obj) {
    deepSeaSalvage_WaterMain(obj);
}

// Loads the fish.
void deepSeaSalvage_FishInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x4C000C, 0x299);
    deepSeaSalvage_FishCreate(obj);
    obj->func = deepSeaSalvage_FishMain;
}

// Text for deepSeaSalvage_HeadName: the part of each character model that goes onto the neck of the diver
const char deepSeaSalvage_Str_c005_000_bmerge1[] = "c005_000-bmerge1";
const char deepSeaSalvage_Str_Luigi1_atama_1[] = "Luigi1-atama_1";
const char deepSeaSalvage_Str_c003_000_head_1[] = "c003_000-head_1";
const char deepSeaSalvage_Str_C002_000b_bmerge10_1[] = "C002_000b-bmerge10_1";
const char deepSeaSalvage_Str_c001_000_atama_2[] = "c001_000-atama_2";
const char deepSeaSalvage_Str_atama_2[] = "atama_2";

// Loads a diver.
void deepSeaSalvage_DiverInit(omObjData *obj) {
    s16 character = gPlayers[deepSeaSalvage_DiverCount].character;
    s32 dir = CharFileNoTbl[character].motionDir;
    MgPlayerData *data;
    DiverWork *work;

    obj->model[0] = ModelRead3(deepSeaSalvage_DiverFile[character] | 0x4C0000, 0x2B9);
    obj->model[1] = ModelRead3(dir | CharFileNoTbl[character].model[1], 0x2BD);
    Hu3DModelObjLink(obj->model[1], deepSeaSalvage_HeadName[character], obj->model[0], "kubi");
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(obj->model[0], 0.0f);
    obj->trans.x = deepSeaSalvage_DiverX[deepSeaSalvage_DiverCount];
    obj->trans.y = 0.0f;
    obj->trans.z = -200.0f;
    obj->rot.y = 90.0f;
    obj->rot.x = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    data = obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(data, 0, sizeof(MgPlayerData));
    data->stateFlags = 0;
    data->motionLockF = 0;
    data->playerNo = deepSeaSalvage_DiverCount;
    data->padNo = gPlayers[deepSeaSalvage_DiverCount].port;
    data->loopCount = 0xFFFF;
    obj->func = deepSeaSalvage_DiverMain;
    work = GET_WORK(obj, DiverWork) = HuMemAllocTag(sizeof(DiverWork), OM_OBJ_TAG);
    work->pos.x = obj->trans.x;
    work->pos.y = obj->trans.y;
    work->pos.z = obj->trans.z;
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    work->state = 0;
    work->motionSpeed = 0.0f;
    work->idleTimer = 8;
    work->timer = 46;
    work->bubbleTimer = 0;
    work->playerNo = deepSeaSalvage_DiverCount;
    work->target = -1;
    work->hitTimer = 0;
    work->flashTimer = 0;
    deepSeaSalvage_DiverCount++;
}

// Plays a voice of a player; returns its number.
s16 deepSeaSalvage_VoicePlay(s16 seNo, u8 playerNo) {
    s16 no = HuAudFXPlayPlayerChecked(gPlayers[playerNo].character + seNo, deepSeaSalvage_VoicePan);

    if (++deepSeaSalvage_VoicePan >= 3) {
        deepSeaSalvage_VoicePan = 1;
    }
    return no;
}

// Moves a diver, collects treasures; steers computer players.
void deepSeaSalvage_DiverMain(omObjData *obj) {
    u16 button = 0;
    DiverWork *work = GET_WORK(obj, DiverWork);
    MgPlayerData *data = obj->data;
    s16 stick = 0;
    f32 pushX;
    f32 pushY;
    TreasureWork *treasure;
    s16 no;

    switch (work->state) {
        case 0:
            if (--work->timer == 0) {
                work->state++;
                work->timer = 40;
            }
            break;
        case 1:
            if (--work->timer == 0) {
                work->state++;
            }
            if (work->timer & 1) {
                button |= A_BUTTON;
            }
            break;
        case 2:
            if (deepSeaSalvage_WaitF != 0) {
                break;
            }
            /* fall through */
        default:
            if (work->hitTimer == 0) {
                if (!(gPlayers[work->playerNo].flags & PLAYER_IS_CPU)) {
                    stick = HuPadStkX[data->padNo];
                    button = HuPadBtnDown[data->padNo];
                } else {
                    if (work->target < 0 && deepSeaSalvage_TreasureFreeCount != 0) {
                        work->target = deepSeaSalvage_TreasureFree[deepSeaSalvage_RandMax(deepSeaSalvage_TreasureFreeCount)];
                    }
                    if (work->target >= 0) {
                        treasure = GET_WORK(deepSeaSalvage_TreasureObj, TreasureWork) + work->target;
                        if (treasure->taken != 0 || treasure->flags == 0) {
                            work->target = -1;
                        } else {
                            if (fabs(treasure->pos.x - work->pos.x) > 30.0f - gPlayers[work->playerNo].cpu_difficulty * 5.0f) {
                                if (treasure->pos.x < work->pos.x) {
                                    stick = -5;
                                } else {
                                    stick = 5;
                                }
                            }
                            if (work->pos.y < treasure->pos.y) {
                                if ((gPlayers[work->playerNo].cpu_difficulty + 1) * 4 > deepSeaSalvage_RandMax(6)) {
                                    button |= A_BUTTON;
                                }
                            }
                        }
                    }
                }
            }
            break;
    }
    if (stick >= 0 ? stick >= 5 : -stick >= 5) {
        if (stick < 0) {
            work->vel.x -= 1.0f;
            if (work->vel.x < -8.0f) {
                work->vel.x = -8.0f;
            }
        } else {
            work->vel.x += 1.0f;
            if (work->vel.x > 8.0f) {
                work->vel.x = 8.0f;
            }
        }
    }
    if (button & A_BUTTON) {
        work->vel.y += 8.0f;
        work->motionSpeed += 0.5f;
        work->idleTimer = 8;
    } else if (work->idleTimer != 0) {
        work->idleTimer--;
    } else {
        work->bubbleTimer++;
    }
    if (deepSeaSalvage_EndF == 0) {
        work->vel.y -= 0.5f;
    }
    if (work->vel.y > 10.0f) {
        work->vel.y = 10.0f;
    }
    if (work->vel.y < -10.0f) {
        work->vel.y = -10.0f;
    }
    if (deepSeaSalvage_EndF == 0) {
        work->pos.x += work->vel.x;
        work->pos.y += work->vel.y;
    }
    deepSeaSalvage_DiverPush(obj, work->vel.x, work->vel.y);
    pushX = pushY = 0.0f;
    deepSeaSalvage_HitRocks(&work->pos.x, &work->pos.y, 90, 0, &pushX, &pushY);
    deepSeaSalvage_LimitPos(&work->pos.x, &work->pos.y, &work->pos.z);
    if (work->hitTimer == 0) {
        if (work->flashTimer == 0) {
            no = deepSeaSalvage_TreasureFind(work->pos.x, work->pos.y);
            if (no >= 0) {
                treasure = GET_WORK(deepSeaSalvage_TreasureObj, TreasureWork) + no;
                treasure->taken = 1;
                switch (treasure->type) {
                    case TREASURE_COIN:
                        HuAudFXPlay(9);
                        gPlayers[work->playerNo].coins_mg += 1;
                        deepSeaSalvage_ScoreAdd(work->playerNo, 1);
                        deepSeaSalvage_PlayerPointF[work->playerNo]++;
                        break;
                    case TREASURE_BAG:
                        HuAudFXPlay(0x15);
                        gPlayers[work->playerNo].coins_mg += 5;
                        deepSeaSalvage_ScoreAdd(work->playerNo, 5);
                        deepSeaSalvage_PlayerPointF[work->playerNo]++;
                        break;
                    case TREASURE_MINE:
                        omVibrate(work->playerNo, 20, 0, 20);
                        deepSeaSalvage_VoicePlay(0x111, work->playerNo);
                        work->vel.x = work->vel.y = work->vel.z = 0.0f;
                        work->hitTimer = 32;
                        break;
                }
            }
        }
        if (work->vel.x < 0.0f) {
            obj->rot.y -= 11.25f;
            if (obj->rot.y < -90.0f) {
                obj->rot.y = -90.0f;
            }
        } else {
            obj->rot.y += 11.25f;
            if (obj->rot.y > 90.0f) {
                obj->rot.y = 90.0f;
            }
        }
        work->motionSpeed -= 0.05f;
        if (work->motionSpeed > 2.0f) {
            work->motionSpeed = 2.0f;
        } else if (work->motionSpeed < 0.0f) {
            work->motionSpeed = 0.0f;
        }
        Hu3DMotionSpeedSet(obj->model[0], work->motionSpeed);
    }
    if ((work->idleTimer == 0) & ((work->bubbleTimer & 7) == 0)) {
        deepSeaSalvage_EffectAdd(0, sindf(obj->rot.y) * -70.0f + obj->trans.x, obj->trans.y, obj->trans.z, 0);
    }
    if (work->flashTimer != 0) {
        HmfModelData[obj->model[0]].attr ^= 4;
        if (--work->flashTimer == 0) {
            HmfModelData[obj->model[0]].attr &= ~4;
        }
    }
    if (work->hitTimer != 0) {
        obj->trans.x = (work->hitTimer & 1) * 40.0f - 20.0f + work->pos.x;
        obj->rot.x += 11.25;
        if (--work->hitTimer == 0) {
            work->flashTimer = 45;
        }
    } else {
        obj->trans.x = work->pos.x;
    }
    obj->trans.y = work->pos.y;
    obj->trans.z = work->pos.z;
}

// Loads Lakitu and the cloud.
void deepSeaSalvage_LakituInit(omObjData *obj) {
    MgPlayerData *data;

    data = obj->data = HuMemAllocTag(sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(data, 0, sizeof(MgPlayerData));
    data->stateFlags = 0;
    data->motionLockF = 0;
    data->loopCount = 0xFFFF;
    obj->model[0] = ModelRead3(0x4C0000, 0x2B9);
    obj->model[1] = ModelRead3(0x4C0009, 0x2B9);
    data->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(data->motions, 0, obj->mtncnt * sizeof(MgPlayerData));
    MgPlayerMotionRegister(obj, 0, 0x4C0000, 1, 0);
    MgPlayerMotionRegister(obj, 1, 0x4C0001, 1, 0);
    MgPlayerMotionRegister(obj, 2, 0x4C0002, 0, 0);
    MgPlayerMotionSet(obj, 0);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->trans.x = 0.0f;
    obj->trans.y = 570.0f;
    obj->trans.z = -300.0f;
    obj->rot.y = obj->rot.x = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x + 50.0, obj->trans.y + 6.0, obj->trans.z + 100.0);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->func = deepSeaSalvage_LakituMain;
    obj->work[0] = 0;
    obj->work[1] = 1;
    obj->work[2] = 0;
    obj->work[3] = 64;
}

// Moves Lakitu and throws the treasures.
void deepSeaSalvage_LakituMain(omObjData *obj) {
    MgPlayerData *data;
    s16 i;
    f64 turn;
    f32 speed = 0.0f;

    if (deepSeaSalvage_WaitF == 0) {
        data = obj->data;
        turn = (f32)obj->work[3] * 1.40625;
        obj->work[3]++;
        speed = sindf(turn) * 16.0f;
        if (speed > 8.0f) {
            speed = 8.0f;
        } else if (speed < -8.0f) {
            speed = -8.0f;
        }
        obj->trans.x += speed;
        if (--obj->work[1] == 0) {
            if (obj->work[2] < DROP_NUM) {
                obj->work[0] = 16;
                MgPlayerMotionSet(obj, 2);
                Hu3DMotionSpeedSet(obj->model[0], 2.0f);
            }
            obj->work[1] = 47 - obj->work[2];
        }
        if (obj->work[0] != 0 && --obj->work[0] == 0) {
            for (i = 0; i < MAX_PLAYERS; i++) {
                if ((deepSeaSalvage_DropOrder[obj->work[2]] >> i) & 1) {
                    deepSeaSalvage_TreasureAdd(obj, deepSeaSalvage_TreasureOrder[i][deepSeaSalvage_TreasureDropCount[i]++], i);
                }
            }
            obj->work[2]++;
        }
        if (data->timer.motionNo == 2 && data->loopCount == 0xFFFF) {
            MgPlayerMotionSet(obj, 0);
            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
        }
    }
    Hu3DMotionSpeedSet(obj->model[1], __builtin_fabsf(speed / 2.0f));
    obj->trans.y += -sindf((deepSeaSalvage_LakituTimer & 0x3F) * 5.625) * 0.5f;
    deepSeaSalvage_LakituTimer++;
    Hu3DModelPosSet(obj->model[1], obj->trans.x + 50.0, obj->trans.y + 6.0, obj->trans.z + 100.0);
    MgPlayerMotionUpdate(obj);
}

// Loads the treasure models and creates their object.
void deepSeaSalvage_TreasureLoad(void) {
    deepSeaSalvage_TreasureSprModel[0] = SprModelRead(0xE, 0x28D, 8);
    deepSeaSalvage_TreasureSprModel[1] = SprModelRead(0x25, 0x28D, 8);
    deepSeaSalvage_TreasureSprModel[2] = SprModelRead(0x4C000E, 0x28D, 8);
    deepSeaSalvage_TreasureSprModel[3] = SprModelRead(0x14, 0x28D, 8);
    deepSeaSalvage_TreasureSprModel[4] = SprModelRead(0x3B0011, 0x28D, 8);
    deepSeaSalvage_TreasureObj = omAddObj(4, TREASURE_NUM, 0, -1, deepSeaSalvage_TreasureInit);
    deepSeaSalvage_TreasureOrderSet();
    deepSeaSalvage_TreasureDropCount[0] = deepSeaSalvage_TreasureDropCount[1] = deepSeaSalvage_TreasureDropCount[2] = deepSeaSalvage_TreasureDropCount[3] = 0;
    deepSeaSalvage_TreasureFreeCount = 0;
    deepSeaSalvage_TreasureOnRockF[0] = deepSeaSalvage_TreasureOnRockF[1] = 0;
    deepSeaSalvage_PlayerPointF[0] = deepSeaSalvage_PlayerPointF[1] = deepSeaSalvage_PlayerPointF[2] = deepSeaSalvage_PlayerPointF[3] = 0;
}

// Shuffles the treasures of each player and chooses for whom Lakitu throws one: each group of three throws has one for
// all players, one for two and one for a single player.
void deepSeaSalvage_TreasureOrderSet(void) {
    u8 pairs[8] = { 3, 5, 6, 9, 10, 12, 0, 0 };
    u8 singles[8] = { 1, 2, 4, 8, 1, 2, 4, 8 };
    u8 order[DROP_NUM];
    s16 i;
    s16 j;
    s16 no;
    s16 other;

    s16 singleNo;
    u8 temp;

    for (i = 0; i < MAX_PLAYERS; i++) {
        for (j = 0; j < TREASURES_PER_PLAYER; j++) {
            deepSeaSalvage_TreasureOrder[i][j] = deepSeaSalvage_TreasureKindTbl[j];
        }
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        for (j = 0; j < SHUFFLE_NUM; j++) {
            no = deepSeaSalvage_RandMax(TREASURES_PER_PLAYER);
            other = deepSeaSalvage_RandMax(TREASURES_PER_PLAYER);
            temp = deepSeaSalvage_TreasureOrder[i][no];
            deepSeaSalvage_TreasureOrder[i][no] = deepSeaSalvage_TreasureOrder[i][other];
            deepSeaSalvage_TreasureOrder[i][other] = temp;
        }
    }
    for (j = 0; j < 21; j += 3) {
        if (j == 0) {
            no = deepSeaSalvage_RandMax(2);
        } else {
            no = deepSeaSalvage_RandMax(6);
        }
        order[j] = deepSeaSalvage_OrderTbl[no][0];
        order[j + 1] = deepSeaSalvage_OrderTbl[no][1];
        order[j + 2] = deepSeaSalvage_OrderTbl[no][2];
    }
    if (deepSeaSalvage_RandMax(2) != 0) {
        order[j] = 1;
        order[j + 1] = 2;
    } else {
        order[j] = 2;
        order[j + 1] = 1;
    }
    switch (deepSeaSalvage_RandMax(3)) {
        case 0:
            pairs[6] = 3;
            pairs[7] = 12;
            break;
        case 1:
            pairs[6] = 5;
            pairs[7] = 10;
            break;
        case 2:
            pairs[6] = 6;
            pairs[7] = 9;
            break;
    }
    for (j = 0; j < SHUFFLE_NUM; j++) {
        no = deepSeaSalvage_RandMax(8);
        other = deepSeaSalvage_RandMax(8);
        temp = pairs[no];
        pairs[no] = pairs[other];
        pairs[other] = temp;
    }
    for (j = 0; j < SHUFFLE_NUM; j++) {
        no = deepSeaSalvage_RandMax(8);
        other = deepSeaSalvage_RandMax(8);
        temp = singles[no];
        singles[no] = singles[other];
        singles[other] = temp;
    }
    singleNo = 0;
    no = 0;
    for (j = 0; j < DROP_NUM; j++) {
        switch (order[j]) {
            case 0:
                deepSeaSalvage_DropOrder[j] = 0xF;
                break;
            case 1:
                deepSeaSalvage_DropOrder[j] = pairs[no++];
                break;
            case 2:
                deepSeaSalvage_DropOrder[j] = singles[singleNo++];
                break;
        }
    }
}

// Clears the list of treasures.
void deepSeaSalvage_TreasureInit(omObjData *obj) {
    TreasureWork *work;
    void *data;
    s16 i;

    data = obj->data = HuMemAllocTag(0xAC, OM_OBJ_TAG);
    memset(data, 0, 0xAC);
    work = HuMemAllocTag(TREASURE_NUM * sizeof(TreasureWork), OM_OBJ_TAG);
    GET_WORK(obj, TreasureWork) = work;
    obj->func = deepSeaSalvage_TreasureMain;
    for (i = 0; i < TREASURE_NUM; i++, work++) {
        work->sprite = HmfSprModelLink(deepSeaSalvage_TreasureSprModel[0], 0);
        obj->model[i] = HmfSprData[work->sprite].model;
        if (i == 0) {
            obj->scale.x = obj->scale.y = obj->scale.z = 2.5f;
        }
        Hu3DModelScaleSet(obj->model[i], 2.5f, 2.5f, 2.5f);
        work->flags = 0;
    }
}

// Moves all treasures.
void deepSeaSalvage_TreasureMain(omObjData *obj) {
    TreasureWork *work = GET_WORK(obj, TreasureWork);
    s16 i;
    f32 time;

    for (i = 0; i < TREASURE_NUM; i++, work++) {
        if (work->flags == 0) {
            continue;
        }
        if (work->flags >= 0) {
            work->flags |= 0x8000;
            work->taken = 0;
            work->state = 0;
            HmfModelData[obj->model[i]].attr &= ~4;
            work->scale.x = work->scale.y = work->scale.z = deepSeaSalvage_TreasureScale[work->type];
            work->vel.z = 0.0f;
            work->vel.y = deepSeaSalvage_RandMax(8) + 32.0f;
            time = (-work->vel.y - sqrtf(work->vel.y * work->vel.y - -(530.0f - work->pos.y) * -4.0)) / -2.0f;
            switch (work->lane) {
                case 0:
                    if (deepSeaSalvage_TreasureOnRockF[0] != 0) {
                        work->targetX = (work->lane - 2) * 356.0f + 311.5f + deepSeaSalvage_RandMax(44);
                        break;
                    }
                    /* fall through */
                case 3:
                    if (deepSeaSalvage_TreasureOnRockF[1] != 0) {
                        work->targetX = (work->lane - 2) * 356.0f + deepSeaSalvage_RandMax(44);
                        break;
                    }
                    /* fall through */
                default:
                    work->targetX = (work->lane - 2) * 356.0f + 44.5f + deepSeaSalvage_RandMax(267);
                    break;
            }
            work->vel.x = (work->targetX - work->pos.x) / time;
            work->floorY = deepSeaSalvage_FloorHeight(work->targetX, work->pos.y);
            if (work->floorY > -372.0f) {
                work->flags |= 0x80;
                work->floorY += 20.0f;
                if (work->targetX < 0.0f) {
                    deepSeaSalvage_TreasureOnRockF[0] = 1;
                } else {
                    deepSeaSalvage_TreasureOnRockF[1] = 1;
                }
            }
            HmfSprData[work->sprite].frame = HmfSprData[work->sprite].frameNo = HmfSprData[work->sprite].time = HmfSprData[work->sprite].elapsed = 0;
            HmfSprData[work->sprite].alpha = HmfSprData[work->sprite].r = HmfSprData[work->sprite].g = HmfSprData[work->sprite].b = 0xFF;
            HmfSprAlphaSet(work->sprite, 0xFF);
            HmfSprData[work->sprite].texture = HmfSprData[deepSeaSalvage_TreasureSprModel[work->type]].texture;
        } else {
            switch (work->state) {
                case 0:
                    if (work->pos.y <= 530.0f) {
                        work->state++;
                        work->pos.x = work->targetX;
                        work->vel.x = 0.0f;
                        deepSeaSalvage_EffectAdd(1, work->pos.x, 0.0f, work->pos.z, 0);
                    }
                    work->vel.y -= 2.0f;
                    break;
                case 1:
                    if (work->pos.y <= -572.0f) {
                        work->flags = 0;
                        HmfModelData[obj->model[i]].attr |= 4;
                    }
                    work->vel.y -= 0.5f;
                    if (work->vel.y < deepSeaSalvage_TreasureFallMax[work->type]) {
                        work->vel.y = deepSeaSalvage_TreasureFallMax[work->type];
                    }
                    if (work->taken != 0 || deepSeaSalvage_timer == 0) {
                        work->state++;
                        work->vel.x = work->vel.y = work->vel.z = 0.0f;
                        work->timer = 16;
                        if (work->flags & 0x80) {
                            if (work->targetX < 0.0f) {
                                deepSeaSalvage_TreasureOnRockF[0] = 0;
                            } else {
                                deepSeaSalvage_TreasureOnRockF[1] = 0;
                            }
                        }
                        HmfSprData[work->sprite].frame = HmfSprData[work->sprite].frameNo = HmfSprData[work->sprite].time = HmfSprData[work->sprite].elapsed = 0;
                        if (work->type != TREASURE_MINE) {
                            HmfSprData[work->sprite].texture = HmfSprData[deepSeaSalvage_TreasureSprModel[3]].texture;
                            HmfSprAlphaSet(work->sprite, 0xC0);
                            HmfSprColorSet(work->sprite, 0xFF, 0xFF, 0xBE);
                            work->scale.z = work->scale.y = work->scale.x = 8.0f;
                        } else {
                            HmfSprData[work->sprite].texture = HmfSprData[deepSeaSalvage_TreasureSprModel[4]].texture;
                            HmfSprColorSet(work->sprite, 0xFF, 0xFF, 0xFF);
                            work->scale.x = work->scale.y = work->scale.z = 6.0f;
                            HuAudFXPlay(0x313);
                        }
                    }
                    break;
                case 2:
                    if (--work->timer == 0) {
                        work->flags = 0;
                        HmfModelData[obj->model[i]].attr |= 4;
                    }
                    break;
            }
            work->pos.x += work->vel.x;
            work->pos.y += work->vel.y;
            work->pos.z += work->vel.z;
            if ((work->flags & 0x80) && work->pos.y < work->floorY) {
                work->pos.y = work->floorY;
                if (work->type == TREASURE_MINE) {
                    work->taken = 1;
                }
            }
        }
        if (i == 0) {
            obj->trans.x = work->pos.x;
            obj->trans.y = work->pos.y;
            obj->trans.z = work->pos.z;
            obj->scale.x = work->scale.x;
            obj->scale.y = work->scale.y;
            obj->scale.z = work->scale.z;
        } else {
            Hu3DModelPosSet(obj->model[i], work->pos.x, work->pos.y, work->pos.z);
            Hu3DModelScaleSet(obj->model[i], work->scale.x, work->scale.y, work->scale.z);
        }
    }
}

// Makes the list of treasures that nobody took yet.
void deepSeaSalvage_TreasureListFree(void) {
    TreasureWork *work = GET_WORK(deepSeaSalvage_TreasureObj, TreasureWork);
    s16 i;

    deepSeaSalvage_TreasureFreeCount = 0;
    for (i = 0; i < TREASURE_NUM; i++, work++) {
        if (work->flags < 0 && work->taken == 0 && work->state < 2) {
            deepSeaSalvage_TreasureFree[deepSeaSalvage_TreasureFreeCount++] = i;
        }
    }
}

// Adds a treasure; returns its number or -1.
s16 deepSeaSalvage_TreasureAdd(omObjData *obj, s16 type, s16 lane) {
    TreasureWork *work = GET_WORK(deepSeaSalvage_TreasureObj, TreasureWork);
    s16 i;

    for (i = 0; i < TREASURE_NUM; i++, work++) {
        if (work->flags == 0) {
            work->flags = 1;
            work->type = type;
            work->lane = lane;
            work->pos.x = obj->trans.x;
            work->pos.y = obj->trans.y + 80.0f;
            work->pos.z = -100.0f;
            return i;
        }
    }
    return -1;
}

// Moves a bubble: it sways, rises and fades.
void deepSeaSalvage_EffectBubble(s16 no) {
    if (deepSeaSalvage_Effects[no].flags >= 0) {
        deepSeaSalvage_Effects[no].flags |= 0x8000;
        SprAttrSet(deepSeaSalvage_Effects[no].group, 0, deepSeaSalvage_Rand() & 1);
        SprAnimSet(deepSeaSalvage_Effects[no].group, 0, deepSeaSalvage_EffectAnims[4], 0);
        HuSprAnmModeSet(deepSeaSalvage_Effects[no].group, 0, HUSPR_ANM_STOP);
        SprBankSet(deepSeaSalvage_Effects[no].group, 0, deepSeaSalvage_Rand() & 3);
        deepSeaSalvage_Effects[no].work[2] = 32;
        SprScaleSet(deepSeaSalvage_Effects[no].group, 0, 4.0f, 4.0f);
    }
    deepSeaSalvage_Effects[no].pos.x += sindf(deepSeaSalvage_Effects[no].work[0] * 4 % 360) * 5.0;
    deepSeaSalvage_Effects[no].pos.y += 5.0;
    deepSeaSalvage_Effects[no].scaleY = sindf(deepSeaSalvage_Effects[no].work[0] * 32 % 360) * 0.125 + 0.875;
    deepSeaSalvage_Effects[no].work[0]++;
    if (deepSeaSalvage_Effects[no].work[1] != 0) {
        if (--deepSeaSalvage_Effects[no].work[1] == 0) {
            deepSeaSalvage_EffectEnd(no);
        }
        HuSprAlphaSet(deepSeaSalvage_Effects[no].group, 0, (u16)deepSeaSalvage_Effects[no].work[1] * 32);
    } else if (--deepSeaSalvage_Effects[no].work[2] == 0 || deepSeaSalvage_Effects[no].pos.y >= 370.0) {
        deepSeaSalvage_Effects[no].work[1] = 8;
    }
}

// Runs the splash of a treasure on the surface.
void deepSeaSalvage_EffectSplash(s16 no) {
    if (deepSeaSalvage_Effects[no].flags >= 0) {
        deepSeaSalvage_Effects[no].flags |= 0x8000;
        deepSeaSalvage_Effects[no].pos.y = 538.0f;
        SprAnimSet(deepSeaSalvage_Effects[no].group, 0, deepSeaSalvage_EffectAnims[0], 0);
        SprScaleSet(deepSeaSalvage_Effects[no].group, 0, 3.0f, 2.0f);
        HuAudFXPlay(0x88);
    } else if (HuSprAnmFlagsGet(deepSeaSalvage_Effects[no].group, 0) & 2) {
        deepSeaSalvage_EffectEnd(no);
    }
}

// Sets up one picture of the score display.
void deepSeaSalvage_PanelSprite(SalvagePanel *panel, s16 member, u16 anim, u16 x, u16 y) {
    SprAnimSet(panel->group, member, anim, 0);
    SprAttrSet(panel->group, member, HUSPR_ATTR_XLU);
    SprPosSet(panel->group, member, x, y);
    SprPrioSet(panel->group, member, 0xFFF4);
}

// Creates the score display.
void deepSeaSalvage_PanelInit(omObjData *obj) {
    SalvagePanel *panel = &deepSeaSalvage_Panel;
    s16 i;
    s16 j;
    s16 anim;

    memset(panel, 0, sizeof(SalvagePanel));
    memset(deepSeaSalvage_Scores, 0, sizeof(deepSeaSalvage_Scores));
    panel->group = SprCreate(24, 0);
    for (i = 0; i < 4; i++) {
        deepSeaSalvage_PanelSprite(panel, i, espFileLoad(deepSeaSalvage_FaceFile[gPlayers[i].character]), deepSeaSalvage_PanelPos[i].x, deepSeaSalvage_PanelPos[i].y);
    }
    anim = espFileLoad(0x480006);
    for (; i < 8; i++) {
        deepSeaSalvage_PanelSprite(panel, i, anim, deepSeaSalvage_PanelPos[i].x, deepSeaSalvage_PanelPos[i].y);
    }
    anim = espFileLoad(0x170010);
    for (; i < 12; i++) {
        deepSeaSalvage_PanelSprite(panel, i, anim, deepSeaSalvage_PanelPos[i].x, deepSeaSalvage_PanelPos[i].y);
    }
    anim = espFileLoad(0x43);
    for (j = i; j < 16; j++) {
        deepSeaSalvage_PanelSprite(panel, i++, anim, deepSeaSalvage_PanelPos[j].x, deepSeaSalvage_PanelPos[j].y);
        deepSeaSalvage_PanelSprite(panel, i, anim, deepSeaSalvage_PanelPos[j].x + 12, deepSeaSalvage_PanelPos[j].y);
        SprAttrSet(panel->group, i++, HUSPR_ATTR_DISPOFF);
        deepSeaSalvage_PanelSprite(panel, i, anim, deepSeaSalvage_PanelPos[j].x + 24, deepSeaSalvage_PanelPos[j].y);
        SprAttrSet(panel->group, i++, HUSPR_ATTR_DISPOFF);
    }
    obj->func = deepSeaSalvage_PanelMain;
}

// Updates the score display.
void deepSeaSalvage_PanelMain(omObjData *obj) {
    SalvageScore *score;
    SalvagePanel *panel = &deepSeaSalvage_Panel;
    s16 i;
    s16 member;
    u16 value;
    u16 digit;
    s16 isShown;
    f32 scale;

    for (i = 0; i < MAX_PLAYERS; i++) {
        score = &deepSeaSalvage_Scores[i];
        switch (score->state) {
            case 0:
                if (score->shown != score->score) {
                    if (score->shown < score->score) {
                        value = score->shown + 1;
                    } else {
                        value = score->shown - 1;
                    }
                    isShown = 0;
                    member = i * 3 + NUMBER_MEMBER;
                    digit = value / 100;
                    if (digit != 0) {
                        SprBankSet(panel->group, member++, (s16)digit);
                        isShown = 1;
                    } else {
                        SprAttrSet(panel->group, member + 2, HUSPR_ATTR_DISPOFF);
                    }

                    if ((digit = value % 100 / 10) != 0 || isShown) {
                        SprBankSet(panel->group, member++, (s16)digit);
                    } else {
                        SprAttrSet(panel->group, member + 1, HUSPR_ATTR_DISPOFF);
                    }
                    digit = value % 10;
                    SprBankSet(panel->group, member, (s16)digit);
                    SprAttrReset(panel->group, member, HUSPR_ATTR_DISPOFF);
                    score->shown = value;
                    score->state = 1;
                }
                break;
            case 1:
                member = i + 4;
                score->angle += 40.0f;
                if (score->angle > 180.0f) {
                    score->angle = 0.0f;
                    score->state = 0;
                }
                scale = sind(score->angle) + 1.0;
                SprScaleSet(panel->group, member, scale, scale);
                break;
        }
    }
}

// Adds to the score of a player.
void deepSeaSalvage_ScoreAdd(s32 no, s32 num) {
    SalvageScore *score = &deepSeaSalvage_Scores[no];

    score->score += num;
}
