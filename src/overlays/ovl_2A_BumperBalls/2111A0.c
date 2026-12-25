/*
 * Bumper Balls, everyone for themselves: the game itself.
 * The players roll on balls and push each other off the stage. The last one wins, or nobody when the time is over.
 * There are three stages: lava, ice and water, with their own ways to fall; a fish carries a player out of the water.
 * The computer players wait, avoid the edge or push a target. The camera and the water and lava are in 216DB0.c.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_2A.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/pause.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/coaster.h"
#include "game/sysflag.h"

#define STICK_SPEED 80
#define BALL_RADIUS 50.0f
#define BALL_BOTTOM -50.0f
#define PLAYER_BOTTOM -100.0f
#define SET_STICK(angle, stickX, stickY)                                     \
    *(stickX) = cosdf(angle) * STICK_SPEED;                          \
    *(stickY) = -sindf(angle) * STICK_SPEED

typedef struct TexSize {
    /* 0x00 */ u16 width;
    /* 0x02 */ u16 height;
} TexSize;

typedef struct MinigameVtx16 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} MinigameVtx16;

/* bumperBalls_EndStep: steps at the end of the game; nothing leads to the steps 6, 7 and 9 of the switch */
enum {
    BALL_END_TURN_START,
    BALL_END_TURN,
    BALL_END_CHEER,
    BALL_END_LEAVE = 8,
    BALL_END_RESULT = 10,
    BALL_END_MESSAGE,
    BALL_END_COASTER,
    BALL_END_FINISH,
    BALL_END_FINISH_WAIT
};

/* states of the fish */
enum { FISH_WAIT, FISH_COME, FISH_LEAVE_START, FISH_BITE, FISH_LEAVE, FISH_GONE };

/* work data of the fish that carries a player away */
typedef struct FishWork {
    /* 0x00 */ u16 player;
    /* 0x02 */ u16 state;
    /* 0x04 */ u16 fromLeft;
    /* 0x06 */ u16 modelA;
    /* 0x08 */ u16 modelB;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 angleStep;
    /* 0x14 */ f32 speed;
    /* 0x18 */ f32 rise;
    /* 0x1C */ f32 startX;
} FishWork; // sizeof 0x20

extern s16 bumperBalls_Unused25E; // only cleared
extern u16 bumperBalls_PlayersLeft; // number of players on the stage
extern u16 bumperBalls_SecondTimer;
extern u16 bumperBalls_TimeLeft; // time left in seconds
extern u16 bumperBalls_Phase; // phase of the game
extern TexSize bumperBalls_LavaTexSize1;
extern TexSize bumperBalls_LavaTexSize2;
extern f32 bumperBalls_LavaScroll1;
extern f32 bumperBalls_LavaScroll2;
extern u16 bumperBalls_Stage; // which of the three stages is used
extern s16 bumperBalls_StageSound;
extern u16 bumperBalls_IntroState;
extern Vec bumperBalls_StartPos[];
extern char *bumperBalls_BallTexNames[];
extern s32 bumperBalls_StageFiles[];
extern u8 bumperBalls_IsPlaceUsed[];
extern u8 bumperBalls_PlayerCount;
extern u16 bumperBalls_WinnerCount;
extern u16 bumperBalls_Winners[];
extern u16 bumperBalls_IsFading;
extern u16 bumperBalls_ComTable1[];
extern u16 bumperBalls_ComTable2[];
extern u16 bumperBalls_ComTable3[];
extern u16 bumperBalls_IsLeaving;
extern const char bumperBalls_BallTexName0[];
extern u16 bumperBalls_LeaveStep; // step of the end
extern u16 bumperBalls_Winner; // number of the winner
extern f32 bumperBalls_WinnerTurnSpeed; // how fast the winner turns to the camera
extern omObjData *bumperBalls_WinnerObj; // object of the winner
extern u16 bumperBalls_EndTimer;
extern s16 bumperBalls_IsCoaster;
extern s16 bumperBalls_Unused268; // only set
extern s16 bumperBalls_SmokeTexture;
extern s16 bumperBalls_SplashTexture;
extern s16 bumperBalls_HumanNum; // number of people who are still in the game
extern s16 bumperBalls_BackSprite;
extern f32 bumperBalls_ComNextX;
extern f32 bumperBalls_ComNextZ;
extern omObjData *bumperBalls_StageObj; // object of the stage
extern omObjData *bumperBalls_IntroObj;
extern omObjData *bumperBalls_EndObj;
extern omObjData **bumperBalls_PlayerObjs; // objects of the players
extern omObjData **bumperBalls_FishObjs; // objects of the fish
extern u16 bumperBalls_EndStep; // step at the end of the game

void bumperBalls_GameMain(omObjData *obj);
void bumperBalls_StageInit(omObjData *obj);
void bumperBalls_PlayerMain(omObjData *obj);
void bumperBalls_PlayerFallStart(omObjData *obj);
void bumperBalls_PlayerFallLava(omObjData *obj);
void bumperBalls_PlayerBurn(omObjData *obj);
void bumperBalls_PlayerFallWater(omObjData *obj);
void bumperBalls_PlayerSwim(omObjData *obj);
void bumperBalls_PlayerFallIce(omObjData *obj);
void bumperBalls_BallFall(omObjData *obj);
void bumperBalls_DustAdd(omObjData *obj);
void bumperBalls_DustMain(omObjData *obj);
void bumperBalls_FishMain(omObjData *obj);
void bumperBalls_EndMain(omObjData *obj);
void bumperBalls_ExitMain(omObjData *obj);
u16 bumperBalls_BallHit(omObjData *obj);
void bumperBalls_BallHitSound(f32 speed, u16 player);
f32 bumperBalls_GroundGet(s16 *surface, Vec *slope, f32 x, f32 y, f32 z);
u16 bumperBalls_OutPlayerHit(omObjData *obj);
u16 bumperBalls_NobodyFallingCheck(void);
void bumperBalls_ComStateSet(omObjData *obj);
void bumperBalls_ComMain(omObjData *obj, s8 *stickX, s8 *stickY);
void bumperBalls_ComPushEdge(omObjData *obj, s8 *stickX, s8 *stickY);
void bumperBalls_ComWait(omObjData *obj, s8 *stickX, s8 *stickY);
void bumperBalls_ComPushTarget(omObjData *obj, s8 *stickX, s8 *stickY);
void bumperBalls_ComAvoid(omObjData *obj, s8 *stickX, s8 *stickY);
f32 bumperBalls_CenterAngleGet(omObjData *obj);
void bumperBalls_GameInit(omObjData *obj);
void bumperBalls_WaterStageMain(omObjData *obj);
void bumperBalls_LavaStageMain(omObjData *obj);
void bumperBalls_Player1Init(omObjData *obj);
void bumperBalls_Player2Init(omObjData *obj);
void bumperBalls_Player3Init(omObjData *obj);
void bumperBalls_Player4Init(omObjData *obj);
void bumperBalls_PlayerInit(omObjData *obj, s32 player);
void bumperBalls_Fish1Init(omObjData *obj);
void bumperBalls_Fish2Init(omObjData *obj);
void bumperBalls_Fish3Init(omObjData *obj);
void bumperBalls_Fish4Init(omObjData *obj);
void bumperBalls_FishInit(omObjData *obj, s32 player);
void bumperBalls_IntroMain(omObjData *obj);
void bumperBalls_PointInFaceCallback(s32, s16 *indices, MinigameVtx16 *verts, Vec *pos);
s32 bumperBalls_PointInFace(Vec *pos, s16 *indices, MinigameVtx16 *verts);

const char bumperBalls_BallTexName5[] = "152_01f_DEF";
const char bumperBalls_BallTexName4[] = "152_01e_DEF";
const char bumperBalls_BallTexName3[] = "152_01d_DEF";
const char bumperBalls_BallTexName2[] = "152_01c_DEF";
const char bumperBalls_BallTexName1[] = "152_01b_DEF";
const char bumperBalls_BallTexName0[] = "152_01a_DEF";

