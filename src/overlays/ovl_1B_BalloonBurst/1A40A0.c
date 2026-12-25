/*
 * Balloon Burst, two against two: the whole minigame.
 * Each player works a pump, down with A and up with B or Z, to blow air into the balloon of the team. The balloon
 * bursts at 50, and the first one wins; the team that is behind gets more air for each pump. 30 seconds.
 * balloonBurst_Phase: opening, play, burst, result, closing. Objects: the pumps, hoses, balloons and the four players.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

/* the air of a stroke moves one step along the hose in every frame */
#define HOSE_AIR_NUM 49

#define BUTTON_A_SHIFT 15
#define BUTTON_B_Z 0x6000

#define IS_PAUSED() (omPauseChk() + omAllPauseF != 0)
#define CLAMP(x, min, max) ((x) < (min) ? (min) : (x) > (max) ? (max) : (x))
#define SQ(x) ((x) * (x))

/* air in the balloon of a team: bursts at 50 */
#define AIR(team) (balloonBurst_Air[team] / 6.0f)

#define TEAM_BALLOON(team) ((team) ? balloonBurst_Balloon2Obj : balloonBurst_Balloon1Obj)
#define TEAM_SHADOW(team) ((team) ? balloonBurst_BalloonShadow2 : balloonBurst_BalloonShadow1)
#define TEAM_HOSE(team) ((team) ? balloonBurst_Hose2Obj : balloonBurst_Hose1Obj)

#define BALLOON_MODEL(team) ((team) ? balloonBurst_Balloon2Obj->model[0] : balloonBurst_Balloon1Obj->model[0])
#define SHADOW_MODEL(team) ((team) ? balloonBurst_BalloonShadow2->model[0] : balloonBurst_BalloonShadow1->model[0])
#define HOSE_MODEL(team, no) ((team) ? balloonBurst_Hose2Obj->model[no] : balloonBurst_Hose1Obj->model[no])

/* where a player stands */
#define STAND_X(player) (balloonBurst_PumpPos[(player)->place].x + ((player)->chara == 5 ? 7.0 : 0.0) + balloonBurst_CharaOffsetX[(player)->chara])
#define STAND_Z(player) (balloonBurst_PumpPos[(player)->place].z + ((player)->chara == 5 ? 45.0 : 0.0))

/* a winner jumps and shouts */
#define SHOW_WINNER(no)                                                                       \
    {                                                                                         \
        Player *player = balloonBurst_Players[no];                                                      \
        omObjData **obj = &balloonBurst_PlayerObjs[no];                                                    \
                                                                                              \
        Hu3DMotionShiftSet((*obj)->model[0], Hu3DModelMotionGet((*obj)->model[3]), 0, 4, 0);            \
        CharVoicePlay(voice[player->chara] << 16 | (player->voice ? 0x4E : 0x4F));            \
    }

/* turns the number of steps that a team is behind into the speed of its air */
#define GET_BOOST(rate, slow)                                                 \
    if (rate > 5.0) {                                                    \
        rate = rate > 25.0 ? 1.5f : (rate - 5.0) / 40.0 + 1.0;           \
    } else if (rate < -5.0) {                                            \
        rate = rate < -25.0 ? 0.875f : 1.0 - (-rate - 5.0) / (slow);      \
    } else {                                                             \
        rate = 1.0f;                                                     \
    }

/* 0 to 1 while a handle moves for the given number of frames, slower at the end */
#define HANDLE_RATE(rate, no, frames)          \
    rate = 1.0 - balloonBurst_PressTimer[no] / frames; \
    rate = 1.0 - rate
/* how far down a pump goes: less if it did not come up all the way */
#define STROKE(player) ((player)->full * 0.6 + 0.4)

/* moves the picture of the balloons with the camera */
#define SET_CAMERA(strip, zoom, zoomY, range, posX, posY, high, move)               \
    CZoom = balloonBurst_CameraZoom * (zoom) + (zoomY);                                     \
    (strip)->scaleY = (strip)->scaleX = 1.0 / ((CZoom - 1436.705444) / (range) + 1.0); \
    Center.x = posX + 7.0;                                                      \
    Center.y = posY + 50.846 - (high);                                          \
    (strip)->x = (Center.x - 7.0) * (move) * (strip)->scaleX;                   \
    (strip)->y = (Center.y - 50.846) * (move) * -(strip)->scaleY

/* puts a hose between the pumps and the balloon of a team */
#define PLACE_HOSE(hose, team, startX, endX)                                                                    \
    {                                                                                                           \
        Vec end;                                                                                                \
                                                                                                                \
        balloonBurst_HosePos[team][0].x = startX;                                                                         \
        balloonBurst_HosePos[team][0].y = -2210.0f;                                                                       \
        balloonBurst_HosePos[team][0].z = -5490.0f;                                                                       \
        omSetTra(hose, startX, -2210.0f, -5490.0f);                                                             \
        omSetSca(hose, 0.5f, 0.5f, 0.5f);                                                                       \
        end.x = endX;                                                                                           \
        end.y = -2253.2f;                                                                                       \
        end.z = -5925.0f;                                                                                       \
        balloonBurst_BalloonHeight[team] = 0.0f;                                                                                \
        balloonBurst_BalloonSpeed[team] = 0.0f;                                                                                \
        for (j = 1; j < 4; j++) {                                                                               \
            rateX = j / 6.0f;                                                                                   \
            rateY = 1.0 - (1.0 - rateX) * (1.0 - rateX) * (1.0 - rateX);                                        \
            balloonBurst_HosePos[team][j].x = balloonBurst_HosePos[team][0].x * (1.0 - rateX) + rateX * end.x;                      \
            balloonBurst_HosePos[team][j].y = balloonBurst_HosePos[team][0].y * (1.0 - rateY) + rateY * end.y;                      \
            balloonBurst_HosePos[team][j].z = balloonBurst_HosePos[team][0].z * (1.0 - rateY) + rateY * end.z;                      \
            Hu3DModelPosSet((hose)->model[j], balloonBurst_HosePos[team][j].x, balloonBurst_HosePos[team][j].y, balloonBurst_HosePos[team][j].z); \
            Hu3DModelScaleSet((hose)->model[j], 0.5f, 0.5f, 0.5f);                                                  \
        }                                                                                                       \
    }

/* the balloon that burst flies away */
#define SHRINK_BALLOON()                                                                  \
    {                                                                                     \
        f32 frame;                                                                        \
        f32 size;                                                                         \
                                                                                          \
        size = balloonBurst_PhaseTimer / 30.0f;                                                        \
        frame = size > 0.5 ? 0.0 : (0.5 - size) * 2.0;                                    \
        size = (1.0 - size * size * size) * 1.5;                                          \
        frame = frame < 0.0 ? 0.0f : frame;                                               \
        Hu3DModelExplodeSet(BALLOON_MODEL(balloonBurst_Winner), frame, size * 5.0 + 1.0, 2);                                 \
        size *= 360.0;                                                                    \
        Hu3DExplodeSpinAngle = size - (s16)((s16)size / 360) * 360.0;                               \
    }

/* balloonBurst_Phase: steps of the minigame */
enum {
    PHASE_OPENING,
    PHASE_PLAY,
    PHASE_RESULT,
    PHASE_WIN,
    PHASE_BURST,
    PHASE_SHRINK,
    PHASE_DRAW,
    PHASE_TIME_UP,
    PHASE_CLOSING
};

/* Player.state: which way the pump handle goes */
enum { PUMP_UP, PUMP_AT_TOP, PUMP_AT_BOTTOM, PUMP_DOWN };

/* CpuWork.step: what a computer player does with the pump */
enum { CPU_START, CPU_WAIT, CPU_PUSH, CPU_AT_BOTTOM, CPU_PULL, CPU_AT_TOP };

typedef struct Player {
    /* 0x00 */ s8 no;
    /* 0x01 */ u8 team;
    /* 0x02 */ u8 place;
    /* 0x03 */ s8 chara;
    /* 0x04 */ s8 pad;
    /* 0x05 */ s8 level; /* -1: not a computer player */
    /* 0x06 */ s8 height; /* of the pump: 0 to 6 */
    /* 0x07 */ s8 full;
    /* 0x08 */ s8 state;
    /* 0x09 */ u8 isReady;
    /* 0x0A */ u8 voice;
    /* 0x0B */ u8 trail;
    /* 0x0C */ s8 sound;
} Player; // size 0xD

typedef struct CpuWork {
    /* 0x00 */ s16 step;
    /* 0x02 */ s16 timer;
} CpuWork;

extern s16 balloonBurst_SoundPan[];
extern f32 balloonBurst_CharaOffsetX[];
extern f32 balloonBurst_CharaOffsetY[];
extern f32 balloonBurst_PumpTimeMin[];
extern f32 balloonBurst_PumpTimeMax[];
extern Vec balloonBurst_PumpPos[];
extern f32 balloonBurst_FrontCurve[];
extern f32 balloonBurst_BackCurve[];
extern s8 balloonBurst_FrontKeys[];
extern s8 balloonBurst_BackKeys[];
extern s8 balloonBurst_ToadFace[][4];
extern Player *balloonBurst_Players[4];
extern omObjData *balloonBurst_BalloonShadow2;
extern Vec balloonBurst_HosePos[2][8];
extern f32 balloonBurst_BounceHeight;
extern s16 balloonBurst_RedTankSprite; // front of the red gas tank, drawn over the hose
extern s8 balloonBurst_IsPumpLit[4]; // a pump that is all the way up blinks
extern s16 balloonBurst_GreenTankSprite; // front of the green gas tank
extern u8 balloonBurst_FadeTimer;
extern f32 balloonBurst_NeedleAngle[4];
extern omObjData *balloonBurst_NeedleObjs[4]; // needles that show how strong the last stroke was
extern omObjData *balloonBurst_Balloon1Obj;
extern s16 balloonBurst_FinishText;
extern omObjData *balloonBurst_Hose1Obj;
extern f32 balloonBurst_Air[2]; // air in both balloons; 300 bursts it
extern f32 balloonBurst_CameraZoom;
extern s8 balloonBurst_MemberNow[2];
extern f32 balloonBurst_BalloonHeight[2];
extern u16 balloonBurst_PlaceNext1;
extern u16 balloonBurst_PlaceNext2;
extern s8 balloonBurst_PressTimer[4];
extern omObjData *balloonBurst_Balloon2Obj;
extern CpuWork balloonBurst_Coms[4];
extern s8 balloonBurst_HoseLast[2];
extern omObjData *balloonBurst_PumpObjs[4];
extern f32 balloonBurst_ShakeX;
extern omObjData *balloonBurst_BalloonShadow1;
extern s32 balloonBurst_Timer;
extern f32 balloonBurst_BalloonSpeed[2];
extern omObjData *balloonBurst_StageObj;
extern s32 balloonBurst_PhaseTimer;
extern f32 balloonBurst_HoseSize[2][HOSE_AIR_NUM];
extern u16 balloonBurst_ExitTimer;
extern f32 balloonBurst_BounceStart;
extern f32 balloonBurst_HoseAir[2][HOSE_AIR_NUM];
extern f32 balloonBurst_ShakeY;
extern omObjData *balloonBurst_Hose2Obj;
extern omObjData *balloonBurst_PumpShadowObjs[4];
extern s16 balloonBurst_BackSprite;
extern omObjData *balloonBurst_PlayerObjs[4];
extern s8 balloonBurst_Winner;
extern HuScrollBg balloonBurst_BackDraw;
extern s8 balloonBurst_WinnerOrder[4];
extern s16 balloonBurst_ToadFrame;
extern u8 balloonBurst_Phase;
extern f32 balloonBurst_BounceSpeed;
/* the letters A to Z, loaded before the messages of the game need them */
const s16 balloonBurst_Letters[] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267,
    0x8268, 0x8269, 0x826A, 0x826B, 0x826C, 0x826D, 0x826E, 0x826F,
    0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277,
    0x8278, 0x8279, 0, 0,
};

void balloonBurst_ObjWait(omObjData *);

void balloonBurst_GameInit(omObjData *obj);
void balloonBurst_ScreenInit(omObjData *obj);
void balloonBurst_GameDraw(HuScrollBg *strip);
void balloonBurst_SpriteDraw(Gfx **gfx, s32, s32);
void balloonBurst_Player1Init(omObjData *obj);
void balloonBurst_Player2Init(omObjData *obj);
void balloonBurst_Player3Init(omObjData *obj);
void balloonBurst_Player4Init(omObjData *obj);
void balloonBurst_PlayerInit(omObjData *obj, s32 no);
void balloonBurst_PlayerMain(omObjData *obj);
u16 balloonBurst_PlayerPlaceGet(u16 no);
void balloonBurst_ExitMain(omObjData *obj);