// Starts the minigame.
void bumperBalls_OvlEntry(void) {
    s32 i;
    void *tex;

    omInitObjMan(0x20, 0);
    omSysObjInit();
    bumperBalls_HumanNum = 4;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].flags & PLAYER_IS_CPU) {
            bumperBalls_HumanNum--;
        }
    }
    bumperBalls_Stage = mgVariantNo;
    Hu3DAnimInit(2);
    HmfSprInit(0x18);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    Hu3DBGColorSet(0, 0x20, 0x80);
    Hu3DBackClearSet(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamModelHookSet(0, (Hu3DCamModelHook)Hu3DGridDrawView, &omOutViewDataSingle);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x2C, 0x2C, 0x40);
    omMakeGroup(0, 4);
    bumperBalls_PlayerObjs = omGetGroupMemberList(0);
    omMakeGroup(1, 4);
    bumperBalls_FishObjs = omGetGroupMemberList(1);
    omSetStatBit(omAddObj(100, 0, 0, -1, bumperBalls_PadUnused), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    bumperBalls_IsCoaster = _CheckFlag(FLAG_COASTER);
    if (bumperBalls_IsCoaster != 0) {
        for (i = 0; i < 4; i++) {
            if (gPlayers[i].flags & PLAYER_IS_CPU) {
                gPlayers[i].cpu_difficulty = coasterWork.difficulty;
            }
        }
    }
    omAddObj(20, 13, 7, 0, bumperBalls_Player1Init);
    omAddObj(20, 13, 7, 0, bumperBalls_Player2Init);
    omAddObj(20, 13, 7, 0, bumperBalls_Player3Init);
    omAddObj(20, 13, 7, 0, bumperBalls_Player4Init);
    if (bumperBalls_Stage == BALL_STAGE_WATER) {
        omAddObj(10, 7, 0, 1, bumperBalls_Fish1Init);
        omAddObj(10, 7, 0, 1, bumperBalls_Fish2Init);
        omAddObj(10, 7, 0, 1, bumperBalls_Fish3Init);
        omAddObj(10, 7, 0, 1, bumperBalls_Fish4Init);
    }
    omAddObj(0, 0, 0, -1, bumperBalls_GameInit);
    bumperBalls_StageObj = omAddObj(6, 3, 0, -1, bumperBalls_StageInit);
    omAddObj(10000, 0, 0, -1, bumperBalls_ExitMain);
    bumperBalls_Unused268 = espFileLoad(0x2F);
    tex = DataRead(0x10);
    bumperBalls_SmokeTexture = HuAnimDataRead(tex);
    HuMemMemoryFreePerm(tex);
    tex = DataRead(0xF);
    bumperBalls_SplashTexture = HuAnimDataRead(tex);
    HuMemMemoryFreePerm(tex);
    GMesPreload("\x82\x60\x82\x61\x82\x62", 1); // "ABC" in full width letters (Shift-JIS)
    bumperBalls_IntroState = 0;
    InitFadeIn(0, 16);
    if (bumperBalls_Stage == BALL_STAGE_LAVA) {
        bumperBalls_StageSound = HuAudFXPlay(0x4AF);
    }
}

// Clears the state of the game.
void bumperBalls_GameInit(omObjData *obj) {
    bumperBalls_Phase = BALL_GAME_INTRO;
    bumperBalls_EndObj = NULL;
    bumperBalls_IntroObj = NULL;
    bumperBalls_TimeLeft = 60;
    bumperBalls_SecondTimer = 30;
    bumperBalls_Unused25E = 0;
    bumperBalls_PlayersLeft = 4;
    obj->func = bumperBalls_GameMain;
}

// Timer, and looks whether the game is over.
void bumperBalls_GameMain(omObjData *obj) {
    BallWork *work;
    s32 i;

    GMesTimerValueSet(bumperBalls_TimeLeft);
    switch (bumperBalls_Phase) {
        case BALL_GAME_INTRO:
            if (bumperBalls_IntroObj == NULL) {
                bumperBalls_IntroObj = omAddObj(4, 0, 0, -1, bumperBalls_IntroMain);
            }
            break;
        case BALL_GAME_PLAY:
            if (bumperBalls_PlayersLeft >= 2) {
                bumperBalls_SecondTimer--;
            }
            if (bumperBalls_SecondTimer == 0) {
                if (bumperBalls_TimeLeft != 0) {
                    bumperBalls_TimeLeft--;
                }
                bumperBalls_SecondTimer = 30;
            }
            if (bumperBalls_PlayersLeft < 2 || bumperBalls_TimeLeft == 0) {
                if (bumperBalls_NobodyFallingCheck() == 1) {
                    if (bumperBalls_PlayersLeft == 0) {
                        bumperBalls_Phase = BALL_GAME_END;
                        bumperBalls_EndStep = BALL_END_FINISH;
                    } else {
                        bumperBalls_Phase = BALL_GAME_END;
                        if (bumperBalls_PlayersLeft == 1) {
                            bumperBalls_EndStep = BALL_END_RESULT;
                        } else {
                            bumperBalls_EndStep = BALL_END_FINISH;
                        }
                        for (i = 0; i < 4; i++) {
                            work = bumperBalls_PlayerObjs[i]->data;
                            if (work->state != BALL_FALL && work->state != BALL_OUT && work->state != BALL_CAUGHT) {
                                work->state = BALL_LEFT_OVER;
                            }
                        }
                    }
                }
            }
            if (bumperBalls_IsCoaster != 0 && bumperBalls_NobodyFallingCheck() == 1) {
                work = bumperBalls_PlayerObjs[0]->data;
                if (work->player == 0 && (work->state == BALL_FALL || work->state == BALL_OUT || work->state == BALL_CAUGHT)) {
                    bumperBalls_Phase = BALL_GAME_END;
                    bumperBalls_EndStep = BALL_END_RESULT;
                    for (i = 1; i < 4; i++) {
                        work = bumperBalls_PlayerObjs[i]->data;
                        if (work->state != BALL_FALL && work->state != BALL_OUT && work->state != BALL_CAUGHT) {
                            work->state = BALL_LEFT_OVER;
                        }
                    }
                }
            }
            break;
        case BALL_GAME_END:
            if (bumperBalls_EndObj == NULL) {
                bumperBalls_EndObj = omAddObj(4, 0, 0, -1, bumperBalls_EndMain);
            }
            break;
    }
}

// Makes one of the three stages.
void bumperBalls_StageInit(omObjData *obj) {
    Vec pos;
    Vec rot;
    s32 attr;

    attr = 0x2A9;
    if (bumperBalls_Stage != BALL_STAGE_ICE) {
        attr |= 0x20000;
    }
    if (bumperBalls_Stage == BALL_STAGE_LAVA) {
        Hu3DAmbColScale = Hu3DMatColScale = 0.6f;
    }
    obj->model[0] = ModelRead3(bumperBalls_StageFiles[bumperBalls_Stage], attr);
    if (bumperBalls_Stage == BALL_STAGE_LAVA) {
        Hu3DAmbColScale = Hu3DMatColScale = 1.0f;
    }
    pos.x = 0.0f;
    pos.y = 1589.7578f;
    pos.z = 2404.1443f;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = -140.0f;
    switch (bumperBalls_Stage) {
        case BALL_STAGE_LAVA:
            bumperBalls_LavaScroll1 = bumperBalls_LavaScroll2 = 0.0f;
            obj->model[1] = ModelRead3(0x3A000C, 0x689);
            HuTexSizeGet("152_yougan2_IA44", &bumperBalls_LavaTexSize1.width);
            HuTexSizeGet("152_yougan1_DEF", &bumperBalls_LavaTexSize2.width);
            Hu3DModelVtxBufferCopy(obj->model[1]);
            Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, -500.0f);
            Hu3DModelLightCreate(obj->model[1], 1);
            Hu3DModelLightColorSet(obj->model[1], 0xFF, 0xFF, 0xFF);
            Hu3DModelLightDirSet(obj->model[1], 0.0f, -127.0f, 0.0f);
            HmfLightStatSet(1, 1, 1);
            HmfLightStatSet(2, 1, 1);
            HmfLightDirSet(1, -2.0f, 119.0f, -6.0f);
            HmfLightColorSet(2, 0xFF, 0x5F, 0);
            HmfLightDirSet(2, 7.0f, -119.0f, 12.0f);
            HuScrollBgCreate(0x7FDA, 0, NULL, 20.0f, &pos, &rot);
            obj->func = bumperBalls_LavaStageMain;
            omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
            break;
        case BALL_STAGE_ICE:
            HmfLightColorSet(1, 0x28, 0x28, 0xFF);
            HmfLightDirSet(1, 23.0f, 117.0f, 10.0f);
            HmfLightColorSet(2, 0x50, 0x3C, 0xFF);
            HmfLightDirSet(2, -73.0f, 94.0f, 2.0f);
            HmfLightColorSet(3, 0x23, 0x1E, 0xFF);
            HmfLightDirSet(3, 105.0f, 28.0f, 49.0f);
            bumperBalls_BackSprite = InitEspriteSlot(espFileLoad(0x3A000B), 0, 1);
            espDispOff(bumperBalls_BackSprite);
            HuScrollBgCreate(0x7FDA, espData[bumperBalls_BackSprite].sprGrp, HuScrollBgDraw, 20.0f, &pos, &rot);
            obj->func = NULL;
            break;
        case BALL_STAGE_WATER:
            HmfLightColorSet(1, 0x60, 0x60, 0x10);
            HmfLightDirSet(1, 100.0f, 80.0f, 100.0f);
            HmfLightColorSet(2, 0, 0, 0);
            HmfLightDirSet(2, 100.0f, 80.0f, 100.0f);
            HmfLightColorSet(3, 0, 0, 0);
            HmfLightDirSet(3, 100.0f, 80.0f, 100.0f);
            obj->model[1] = ModelRead3(0x10002, 0x48D);
            obj->model[2] = ModelRead3(0x10003, 0x48D);
            bumperBalls_WaterInit("47mt003_DEF", "47mt002_IA44", 0);
            HuScrollBgCreate(0x7FDA, 0, NULL, 20.0f, &pos, &rot);
            obj->func = bumperBalls_WaterStageMain;
            break;
    }
}

// Moves the water of the third stage.
void bumperBalls_WaterStageMain(omObjData *obj) {
    bumperBalls_WaterMain(obj);
}

// Moves the lava of the first stage.
void bumperBalls_LavaStageMain(omObjData *obj) {
    if ((u16)omPauseChk() + omAllPauseF == 0) {
        bumperBalls_LavaScroll1 += 0.1f;
        bumperBalls_LavaScroll2 -= 0.1f;
    }
    Hu3DModelObjTexScrollSet(obj->model[1], 0.0f, bumperBalls_LavaScroll1, bumperBalls_LavaTexSize1.width, bumperBalls_LavaTexSize1.height, "152_02map-grid6_1", 0);
    Hu3DModelObjTexScrollSet(obj->model[1], 0.0f, bumperBalls_LavaScroll2, bumperBalls_LavaTexSize2.width, bumperBalls_LavaTexSize2.height, "152_02map-grid6_1_1", 0);
}

// Makes the first player.
void bumperBalls_Player1Init(omObjData *obj) {
    ModelRead3(0x3A0007, 0x69D);
    bumperBalls_PlayerInit(obj, 0);
}

// Makes the second player.
void bumperBalls_Player2Init(omObjData *obj) {
    bumperBalls_PlayerInit(obj, 1);
}

// Makes the third player.
void bumperBalls_Player3Init(omObjData *obj) {
    bumperBalls_PlayerInit(obj, 2);
}

// Makes the fourth player.
void bumperBalls_Player4Init(omObjData *obj) {
    bumperBalls_PlayerInit(obj, 3);
}

// Makes a player on a ball.
void bumperBalls_PlayerInit(omObjData *obj, s32 player) {
    BallWork *work;
    s32 i;
    u8 place;
    s8 character;
    s32 dir;
    s32 model;
    s32 motion;

    if (bumperBalls_PlayerCount == 3) {
        for (i = 0; i < 4; i++) {
            if (bumperBalls_IsPlaceUsed[i] == 0) {
                place = i;
                break;
            }
        }
    } else {
        do {
            place = rand8();
            place &= 3;
        } while (bumperBalls_IsPlaceUsed[place] != 0);
    }
    bumperBalls_IsPlaceUsed[place] = 1;
    work = obj->data = HuMemAllocTag(sizeof(BallWork), OM_OBJ_TAG);
    work->state = BALL_STAND;
    work->player = player;
    work->radius = BALL_RADIUS;
    work->unk1C = 0.0f;
    work->ballRot.x = work->ballRot.y = work->ballRot.z = work->vel.x = work->vel.z = work->unk1C;
    work->dustTimer = 0;
    work->cpuState = BALL_COM_NONE;
    work->target = NULL;
    work->cpuWait = 0;
    work->aimTime = 0;
    work->cpuRange = 0;
    work->unk5A = 0;
    work->cpuTime = 0;
    work->angle = 0.0f;
    work->splashed = 0;
    work->first = 1;
    work->waitCount = 0;
    work->surface = SURFACE_ROUGH;
    work->slope.x = work->slope.y = work->slope.z = 0.0f;
    for (i = 0; i < 2; i++) {
        work->dust[i] = 0;
    }
    character = gPlayers[player].character;
    work->character = character;
    dir = CharFileNoTbl[character].motionDir;
    model = CharFileNoTbl[character].model[0];
    if (bumperBalls_Stage == BALL_STAGE_LAVA) {
        Hu3DAmbColScale = Hu3DMatColScale = 0.6f;
    }
    obj->model[0] = ModelRead3(dir | model, 0x206B9);
    omSetTra(obj, bumperBalls_StartPos[place].x, bumperBalls_StartPos[place].y, bumperBalls_StartPos[place].z);
    if (CharFileNoTbl[character].unk00 == 5) {
        work->height = 10.0f;
        omSetSca(obj, 0.95f, 0.95f, 0.95f);
        omSetTra(obj, bumperBalls_StartPos[place].x, bumperBalls_StartPos[place].y - 10.0f, bumperBalls_StartPos[place].z);
    } else {
        work->height = 0.0f;
        omSetSca(obj, 1.0f, 1.0f, 1.0f);
    }
    obj->model[1] = ModelRead2(0xD, 0x689);
    MgModelVtxBufCopy(obj->model[1]);
    Hu3DModelScaleSet(obj->model[1], 1.25f, 1.25f, 1.25f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 120.0f, obj->trans.z);
    obj->model[5] = ModelRead3(8, 0x68D);
    for (i = 0; i < 4; i++) {
        if (player == 0 && i == 0) {
            obj->model[i + 6] = ModelRead3(0x10014, 0x68D);
        } else {
            obj->model[i + 6] = Hu3DModelLink(bumperBalls_PlayerObjs[0]->model[6]);
        }
    }
    for (i = 0; i < 2; i++) {
        if (player == 0 && i == 0) {
            obj->model[i + 10] = ModelRead3(7, 0x68D);
        } else {
            obj->model[i + 10] = Hu3DModelLink(bumperBalls_PlayerObjs[0]->model[10]);
        }
    }
    MotionRead(obj, 0, dir | 0x5B);
    MotionRead(obj, 1, dir | 0x5C);
    MotionRead(obj, 2, dir | 0x5D);
    motion = (rand8() & 1) ? (dir | 0x4E) : (dir | 0x4F);
    MotionRead(obj, 3, motion);
    work->winMotion = motion;
    motion = (rand8() & 1) ? (dir | 0x55) : (dir | 0x56);
    MotionRead(obj, 6, motion);
    work->loseMotion = motion;
    switch (bumperBalls_Stage) {
        case BALL_STAGE_LAVA:
            MotionRead(obj, 4, dir | 0x1C);
            MotionRead(obj, 5, dir | 0xA);
            break;
        case BALL_STAGE_ICE:
            MotionRead(obj, 4, dir | 0xE);
            MotionRead(obj, 5, dir | 0xA);
            break;
        case BALL_STAGE_WATER:
            MotionRead(obj, 4, dir | 0xE);
            MotionRead(obj, 5, dir | 0xA);
            break;
    }
    obj->model[4] = HmfSprModelCreate((void *)-1, 0x68D, 8);
    HmfSprData[obj->model[4]].texture = bumperBalls_SplashTexture;
    HmfModelObjAttrSet(HmfSprData[obj->model[4]].model, 0x40000000, 0x40000000);
    HmfSprAttrChange(obj->model[4], HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    obj->model[3] = HmfSprModelCreate((void *)-1, 0x68D, 8);
    HmfSprData[obj->model[3]].texture = bumperBalls_SmokeTexture;
    HmfModelObjAttrSet(HmfSprData[obj->model[3]].model, 0x40000000, 0x40000000);
    HmfSprAttrChange(obj->model[3], HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    obj->model[2] = ModelRead3(0x3A0006, 0x206A9);
    Hu3DModelTexReplace(obj->model[2], bumperBalls_BallTexName0, bumperBalls_BallTexNames[character]);
    Hu3DModelRemakeStatic(obj->model[2]);
    work->rotY = atan2df(-obj->trans.x, -obj->trans.z);
    if (work->rotY < 0.0f) {
        work->rotY += 360.0f;
    }
    work->ballRot.y = work->targetRotY = work->prevRotY = work->rotY;
    omSetRot(obj, 0.0f, work->rotY, 0.0f);
    Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + BALL_BOTTOM + work->height, obj->trans.z);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    if (bumperBalls_Stage == BALL_STAGE_LAVA) {
        Hu3DAmbColScale = Hu3DMatColScale = 1.0f;
        Hu3DModelLightCreate(obj->model[0], 1);
        Hu3DModelLightCreate(obj->model[2], 1);
        bumperBalls_LavaLightSet(obj);
    }
    work->unk77 = 0;
    work->smokeTimer = 0;
    for (i = 0; i < 4; i++) {
        work->smoke[i] = 0;
    }
    obj->func = bumperBalls_PlayerMain;
}

// Rolls the ball.
void bumperBalls_PlayerMain(omObjData *obj) {
    s8 stickX;
    s8 stickY;
    BallWork *work = obj->data;
    f32 angle;
    f32 accel;
    f32 height;
    f32 roll;
    f32 turn;
    f32 dustX;
    f32 dustZ;
    s16 port;

    if (bumperBalls_Phase != BALL_GAME_PLAY) {
        return;
    }
    port = gPlayers[work->player].port;
    if (!(gPlayers[work->player].flags & PLAYER_IS_CPU)) {
        stickX = HuPadStkX[port];
        stickY = HuPadStkY[port];
    } else {
        if (work->cpuState == BALL_COM_NONE) {
            bumperBalls_ComStateSet(obj);
        }
        bumperBalls_ComMain(obj, &stickX, &stickY);
    }
    if (stickX != 0 || stickY != 0) {
        angle = atan2df(stickX, -stickY);
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        work->targetRotY = angle;
    }
    if (work->rotY != work->targetRotY) {
        angle = work->targetRotY - work->rotY;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle < 180.0f) {
            turn = 30.0f;
            if (angle > turn) {
                work->rotY += turn;
            } else {
                turn = angle;
                work->rotY = turn + work->rotY;
            }
        } else {
            if (360.0f - angle > 30.0f) {
                work->rotY -= 30.0f;
            } else {
                work->rotY -= 360.0f - angle;
            }
        }
        if (work->rotY < 0.0f) {
            work->rotY += 360.0f;
        }
        if (work->rotY >= 360.0f) {
            work->rotY -= 360.0f;
        }
        omSetRot(obj, obj->rot.x, work->rotY, obj->rot.z);
        work->ballRot.y = work->rotY;
        Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
    }
    accel = kmc_sqrtf(stickX * stickX + stickY * stickY) / 100.0f;
    if (work->surface == SURFACE_SLOW) {
        accel *= 0.5f;
    }
    work->vel.x += sindf(work->rotY) * accel;
    work->vel.z += cosdf(work->rotY) * accel;
    if (work->surface == SURFACE_ROUGH) {
        work->vel.x *= 0.96f;
    } else {
        work->vel.x *= 0.998f;
    }
    if (fabs(work->vel.x) < 0.01f) {
        work->vel.x = 0.0f;
    }
    if (work->surface == SURFACE_ROUGH) {
        work->vel.z *= 0.96f;
    } else {
        work->vel.z *= 0.998f;
    }
    if (fabs(work->vel.z) < 0.01f) {
        work->vel.z = 0.0f;
    }
    work->vel.x += work->slope.x;
    work->vel.z += work->slope.z;
    height = bumperBalls_GroundGet(&work->surface, &work->slope, obj->trans.x, obj->trans.y + PLAYER_BOTTOM, obj->trans.z);
    if (height < 120.0f) {
        bumperBalls_PlayerFallStart(obj);
        return;
    }
    if (height < obj->trans.y + PLAYER_BOTTOM) {
        obj->trans.y -= 10.0f;
    }
    if (obj->trans.y + PLAYER_BOTTOM < height) {
        obj->trans.y = height - PLAYER_BOTTOM;
    }
    if (bumperBalls_BallHit(obj) == 1) {
        work->cpuState = BALL_COM_NONE;
    }
    if (work->vel.z != 0.0f || work->vel.x != 0.0f) {
        roll = kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z) / BALL_BOTTOM / M_PI * 180.0;
        work->ballRot.x -= roll;
        if (work->ballRot.x >= 360.0f) {
            work->ballRot.x -= 360.0f;
        }
        if (work->ballRot.x < 0.0f) {
            work->ballRot.x += 360.0f;
        }
    }
    if (fabs(work->vel.z) + fabs(work->vel.x) > 8.0) {
        if (work->state != BALL_RUN) {
            work->state = BALL_RUN;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[2]), 0, 10, 2);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
        }
    } else if (fabs(work->vel.z) + fabs(work->vel.x) > 1.0 || stickX != 0 || stickY != 0) {
        if (work->state != BALL_WALK) {
            work->state = BALL_WALK;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[1]), 0, 10, 2);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
        }
    } else if (work->state == BALL_WALK || work->state == BALL_RUN) {
        work->state = BALL_STAND;
        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 30, 2);
    }
    if (work->dustTimer == 0) {
        if (fabs(work->vel.z) + fabs(work->vel.x) > 8.0) {
            bumperBalls_DustAdd(obj);
            work->dustTimer = 3;
        }
    } else {
        work->dustTimer--;
    }
    if (fabs(work->targetRotY - work->prevRotY) > 90.0) {
        dustX = sindf(work->prevRotY) * 18.0f;
        dustZ = cosdf(work->prevRotY) * 18.0f;
        Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(obj->model[5], dustX + obj->trans.x, 120.0f, dustZ + obj->trans.z);
        Hu3DModelRotSet(obj->model[5], obj->rot.x, obj->rot.y, 0.0f);
        if (HmfModelData[obj->model[5]].hmf->colorMotion != NULL) {
            HmfModelData[obj->model[5]].hmf->colorMotion->time = 0.0f;
        }
        Hu3DMotionTimeSet(obj->model[5], 0.0f);
    }
    omSetTra(obj, obj->trans.x + work->vel.x, obj->trans.y, obj->trans.z + work->vel.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + BALL_BOTTOM + work->height, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, height, obj->trans.z);
    work->prevRotY = work->rotY;
    if (bumperBalls_Stage == BALL_STAGE_LAVA) {
        bumperBalls_LavaLightSet(obj);
    }
}