// Sets up the light and adds the objects of the minigame.
void balloonBurst_OvlEntry(void) {
    s32 i;
    s32 j;
    s16 no;
    f32 rateX;
    f32 rateY;

    HmfSprInit(40);
    omInitObjMan(50, 0);
    omSysObjInit();
    Hu3DBackClearSet(0);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 144, 144, 144);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightDirSet(1, 50.0f, 80.0f, 130.0f);
    omAddObj(0, 0, 0, -1, balloonBurst_GameInit);
    omAddObj(8, 0, 0, -1, balloonBurst_ScreenInit);
    GMesPreload(balloonBurst_Letters, 1);
    balloonBurst_PlayerObjs[0] = omAddObj(2, 7, 0, -1, balloonBurst_Player1Init);
    balloonBurst_PlayerObjs[1] = omAddObj(2, 7, 0, -1, balloonBurst_Player2Init);
    balloonBurst_PlayerObjs[2] = omAddObj(2, 7, 0, -1, balloonBurst_Player3Init);
    balloonBurst_PlayerObjs[3] = omAddObj(2, 7, 0, -1, balloonBurst_Player4Init);

    balloonBurst_StageObj = omAddObj(6, 2, 2, -1, NULL);
    balloonBurst_StageObj->model[0] = ModelRead3(0x2B0005, 0x499);
    omSetTra(balloonBurst_StageObj, 0.0f, -2475.0f, -5925.0f);
    omSetSca(balloonBurst_StageObj, 1.5f, 1.5f, 1.5f);
    HmfModelObjAttrSet(balloonBurst_StageObj->model[0], 0x600, 0x600);
    Hu3DMotionAttrChange(balloonBurst_StageObj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);

    balloonBurst_Balloon2Obj = omAddObj(6, 2, 2, -1, NULL);
    balloonBurst_Balloon2Obj->model[0] = ModelRead3(0x2B0000, 0x386A9);
    omSetTra(balloonBurst_Balloon2Obj, 336.0f, -2223.0f, -5925.0f);
    omSetSca(balloonBurst_Balloon2Obj, 1.8f, 1.8f, 1.8f);
    HmfModelObjAttrSet(balloonBurst_Balloon2Obj->model[0], 0x600, 0x600);
    Hu3DMotionAttrChange(balloonBurst_Balloon2Obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    HmfModelObjAttrSet(balloonBurst_Balloon2Obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(balloonBurst_Balloon2Obj->model[0]);
    Hu3DModelVtxBufferCopy(balloonBurst_Balloon2Obj->model[0]);
    Hu3DModelColorSet(balloonBurst_Balloon2Obj->model[0], 0, 0, 0, 0);

    balloonBurst_Balloon1Obj = omAddObj(6, 2, 2, -1, NULL);
    balloonBurst_Balloon1Obj->model[0] = ModelRead3(0x2B0000, 0x306A9);
    omSetTra(balloonBurst_Balloon1Obj, -336.0f, -2223.0f, -5925.0f);
    omSetSca(balloonBurst_Balloon1Obj, 1.8f, 1.8f, 1.8f);
    HmfModelObjAttrSet(balloonBurst_Balloon1Obj->model[0], 0x600, 0x600);
    Hu3DMotionAttrChange(balloonBurst_Balloon1Obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    HmfModelObjAttrSet(balloonBurst_Balloon1Obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(balloonBurst_Balloon1Obj->model[0]);
    Hu3DModelVtxBufferCopy(balloonBurst_Balloon1Obj->model[0]);
    Hu3DModelColorSet(balloonBurst_Balloon1Obj->model[0], 0, 0, 0, 0);

    balloonBurst_BalloonShadow2 = omAddObj(6, 2, 2, -1, NULL);
    balloonBurst_BalloonShadow2->model[0] = ModelRead3(0x2B0006, 0x489);
    omSetTra(balloonBurst_BalloonShadow2, 336.0f, -2223.0f, -5925.0f);
    omSetSca(balloonBurst_BalloonShadow2, 1.85f, 1.85f, 1.85f);
    balloonBurst_BalloonShadow1 = omAddObj(6, 2, 2, -1, NULL);
    balloonBurst_BalloonShadow1->model[0] = ModelRead3(0x2B0006, 0x489);
    omSetTra(balloonBurst_BalloonShadow1, -336.0f, -2223.0f, -5925.0f);
    omSetSca(balloonBurst_BalloonShadow1, 1.85f, 1.85f, 1.85f);

    for (i = 0; i < 4; i++) {
        f32 offsetX[4] = { 3.0f, 3.0f, -3.0f, -3.0f };

        balloonBurst_PumpObjs[i] = omAddObj(6, 2, 2, -1, NULL);
        balloonBurst_PumpObjs[i]->model[0] = ModelRead3(i < 2 ? 0x2B0004 : 0x2B0003, 0x10489);
        omSetTra(balloonBurst_PumpObjs[i], balloonBurst_PumpPos[i].x + offsetX[i], balloonBurst_PumpPos[i].y, balloonBurst_PumpPos[i].z + 110.0f);
        omSetSca(balloonBurst_PumpObjs[i], 0.89f, 1.000004f, 0.89f);
        omSetRot(balloonBurst_PumpObjs[i], -13.573945f, 0.0f, 0.0f);
        HmfModelObjAttrSet(balloonBurst_PumpObjs[i]->model[0], 0x600, 0x600);
        Hu3DMotionAttrChange(balloonBurst_PumpObjs[i]->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        Hu3DModelPrimColorSet(balloonBurst_PumpObjs[i]->model[0], 0, 0, 0, 0);
        Hu3DModelEnvColorSet(balloonBurst_PumpObjs[i]->model[0], 0, 0, 0, 0);

        balloonBurst_PumpShadowObjs[i] = omAddObj(6, 2, 2, -1, NULL);
        balloonBurst_PumpShadowObjs[i]->model[0] = ModelRead3(i < 2 ? 0x2B0004 : 0x2B0003, 0x48D);
        omSetTra(balloonBurst_PumpShadowObjs[i], balloonBurst_PumpPos[i].x + offsetX[i], balloonBurst_PumpPos[i].y, balloonBurst_PumpPos[i].z + 110.0f);
        omSetSca(balloonBurst_PumpShadowObjs[i], 0.89f, 1.000004f, 0.89f);
        omSetRot(balloonBurst_PumpShadowObjs[i], -13.573945f, 0.0f, 0.0f);
        HmfModelObjAttrSet(balloonBurst_PumpShadowObjs[i]->model[0], 0x600, 0x600);
        Hu3DMotionAttrChange(balloonBurst_PumpShadowObjs[i]->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        Hu3DModelPrimColorSet(balloonBurst_PumpShadowObjs[i]->model[0], 0, 0, 0, 0);
        Hu3DModelColorSet(balloonBurst_PumpShadowObjs[i]->model[0], 0, 0, 0, 0);
        Hu3DModelRemakeStatic(balloonBurst_PumpShadowObjs[i]->model[0]);
        Hu3DModelColorChangeInit(balloonBurst_PumpShadowObjs[i]->model[0]);
    }

    for (no = 0; no < 4; no++) {
        balloonBurst_NeedleObjs[no] = omAddObj(6, 2, 2, -1, NULL);
        balloonBurst_NeedleObjs[no]->model[0] = ModelRead3(0x2B0007, 0x10429);
        omSetSca(balloonBurst_NeedleObjs[no], 0.75f, 0.75f, 0.75f);
        HmfModelObjAttrSet(balloonBurst_NeedleObjs[no]->model[0], 0x600, 0x600);
        Hu3DMotionAttrChange(balloonBurst_NeedleObjs[no]->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        Hu3DModelPrimColorSet(balloonBurst_NeedleObjs[no]->model[0], 0, 0, 0, 0);
        Hu3DModelEnvColorSet(balloonBurst_NeedleObjs[no]->model[0], 0, 0, 0, 0);
    }
    omSetTra(balloonBurst_NeedleObjs[0], -372.7f, -1794.0f, -3420.0f);
    omSetTra(balloonBurst_NeedleObjs[1], -194.9f, -1794.0f, -3420.0f);
    omSetTra(balloonBurst_NeedleObjs[2], 204.3f, -1794.0f, -3420.0f);
    omSetTra(balloonBurst_NeedleObjs[3], 383.1f, -1794.0f, -3420.0f);

    balloonBurst_Hose2Obj = omAddObj(4, 8, 2, -1, NULL);
    balloonBurst_Hose2Obj->model[0] = ModelRead3(0x2B0001, 0x499);
    HmfModelObjAttrSet(balloonBurst_Hose2Obj->model[0], 0x600, 0x600);
    for (j = 1; j < 7; j++) {
        balloonBurst_Hose2Obj->model[j] = Hu3DModelLink(balloonBurst_Hose2Obj->model[0]);
    }
    for (j = 0; j < 3; j++) {
        Hu3DModelAttrChange(balloonBurst_Hose2Obj->model[j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    PLACE_HOSE(balloonBurst_Hose2Obj, 0, 33.0f, -324.0f);

    balloonBurst_Hose1Obj = omAddObj(4, 8, 2, -1, NULL);
    balloonBurst_Hose1Obj->model[0] = ModelRead3(0x2B0002, 0x499);
    HmfModelObjAttrSet(balloonBurst_Hose1Obj->model[0], 0x600, 0x600);
    for (j = 1; j < 7; j++) {
        balloonBurst_Hose1Obj->model[j] = Hu3DModelLink(balloonBurst_Hose1Obj->model[0]);
    }
    for (j = 0; j < 3; j++) {
        Hu3DModelAttrChange(balloonBurst_Hose1Obj->model[j], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    PLACE_HOSE(balloonBurst_Hose1Obj, 1, -33.0f, 336.0f);
    InitFadeIn(0, 16);
}

// Clears the state of the game.
void balloonBurst_GameInit(omObjData *obj) {
    balloonBurst_FinishText = -1;
    balloonBurst_ExitTimer = 0;
    balloonBurst_Phase = PHASE_OPENING;
    balloonBurst_PhaseTimer = 60;
    balloonBurst_Timer = 0;
    balloonBurst_Winner = 3;
    balloonBurst_PlaceNext1 = 0;
    balloonBurst_PlaceNext2 = 2;
    bzero(balloonBurst_HoseAir, sizeof(balloonBurst_HoseAir));
    bzero(balloonBurst_HoseSize, sizeof(balloonBurst_HoseSize));
    balloonBurst_Air[0] = balloonBurst_Air[1] = 0.0f;
    balloonBurst_HoseLast[0] = balloonBurst_HoseLast[1] = 0;
    balloonBurst_Coms[0].step = balloonBurst_Coms[1].step = balloonBurst_Coms[2].step = balloonBurst_Coms[3].step = 0;
    balloonBurst_IsPumpLit[0] = balloonBurst_IsPumpLit[1] = balloonBurst_IsPumpLit[2] = balloonBurst_IsPumpLit[3] = 0;
    balloonBurst_ToadFrame = 0;
    balloonBurst_NeedleAngle[0] = balloonBurst_NeedleAngle[1] = balloonBurst_NeedleAngle[2] = balloonBurst_NeedleAngle[3] = 0.0f;
    balloonBurst_PressTimer[0] = balloonBurst_PressTimer[1] = balloonBurst_PressTimer[2] = balloonBurst_PressTimer[3] = 10;
    balloonBurst_FadeTimer = 0;
    obj->func = NULL;
}

// Sets up the camera and loads the background and the displays.
void balloonBurst_ScreenInit(omObjData *obj) {
    Vec pos;
    Vec at;
    s16 numbers;
    s16 meter;

    pos.x = 7.0f;
    pos.y = 595.412f;
    pos.z = 1329.5f;
    at.x = 7.0f;
    at.y = 50.846f;
    at.z = 0.0f;
    pos.x = 7.0f;
    pos.y = 375.672f;
    pos.z = 1329.5f;
    at.x = 7.0f;
    at.y = 54.701f;
    at.z = 0.0f;
    balloonBurst_BackSprite = InitEspriteSlot(espFileLoad(0x2B000A), 0, 0);
    espDispOff(balloonBurst_BackSprite);
    HuScrollBgCreate(0x7FDA, espData[balloonBurst_BackSprite].sprGrp, balloonBurst_GameDraw, 5.1275f, &pos, &at);
    Hu3DCamSetPerspective(0, 5.1275f, 8000.0f, 16000.0f);

    meter = espFileLoad(0x2B0009);
    balloonBurst_RedTankSprite = SprCreate(1, 0);
    SprAnimSet(balloonBurst_RedTankSprite, 0, meter, 0);
    SprAttrReset(balloonBurst_RedTankSprite, 0, 0xFFFF);
    SprAttrSet(balloonBurst_RedTankSprite, 0, HUSPR_ATTR_BILERP | HUSPR_ATTR_BACK | HUSPR_ATTR_ZBUF);
    SprPosSet(balloonBurst_RedTankSprite, 0, 260, 220);
    SprScaleSet(balloonBurst_RedTankSprite, 0, 1.0f, 1.0f);
    HuSprDepthSet(balloonBurst_RedTankSprite, 0, 0x4800);

    numbers = espFileLoad(0x2B0008);
    balloonBurst_GreenTankSprite = SprCreate(1, 0);
    SprAnimSet(balloonBurst_GreenTankSprite, 0, numbers, 0);
    SprAttrReset(balloonBurst_GreenTankSprite, 0, 0xFFFF);
    SprAttrSet(balloonBurst_GreenTankSprite, 0, HUSPR_ATTR_BILERP | HUSPR_ATTR_BACK | HUSPR_ATTR_ZBUF);
    SprPosSet(balloonBurst_GreenTankSprite, 0, 260, 220);
    SprScaleSet(balloonBurst_GreenTankSprite, 0, 1.0f, 1.0f);
    HuSprDepthSet(balloonBurst_GreenTankSprite, 0, 0x4800);

    Hu3DHookFuncCreate(0, balloonBurst_SpriteDraw, 0);
    omAddObj(100, 0, 0, -1, balloonBurst_ExitMain);
    obj->func = balloonBurst_ObjWait;
}

// Air in the balloons, winner and end of the game; runs while the background is drawn.
void balloonBurst_GameDraw(HuScrollBg *strip) {
    Vec pos;
    Vec at;
    Vec up;
    s32 i;
    s32 j;
    s32 no;
    f32 top;

    pos.x = 7.0f;
    pos.y = -124.328f;
    pos.z = 1329.5f;
    at.x = 7.0f;
    at.y = -445.299f;
    at.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    if (!IS_PAUSED()) {
        if (balloonBurst_Phase == PHASE_PLAY) {
            /* the air comes twice in a frame; the team that is behind gets more */
            for (j = 0; j < 2; j++) {
                f32 rate;

                // Unused in the game: this rate is not used, but the ROM calculates it.
                rate = balloonBurst_Air[1] - balloonBurst_Air[0];
                GET_BOOST(rate, 40.0);
                for (no = 0; no < 2; no++) {
                    rate = (balloonBurst_Air[no == 0 ? 1 : 0] - balloonBurst_Air[no]) / 6.0f;
                    GET_BOOST(rate, 160.0);
                    balloonBurst_Air[no] += rate * balloonBurst_HoseAir[no][43];
                    balloonBurst_HoseLast[no] = 0;
                    // Unused in the game: this rate is not used, but the ROM calculates it.
                    rate = balloonBurst_Air[no == 0 ? 1 : 0] - balloonBurst_Air[no];
                    if (balloonBurst_HoseSize[no][43] != 0.0f) {
                        if (balloonBurst_HoseSize[no][43] > 0.0f) {
                            balloonBurst_HoseLast[no] = balloonBurst_HoseSize[no][43];
                        }
                    }
                    for (i = HOSE_AIR_NUM - 1; i > 0; i--) {
                        balloonBurst_HoseAir[no][i] = balloonBurst_HoseAir[no][i - 1];
                        balloonBurst_HoseSize[no][i] = balloonBurst_HoseSize[no][i - 1];
                    }
                    balloonBurst_HoseAir[no][0] = 0.0f;
                    balloonBurst_HoseSize[no][0] = 0.0f;
                }
            }
        } else if (balloonBurst_Phase != PHASE_BURST || balloonBurst_Phase == PHASE_OPENING) {
            for (no = 0; no < 2; no++) {
                for (i = HOSE_AIR_NUM - 1; i > 0; i--) {
                    balloonBurst_HoseAir[no][i] *= 0.925;
                    balloonBurst_HoseSize[no][i] *= 0.925;
                }
            }
        }
    }

    if (!IS_PAUSED()) {
        switch (balloonBurst_Phase) {
        case PHASE_OPENING:
            if (balloonBurst_PhaseTimer <= 0) {
                balloonBurst_Phase = PHASE_PLAY;
                balloonBurst_PhaseTimer = 900;
                balloonBurst_FinishText = GMesCreate(GMES_MES_TIMER, 30, 160, 32);
            } else {
                balloonBurst_Players[0]->state = balloonBurst_Players[1]->state = balloonBurst_Players[2]->state = balloonBurst_Players[3]->state = PUMP_AT_BOTTOM;
                if (balloonBurst_PhaseTimer == 45 && balloonBurst_ExitTimer == 0 && omSysExitReq == 0) {
                    PlayMusic(28);
                }
                if (balloonBurst_PhaseTimer == 40) {
                    GMesCreate(GMES_MES_START_A);
                }
                break;
            }
            /* fallthrough */
        case PHASE_PLAY:
            if (AIR(0) >= 50.0f || AIR(1) >= 50.0f) {
                s8 num[2];
                s8 k;

                if (AIR(0) >= 50.0f && AIR(1) >= 50.0f) {
                    /* both burst: the team that gets more air next wins */
                    for (i = HOSE_AIR_NUM - 1; i > 0; i--) {
                        if (balloonBurst_Air[0] > balloonBurst_Air[1]) {
                            balloonBurst_Winner = 0;
                            break;
                        }
                        if (balloonBurst_Air[0] < balloonBurst_Air[1]) {
                            balloonBurst_Winner = 1;
                            break;
                        }
                        for (no = 0; no < 2; no++) {
                            balloonBurst_Air[no] += balloonBurst_HoseAir[no][i];
                        }
                    }
                    if (i == 0) {
                        balloonBurst_Winner = rand8() & 1;
                    }
                } else if (AIR(0) >= 50.0f) {
                    balloonBurst_Winner = 0;
                } else {
                    balloonBurst_Winner = 1;
                }
                num[0] = 0;
                num[1] = 0;
                balloonBurst_WinnerOrder[0] = balloonBurst_WinnerOrder[1] = balloonBurst_WinnerOrder[2] = balloonBurst_WinnerOrder[3] = 0;
                for (k = 0; k < 4; k++) {
                    balloonBurst_WinnerOrder[num[balloonBurst_Winner != balloonBurst_Players[k]->team] + (balloonBurst_Winner == balloonBurst_Players[k]->team ? 0 : 2)] = k;
                    num[balloonBurst_Winner != balloonBurst_Players[k]->team]++;
                }
                balloonBurst_Phase = PHASE_BURST;
                balloonBurst_PhaseTimer = 7;
                HuAudSeqFadeOut(40);
                for (no = 0; no < 4; no++) {
                    Hu3DModelPrimColorSet(balloonBurst_PumpObjs[no]->model[0], 0, 0, 0, 0);
                    Hu3DModelEnvColorSet(balloonBurst_PumpObjs[no]->model[0], 0, 0, 0, 0);
                }
                break;
            }
            if (balloonBurst_PhaseTimer <= 0) {
                balloonBurst_Phase = PHASE_TIME_UP;
                balloonBurst_PhaseTimer = 60;
                HuAudSeqFadeOut(40);
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerValueSet(0);
                GMesTimerEnd();
                balloonBurst_Winner = 2;
                for (no = 0; no < 4; no++) {
                    Hu3DModelPrimColorSet(balloonBurst_PumpObjs[no]->model[0], 0, 0, 0, 0);
                    Hu3DModelEnvColorSet(balloonBurst_PumpObjs[no]->model[0], 0, 0, 0, 0);
                }
            } else {
                if ((balloonBurst_PhaseTimer + 1) % 30 == 0) {
                    GMesTimerValueSet(balloonBurst_PhaseTimer / 30 + 1);
                }
                break;
            }
            /* fallthrough */
        case PHASE_TIME_UP:
            if (balloonBurst_PhaseTimer > 0) {
                break;
            }
            if (_CheckFlag(FLAG_COASTER)) {
                balloonBurst_Phase = PHASE_CLOSING;
                InitFadeOut(0, 20);
                balloonBurst_PhaseTimer = 20;
                for (no = 0; no < 4; no++) {
                    Hu3DMotionAttrChange(balloonBurst_PlayerObjs[no]->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                }
            } else {
                balloonBurst_Phase = PHASE_DRAW;
                balloonBurst_PhaseTimer = 120;
                if (balloonBurst_ExitTimer == 0 && omSysExitReq == 0) {
                    PlayMusic(87);
                }
                GMesCreate(GMES_MES_DRAW);
                for (no = 0; no < 4; no++) {
                    Player *player = balloonBurst_Players[no];

                    Hu3DModelAttrChange(balloonBurst_PumpObjs[no]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DMotionTimeSet(balloonBurst_PumpShadowObjs[no]->model[0], Hu3DMotionTimeGet(balloonBurst_PumpObjs[no]->model[0]));
                    Hu3DModelAttrChange(balloonBurst_PumpShadowObjs[no]->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelColorChangeInit(balloonBurst_PumpShadowObjs[no]->model[0]);
                    omSetTra(balloonBurst_PlayerObjs[no], STAND_X(player), balloonBurst_PumpPos[player->place].y, STAND_Z(player));
                }
                for (no = 0; no < 4; no++) {
                    Hu3DMotionShiftSet(balloonBurst_PlayerObjs[no]->model[0], Hu3DModelMotionGet(balloonBurst_PlayerObjs[no]->model[5]), 0, 12, 2);
                }
            }
            /* fallthrough */
        case PHASE_DRAW:
            if (balloonBurst_PhaseTimer <= 0) {
                balloonBurst_Phase = PHASE_CLOSING;
                InitFadeOut(0, 20);
                balloonBurst_PhaseTimer = 20;
            }
            break;
        case PHASE_BURST:
            if (balloonBurst_PhaseTimer <= 0) {
                Player *player;
                s32 winner;

                balloonBurst_Phase = PHASE_SHRINK;
                balloonBurst_PhaseTimer = 30;
                Hu3DMotionAttrChange(balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[0]]->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                Hu3DMotionAttrChange(balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[1]]->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                if (_CheckFlag(FLAG_COASTER)) {
                    Hu3DMotionAttrChange(balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[2]]->model[0], HU3D_MOTATTR_PAUSE,
                                         HU3D_MOTATTR_PAUSE);
                    Hu3DMotionAttrChange(balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[3]]->model[0], HU3D_MOTATTR_PAUSE,
                                         HU3D_MOTATTR_PAUSE);
                } else {
                    Hu3DMotionCopy(balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[2]]->model[0], balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[2]]->model[4]);
                    Hu3DMotionAttrChange(balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[2]]->model[0], HU3D_MOTATTR_LOOP,
                                         HU3D_MOTATTR_LOOP);
                    Hu3DMotionCopy(balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[3]]->model[0], balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[3]]->model[4]);
                    Hu3DMotionAttrChange(balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[3]]->model[0], HU3D_MOTATTR_LOOP,
                                         HU3D_MOTATTR_LOOP);
                }
                Hu3DModelColorChangeInit(SHADOW_MODEL(balloonBurst_Winner));
                HuAudFXPlay(0x211);
                balloonBurst_BounceHeight = 0.0f;
                balloonBurst_BounceStart = balloonBurst_BounceSpeed = 2.0f;
                winner = balloonBurst_WinnerOrder[0];
                player = balloonBurst_Players[winner];
                omSetTra(balloonBurst_PlayerObjs[winner], STAND_X(player), balloonBurst_PumpPos[player->place].y, STAND_Z(player));
                for (no = 1; no < (_CheckFlag(FLAG_COASTER) ? 4 : 2); no++) {
                    winner = balloonBurst_WinnerOrder[no];
                    player = balloonBurst_Players[winner];
                    omSetTra(balloonBurst_PlayerObjs[winner], STAND_X(player), balloonBurst_PumpPos[player->place].y, STAND_Z(player));
                }
            } else if (balloonBurst_PhaseTimer == 1) {
                omVibrate(balloonBurst_WinnerOrder[0], 10, 0, 10);
                omVibrate(balloonBurst_WinnerOrder[1], 10, 0, 10);
                omVibrate(balloonBurst_WinnerOrder[2], 20, 0, 20);
                omVibrate(balloonBurst_WinnerOrder[3], 20, 0, 20);
            } else {
                break;
            }
            /* fallthrough */
        case PHASE_SHRINK:
            /* the players of the other team bounce */
            if (balloonBurst_BounceStart > 0.0) {
                balloonBurst_BounceSpeed -= 0.25;
                balloonBurst_BounceHeight += balloonBurst_BounceSpeed;
                if (balloonBurst_BounceHeight <= 0.0) {
                    balloonBurst_BounceStart -= 1.0;
                    if (balloonBurst_BounceStart > 0.0) {
                        balloonBurst_BounceHeight = -balloonBurst_BounceHeight;
                        balloonBurst_BounceSpeed = balloonBurst_BounceStart;
                    } else {
                        balloonBurst_BounceHeight = 0.0f;
                    }
                }
            }
            if (balloonBurst_PhaseTimer <= 0) {
                balloonBurst_Phase = PHASE_RESULT;
                balloonBurst_PhaseTimer = 60;
                GMesCreate(GMES_MES_FINISH_A);
                GMesTimerEnd();
                for (no = _CheckFlag(FLAG_COASTER) ? 0 : balloonBurst_Winner * 2; no < (_CheckFlag(FLAG_COASTER) ? 4 : balloonBurst_Winner * 2 + 2); no++) {
                    Hu3DModelAttrChange(balloonBurst_PumpObjs[no]->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DMotionTimeSet(balloonBurst_PumpShadowObjs[no]->model[0], Hu3DMotionTimeGet(balloonBurst_PumpObjs[no]->model[0]));
                    Hu3DModelAttrChange(balloonBurst_PumpShadowObjs[no]->model[0], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelColorChangeInit(balloonBurst_PumpShadowObjs[no]->model[0]);
                }
                for (no = 0; no < (_CheckFlag(FLAG_COASTER) ? 4 : 2); no++) {
                    Hu3DMotionShiftSet(balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[no]]->model[0], Hu3DModelMotionGet(balloonBurst_PlayerObjs[balloonBurst_WinnerOrder[no]]->model[6]), 0, 25, 2);
                }
            } else if (balloonBurst_PhaseTimer == 25) {
                omVibrate(balloonBurst_WinnerOrder[2], 20, 0, 20);
                omVibrate(balloonBurst_WinnerOrder[3], 20, 0, 20);
            } else if (balloonBurst_PhaseTimer == 22) {
                omVibrate(balloonBurst_WinnerOrder[2], 1, 3, 6);
                omVibrate(balloonBurst_WinnerOrder[3], 1, 3, 6);
            } else {
                break;
            }
            /* fallthrough */
        case PHASE_RESULT:
            if (balloonBurst_PhaseTimer == 1) {
                omSetTra(balloonBurst_PumpObjs[balloonBurst_Winner * 2], (balloonBurst_PumpPos[balloonBurst_Winner * 2].x - 3.0) * 0.96, balloonBurst_PumpPos[balloonBurst_Winner * 2].y * 0.947,
                         (balloonBurst_PumpPos[balloonBurst_Winner * 2].z + 110.0f) * 0.9);
                omSetTra(balloonBurst_PumpObjs[balloonBurst_Winner * 2 + 1], (balloonBurst_PumpPos[balloonBurst_Winner * 2 + 1].x - 3.0) * 0.96,
                         balloonBurst_PumpPos[balloonBurst_Winner * 2 + 1].y * 0.947, (balloonBurst_PumpPos[balloonBurst_Winner * 2 + 1].z + 110.0f) * 0.9);
                break;
            }
            if (balloonBurst_PhaseTimer > 0) {
                break;
            }
            if (_CheckFlag(FLAG_COASTER)) {
                balloonBurst_Phase = PHASE_CLOSING;
                InitFadeOut(0, 20);
                balloonBurst_PhaseTimer = 20;
                gPlayers[balloonBurst_WinnerOrder[0]].coins_mg_bonus += 10;
                gPlayers[balloonBurst_WinnerOrder[1]].coins_mg_bonus += 10;
            } else {
                balloonBurst_Phase = PHASE_WIN;
                balloonBurst_PhaseTimer = 168;
                gPlayers[balloonBurst_WinnerOrder[0]].coins_mg_bonus += 10;
                gPlayers[balloonBurst_WinnerOrder[1]].coins_mg_bonus += 10;
                if (balloonBurst_ExitTimer == 0 && omSysExitReq == 0) {
                    PlayMusic(82);
                }
                GMesCreate(GMES_MES_WINNERS_2, balloonBurst_Players[balloonBurst_WinnerOrder[0]]->chara, balloonBurst_Players[balloonBurst_WinnerOrder[1]]->chara);
            }
            /* fallthrough */
        case PHASE_WIN:
            if (balloonBurst_PhaseTimer <= 0) {
                balloonBurst_Phase = PHASE_CLOSING;
                InitFadeOut(0, 20);
                balloonBurst_PhaseTimer = 20;
            } else if (balloonBurst_PhaseTimer == 168) {
                s32 voice[6] = { 2, 3, 7, 4, 5, 6 };

                SHOW_WINNER(balloonBurst_WinnerOrder[0]);
                SHOW_WINNER(balloonBurst_WinnerOrder[1]);
            }
            break;
        case PHASE_CLOSING:
            if (balloonBurst_PhaseTimer <= 0) {
                balloonBurst_ExitTimer = 1;
                balloonBurst_PhaseTimer = 0;
            }
            break;
        }
    }

    if (balloonBurst_Air[0] > 300.0f) {
        balloonBurst_Air[0] = 300.0f;
    }
    if (balloonBurst_Air[1] > 300.0f) {
        balloonBurst_Air[1] = 300.0f;
    }
    SET_CAMERA(strip, 14.25, 1436.705444, 4206.0, balloonBurst_ShakeX, balloonBurst_ShakeY, 0.0, 0.216797);
    SprPosSet(balloonBurst_RedTankSprite, 0,
              (f32)balloonBurst_ToadFace[balloonBurst_ToadFrame][0] * 0.5 + 160.4 - (s16)(strip->scaleX * (balloonBurst_Phase == PHASE_OPENING ? 24.1625 : 24.4125) + strip->x) +
                  (balloonBurst_Phase == PHASE_SHRINK && balloonBurst_PhaseTimer >= 16) + (balloonBurst_ToadFrame >= 32 && balloonBurst_ToadFrame < 35 ? 1.0 : 0.0),
              (f32)balloonBurst_ToadFace[balloonBurst_ToadFrame][1] * 0.5 + (s16)(strip->scaleY * 58.125 + 122.5 - strip->y));
    SprPosSet(balloonBurst_GreenTankSprite, 0,
              (f32)balloonBurst_ToadFace[balloonBurst_ToadFrame][2] * 0.5 + (s16)(strip->scaleX * (balloonBurst_Phase == PHASE_OPENING ? 25.8875 : 25.1375) + 158.35 - strip->x) +
                  (balloonBurst_Phase == PHASE_SHRINK && balloonBurst_PhaseTimer >= 16) + (balloonBurst_ToadFrame >= 29 && balloonBurst_ToadFrame < 35 ? 1.0 : 0.0),
              (f32)balloonBurst_ToadFace[balloonBurst_ToadFrame][3] * 0.5 + (s16)(strip->scaleY * 58.125 + 122.5 - strip->y) + 0.0);
    SprScaleSet(balloonBurst_RedTankSprite, 0, strip->scaleX, strip->scaleY);
    SprScaleSet(balloonBurst_GreenTankSprite, 0, strip->scaleX, strip->scaleY);
    bcopy(strip, &balloonBurst_BackDraw, sizeof(HuScrollBg));
    balloonBurst_MemberNow[0] = balloonBurst_MemberNow[1] = 0;
    if (!IS_PAUSED()) {
        balloonBurst_PhaseTimer--;
        balloonBurst_Timer++;
    }

    top = (balloonBurst_Air[0] > balloonBurst_Air[1] ? balloonBurst_Air[0] : balloonBurst_Air[1]) / 6.0f;
    if (!IS_PAUSED()) {
        if (balloonBurst_Phase == PHASE_SHRINK && balloonBurst_PhaseTimer >= 16) {
            balloonBurst_CameraZoom = (f32)(rand8() % ((balloonBurst_PhaseTimer - 15) * 200 / 30)) * -0.5;
            balloonBurst_ShakeX = (f32)(rand8() % ((balloonBurst_PhaseTimer - 15) * 200 / 30)) * 0.6 - 0.3;
            balloonBurst_ShakeY = (f32)(rand8() % ((balloonBurst_PhaseTimer - 15) * 200 / 30)) * 0.6 - 0.3 + balloonBurst_CameraZoom * 1.125;
        } else if (balloonBurst_Phase == PHASE_OPENING && balloonBurst_PhaseTimer > 48) {
            f32 rate = (balloonBurst_PhaseTimer - 48) / 12.0f;

            rate = (rate * rate * rate * rate + rate) * 0.5;
            balloonBurst_CameraZoom = -(45.0 - rate * 30.0);
            balloonBurst_ShakeX = 0.0f;
            balloonBurst_ShakeY = balloonBurst_CameraZoom * 1.125 + SQ(balloonBurst_PhaseTimer / 30.0f - 1.0) * 50.0 * 0.0;
        } else if (balloonBurst_Phase == PHASE_RESULT && balloonBurst_PhaseTimer > 30) {
            f32 rest = (balloonBurst_PhaseTimer - 30) / 30.0f;
            f32 rate;

            rest *= rest;
            rate = SQ(rest);
            rate *= rate;
            Hu3DModelTPLvlSet(balloonBurst_PumpShadowObjs[balloonBurst_Winner * 2]->model[0], rate * 255.0);
            Hu3DModelTPLvlSet(balloonBurst_PumpShadowObjs[balloonBurst_Winner * 2 + 1]->model[0], rate * 255.0);
        } else if (balloonBurst_Phase == PHASE_DRAW && balloonBurst_PhaseTimer > 90) {
            f32 rate = (balloonBurst_PhaseTimer - 90) / 30.0f;

            rate *= rate;
            rate *= rate;
            for (no = 0; no < 4; no++) {
                Hu3DModelTPLvlSet(balloonBurst_PumpShadowObjs[no]->model[0], rate * 255.0);
            }
        } else {
            if (balloonBurst_ToadFrame / 7 < (s16)((top - 25.0) / 4.5) && top < 50.0) {
                balloonBurst_ToadFrame++;
            }
            if (balloonBurst_ToadFrame % 7 != 0) {
                f32 diff = (balloonBurst_ToadFrame % 7) / 7.0f;
                f32 rate = 1.0 - diff;

                rate = (1.0 - rate * rate * rate + diff) * 0.5;
                balloonBurst_CameraZoom = (f32)(balloonBurst_ToadFrame / 7) * 9.0 + -45.0 + rate * 9.0;
            } else {
                balloonBurst_CameraZoom = (f32)(balloonBurst_ToadFrame / 7) * 9.0 + -45.0;
            }
            balloonBurst_ShakeX = 0.0f;
            balloonBurst_ShakeY = balloonBurst_CameraZoom * 1.125;
        }
    }
    SET_CAMERA(strip, 37.5, 7528.0, 4846.0, balloonBurst_ShakeX * 0.88, balloonBurst_ShakeY, 632.0, 0.256836);
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    SET_CAMERA(strip, 14.25, 1436.705444, 4206.0, balloonBurst_ShakeX, balloonBurst_ShakeY, 0.0, 0.216797);
    CZoom = balloonBurst_CameraZoom * 37.5 + 7528.0;
    Center.x = balloonBurst_ShakeX * 0.88 + 7.0;
    Center.y = balloonBurst_ShakeY * 0.92 + 50.846 - 632.0;
}

// Does nothing; an object waits with it.
void balloonBurst_ObjWait(omObjData *obj) {
}

// Draws the sprites and the strips.
void balloonBurst_SpriteDraw(Gfx **gfx, s32 camera, s32 layer) {
    SprExec(gfx, camera, layer);
    gDPSetPrimDepth(gMainGfxPos++, 0x7FFF, 0x7FFF);
    HuScrollBgDraw(&balloonBurst_BackDraw);
}

// Sets up the first player.
void balloonBurst_Player1Init(omObjData *obj) {
    balloonBurst_PlayerInit(obj, 0);
}

// Sets up the second player.
void balloonBurst_Player2Init(omObjData *obj) {
    balloonBurst_PlayerInit(obj, 1);
}

// Sets up the third player.
void balloonBurst_Player3Init(omObjData *obj) {
    balloonBurst_PlayerInit(obj, 2);
}

// Sets up the fourth player.
void balloonBurst_Player4Init(omObjData *obj) {
    balloonBurst_PlayerInit(obj, 3);
}

// Loads one player.
void balloonBurst_PlayerInit(omObjData *obj, s32 no) {
    u16 place;
    s16 i;
    s32 file;
    s32 attr;

    obj->data = HuMemAllocTag(sizeof(Player), OM_OBJ_TAG);
    balloonBurst_Players[no] = obj->data;
    place = balloonBurst_PlayerPlaceGet(no);
    balloonBurst_Players[no]->no = no;
    balloonBurst_Players[no]->team = gPlayers[no].group;
    balloonBurst_Players[no]->place = place;
    balloonBurst_Players[no]->chara = gPlayers[no].character;
    balloonBurst_Players[no]->pad = gPlayers[no].port;
    balloonBurst_Players[no]->level = gPlayers[no].flags & PLAYER_IS_CPU ? gPlayers[no].cpu_difficulty : -1;
    balloonBurst_Players[no]->height = 0;
    balloonBurst_Players[no]->full = 0;
    balloonBurst_Players[no]->state = PUMP_UP;
    balloonBurst_Players[no]->voice = rand8() & 1;
    balloonBurst_Players[no]->trail = 0;
    balloonBurst_Players[no]->sound = -1;
    if (!(no & 1)) {
        for (i = 0; i < HOSE_AIR_NUM; i++) {
            balloonBurst_HoseAir[no / 2][i] = 0.0f;
            balloonBurst_HoseSize[no / 2][i] = 0.0f;
        }
    }
    balloonBurst_Players[no]->isReady = 0;

    file = CharFileNoTbl[gPlayers[no].character].motionDir;
    obj->model[0] = ModelRead3(file | CharFileNoTbl[gPlayers[no].character].model[0], 0x20489);
    obj->model[1] = ModelRead3(1, 0x489);
    attr = 0x2048D;
    obj->model[2] = ModelRead3(file | 0x15, attr);
    obj->model[3] = ModelRead3(file | (balloonBurst_Players[no]->voice ? 0x4E : 0x4F), attr);
    obj->model[4] = ModelRead3(file | 0x16, attr);
    obj->model[5] = ModelRead3(file | 0x14, attr);
    obj->model[6] = ModelRead3(file, attr);
    Hu3DMotionCopy(obj->model[0], obj->model[2]);
    omSetTra(obj, balloonBurst_PumpPos[place].x - 3.0 + (balloonBurst_Players[no]->chara == 5 ? 7.0 : 0.0) + balloonBurst_CharaOffsetX[gPlayers[no].character],
             balloonBurst_PumpPos[place].y + balloonBurst_CharaOffsetY[gPlayers[no].character] + 1.0f, balloonBurst_PumpPos[place].z + (balloonBurst_Players[no]->chara == 5 ? 45.0 : 0.0));
    omSetSca(obj, 0.9f, 0.9f, 0.9f);
    Hu3DModelPosSet(obj->model[1],
                  (balloonBurst_PumpPos[place].x + (balloonBurst_Players[no]->chara == 5 ? 7.0 : 0.0) + balloonBurst_CharaOffsetX[gPlayers[no].character]) * 0.97,
                  balloonBurst_PumpPos[place].y - 8.0 + 1.0 + 85.0, balloonBurst_PumpPos[place].z + 0.0 + 300.0);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.5f);
    HmfModelObjAttrSet(obj->model[0], 0x600, 0x600);
    obj->func = balloonBurst_PlayerMain;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// One step of a player: pumping, a computer player's timing, winning and losing.
void balloonBurst_PlayerMain(omObjData *obj) {
    s8 down = 0;
    s8 up = 0;
    Player *player = obj->data;
    s8 no;
    s8 side;
    u8 trail;
    u8 next;
    u8 phase;
    s16 i;
    s16 j;
    f32 sway;
    f32 t;

    side = balloonBurst_MemberNow[player->team] + player->team * 2;
    no = player->no;
    if (no == 3 && IS_PAUSED() && balloonBurst_Phase == PHASE_SHRINK) {
        SHRINK_BALLOON()
    }
    if (IS_PAUSED()) {
        return;
    }

    next = player->trail;
    player->trail = trail = next >= HOSE_AIR_NUM ? next : next + 2;
    player->trail = trail >= HOSE_AIR_NUM ? HOSE_AIR_NUM - 1 : trail;
    if (balloonBurst_Phase == PHASE_SHRINK && player->team != balloonBurst_Winner && !_CheckFlag(FLAG_COASTER)) {
        omSetTra(balloonBurst_PlayerObjs[no], balloonBurst_PumpPos[side].x + 0.0,
                 balloonBurst_PumpPos[side].y + (player->chara == 5 ? -9.0 : 0.0) + (player->team != balloonBurst_Winner ? balloonBurst_BounceHeight * 10.0 : 0.0),
                 balloonBurst_PumpPos[side].z);
        omSetSca(balloonBurst_PumpObjs[side], 0.0f, 0.0f, 0.0f);
    }

    if (balloonBurst_Phase == PHASE_PLAY) {
        switch (player->level) {
        case 0:
            switch (balloonBurst_Coms[no].step) {
            case CPU_START:
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 8 + 2;
                /* fallthrough */
            case CPU_WAIT:
                if (--balloonBurst_Coms[no].timer != 0) {
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 2 + 4;
                /* fallthrough */
            case CPU_PUSH:
                if (--balloonBurst_Coms[no].timer != 0) {
                    down = 1;
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 2 + 2;
                /* fallthrough */
            case CPU_AT_BOTTOM:
                if (--balloonBurst_Coms[no].timer != 0) {
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 2 + 4;
                /* fallthrough */
            case CPU_PULL:
                if (--balloonBurst_Coms[no].timer != 0) {
                    up = 1;
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 2 + 2;
                /* fallthrough */
            case CPU_AT_TOP:
                if (--balloonBurst_Coms[no].timer != 0) {
                    break;
                }
                balloonBurst_Coms[no].step = CPU_PUSH;
                balloonBurst_Coms[no].timer = rand8() % 3 + 4;
                break;
            }
            break;
        case 1:
            switch (balloonBurst_Coms[no].step) {
            case CPU_START:
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 4 + 2;
                /* fallthrough */
            case CPU_WAIT:
                if (--balloonBurst_Coms[no].timer != 0) {
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 2 + 5;
                /* fallthrough */
            case CPU_PUSH:
                if (--balloonBurst_Coms[no].timer != 0) {
                    down = 1;
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 2 + 2;
                /* fallthrough */
            case CPU_AT_BOTTOM:
                if (--balloonBurst_Coms[no].timer != 0) {
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 2 + 5;
                /* fallthrough */
            case CPU_PULL:
                if (--balloonBurst_Coms[no].timer != 0) {
                    up = 1;
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 2 + 2;
                /* fallthrough */
            case CPU_AT_TOP:
                if (--balloonBurst_Coms[no].timer != 0) {
                    break;
                }
                balloonBurst_Coms[no].step = CPU_PUSH;
                balloonBurst_Coms[no].timer = rand8() % 5 / 2 + 5;
                break;
            }
            break;
        case 2:
            switch (balloonBurst_Coms[no].step) {
            case CPU_START:
                balloonBurst_Coms[no].step = CPU_PUSH;
                balloonBurst_Coms[no].timer = 6;
                break;
            case CPU_PUSH:
                if (--balloonBurst_Coms[no].timer != 0) {
                    down = 1;
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 3 + 1;
                /* fallthrough */
            case CPU_AT_BOTTOM:
                if (--balloonBurst_Coms[no].timer != 0) {
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 30 * 6 / 100;
                /* fallthrough */
            case CPU_PULL:
                if (player->height > balloonBurst_Coms[no].timer) {
                    up = 1;
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 3 + 1;
                /* fallthrough */
            case CPU_AT_TOP:
                if (--balloonBurst_Coms[no].timer != 0) {
                    break;
                }
                balloonBurst_Coms[no].step = CPU_PUSH;
                balloonBurst_Coms[no].timer = rand8() % 2 + 5;
                break;
            }
            break;
        case 3:
            switch (balloonBurst_Coms[no].step) {
            case CPU_START:
                balloonBurst_Coms[no].step = CPU_PUSH;
                balloonBurst_Coms[no].timer = (rand8() % 5 + 95) * 6 / 100;
                /* fallthrough */
            case CPU_PUSH:
                if (player->height < balloonBurst_Coms[no].timer) {
                    down = 1;
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 2 + 1;
                /* fallthrough */
            case CPU_AT_BOTTOM:
                if (--balloonBurst_Coms[no].timer != 0) {
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 9 * 6 / 100;
                /* fallthrough */
            case CPU_PULL:
                if (player->height > balloonBurst_Coms[no].timer) {
                    up = 1;
                    break;
                }
                balloonBurst_Coms[no].step++;
                balloonBurst_Coms[no].timer = rand8() % 2 + 1;
                /* fallthrough */
            case CPU_AT_TOP:
                if (--balloonBurst_Coms[no].timer != 0) {
                    break;
                }
                balloonBurst_Coms[no].step = CPU_PUSH;
                balloonBurst_Coms[no].timer = (rand8() % 12 + 88) * 6 / 100;
                break;
            }
            break;
        case -1:
            down = HuPadBtn[player->pad] >> BUTTON_A_SHIFT;
            up = (HuPadBtn[player->pad] & BUTTON_B_Z) != 0;
            break;
        }

        if (up & down) {
            if (player->state < PUMP_AT_BOTTOM) {
                up = 0;
            } else {
                down = 0;
            }
        }
        if (down && player->height < 6) {
            if (player->state > PUMP_UP) {
                if (player->state >= PUMP_AT_BOTTOM) {
                    f32 rate;

                    HANDLE_RATE(rate, no, 10.0f);
                    balloonBurst_NeedleAngle[no] = balloonBurst_PressTimer[no] < 10 ? balloonBurst_NeedleAngle[no] * (1.0 - rate) : 0.0;
                } else {
                    f32 rate;

                    HANDLE_RATE(rate, no, 5.0f);
                    balloonBurst_NeedleAngle[no] = balloonBurst_PressTimer[no] >= 5 ? STROKE(player) : STROKE(player) * rate + balloonBurst_NeedleAngle[no] * (1.0 - rate);
                }
                balloonBurst_PressTimer[no] = 0;
                player->full = player->height == 0;
                player->trail = 22;
                if (player->state >= PUMP_AT_BOTTOM) {
                    if (player->sound != -1) {
                        HuAudFXStop(player->sound);
                    }
                    player->sound = HuAudFXPlayPlayerChecked(0x210, no);
                    HuAudFXPitchSet(player->sound, (s16)((rand8() * 4 + rand8()) % 1001 - 600));
                    HuAudFXPanSet(player->sound, balloonBurst_SoundPan[side]);
                }
                if (player->state == PUMP_AT_TOP) {
                    player->full = 0;
                }
            }
            player->trail--;
            if (balloonBurst_HoseSize[player->team][player->trail] < player->full + 1) {
                balloonBurst_HoseSize[player->team][player->trail] = player->full + 1;
            }
            player->height++;
            player->state = PUMP_UP;
            balloonBurst_HoseAir[player->team][21] += player->full ? 1.25 : 0.5;
        } else {
            if (player->state == PUMP_UP && (!up || player->height <= 0)) {
                player->state = PUMP_AT_TOP;
            }
            player->trail = 22;
        }
        if (up && player->height > 0) {
            if (player->state < PUMP_AT_BOTTOM) {
                f32 rate;

                HANDLE_RATE(rate, no, 5.0f);
                balloonBurst_NeedleAngle[no] = balloonBurst_PressTimer[no] >= 5 ? STROKE(player) : STROKE(player) * rate + balloonBurst_NeedleAngle[no] * (1.0 - rate);
                balloonBurst_PressTimer[no] = 0;
                if (player->sound != -1) {
                    HuAudFXStop(player->sound);
                }
                player->sound = HuAudFXPlayPlayerChecked(0x20F, no);
                HuAudFXPitchSet(player->sound, (s16)((rand8() * 4 + rand8()) % 1001 - 600));
                HuAudFXPanSet(player->sound, balloonBurst_SoundPan[side]);
            }
            player->height--;
            player->state = PUMP_DOWN;
        } else if (player->state == PUMP_DOWN && (!down || player->height >= 6)) {
            player->state = PUMP_AT_BOTTOM;
        }

        if (player->height == 0 && balloonBurst_Phase == PHASE_PLAY) {
            balloonBurst_IsPumpLit[no] = balloonBurst_IsPumpLit[no] == 0;
            if (balloonBurst_IsPumpLit[no]) {
                Hu3DModelPrimColorSet(balloonBurst_PumpObjs[side]->model[0], 64, 64, 64, 0);
                Hu3DModelEnvColorSet(balloonBurst_PumpObjs[side]->model[0], 0, 0, 0, 0);
            } else {
                Hu3DModelPrimColorSet(balloonBurst_PumpObjs[side]->model[0], 0, 0, 0, 0);
                Hu3DModelEnvColorSet(balloonBurst_PumpObjs[side]->model[0], 16, 16, 16, 0);
            }
        } else if (player->state == PUMP_UP && player->full && player->height < 3 && balloonBurst_Phase == PHASE_PLAY) {
            if (player->height != balloonBurst_IsPumpLit[no]) {
                f32 rate = 1.0 - (f32)player->height / 3.0;

                Hu3DModelPrimColorSet(balloonBurst_PumpObjs[side]->model[0], rate * 64.0, rate * 64.0, rate * 64.0, 0);
                Hu3DModelEnvColorSet(balloonBurst_PumpObjs[side]->model[0], 0, 0, 0, 0);
            } else {
                Hu3DModelPrimColorSet(balloonBurst_PumpObjs[side]->model[0], 0, 0, 0, 0);
                Hu3DModelEnvColorSet(balloonBurst_PumpObjs[side]->model[0], 16, 16, 16, 0);
            }
        } else {
            balloonBurst_IsPumpLit[no] = 0;
            Hu3DModelPrimColorSet(balloonBurst_PumpObjs[side]->model[0], 0, 0, 0, 0);
            Hu3DModelEnvColorSet(balloonBurst_PumpObjs[side]->model[0], 0, 0, 0, 0);
        }
    }

    phase = balloonBurst_Phase;
    if (phase <= PHASE_PLAY || (phase == PHASE_BURST || phase == PHASE_TIME_UP)) {
        balloonBurst_PressTimer[no] += balloonBurst_PressTimer[no] < 50 && player->state != PUMP_AT_TOP && (balloonBurst_Phase == PHASE_PLAY || balloonBurst_Phase == PHASE_TIME_UP);
        if (player->state >= PUMP_AT_BOTTOM) {
            f32 rate;

            HANDLE_RATE(rate, no, 10.0f);
            omSetRot(balloonBurst_NeedleObjs[side], 0.0f, 0.0f, 90.0 - (balloonBurst_PressTimer[no] < 10 ? balloonBurst_NeedleAngle[no] * (1.0 - rate) : 0.0) * 180.0);
        } else {
            f32 rate;

            HANDLE_RATE(rate, no, 5.0f);
            omSetRot(balloonBurst_NeedleObjs[side], 0.0f, 0.0f,
                     90.0 - (balloonBurst_PressTimer[no] >= 5 ? STROKE(player) : STROKE(player) * rate + balloonBurst_NeedleAngle[no] * (1.0 - rate)) * 180.0);
        }
        Hu3DMotionTimeSet(balloonBurst_PumpObjs[side]->model[0], player->height / 6.0f * 12.5 + 0.0);
        Hu3DMotionTimeSet(obj->model[0], player->height / 6.0f * (15.0 - balloonBurst_PumpTimeMax[player->chara]) + balloonBurst_PumpTimeMin[player->chara]);
    }

    if (side % 2 == 1) {
        f32 rotY;
        f32 rotZ;
        f32 size;
        f32 air;
        f32 frame;
        f32 front;
        f32 back;

        t = (u32)balloonBurst_Timer - (f32)(balloonBurst_Timer / 360);
        sway = balloonBurst_Air[player->team] != 0.0f ? 1.0
               : balloonBurst_Air[player->team] < 30.0 ? 0.0 : (AIR(player->team) - 5.0) * 0.4;
        air = balloonBurst_Air[player->team];
        size = 1.0f;
        if (player->team != balloonBurst_Winner) {
            balloonBurst_BalloonSpeed[player->team] += (air - 10.0) / 100.0;
            balloonBurst_BalloonSpeed[player->team] = CLAMP(balloonBurst_BalloonSpeed[player->team], 0.0, 20.0);
            balloonBurst_BalloonHeight[player->team] += balloonBurst_BalloonSpeed[player->team];
            balloonBurst_BalloonHeight[player->team] = CLAMP(balloonBurst_BalloonHeight[player->team], 0.0, 150.0);
            balloonBurst_BalloonHeight[player->team] = 110.0 - SQ(1.0 - AIR(player->team) / 50.0) * 110.0;
            balloonBurst_HosePos[player->team][7].x =
                sindf(t * 1.5 + 90.0 + (player->team ? 60.0 : 0.0)) * -sway * 12.0 + (player->team ? 336.0 : -336.0);
            balloonBurst_HosePos[player->team][7].y = balloonBurst_BalloonHeight[player->team] + -2223.0;
            balloonBurst_HosePos[player->team][7].z = (sindf(t * 1.75 + 100.0 + (player->team ? 60.0 : 0.0)) + 1.0) *
                                                (balloonBurst_Air[player->team] > 40.0 ? 4.0 : balloonBurst_Air[player->team] * 0.1) * 18.0 +
                                            -5925.0;
            omSetTra(TEAM_BALLOON(player->team), balloonBurst_HosePos[player->team][7].x, balloonBurst_HosePos[player->team][7].y,
                     balloonBurst_HosePos[player->team][7].z - 1.0);
            rotY = sindf(t * 1.5 + (player->team ? 60.0 : 0.0)) * -sway * 1.1;
            rotZ = sindf(t * 1.5 + 90.0 + (player->team ? 60.0 : 0.0)) * sway * 1.1;
            omSetRot(TEAM_BALLOON(player->team), AIR(player->team) < 25.0 ? 8.0 : (AIR(player->team) - 25.0) / 25.0 * 12.0 + 8.0, rotY, rotZ);
        } else if (balloonBurst_Phase != PHASE_BURST) {
            balloonBurst_BalloonSpeed[player->team] -= 0.5;
            balloonBurst_BalloonSpeed[player->team] = CLAMP(balloonBurst_BalloonSpeed[player->team], -100.0, 0.0);
            balloonBurst_BalloonHeight[player->team] += balloonBurst_BalloonSpeed[player->team];
            balloonBurst_BalloonHeight[player->team] = CLAMP(balloonBurst_BalloonHeight[player->team], 65.0, 150.0);
            balloonBurst_HosePos[player->team][7].y = balloonBurst_BalloonHeight[player->team] + -2301.0;
        }
        omSetSca(TEAM_BALLOON(player->team), size, size, size);
        Hu3DModelColorSet(BALLOON_MODEL(player->team), AIR(player->team) > 40.0 ? (s32)((AIR(player->team) - 40.0) * 15.0) : 0, 0, 0, 0);

        frame = balloonBurst_Air[player->team] / 50.0 / 6.0 * 90.0;
        frame = frame > 90.0 ? 90.0f : frame;
        Hu3DMotionTimeSet(BALLOON_MODEL(player->team), frame);
        for (i = 0; frame > balloonBurst_FrontKeys[i + 1]; i++) {
        }
        front = (frame - balloonBurst_FrontKeys[i]) / (balloonBurst_FrontKeys[i + 1] - balloonBurst_FrontKeys[i]);
        front = balloonBurst_FrontCurve[i] + front * (balloonBurst_FrontCurve[i + 1] - balloonBurst_FrontCurve[i]);
        for (j = 0; frame > balloonBurst_BackKeys[j + 1]; j++) {
        }
        back = (frame - balloonBurst_BackKeys[j]) / (balloonBurst_BackKeys[j + 1] - balloonBurst_BackKeys[j]);
        back = balloonBurst_BackCurve[j] + back * (balloonBurst_BackCurve[j + 1] - balloonBurst_BackCurve[j]);
        omSetTra(TEAM_SHADOW(player->team), balloonBurst_HosePos[player->team][7].x, -2244.0f, (front + back) * 0.5 * 10.0 + -6004.0);
        omSetSca(TEAM_SHADOW(player->team), frame / 90.0 * 2.5 + 2.0, 2.0f, (front - back) * 0.4);
        if (balloonBurst_Phase == PHASE_SHRINK && player->team == balloonBurst_Winner && balloonBurst_PhaseTimer >= 16) {
            f32 rate = (balloonBurst_PhaseTimer - 15) / 15.0f;

            rate *= rate;
            rate *= rate;
            Hu3DModelTPLvlSet(SHADOW_MODEL(player->team), rate * 96.0);
        }
        if (balloonBurst_Phase == PHASE_SHRINK) {
            SHRINK_BALLOON()
        } else if (balloonBurst_Phase == PHASE_RESULT || balloonBurst_Phase == PHASE_WIN) {
            Hu3DModelExplodeSet(BALLOON_MODEL(balloonBurst_Winner), 1.0f, 100.0f, 2);
        }
    }

    if (balloonBurst_MemberNow[player->team] == 1) {
        /* the hose follows the balloon */
        u8 team = player->team;

        for (i = 3; i < 7; i++) {
            f32 rate;
            f32 rateX;
            f32 rateY;
            f32 rateZ;

            rate = ((f32)(i - 2) + 0.1) / 4.6;
            rateY = rate * rate * rate;
            rate = ((f32)(i - 2) - 0.2) / 5.0;
            rateZ = 1.0 - SQ(1.0 - rate);
            rate = ((f32)(i - 2) + 0.1) / 4.6;
            rateX = balloonBurst_BalloonHeight[player->team] < 65.0 ? rate
                                                    : rate * (1.0 - (balloonBurst_BalloonHeight[player->team] - 65.0) / 55.0) +
                                                          rateZ * ((balloonBurst_BalloonHeight[player->team] - 65.0) / 55.0);
            balloonBurst_HosePos[team][i].x = balloonBurst_HosePos[team][2].x * (1.0 - rateX) + rateX * balloonBurst_HosePos[team][7].x;
            balloonBurst_HosePos[team][i].y = balloonBurst_HosePos[team][2].y * (1.0 - rateY) + rateY * balloonBurst_HosePos[team][7].y;
            balloonBurst_HosePos[team][i].z = balloonBurst_HosePos[team][2].z * (1.0 - rateZ) + rateZ * balloonBurst_HosePos[team][7].z;
            Hu3DModelPosSet(HOSE_MODEL(team, i), balloonBurst_HosePos[team][i].x, balloonBurst_HosePos[team][i].y, balloonBurst_HosePos[team][i].z);
        }
        /* and swells where the air goes through */
        for (i = 0; i < 7; i++) {
            f32 air = 0.0f;
            f32 size;

            for (j = 0; j < 7; j++) {
                air += balloonBurst_HoseSize[player->team][i * 7 + j];
            }
            air = air > 12.0f ? 12.0f : air;
            air = air / 12.0;
            size = air * 0.4 + 0.77 + ((i == 2) + (i == 3 ? 6 : 0) + (i == 4 ? 3 : 0)) * 0.01;
            air = air * 10.0;
            if (i == 0) {
                omSetSca(TEAM_HOSE(player->team), size, size, size);
                omSetTra(TEAM_HOSE(player->team), balloonBurst_HosePos[player->team][0].x, air + balloonBurst_HosePos[player->team][0].y,
                         balloonBurst_HosePos[player->team][0].z);
            } else {
                Hu3DModelScaleSet(HOSE_MODEL(player->team, i), size, size, size);
                Hu3DModelPosSet(HOSE_MODEL(player->team, i), balloonBurst_HosePos[player->team][i].x, air + balloonBurst_HosePos[player->team][i].y,
                              balloonBurst_HosePos[player->team][i].z);
            }
        }
    }
    balloonBurst_MemberNow[player->team]++;
    player->isReady = 1;
}

// Next free place in the team of a player.
u16 balloonBurst_PlayerPlaceGet(u16 no) {
    u16 place;

    if (gPlayers[no].group == 0) {
        place = balloonBurst_PlaceNext1++;
    } else {
        place = balloonBurst_PlaceNext2++;
    }
    return place;
}

// Leaves the minigame when it is over or asked for.
void balloonBurst_ExitMain(omObjData *obj) {
    if (balloonBurst_ExitTimer != 0 || omSysExitReq != 0) {
        if (omSysExitReq != 0) {
            if (balloonBurst_FadeTimer == 0) {
                InitFadeOut(0, 20);
                HuAudSeqFadeOut(20);
                HuAudFXFadeOutAll(20);
            }
            balloonBurst_FadeTimer++;
            if (balloonBurst_FadeTimer <= 24) {
                return;
            }
        }
        HuAudSeqFadeOut(40);
        omOvlReturnEx(1);
    }
}