// A player falls off the stage.
void bumperBalls_PlayerFallStart(omObjData *obj) {
    BallWork *work = obj->data;
    f32 angle;

    work->vel.x *= 1.2f;
    work->vel.z *= 1.2f;
    if (kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z) < 15.0f) {
        angle = atan2df(obj->trans.x, obj->trans.z);
        if (bumperBalls_Stage == BALL_STAGE_ICE && kmc_sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) < 220.0f) {
            work->vel.x -= sindf(angle) * 9.0f;
            work->vel.z -= cosdf(angle) * 9.0f;
        } else {
            work->vel.x += sindf(angle) * 9.0f;
            work->vel.z += cosdf(angle) * 9.0f;
        }
    }
    work->vel.y = -10.0f;
    bumperBalls_PlayersLeft--;
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    CharFXPlayPlayer(0x111, work->player);
    if (!(gPlayers[work->player].flags & PLAYER_IS_CPU)) {
        bumperBalls_HumanNum--;
    }
    switch (bumperBalls_Stage) {
        case BALL_STAGE_LAVA:
            work->state = BALL_OUT;
            obj->func = bumperBalls_PlayerFallLava;
            break;
        case BALL_STAGE_ICE:
            work->state = BALL_OUT;
            obj->func = bumperBalls_PlayerFallIce;
            break;
        case BALL_STAGE_WATER:
            work->state = BALL_FALL;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[4]), 0, 30, 2);
            obj->func = bumperBalls_PlayerFallWater;
            break;
    }
}

// A player falls into the lava.
void bumperBalls_PlayerFallLava(omObjData *obj) {
    BallWork *work = obj->data;
    omObjData *ball;

    obj->trans.y += work->vel.y;
    work->vel.y -= fabs(work->vel.y / 100.0f) + 5.0;
    omSetTra(obj, obj->trans.x + work->vel.x, obj->trans.y, obj->trans.z + work->vel.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + BALL_BOTTOM + work->height, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
    if (obj->trans.y <= -650.0f) {
        ball = omAddObj(20, 1, 0, -1, bumperBalls_BallFall);
        ball->model[0] = obj->model[2];
        omSetTra(ball, obj->trans.x, obj->trans.y + BALL_BOTTOM + work->height, obj->trans.z);
        omSetRot(ball, work->ballRot.x, work->ballRot.y, work->ballRot.x); // the game gives x twice and leaves z out
        work->state = BALL_OUT;
        work->angle = 0.0f;
        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[4]), 0, 15, 0);
        Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        work->vel.x *= 2.0f;
        work->vel.z *= 2.0f;
        work->vel.y = 80.0f;
        obj->func = bumperBalls_PlayerBurn;
        omVibrate(work->player, 2, 2, 20);
    }
}

// A player jumps over the lava and smokes.
void bumperBalls_PlayerBurn(omObjData *obj) {
    BallWork *work = obj->data;
    s32 i;

    obj->trans.y += work->vel.y;
    work->vel.y -= fabs(work->vel.y / 100.0f) + 5.0;
    omSetTra(obj, obj->trans.x + work->vel.x, obj->trans.y, obj->trans.z + work->vel.z);
    if (kmc_sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) >= 6000.0f) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->func = NULL;
    }
    if (obj->trans.y <= -600.0f) {
        work->vel.y = 80.0f;
    }
    if (work->smokeTimer == 0) {
        for (i = 0; i < 4; i++) {
            if (work->smoke[i] == 0) {
                break;
            }
        }
        if (i != 4) {
            work->smoke[i] = 1;
            work->smokeScale[i] = 0.5f;
            work->smokeTimer = 2;
            Hu3DModelAttrChange(obj->model[i + 6], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(obj->model[i + 6], obj->trans.x, obj->trans.y, obj->trans.z);
        }
    } else {
        work->smokeTimer--;
    }
    for (i = 0; i < 4; i++) {
        if (work->smoke[i] != 0) {
            Hu3DModelScaleSet(obj->model[i + 6], work->smokeScale[i], work->smokeScale[i], work->smokeScale[i]);
            work->smokeScale[i] += 0.2f;
            if (work->smokeScale[i] > 2.0f) {
                work->smoke[i] = 0;
                Hu3DModelAttrChange(obj->model[i + 6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
        }
    }
}

// A player falls into the water.
void bumperBalls_PlayerFallWater(omObjData *obj) {
    BallWork *work = obj->data;
    omObjData *ball;
    s16 model;

    if (bumperBalls_Phase == BALL_GAME_PLAY) {
        obj->trans.y += work->vel.y;
        work->vel.y -= fabs(work->vel.y / 100.0f) + 5.0;
        omSetTra(obj, obj->trans.x + work->vel.x, obj->trans.y, obj->trans.z + work->vel.z);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + BALL_BOTTOM + work->height, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 120.0f, obj->trans.z);
        Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
        if (bumperBalls_OutPlayerHit(obj) == 1) {
            work->vel.y = -work->vel.y;
            work->vel.x *= 1.1f;
            work->vel.z *= 1.1f;
        }
        if (obj->trans.y < -20.0f && work->splashed == 0) {
            work->splashed = 1;
            model = HmfSprData[obj->model[4]].model;
            Hu3DModelPosSet(model, obj->trans.x, 0.0f, obj->trans.z + 80.0f);
            Hu3DModelScaleSet(model, 5.0f, 5.0f, 5.0f);
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
            omVibrate(work->player, 2, 2, 20);
        }
        if (obj->trans.y < -80.0f) {
            omSetTra(obj, obj->trans.x, -80.0f, obj->trans.z);
            model = HmfSprData[obj->model[3]].model;
            Hu3DModelPosSet(model, obj->trans.x, -60.0f, obj->trans.z + 160.0f);
            Hu3DModelScaleSet(model, 10.0f, 10.0f, 10.0f);
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
            ball = omAddObj(20, 1, 0, -1, bumperBalls_BallFall);
            ball->model[0] = obj->model[2];
            omSetTra(ball, obj->trans.x, obj->trans.y + BALL_BOTTOM + work->height, obj->trans.z);
            omSetRot(ball, work->ballRot.x, work->ballRot.y, work->ballRot.x); // the game gives x twice and leaves z out
            work->state = BALL_OUT;
            work->angle = 0.0f;
            HuAudFXPlay(0x28A);
            obj->func = bumperBalls_PlayerSwim;
        }
    }
}

// A player swims until the fish comes.
void bumperBalls_PlayerSwim(omObjData *obj) {
    BallWork *work = obj->data;

    switch (obj->signals) {
        case 0:
            break;
        case 1:
            obj->signals = 0;
            work->state = BALL_CAUGHT;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[5]), 0, 15, 0);
            break;
        default:
            obj->signals = 0;
            break;
    }
    if (work->state != BALL_CAUGHT) {
        omSetTra(obj, obj->trans.x, obj->trans.y + sindf(work->angle) * 2.0f, obj->trans.z);
        work->angle += 8.0f;
        if (work->angle >= 360.0f) {
            work->angle -= 360.0f;
        }
    }
}

// A player falls off the ice.
void bumperBalls_PlayerFallIce(omObjData *obj) {
    BallWork *work = obj->data;
    f32 angle;
    f32 x;
    f32 z;

    obj->trans.y += work->vel.y;
    work->vel.y -= fabs(work->vel.y / 100.0f) + 5.0;
    angle = atan2df(obj->trans.x, obj->trans.z);
    x = obj->trans.x + work->vel.x;
    z = obj->trans.z + work->vel.z;
    if (kmc_sqrtf(x * x + z * z) < (220.0f - obj->trans.y) * 0.5f + 528.0f) {
        x = sindf(angle) * ((220.0f - obj->trans.y) * 0.5f + 528.0f);
        z = cosdf(angle) * ((220.0f - obj->trans.y) * 0.5f + 528.0f);
    }
    omSetTra(obj, x, obj->trans.y, z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + BALL_BOTTOM + work->height, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
    if (obj->trans.y <= -650.0f) {
        work->state = BALL_OUT;
        work->angle = 0.0f;
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        obj->func = NULL;
    }
}

// A ball without a player falls.
void bumperBalls_BallFall(omObjData *obj) {
    omSetTra(obj, obj->trans.x, obj->trans.y - 20.0f, obj->trans.z);
    if (obj->trans.y < -3000.0f) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        omDelObj(obj);
    }
}

// Makes dust behind a fast ball.
void bumperBalls_DustAdd(omObjData *obj) {
    BallWork *work = obj->data;
    omObjData *dust;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (work->dust[i] == 0) {
            break;
        }
    }
    if (i != 2) {
        work->dust[i] = 1;
        dust = omAddObj(40, 0, 0, -1, bumperBalls_DustMain);
        dust->work[0] = obj->model[i + 10];
        dust->work[1] = work->player;
        dust->work[2] = i;
        Hu3DModelPosSet(dust->work[0], obj->trans.x, 120.0f, obj->trans.z);
        Hu3DModelRotSet(dust->work[0], obj->rot.x, obj->rot.y, 0.0f);
        Hu3DModelAttrChange(dust->work[0], HU3D_ATTR_DISPOFF, 0);
        if (HmfModelData[dust->work[0]].hmf->colorMotion != NULL) {
            HmfModelData[dust->work[0]].hmf->colorMotion->time = 0.0f;
        }
        Hu3DMotionTimeSet(dust->work[0], 0.0f);
    }
}

// Hides the dust when its motion is over.
void bumperBalls_DustMain(omObjData *obj) {
    if (Hu3DMotionTimeGet(obj->work[0]) >= Hu3DModelMotionMaxTimeGet(obj->work[0])) {
        ((BallWork *)bumperBalls_PlayerObjs[obj->work[1]]->data)->dust[obj->work[2]] = 0;
        Hu3DModelAttrChange(obj->work[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        omDelObj(obj);
    }
}

// Makes the fish for the first player.
void bumperBalls_Fish1Init(omObjData *obj) {
    bumperBalls_FishInit(obj, 0);
}

// Makes the fish for the second player.
void bumperBalls_Fish2Init(omObjData *obj) {
    bumperBalls_FishInit(obj, 1);
}

// Makes the fish for the third player.
void bumperBalls_Fish3Init(omObjData *obj) {
    bumperBalls_FishInit(obj, 2);
}

// Makes the fish for the fourth player.
void bumperBalls_Fish4Init(omObjData *obj) {
    bumperBalls_FishInit(obj, 3);
}

// Makes a fish.
void bumperBalls_FishInit(omObjData *obj, s32 player) {
    FishWork *work;
    s32 i;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    work = HuMemAllocTag(sizeof(FishWork), OM_OBJ_TAG);
    obj->data = work;
    work->player = player;
    work->state = FISH_WAIT;
    work->modelA = 1;
    work->modelB = 2;
    work->angle = 0.0f;
    work->angleStep = 10.0f;
    obj->model[0] = -1;
    if (player == 0) {
        obj->model[1] = ModelRead3(0x3A0000, 0x69D);
        obj->model[2] = ModelRead3(0x3A0001, 0x69D);
        obj->model[3] = ModelRead3(0x3A0002, 0x69D);
        obj->model[4] = ModelRead3(0x3A0003, 0x69D);
        obj->model[5] = ModelRead3(0x3A0004, 0x69D);
        obj->model[6] = ModelRead3(0x3A0005, 0x69D);
    } else {
        obj->model[1] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[1]);
        obj->model[2] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[2]);
        obj->model[3] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[3]);
        obj->model[4] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[4]);
        obj->model[5] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[5]);
        obj->model[6] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[6]);
    }
    for (i = 1; i < 7; i++) {
        Hu3DModelScaleSet(obj->model[i], 0.7f, 0.7f, 0.7f);
    }
    Hu3DModelVtxBufferCopy(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[3]);
    Hu3DModelVtxBufferCopy(obj->model[5]);
    obj->func = bumperBalls_FishMain;
}

// A fish comes and carries a player away.
void bumperBalls_FishMain(omObjData *obj) {
    FishWork *work = obj->data;
    omObjData *target = bumperBalls_PlayerObjs[work->player];
    BallWork *ball = target->data;
    f32 x;

    if (ball->state != BALL_OUT && ball->state != BALL_CAUGHT) {
        return;
    }
    if ((u16)omPauseChk() + omAllPauseF != 0) {
        Hu3DModelVtxBlend(obj->model[work->modelA], obj->model[work->modelB], sindf(work->angle));
        return;
    }
    switch (work->state) {
        case FISH_WAIT:
            work->state = FISH_COME;
            if (target->trans.x < 0.0f) {
                work->fromLeft = 1;
                work->speed = 10.0f;
                x = -1200.0f;
                if (target->trans.x <= x) {
                    x = -1360.0f;
                }
            } else {
                work->fromLeft = 0;
                work->speed = -10.0f;
                x = 1200.0f;
                if (target->trans.x >= x) {
                    x = 1360.0f;
                }
            }
            omSetTra(obj, x, -150.0f, target->trans.z);
            work->startX = x;
            Hu3DModelAttrChange(obj->model[work->modelA], HU3D_ATTR_DISPOFF, 0);
            break;
        case FISH_COME:
            obj->trans.x += sindf(work->angle) * 4.0f + work->speed;
            if (kmc_sqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) +
                              (target->trans.z - obj->trans.z) * (target->trans.z - obj->trans.z)) <= 80.0f) {
                work->state = FISH_BITE;
                if (work->fromLeft == 1) {
                    work->modelB = 3;
                } else {
                    work->modelB = 5;
                }
                work->angle = 0.0f;
                work->angleStep = 5.0f;
                omSetObjFlagBit(target, 1);
                work->rise = (target->trans.y - obj->trans.y) / (90.0f / work->angleStep);
            }
            break;
        case FISH_BITE:
            if (work->fromLeft == 1) {
                omSetTra(target, obj->trans.x + 80.0f, obj->trans.y + work->rise, obj->trans.z);
            } else {
                omSetTra(target, obj->trans.x - 80.0f, obj->trans.y + work->rise, obj->trans.z);
            }
            if (work->angle + work->angleStep >= 90.0f) {
                work->state = FISH_LEAVE_START;
                Hu3DModelAttrChange(obj->model[work->modelA], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                if (work->fromLeft == 1) {
                    work->modelA = 3;
                    work->modelB = 4;
                } else {
                    work->modelA = 5;
                    work->modelB = 6;
                }
                work->angle = 0.0f;
                work->angleStep = 15.0f;
                obj->trans.y += 20.0f;
                Hu3DModelAttrChange(obj->model[work->modelA], HU3D_ATTR_DISPOFF, 0);
            }
            break;
        case FISH_LEAVE_START:
            work->state = FISH_LEAVE;
            if (work->fromLeft == 1) {
                omSetTra(target, obj->trans.x + 80.0f, obj->trans.y, obj->trans.z);
            } else {
                omSetTra(target, obj->trans.x - 80.0f, obj->trans.y, obj->trans.z);
            }
            break;
        case FISH_LEAVE:
            obj->trans.x -= sindf(work->angle) * 4.0f + work->speed;
            if (work->fromLeft == 1) {
                omSetTra(target, obj->trans.x + 80.0f, obj->trans.y, obj->trans.z);
            } else {
                omSetTra(target, obj->trans.x - 80.0f, obj->trans.y, obj->trans.z);
            }
            if (work->fromLeft == 1) {
                if (obj->trans.x < work->startX) {
                    Hu3DModelAttrChange(obj->model[work->modelA], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    work->state = FISH_GONE;
                }
            } else {
                if (obj->trans.x > work->startX) {
                    Hu3DModelAttrChange(obj->model[work->modelA], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    work->state = FISH_GONE;
                }
            }
            break;
        case FISH_GONE:
            return;
    }
    Hu3DModelVtxBlend(obj->model[work->modelA], obj->model[work->modelB], sindf(work->angle));
    Hu3DModelPosSet(obj->model[work->modelA], obj->trans.x, obj->trans.y, obj->trans.z);
    work->angle += work->angleStep;
    if (work->angle >= 360.0f) {
        work->angle -= 360.0f;
    }
}

// Start message and music.
void bumperBalls_IntroMain(omObjData *obj) {
    switch (bumperBalls_IntroState) {
        case 0:
            bumperBalls_IntroState = 1;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                bumperBalls_IntroState = 2;
                GMesCreate(GMES_MES_START_A);
                PlayMusic(30);
            }
            break;
        case 2:
            if (GMesStatGet() == 0) {
                bumperBalls_Phase = BALL_GAME_PLAY;
                omDelObj(obj);
                bumperBalls_IntroObj = NULL;
                if (bumperBalls_Stage == BALL_STAGE_LAVA) {
                    HuAudFXStop(bumperBalls_StageSound);
                }
                GMesCreate(GMES_MES_TIMER, bumperBalls_TimeLeft, 160, 32);
            }
            break;
    }
}

// The winner turns to the camera and cheers.
void bumperBalls_EndMain(omObjData *obj) {
    BallWork *work;
    s32 i;

    switch (bumperBalls_EndStep) {
        case BALL_END_RESULT:
            if (bumperBalls_PlayersLeft == 1) {
                for (i = 0; i < 4; i++) {
                    work = bumperBalls_PlayerObjs[i]->data;
                    if (work->state == BALL_LEFT_OVER) {
                        bumperBalls_Winner = i;
                    }
                }
                gPlayers[bumperBalls_Winner].coins_mg_bonus += 10;
                HuAudSeqFadeOut(0x96);
                GMesCreate(GMES_MES_FINISH_A);
                if (bumperBalls_IsCoaster == 0) {
                    bumperBalls_EndStep = BALL_END_TURN_START;
                } else {
                    bumperBalls_EndStep = BALL_END_COASTER;
                    Hu3DMotionShiftSet(bumperBalls_PlayerObjs[bumperBalls_Winner]->model[0], Hu3DModelMotionGet(bumperBalls_PlayerObjs[bumperBalls_Winner]->motion[0]), 0, 20, 2);
                }
            } else {
                if (bumperBalls_IsCoaster == 0) {
                    GMesCreate(GMES_MES_DRAW);
                    bumperBalls_EndStep = BALL_END_MESSAGE;
                } else {
                    HuAudSeqFadeOut(0x96);
                    GMesCreate(GMES_MES_FINISH_A);
                    bumperBalls_EndStep = BALL_END_COASTER;
                }
                for (i = 0; i < 4; i++) {
                    work = bumperBalls_PlayerObjs[i]->data;
                    if (work->state == BALL_LEFT_OVER) {
                        Hu3DMotionShiftSet(bumperBalls_PlayerObjs[i]->model[0], Hu3DModelMotionGet(bumperBalls_PlayerObjs[i]->motion[0]), 0, 20, 2);
                    }
                }
            }
            GMesTimerEnd();
            break;
        case BALL_END_TURN_START:
            for (i = 0; i < 4; i++) {
                work = bumperBalls_PlayerObjs[i]->data;
                if (work->state == BALL_LEFT_OVER) {
                    bumperBalls_WinnerObj = bumperBalls_PlayerObjs[i];
                }
            }
            work = bumperBalls_WinnerObj->data;
            if (work->rotY > 180.0f) {
                work->rotY -= 360.0f;
            }
            if (fabs(work->rotY) > 7.0) {
                if (work->rotY < 0.0f) {
                    bumperBalls_WinnerTurnSpeed = 7.0f;
                } else {
                    bumperBalls_WinnerTurnSpeed = -7.0f;
                }
            } else {
                bumperBalls_WinnerTurnSpeed = work->rotY;
            }
            bumperBalls_EndStep = BALL_END_TURN;
            Hu3DMotionShiftSet(bumperBalls_WinnerObj->model[0], Hu3DModelMotionGet(bumperBalls_WinnerObj->motion[1]), 0, 10, 2);
            Hu3DMotionAttrChange(bumperBalls_WinnerObj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV,
                                 HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
            break;
        case BALL_END_TURN:
            work = bumperBalls_WinnerObj->data;
            work->rotY += bumperBalls_WinnerTurnSpeed;
            if (bumperBalls_WinnerTurnSpeed < 0.0f) {
                if (work->rotY <= 0.0f) {
                    work->rotY = 0.0f;
                    Hu3DMotionShiftSet(bumperBalls_WinnerObj->model[0], Hu3DModelMotionGet(bumperBalls_WinnerObj->motion[0]), 0, 20, 2);
                    bumperBalls_EndStep = BALL_END_MESSAGE;
                }
            } else {
                if (work->rotY >= 0.0f) {
                    work->rotY = 0.0f;
                    Hu3DMotionShiftSet(bumperBalls_WinnerObj->model[0], Hu3DModelMotionGet(bumperBalls_WinnerObj->motion[0]), 0, 20, 2);
                    bumperBalls_EndStep = BALL_END_MESSAGE;
                }
            }
            omSetRot(bumperBalls_WinnerObj, 0.0f, work->rotY, 0.0f);
            break;
        case BALL_END_MESSAGE:
            if (GMesStatGet() & 2) {
                bumperBalls_EndStep = BALL_END_CHEER;
            }
            break;
        case BALL_END_CHEER:
            for (i = 0; i < 4; i++) {
                work = bumperBalls_PlayerObjs[i]->data;
                if (work->state == BALL_LEFT_OVER) {
                    if (bumperBalls_PlayersLeft == 1) {
                        Hu3DMotionShiftSet(bumperBalls_PlayerObjs[i]->model[0], Hu3DModelMotionGet(bumperBalls_PlayerObjs[i]->motion[3]), 0, 30, 0);
                        CharVoicePlay(work->winMotion);
                        bumperBalls_Winner = work->player;
                    } else {
                        Hu3DMotionShiftSet(bumperBalls_PlayerObjs[i]->model[0], Hu3DModelMotionGet(bumperBalls_PlayerObjs[i]->motion[6]), 0, 30, 0);
                        CharVoicePlay(work->loseMotion);
                    }
                    bumperBalls_Winners[bumperBalls_WinnerCount++] = work->player;
                }
            }
            if (bumperBalls_PlayersLeft == 1) {
                PlayMusic(0x51);
                GMesCreate(GMES_MES_WINNER, gPlayers[bumperBalls_Winner].character);
            } else {
                PlayMusic(0x57);
            }
            bumperBalls_EndTimer = 120;
            bumperBalls_EndStep = BALL_END_LEAVE;
            bumperBalls_LeaveStep = 0;
            break;
        case 6:
            if (GMesStatGet() & 2) {
                bumperBalls_EndStep = 7;
            }
            break;
        case 7:
            bumperBalls_EndStep = BALL_END_LEAVE;
            break;
        case BALL_END_LEAVE:
            if (--bumperBalls_EndTimer == 0) {
                bumperBalls_IsLeaving = 1;
            }
            break;
        case 9:
            if (WipeStatGet() == 0) {
                bumperBalls_IsLeaving = 1;
            }
            break;
        case BALL_END_COASTER:
            bumperBalls_EndTimer = 60;
            bumperBalls_EndStep = BALL_END_LEAVE;
            break;
        case BALL_END_FINISH:
            HuAudSeqFadeOut(0x96);
            GMesCreate(GMES_MES_FINISH_A);
            GMesTimerEnd();
            for (i = 0; i < 4; i++) {
                work = bumperBalls_PlayerObjs[i]->data;
                if (work->state == BALL_LEFT_OVER) {
                    Hu3DMotionShiftSet(bumperBalls_PlayerObjs[i]->model[0], Hu3DModelMotionGet(bumperBalls_PlayerObjs[i]->motion[0]), 0, 20, 2);
                }
            }
            if (bumperBalls_IsCoaster != 0) {
                bumperBalls_EndStep = BALL_END_COASTER;
            } else {
                bumperBalls_EndStep = BALL_END_FINISH_WAIT;
            }
            break;
        case BALL_END_FINISH_WAIT:
            if (GMesStatGet() & 2) {
                bumperBalls_EndStep = BALL_END_RESULT;
            }
            break;
    }
}

// Leaves the minigame.
void bumperBalls_ExitMain(omObjData *obj) {
    if (bumperBalls_IsLeaving != 0 || omSysExitReq != 0) {
        if (bumperBalls_IsFading == 0) {
            bumperBalls_IsFading = 1;
            bumperBalls_Phase = BALL_GAME_END;
            bumperBalls_EndStep = BALL_END_LEAVE;
            InitFadeOut(0, 20);
            if (bumperBalls_IsCoaster == 0) {
                HuAudSeqFadeOut(20);
            }
        } else if (WipeStatGet() == 0) {
            bumperBalls_GameExit(0);
        }
    }
}

// Two balls push each other.
u16 bumperBalls_BallHit(omObjData *obj) {
    BallWork *work = obj->data;
    BallWork *otherWork;
    omObjData *other;
    f32 x = obj->trans.x + work->vel.x;
    f32 z = obj->trans.z + work->vel.z;
    f32 dist;
    f32 speed;
    f32 otherSpeed;
    f32 length;
    f32 dirX;
    f32 dirZ;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = bumperBalls_PlayerObjs[i];
        if (other != obj) {
            otherWork = other->data;
            if (otherWork->state == BALL_WALK || otherWork->state == BALL_RUN) {
                dist = kmc_sqrtf((other->trans.x - x) * (other->trans.x - x) + (other->trans.z - z) * (other->trans.z - z));
                if (dist <= kmc_sqrtf((work->radius + otherWork->radius) * (work->radius + otherWork->radius))) {
                    speed = kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z);
                    otherSpeed = kmc_sqrtf(otherWork->vel.x * otherWork->vel.x + otherWork->vel.z * otherWork->vel.z);
                    if (speed >= otherSpeed) {
                        bumperBalls_BallHitSound(speed, work->player);
                    } else {
                        bumperBalls_BallHitSound(otherSpeed, otherWork->player);
                    }
                    omVibrate(work->player, 10, 0, 10);
                    omVibrate(otherWork->player, 10, 0, 10);
                    x = otherWork->vel.x;
                    z = otherWork->vel.z;
                    otherWork->vel.x = work->vel.x * 1.1f - x * 0.4f;
                    otherWork->vel.z = work->vel.z * 1.1f - otherWork->vel.z * 0.4f;
                    work->vel.x = x * 1.1f - work->vel.x * 0.4f;
                    work->vel.z = z * 1.1f - work->vel.z * 0.4f;
                    if (bumperBalls_HumanNum == 0) {
                        otherWork->vel.x *= 1.01f;
                        otherWork->vel.z *= 1.01f;
                    }
                    length = kmc_sqrtf(otherWork->vel.x * otherWork->vel.x + otherWork->vel.z * otherWork->vel.z);
                    if (length > 22.0f) {
                        dirX = otherWork->vel.x / length;
                        dirZ = otherWork->vel.z / length;
                        otherWork->vel.x = dirX * 22.0f;
                        otherWork->vel.z = dirZ * 22.0f;
                    }
                    length = kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z);
                    if (length > 22.0f) {
                        dirX = work->vel.x / length;
                        dirZ = work->vel.z / length;
                        work->vel.x = dirX * 22.0f;
                        work->vel.z = dirZ * 22.0f;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Sound of two balls, by their speed.
void bumperBalls_BallHitSound(f32 speed, u16 player) {
    s16 se;
    s16 pitch;
    s16 volume;

    if (speed < 8.0f) {
        se = HuAudFXPlayPlayerChecked(0x289, player);
        if (speed < 4.0f) {
            pitch = speed * -25.0f;
        } else {
            pitch = (speed - 4.0f) * 75.0f;
        }
        if (pitch > 300) {
            pitch = 300;
        }
    } else {
        se = HuAudFXPlayPlayerChecked(0x288, player);
        if (speed < 12.0f) {
            pitch = (speed - 8.0f) * -25.0f;
        } else {
            pitch = (speed - 12.0f) * 150.0f;
        }
        if (pitch > 600) {
            pitch = 600;
        }
    }
    volume = speed * 1.9375f;
    if (volume > 31) {
        volume = 31;
    }
    HuAudFXPitchSet(se, pitch);
    HuAudFXVolSet(se, volume + 96);
}

// Height, surface and slope of the stage.
f32 bumperBalls_GroundGet(s16 *surface, Vec *slope, f32 x, f32 y, f32 z) {
    Vec pos;
    Vec normal;
    s16 (*verts)[3];
    s16 *face;
    s16 *hit;
    f32 best = -10000.0f;
    f32 height;
    f32 angle;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    verts = HmfModelData[bumperBalls_StageObj->model[0]].hmf->srcVtx;
    Hu3DGridHitCheck(bumperBalls_StageObj->model[0], &MgHitList, bumperBalls_PointInFaceCallback, &pos);
    face = Hu3DGridHitListNext(&MgHitList);
    while (face != NULL) {
        height = HuFaceHeightGet(x, y, z, verts, face);
        if (height > best) {
            best = height;
            *surface = *(u16 *)face & 0x3FFF;
            hit = face;
        }
        face = Hu3DGridHitListNext(&MgHitList);
    }
    if (best != -10000.0f) {
        HuVecFaceNormal(verts[hit[1]], verts[hit[2]], verts[hit[3]], &normal);
        angle = atan2df(normal.x, normal.z);
        slope->x = -sindf(angle) * (1.0f - normal.y) * -4.0f;
        slope->z = -cosdf(angle) * (1.0f - normal.y) * -4.0f;
    } else {
        slope->x = 0.0f;
        slope->y = 0.0f;
        slope->z = 0.0f;
    }
    return best;
}

// A falling ball bounces off a player in the water.
u16 bumperBalls_OutPlayerHit(omObjData *obj) {
    omObjData *other;
    BallWork *work;
    f32 dist;
    f32 x;
    f32 y;
    f32 z;
    f32 top;
    f32 bottom;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = bumperBalls_PlayerObjs[i];
        if (obj != other) {
            work = other->data;
            if (work->state == BALL_OUT || work->state == BALL_CAUGHT) {
                x = other->trans.x;
                y = other->trans.y;
                z = other->trans.z;
                dist = kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (z - obj->trans.z) * (z - obj->trans.z));
                if (dist <= kmc_sqrtf(10000.0f)) {
                    top = y + BALL_RADIUS;
                    bottom = obj->trans.y + BALL_BOTTOM;
                    if (bottom <= top) {
                        obj->trans.y += fabs(top - bottom);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// Passes a face of the stage to the test of the point.
void bumperBalls_PointInFaceCallback(s32 no, s16 *indices, MinigameVtx16 *verts, Vec *pos) {
    bumperBalls_PointInFace(pos, indices - 1, verts);
}

// Whether a point is above a face.
s32 bumperBalls_PointInFace(Vec *pos, s16 *indices, MinigameVtx16 *verts) {
    f32 x = pos->x;
    f32 z = pos->z;
    s32 count = ((u16)*indices >> 14) + 2;
    MinigameVtx16 *a;
    MinigameVtx16 *b;
    s32 next;
    s32 i;

    indices++;

    if (HuTriSideXZ(x, z, &verts[indices[0]], &verts[indices[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (HuTriSideXZ(x, z, a, b) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (HuTriSideXZ(x, z, a, b) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

// Whether no player is falling now.
u16 bumperBalls_NobodyFallingCheck(void) {
    u16 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (((BallWork *)bumperBalls_PlayerObjs[i]->data)->state != BALL_FALL) {
            count++;
        }
    }
    return count >= 4;
}

// Chooses what a computer player does next.
void bumperBalls_ComStateSet(omObjData *obj) {
    u16 list[4];
    BallWork *work = obj->data;
    BallWork *other;
    u16 *table;
    u16 range;
    u16 count;
    s32 i;

    work->cpuWait = 0;
    if (bumperBalls_HumanNum != 0) {
        switch (gPlayers[work->player].cpu_difficulty) {
            case 0:
                table = bumperBalls_ComTable1;
                range = 5;
                break;
            case 1:
                table = bumperBalls_ComTable1;
                range = 4;
                break;
            case 2:
                table = bumperBalls_ComTable3;
                range = 3;
                break;
            case 3:
                table = bumperBalls_ComTable3;
                range = 2;
                break;
        }
    } else {
        switch (gPlayers[work->player].cpu_difficulty) {
            case 0:
                table = bumperBalls_ComTable2;
                range = 4;
                break;
            case 1:
                table = bumperBalls_ComTable2;
                range = 3;
                break;
            case 2:
                table = bumperBalls_ComTable3;
                range = 2;
                break;
            case 3:
                table = bumperBalls_ComTable3;
                range = 2;
                break;
        }
    }
    if (work->first == 1) {
        work->first = 0;
        table = bumperBalls_ComTable3;
    }
    work->cpuState = table[rand8() & 7];
    while (TRUE) {
        switch (work->cpuState) {
            case BALL_COM_PUSH_EDGE:
                work->cpuTime = (rand8() % 180 + 180) / 2;
                work->cpuRange = range;
                work->aimTime = 1;
                work->waitCount = 0;
                return;
            case BALL_COM_WAIT:
                if (work->waitCount < 3) {
                    work->cpuTime = (rand8() % 21 + 20) / 2;
                    work->waitCount++;
                    return;
                }
                work->cpuState = BALL_COM_PUSH_EDGE;
                break;
            case BALL_COM_PUSH_TARGET:
                work->cpuTime = (rand8() % 180 + 180) / 2;
                count = 0;
                for (i = 0; i < 4; i++) {
                    if (obj != bumperBalls_PlayerObjs[i]) {
                        other = bumperBalls_PlayerObjs[i]->data;
                        if (other->state != BALL_FALL && other->state != BALL_OUT && other->state != BALL_CAUGHT && other->state != BALL_LEFT_OVER) {
                            list[count++] = i;
                        }
                    }
                }
                work->waitCount = 0;
                if (count == 0) {
                    work->cpuState = BALL_COM_WAIT;
                    break;
                }
                work->target = bumperBalls_PlayerObjs[list[rand8() % count]];
                work->cpuRange = range;
                work->aimTime = 1;
                return;
            case BALL_COM_AVOID:
                work->cpuTime = (rand8() % 180 + 60) / 2;
                work->waitCount = 0;
                return;
        }
    }
}

// Whether a player has fallen.
u16 bumperBalls_PlayerOutCheck(omObjData *obj) {
    BallWork *work = obj->data;

    if (work->state == BALL_FALL || work->state == BALL_OUT || work->state == BALL_CAUGHT) {
        return 1;
    }
    return 0;
}

// Whether a computer player stays on the stage at its speed.
u16 bumperBalls_ComSafeCheck(omObjData *obj, f32 scale) {
    Vec slope;
    s16 surface;
    BallWork *work = obj->data;
    f32 speed;

    switch (gPlayers[work->player].cpu_difficulty) {
        case 0:
            scale *= 0.65f;
            break;
        case 1:
            scale *= 0.8f;
            break;
        case 2:
            scale *= 0.95f;
            break;
    }
    if (bumperBalls_HumanNum == 0) {
        scale *= 0.8f;
    }
    speed = kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z) * scale;
    bumperBalls_ComNextX = speed * work->vel.x + obj->trans.x;
    bumperBalls_ComNextZ = speed * work->vel.z + obj->trans.z;
    if (bumperBalls_GroundGet(&surface, &slope, bumperBalls_ComNextX, obj->trans.y + PLAYER_BOTTOM, bumperBalls_ComNextZ) < 120.0f) {
        return 0;
    }
    return 1;
}

// Stick of a computer player.
void bumperBalls_ComMain(omObjData *obj, s8 *stickX, s8 *stickY) {
    BallWork *work = obj->data;

    switch (work->cpuState) {
        case BALL_COM_PUSH_EDGE:
            bumperBalls_ComPushEdge(obj, stickX, stickY);
            break;
        case BALL_COM_WAIT:
            bumperBalls_ComWait(obj, stickX, stickY);
            break;
        case BALL_COM_PUSH_TARGET:
            bumperBalls_ComPushTarget(obj, stickX, stickY);
            break;
        case BALL_COM_AVOID:
            bumperBalls_ComAvoid(obj, stickX, stickY);
            break;
    }
}

// Rolls against the player nearest to the edge.
void bumperBalls_ComPushEdge(omObjData *obj, s8 *stickX, s8 *stickY) {
    f32 best = -100000.0f;
    f32 dist;
    BallWork *work = obj->data;
    BallWork *otherWork;
    omObjData *other;
    omObjData *target;
    s32 i;

    if (work->cpuWait != 0) {
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait--;
        return;
    }
    if (--work->cpuTime == 0) {
        work->cpuState = BALL_COM_NONE;
        bumperBalls_ComStateSet(obj);
        return;
    }
    for (i = 0; i < 4; i++) {
        other = bumperBalls_PlayerObjs[i];
        if (other != obj) {
            otherWork = other->data;
            if (otherWork->state != BALL_FALL && otherWork->state != BALL_OUT && otherWork->state != BALL_CAUGHT) {
                dist = kmc_sqrtf(other->trans.x * other->trans.x + other->trans.z * other->trans.z);
                if (dist > best) {
                    target = other;
                    best = dist;
                }
            }
        }
    }
    if (best == -100000.0f) {
        *stickX = *stickY = 0;
        return;
    }
    if (--work->aimTime == 0) {
        work->angle = atan2df(target->trans.z - obj->trans.z, target->trans.x - obj->trans.x);
        if (work->cpuRange < 2) {
            work->aimTime = 1;
        } else {
            work->aimTime = rand8() % work->cpuRange + 1;
        }
    }
    if (bumperBalls_ComSafeCheck(obj, 1.05f) == 0) {
        work->angle = bumperBalls_CenterAngleGet(obj);
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait = rand8() % 15 + 15;
    } else {
        SET_STICK(work->angle, stickX, stickY);
    }
}

// Stays where it is.
void bumperBalls_ComWait(omObjData *obj, s8 *stickX, s8 *stickY) {
    BallWork *work = obj->data;

    if (work->cpuWait != 0) {
        SET_STICK(work->angle, stickX, stickY);
        if (--work->cpuWait == 0) {
            work->cpuState = BALL_COM_NONE;
        }
        return;
    }
    if (--work->cpuTime == 0) {
        work->cpuState = BALL_COM_NONE;
        bumperBalls_ComStateSet(obj);
        return;
    }
    if (bumperBalls_ComSafeCheck(obj, 1.2f) == 0) {
        work->angle = bumperBalls_CenterAngleGet(obj);
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait = rand8() % 15 + 15;
    } else {
        *stickX = *stickY = 0;
    }
}

// Rolls against one player.
void bumperBalls_ComPushTarget(omObjData *obj, s8 *stickX, s8 *stickY) {
    BallWork *work = obj->data;

    if (work->cpuWait != 0) {
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait--;
        return;
    }
    if (--work->cpuTime == 0) {
        work->cpuState = BALL_COM_NONE;
        bumperBalls_ComStateSet(obj);
        return;
    }
    if (bumperBalls_PlayerOutCheck(work->target) == 1) {
        bumperBalls_ComStateSet(obj);
        bumperBalls_ComMain(obj, stickX, stickY);
        return;
    }
    if (--work->aimTime == 0) {
        work->angle = atan2df(work->target->trans.z - obj->trans.z, work->target->trans.x - obj->trans.x);
        if (work->cpuRange < 2) {
            work->aimTime = 1;
        } else {
            work->aimTime = rand8() % work->cpuRange + 1;
        }
    }
    if (bumperBalls_ComSafeCheck(obj, 1.1f) == 0) {
        work->angle = bumperBalls_CenterAngleGet(obj);
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait = rand8() % 15 + 15;
    } else {
        SET_STICK(work->angle, stickX, stickY);
    }
}

// Rolls into a direction without other players.
void bumperBalls_ComAvoid(omObjData *obj, s8 *stickX, s8 *stickY) {
    f32 angles[4];
    BallWork *work = obj->data;
    BallWork *otherWork;
    omObjData *other;
    u16 count;
    u16 i;
    u16 n;

    if (work->cpuWait != 0) {
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait--;
        return;
    }
    if (--work->cpuTime == 0) {
        work->cpuState = BALL_COM_NONE;
        bumperBalls_ComStateSet(obj);
        return;
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        other = bumperBalls_PlayerObjs[i];
        if (obj != other) {
            otherWork = other->data;
            if (otherWork->state == BALL_WALK || otherWork->state == BALL_RUN) {
                angles[count++] = atan2df(other->trans.z - obj->trans.z, other->trans.x - obj->trans.x);
            }
        }
    }
    if (count == 0) {
        work->cpuState = BALL_COM_NONE;
        return;
    }
    n = 0;
    do {
        for (i = 0; i < count; i++) {
            if (__builtin_fabsf(angles[i] - work->angle) <= 20.0f) {
                break;
            }
        }
        if (i == count) {
            break;
        }
        work->angle += 20.0f;
    } while (++n < 18);
    if (bumperBalls_ComSafeCheck(obj, 1.3f) == 0) {
        work->angle = bumperBalls_CenterAngleGet(obj);
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait = rand8() % 15 + 15;
    } else {
        SET_STICK(work->angle, stickX, stickY);
    }
}

// Direction to the middle, with a random part.
f32 bumperBalls_CenterAngleGet(omObjData *obj) {
    f32 angle = atan2df(-obj->trans.z, -obj->trans.x) - 45.0f;

    return angle + rand8() % 90;
}
