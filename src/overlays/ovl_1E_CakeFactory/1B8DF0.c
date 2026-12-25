/*
 * Cake Factory, two against two: the game itself.
 * Toppings come along on belts. The players pick one up while they hold A and drop it on the cake of their team. A
 * finished cake counts, a wrong one is taken away. The belts get faster; the team with more cakes after 30 seconds
 * wins.
 * States: PlayerState, ToppingState and PlateState. Objects: belts, cakes, the four players, and the display. The
 * camera is in 1BDFA0.c.
 */
#include "common.h"
#include "types.h"
#include "variables.h"
#include "engine/graphics.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/mgplayer.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/mgobj.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/coaster.h"
#include "game/sysflag.h"

#define PLAYER_NUM 4
#define TEAM_NUM 2
#define TABLE_MODEL_NUM 12
#define BELT_TOPPING_NUM 7 // toppings that are on a belt at the same time
#define TOPPING_NUM 3
#define TOPPING_MODEL 8
#define TOPPING_CREAM 1
#define TOPPING_STRAWBERRY 2
#define TABLE_FLAG_PICKED 2
#define TABLE_FLAG_TAKE 4
#define TABLE_FLAG_HOLD 0x40
#define TABLE_HIT_HAND 0x20
#define TABLE_HIT_COM 0x80

typedef enum GameState {
    GAME_WAIT = 0,
    GAME_START = 1,
    GAME_MAIN = 2,
    GAME_FINISH = 3,
    GAME_PLAYER_STOP = 4,
    GAME_WIN = 5,
    GAME_WIN_WAIT = 6,
    GAME_COASTER_WIN = 7,
    GAME_END = 8,
    GAME_LEAVE = 9
} GameState;

typedef enum PlayerState {
    PLAYER_IDLE = 0,
    PLAYER_READY = 1,
    PLAYER_PICK = 3,
    PLAYER_PICK_WAIT = 4,
    PLAYER_MISS = 5,
    PLAYER_MISS_WAIT = 6,
    PLAYER_HOLD = 7,
    PLAYER_REQUEST = 8,
    PLAYER_PLACE = 9,
    PLAYER_PLACE_WAIT = 10,
    PLAYER_STOP = 12,
    PLAYER_STOP_WAIT = 13
} PlayerState;

typedef enum ToppingState {
    TOPPING_NONE = 0,
    TOPPING_HOLD = 3,
    TOPPING_DROP = 4,
    TOPPING_FALL = 5,
    TOPPING_ON_CAKE = 6
} ToppingState;

typedef enum PlateState {
    PLATE_MAIN = 0,
    PLATE_GOOD = 1,
    PLATE_BAD = 2,
    PLATE_DOWN = 3,
    PLATE_CHANGE = 4,
    PLATE_UP = 5
} PlateState;

/* cakeFactory_EndState: the same steps in a function that is not used */
enum { END_PLAYER_STOP = 2, END_WIN, END_WIN_WAIT, END_COASTER_WIN, END_FADE_OUT, END_LEAVE };

/* where a player stands, and the work data of that player */
typedef struct CakePlayer {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ f32 scale;
    /* 0x14 */ f32 unk14; // counts down, never read
    /* 0x18 */ s32 playerNo;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 timer;
} CakePlayer; // sizeof 0x24

/* start values of a belt with toppings */
typedef struct CakeBeltParam {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 dir;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 z;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14; // copied to the belt, not used there
    /* 0x16 */ s16 unk16; // copied to the belt, not used there
} CakeBeltParam; // sizeof 0x18

typedef struct CakeBelt {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 speedNow;
    /* 0x08 */ f32 dir;
    /* 0x0C */ f32 x[TABLE_MODEL_NUM - 1];
    /* 0x38 */ f32 y[TABLE_MODEL_NUM - 1];
    /* 0x64 */ f32 z[TABLE_MODEL_NUM - 1];
    /* 0x90 */ f32 dist;
    /* 0x94 */ f32 fallY;
    /* 0x98 */ s32 unk98; // only written
    /* 0x9C */ s16 unk9C; // only written
    /* 0x9E */ s16 unk9E; // only written
    /* 0xA0 */ u8 next;
    /* 0xA1 */ u8 unkA1; // only written
    /* 0xA2 */ u8 interval;
    /* 0xA3 */ u8 count;
    /* 0xA4 */ u8 tableNo;
    /* 0xA5 */ u8 teamNo;
    /* 0xA6 */ u8 topping;
    /* 0xA7 */ char unkA7[0xD];
} CakeBelt; // sizeof 0xB4

/* the cake that a team decorates */
typedef struct CakePlate {
    /* 0x00 */ f32 y;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 angle;
    /* 0x10 */ s16 unk10[2]; // only written
    /* 0x14 */ s32 state;
    /* 0x18 */ s32 topping[2];
    /* 0x20 */ s32 request[2]; // only the first one is used
    /* 0x28 */ s32 result;
    /* 0x2C */ s32 timer;
    /* 0x30 */ char unk30[8];
    /* 0x38 */ u8 isFalling;
    /* 0x39 */ u8 toppingNum;
    /* 0x3A */ u8 unk3A;
    /* 0x3B */ u8 score;
} CakePlate; // sizeof 0x3C

/* the part of a belt that a player can reach */
typedef struct CakeTable {
    /* 0x00 */ char unk00[0xE];
    /* 0x0E */ s16 model[TOPPING_NUM];
    /* 0x14 */ s16 state[TOPPING_NUM];
    /* 0x1C */ s32 flags;
    /* 0x20 */ s32 hit;
    /* 0x24 */ u8 toppingNo;
    /* 0x25 */ u8 hitNo;
    /* 0x26 */ u8 takeNo;
} CakeTable; // sizeof 0x28

extern omObjData *cakeFactory_PlateObjs[2];
extern CakePlayer cakeFactory_PlayerSetup[PLAYER_NUM];
extern f32 cakeFactory_ToppingY[2];
extern f32 cakeFactory_ToppingZ[2];
extern f32 cakeFactory_SpeedRates[];
extern f32 cakeFactory_CameraRotX;
extern CakeBeltParam cakeFactory_BeltSetup[PLAYER_NUM];
extern s32 cakeFactory_ScoreDigitX[PLAYER_NUM];
extern s32 cakeFactory_ScoreX[TEAM_NUM];
extern s32 cakeFactory_ScoreY[TEAM_NUM];
extern s32 cakeFactory_Icon1X;
extern s32 cakeFactory_Icon2X;
extern s32 cakeFactory_DisplayY[PLAYER_NUM];
extern s32 cakeFactory_PlayerOrder[PLAYER_NUM];
extern s32 cakeFactory_PlayerInitNo;
extern s32 cakeFactory_PlayerInitTable;
extern s16 cakeFactory_IsCoaster;
extern s16 cakeFactory_PlayerModel[PLAYER_NUM];
extern omObjData *cakeFactory_BeltObjs[PLAYER_NUM];
extern u8 cakeFactory_TableTopping[PLAYER_NUM]; // the topping that comes to each table
extern s32 cakeFactory_TimeLeft;
extern f32 cakeFactory_SpeedTimer;
extern f32 cakeFactory_SpeedTime;
extern u16 cakeFactory_StartTimer;
extern u16 cakeFactory_SecondTimer;
extern s16 cakeFactory_ToppingModel[PLAYER_NUM];
extern s32 cakeFactory_ScoreDigitSprite;
extern s32 cakeFactory_TimesSprite; // the "x" in front of the number of cakes
extern s32 cakeFactory_Icon1Sprite;
extern s32 cakeFactory_Icon2Sprite;
extern s16 cakeFactory_BeltSound[TEAM_NUM];
extern f32 cakeFactory_BeltScroll[PLAYER_NUM];
extern u8 cakeFactory_IsHuman[PLAYER_NUM];
extern u8 cakeFactory_CreamGap;
extern Vec cakeFactory_CameraLight1; // only set
extern u16 cakeFactory_PadHold[PLAYER_NUM];
extern s32 cakeFactory_TablePlayer[PLAYER_NUM];
extern Vec cakeFactory_CameraLight2; // only set
extern CakeTable cakeFactory_Tables[PLAYER_NUM];
extern s32 cakeFactory_PlayerPort[PLAYER_NUM];
extern u8 cakeFactory_IsLeaving;
extern u8 cakeFactory_StrawberryGap;
extern u8 cakeFactory_ComWait[PLAYER_NUM];
extern s16 cakeFactory_ComLevel[PLAYER_NUM];
extern s32 cakeFactory_WinVoice[PLAYER_NUM];
extern s32 cakeFactory_IsMotionStart[PLAYER_NUM];
extern s32 cakeFactory_Phase;
extern Vec cakeFactory_CameraUp; // only set
extern s32 cakeFactory_ReleaseTimer[PLAYER_NUM]; // frames since a player let go of A
extern s16 cakeFactory_BackSprite;
extern s32 cakeFactory_PlayerTable[PLAYER_NUM];
extern s32 cakeFactory_HoldFlags[PLAYER_NUM];
extern s32 cakeFactory_EndTimer;
extern f32 cakeFactory_BeltSpeed[PLAYER_NUM];
extern u16 cakeFactory_PadPress[PLAYER_NUM];
extern s32 cakeFactory_EndState;
extern u8 cakeFactory_Unused3C[2]; // only cleared
extern s32 cakeFactory_PlaceMotion[PLAYER_NUM];
extern u8 cakeFactory_IsLoser[PLAYER_NUM];
extern s32 cakeFactory_SpeedLevel;
extern s32 cakeFactory_PlayerState[PLAYER_NUM];

void cakeFactory_Belt1Init(omObjData *obj);
void cakeFactory_BeltInit(omObjData *obj, u16 no);
void cakeFactory_BeltMain(omObjData *obj);
void cakeFactory_Belt3Init(omObjData *obj);
void cakeFactory_Plate1Init(omObjData *obj);
void cakeFactory_Plate2Init(omObjData *obj);
void cakeFactory_OvlEntry(void);
void cakeFactory_GameInit(void);
void cakeFactory_CameraUpdate(void);
void cakeFactory_CameraInit(void);
void cakeFactory_ExitMain(omObjData *obj);
void cakeFactory_HookPosGet(s16 mdl, Vec *out, f32 (*hook)[4]);
void cakeFactory_Belt2Init(omObjData *obj);
void cakeFactory_Belt4Init(omObjData *obj);
void cakeFactory_BeltTexScroll(void);
void cakeFactory_GameMain(omObjData *obj);
void cakeFactory_StartWait(omObjData *obj);
void cakeFactory_RuleCreate(void);
void cakeFactory_ScreenCreate(void);
void cakeFactory_PlateMain(omObjData *obj);
void cakeFactory_PlateCreate(void);
void cakeFactory_ComMain(s32 playerNo);
void cakeFactory_PlayerPadRead(s32 playerNo);
void cakeFactory_PlayerMain(omObjData *obj);
void cakeFactory_PlayerInit(omObjData *obj);
void cakeFactory_PlayerCreate(void);
void cakeFactory_EndMain(omObjData *obj);

// Sets up the light and the camera and adds the objects of the minigame.
void cakeFactory_OvlEntry(void) {
    Hu3DAnimInit(4);
    HmfSprInit(0x20);
    omInitObjMan(80, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omAddObj(10, 0, 0, -1, cakeFactory_ExitMain);
    Hu3DBGColorSet(0, 0, 0);
    cakeFactory_CameraInit();
    MgPhysicsInit();
    HmfLightMaxSet(1);
    HmfLightDirSet(0, 0.0f, 30.0f, 115.0f);
    HmfLightColorSet(0, 255, 255, 255);
    cakeFactory_GameInit();
    cakeFactory_RuleCreate();
    cakeFactory_ScreenCreate();
    cakeFactory_BeltObjs[0] = omAddObj(6, 11, 0, -1, cakeFactory_Belt1Init);
    cakeFactory_BeltObjs[1] = omAddObj(6, 11, 0, -1, cakeFactory_Belt2Init);
    cakeFactory_BeltObjs[2] = omAddObj(6, 11, 0, -1, cakeFactory_Belt3Init);
    cakeFactory_BeltObjs[3] = omAddObj(6, 11, 0, -1, cakeFactory_Belt4Init);
    cakeFactory_PlayerCreate();
    InitFadeIn(0, 16);
}

// Sorts the players into teams and tables and clears the state of the game.
void cakeFactory_GameInit(void) {
    // Unused in the game: never read, but the ROM fills it in.
    s32 team[PLAYER_NUM] = { 0, 0, 1, 1 };
    s16 partner[PLAYER_NUM] = { 1, 0, 3, 2 };
    s32 num2 = 0;
    s32 num1 = 0;
    s32 i;

    if (_CheckFlag(FLAG_COASTER)) {
        cakeFactory_IsCoaster = TRUE;
    } else {
        cakeFactory_IsCoaster = FALSE;
    }
    cakeFactory_Unused3C[0] = 0;
    cakeFactory_Unused3C[1] = 0;
    for (i = 0; i < PLAYER_NUM; i++) {
        if (gPlayers[i].group == 0) {
            cakeFactory_PlayerTable[i] = num1++;
        } else {
            cakeFactory_PlayerTable[i] = num2 + 2;
            num2++;
        }
        if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
            cakeFactory_IsHuman[i] = TRUE;
        } else {
            cakeFactory_IsHuman[i] = FALSE;
        }
    }
    for (i = 0; i < PLAYER_NUM; i++) {
        cakeFactory_TablePlayer[cakeFactory_PlayerTable[i]] = i;
        cakeFactory_BeltSpeed[i] = 1.0f;
        cakeFactory_BeltScroll[i] = 1.0f;
    }
    for (i = 0; i < PLAYER_NUM; i++) {
        if (cakeFactory_IsCoaster) {
            cakeFactory_ComLevel[i] = coasterWork.difficulty;
        } else {
            cakeFactory_ComLevel[i] = gPlayers[i].cpu_difficulty;
        }
    }
    for (i = 0; i < PLAYER_NUM; i++) {
        if (cakeFactory_IsHuman[i] == TRUE) {
            cakeFactory_ComLevel[i] = 3;
            cakeFactory_ComLevel[cakeFactory_TablePlayer[partner[cakeFactory_PlayerTable[i]]]] = 3;
        }
    }
    if (!(rand8() & 1)) {
        cakeFactory_TableTopping[0] = TOPPING_STRAWBERRY;
        cakeFactory_TableTopping[1] = TOPPING_CREAM;
    } else {
        cakeFactory_TableTopping[1] = TOPPING_STRAWBERRY;
        cakeFactory_TableTopping[0] = TOPPING_CREAM;
    }
    if (!(rand8() & 1)) {
        cakeFactory_TableTopping[2] = TOPPING_STRAWBERRY;
        cakeFactory_TableTopping[3] = TOPPING_CREAM;
    } else {
        cakeFactory_TableTopping[3] = TOPPING_STRAWBERRY;
        cakeFactory_TableTopping[2] = TOPPING_CREAM;
    }
    cakeFactory_SpeedTimer = cakeFactory_SpeedTime = 30.0f;
    cakeFactory_BeltSound[0] = HuAudFXPlay(551);
    cakeFactory_BeltSound[1] = HuAudFXPlay(552);
    cakeFactory_Phase = GAME_WAIT;
    cakeFactory_IsLeaving = FALSE;
}

// Works out the camera from its angles and passes it on.
void cakeFactory_CameraUpdate(void) {
    s16 i;

    for (i = 0; i < 1; i++) {
        Vec pos, at, up;
        f32 rotX = CRotM[i].x;
        f32 rotY = CRotM[i].y;

        pos.x = CenterM[i].x + sindf(rotY) * cosdf(rotX) * CZoomM[i];
        pos.y = CenterM[i].y + -sindf(rotX) * CZoomM[i];
        pos.z = CenterM[i].z + cosdf(rotY) * cosdf(rotX) * CZoomM[i];
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        up.x = sindf(rotY) * sindf(rotX);
        up.y = cosdf(rotX);
        up.z = cosdf(rotY) * sindf(rotX);
        omOutViewData[i].x = pos.x;
        omOutViewData[i].z = pos.z;
        omOutViewData[i].rot = CRotM[i].y;
        omOutViewData[i].fov = gCameraList[i].fov;
        omOutViewData[i].len = 2.0f;
        omOutViewData[i].dist = omOutViewBackM[i];
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

// Sets up the camera.
void cakeFactory_CameraInit(void) {
    s16 camNo;

    Center.x = 0.0f;
    Center.y = 1680.0f;
    Center.z = 2300.0f;
    CRot.x = -cakeFactory_CameraRotX;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1000.0f;
    cakeFactory_CameraLight1.x = 0.0f;
    cakeFactory_CameraLight1.y = 50.0f;
    cakeFactory_CameraLight1.z = 50.0f;
    cakeFactory_CameraLight2.x = 0.0f;
    cakeFactory_CameraLight2.y = 0.0f;
    cakeFactory_CameraLight2.z = 500.0f;
    cakeFactory_CameraUp.x = 0.0f;
    cakeFactory_CameraUp.y = 1.0f;
    cakeFactory_CameraUp.z = 0.0f;
    omCameraInit(1);
    camNo = omCameraViewAdd();
    ScissorSet(camNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(camNo, 10.0f, 80.0f, 8000.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
}

// Leaves the minigame when it is asked for.
void cakeFactory_ExitMain(omObjData *obj) {
    if (cakeFactory_IsLeaving) {
        if (WipeStatGet() == 0) {
            omOvlReturnEx(1);
        }
    } else if (omSysExitReq == 1) {
        HuAudFXFadeOutAll(60);
        HuAudSeqFadeOut(60);
        InitFadeOut(0, 20);
        cakeFactory_IsLeaving = TRUE;
    }
}

// Loads a conveyor belt and the toppings on it.
void cakeFactory_BeltInit(omObjData *obj, u16 no) {
    s32 beltFile[PLAYER_NUM] = { 0x2E0003, 0x2E0003, 0x2E0002, 0x2E0002 };
    u8 team[PLAYER_NUM] = { 0, 0, 1, 1 };
    CakeBelt *belt;
    s32 i;
    s32 file;
    f32 scale;

    belt = obj->data = HuMemAllocTag(sizeof(CakeBelt), OM_OBJ_TAG);
    belt->tableNo = no;
    belt->unkA1 = 0;
    belt->next = 0;
    belt->unk9C = cakeFactory_BeltSetup[no].unk14;
    belt->unk9E = cakeFactory_BeltSetup[no].unk16;
    belt->speed = cakeFactory_BeltSetup[no].speed;
    belt->dir = cakeFactory_BeltSetup[no].dir;
    belt->count = 0;
    belt->interval = 0;
    belt->teamNo = team[no];
    belt->dist = 0.0f;
    belt->unk98 = 0;
    cakeFactory_Tables[no].flags = 0;
    cakeFactory_Tables[no].toppingNo = 0;
    cakeFactory_Tables[no].takeNo = 0;
    cakeFactory_Tables[no].hitNo = 0;
    obj->model[0] = ModelRead3(beltFile[no], 0x689);
    belt->topping = cakeFactory_TableTopping[no];
    Hu3DModelVtxBufferCopy(obj->model[0]);
    file = (belt->topping == TOPPING_STRAWBERRY) ? 0x2E0000 : 0x2E0001;
    for (i = 1; i < TABLE_MODEL_NUM; i++) {
        obj->model[i] = ModelRead3(file, 0x289);
        belt->x[i] = 1000.0f;
        belt->y[i] = 50.0f;
        belt->z[i] = 1000.0f;
    }
    for (i = 0; i < TOPPING_NUM; i++) {
        cakeFactory_Tables[no].state[i] = TOPPING_NONE;
        cakeFactory_Tables[no].model[i] = obj->model[TOPPING_MODEL + i];
    }
    obj->trans.x = belt->x[0] = 0.0f;
    obj->trans.y = belt->y[0] = 0.0f;
    obj->trans.z = belt->z[0] = cakeFactory_BeltSetup[no].z;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    scale = obj->scale.y = obj->scale.z = obj->scale.x = 1.0f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    for (i = 1; i < TABLE_MODEL_NUM; i++) {
        Hu3DModelScaleSet(obj->model[i], scale, scale, scale);
        Hu3DModelPosSet(obj->model[i], belt->x[i], belt->y[i], belt->z[i]);
        Hu3DModelRotSet(obj->model[i], 0.0f, obj->rot.y, obj->rot.z);
        Hu3DModelAttrChange(obj->model[i], 0x70000000, 0x70000000);
    }
    for (i = 0; i < TOPPING_NUM; i++) {
        Hu3DModelAttrChange(obj->model[TOPPING_MODEL + i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[TOPPING_MODEL + i], 0x70000000, 0x70000000);
        Hu3DModelPosSet(obj->model[TOPPING_MODEL + i], cakeFactory_PlayerSetup[no].pos.x, 50.0f, cakeFactory_BeltSetup[no].z);
    }
    cakeFactory_ToppingModel[no] = obj->model[TOPPING_MODEL];
}

// Position of a hook of a model on the stage.
void cakeFactory_HookPosGet(s16 mdl, Vec *out, f32 (*hook)[4]) {
    f32 mtx[4][4];
    f32 res[4][4];
    HmfModel *m;

    m = &HmfModelData[mdl];
    HuMtxTransF(mtx, m->pos.x, m->pos.y, m->pos.z);
    Hu3DMtxRotApply(mtx, m->rot.x, m->rot.y, m->rot.z);
    Hu3DMtxScaleApply(mtx, m->scale.x, m->scale.y, m->scale.z);
    Hu3DMtxCat(hook, mtx, res);
    out->x = res[0][0] + res[1][0] + res[2][0] + res[3][0];
    out->y = res[0][1] + res[1][1] + res[2][1] + res[3][1];
    out->z = res[0][2] + res[1][2] + res[2][2] + res[3][2];
}

// Moves a belt, puts new toppings on it and gives them to the hands of the player.
void cakeFactory_BeltMain(omObjData *obj) {
    s32 pan[PLAYER_NUM] = { 0x20, 0x60, 0x20, 0x60 };
    Vec pos;
    f32 mtx[4][4];
    CakeBelt *belt = obj->data;
    CakePlate *plate = cakeFactory_PlateObjs[belt->teamNo]->data;
    f32 handMin, handMax;
    f32 comMin, comMax;
    f32 speed;
    f32 speedMin, speedMax;
    f32 dist;
    f32 rate;
    s32 time;
    s32 i;
    u8 isNew;

    rate = (cakeFactory_SpeedTime - cakeFactory_SpeedTimer) / cakeFactory_SpeedTime;
    speedMax = belt->speed * cakeFactory_SpeedRates[cakeFactory_SpeedLevel];
    speedMin = belt->speed * cakeFactory_SpeedRates[cakeFactory_SpeedLevel - 1];
    speed = speedMin * (1.0f - rate) + speedMax * rate;
    dist = speed;
    plate->speed = (1.0f - rate) * cakeFactory_SpeedRates[cakeFactory_SpeedLevel - 1] + rate * cakeFactory_SpeedRates[cakeFactory_SpeedLevel];
    speed *= belt->dir;
    belt->speedNow = speed;
    cakeFactory_BeltSpeed[belt->tableNo] = speed;
    obj->trans.x = speed + obj->trans.x;
    if (belt->dist >= 180.0f) {
        belt->dist = 0.0f;
    }
    isNew = FALSE;
    if (belt->dist == 0.0f) {
        if (belt->topping == TOPPING_STRAWBERRY && belt->interval == belt->count) {
            belt->interval = cakeFactory_StrawberryGap;
            isNew = TRUE;
            belt->count = 0;
        } else if (belt->topping == TOPPING_CREAM && belt->interval == belt->count) {
            belt->interval = cakeFactory_CreamGap;
            isNew = TRUE;
            belt->count = 0;
        } else {
            belt->count++;
        }
    }
    if (isNew && cakeFactory_TimeLeft >= 2) {
        belt->x[belt->next + 1] = cakeFactory_BeltSetup[belt->tableNo].x;
        belt->z[belt->next + 1] = cakeFactory_BeltSetup[belt->tableNo].z;
        belt->next++;
        if (belt->next + 1 >= BELT_TOPPING_NUM) {
            belt->next = 0;
        }
    }
    belt->dist = dist + belt->dist;
    handMin = cakeFactory_PlayerSetup[belt->tableNo].pos.x - 40.0f;
    handMax = cakeFactory_PlayerSetup[belt->tableNo].pos.x + 40.0f;
    switch (cakeFactory_ComLevel[cakeFactory_TablePlayer[belt->tableNo]]) {
        case 0:
            comMin = cakeFactory_PlayerSetup[belt->tableNo].pos.x - speed * 8.0f - 8.0f;
            comMax = cakeFactory_PlayerSetup[belt->tableNo].pos.x - speed * 8.0f;
            break;
        case 1:
            comMin = cakeFactory_PlayerSetup[belt->tableNo].pos.x - speed * 8.0f - 15.0f;
            comMax = cakeFactory_PlayerSetup[belt->tableNo].pos.x - speed * 8.0f;
            break;
        case 2:
            comMin = cakeFactory_PlayerSetup[belt->tableNo].pos.x - speed * 12.0f - 10.0f;
            comMax = cakeFactory_PlayerSetup[belt->tableNo].pos.x - speed * 12.0f;
            break;
        case 3:
            comMin = cakeFactory_PlayerSetup[belt->tableNo].pos.x - speed * 12.0f - 15.0f;
            comMax = cakeFactory_PlayerSetup[belt->tableNo].pos.x - speed * 12.0f;
            break;
    }
    cakeFactory_Tables[belt->tableNo].hit &= ~TABLE_HIT_HAND;
    cakeFactory_Tables[belt->tableNo].hit &= ~TABLE_HIT_COM;
    if (cakeFactory_Tables[belt->tableNo].flags & TABLE_FLAG_TAKE) {
        if (cakeFactory_Tables[belt->tableNo].takeNo != 0) {
            belt->x[cakeFactory_Tables[belt->tableNo].takeNo] = 1000.0f;
            belt->z[cakeFactory_Tables[belt->tableNo].takeNo] = 1000.0f;
            cakeFactory_Tables[belt->tableNo].takeNo = 0;
            cakeFactory_Tables[belt->tableNo].hitNo = 0;
        }
        cakeFactory_Tables[belt->tableNo].flags &= ~TABLE_FLAG_TAKE;
    }
    for (i = 1; i < BELT_TOPPING_NUM; i++) {
        f32 x;

        if (belt->x[i] >= -540.0f && belt->x[i] <= 540.0f) {
            belt->x[i] = speed + belt->x[i];
        } else {
            belt->x[i] = 1000.0f;
            belt->z[i] = 1000.0f;
        }
        x = belt->x[i];
        if ((handMin < x) & (x < handMax)) {
            cakeFactory_Tables[belt->tableNo].hit |= TABLE_HIT_HAND;
            cakeFactory_Tables[belt->tableNo].hitNo = i;
            if (cakeFactory_Tables[belt->tableNo].flags & TABLE_FLAG_TAKE) {
                belt->x[i] = 1000.0f;
                belt->z[i] = 1000.0f;
            }
        }
        if ((comMin < x) & (x < comMax)) {
            cakeFactory_Tables[belt->tableNo].hit |= TABLE_HIT_COM;
        }
        Hu3DModelPosSet(obj->model[i], belt->x[i], belt->y[i], belt->z[i]);
    }
    for (i = 0; i < TOPPING_NUM; i++) {
        switch (cakeFactory_Tables[belt->tableNo].state[i]) {
            case TOPPING_HOLD:
                time = Hu3DMotionTimeGet(cakeFactory_PlayerModel[cakeFactory_TablePlayer[belt->tableNo]]);
                Hu3DMotionObjMtxGet(cakeFactory_PlayerModel[cakeFactory_TablePlayer[belt->tableNo]], time, "item_hook", mtx);
                cakeFactory_HookPosGet(cakeFactory_PlayerModel[cakeFactory_TablePlayer[belt->tableNo]], &pos, mtx);
                Hu3DModelPosSet(cakeFactory_Tables[belt->tableNo].model[i], pos.x, pos.y - 20.0f, pos.z + 6.0f);
                break;
            case TOPPING_DROP: {
                s32 isSecond;

                cakeFactory_Tables[belt->tableNo].state[i] = TOPPING_FALL;
                isSecond = 0;
                if (plate->topping[1] == cakeFactory_TableTopping[belt->tableNo]) {
                    isSecond |= 1;
                }
                belt->y[TOPPING_MODEL + i] = cakeFactory_ToppingY[isSecond];
                belt->z[TOPPING_MODEL + i] = cakeFactory_PlayerSetup[belt->tableNo].pos.z + cakeFactory_ToppingZ[isSecond];
                belt->fallY = 120.0f;
                Hu3DModelPosSet(cakeFactory_Tables[belt->tableNo].model[i], 0.0f, belt->fallY, belt->z[TOPPING_MODEL + i]);
                break;
            }
            case TOPPING_FALL:
                plate->isFalling = TRUE;
                belt->fallY -= 15.0f;
                if (belt->fallY <= belt->y[TOPPING_MODEL + i]) {
                    belt->fallY = belt->y[TOPPING_MODEL + i];
                    cakeFactory_Tables[belt->tableNo].state[i] = TOPPING_ON_CAKE;
                    HuSndSePanSet(HuAudFXPlay((cakeFactory_TableTopping[belt->tableNo] == TOPPING_STRAWBERRY) ? 547 : 548), pan[belt->tableNo]);
                }
                Hu3DModelPosSet(cakeFactory_Tables[belt->tableNo].model[i], 0.0f, belt->fallY, belt->z[TOPPING_MODEL + i]);
                break;
            case TOPPING_ON_CAKE:
                if (plate->state == PLATE_DOWN) {
                    Hu3DModelPosSet(cakeFactory_Tables[belt->tableNo].model[i], 0.0f, belt->y[TOPPING_MODEL + i] + plate->y, belt->z[TOPPING_MODEL + i]);
                    if (belt->y[TOPPING_MODEL + i] + plate->y < -80.0f) {
                        Hu3DModelAttrChange(cakeFactory_Tables[belt->tableNo].model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    }
                }
                if (plate->state == PLATE_CHANGE) {
                    Hu3DModelAttrChange(cakeFactory_Tables[belt->tableNo].model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelPosSet(cakeFactory_Tables[belt->tableNo].model[i], cakeFactory_PlayerSetup[cakeFactory_PlayerTable[belt->tableNo]].pos.x, 50.0f, cakeFactory_BeltSetup[belt->tableNo].z);
                    cakeFactory_Tables[belt->tableNo].state[i] = TOPPING_NONE;
                }
                break;
        }
    }
    if (speed > 0.0f) {
        if (obj->trans.x >= 48.0f) {
            obj->trans.x = 0.0f;
        }
    } else if (obj->trans.x <= 0.0f) {
        obj->trans.x = 48.0f;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Sets up the belt of the first table.
void cakeFactory_Belt1Init(omObjData *obj) {
    cakeFactory_BeltInit(obj, 0);
    obj->func = cakeFactory_BeltMain;
}

// Sets up the belt of the second table.
void cakeFactory_Belt2Init(omObjData *obj) {
    cakeFactory_BeltInit(obj, 1);
    obj->func = cakeFactory_BeltMain;
}

// Sets up the belt of the third table.
void cakeFactory_Belt3Init(omObjData *obj) {
    cakeFactory_BeltInit(obj, 2);
    obj->func = cakeFactory_BeltMain;
}

// Sets up the belt of the fourth table.
void cakeFactory_Belt4Init(omObjData *obj) {
    cakeFactory_BeltInit(obj, 3);
    obj->func = cakeFactory_BeltMain;
}

// Moves the pattern of the belts.
void cakeFactory_BeltTexScroll(void) {
    s32 i;

    if (omPauseChk() + omAllPauseF == 0) {
        for (i = 0; i < PLAYER_NUM; i++) {
            cakeFactory_BeltScroll[i] -= cakeFactory_BeltSpeed[i] * 0.64f;
        }
    }
    for (i = 0; i < PLAYER_NUM; i++) {
        Hu3DModelTexScrollSet(cakeFactory_BeltObjs[i]->model[0], cakeFactory_BeltScroll[i], 0.0f, 32, 64);
    }
}

// Rules of the game: clock, speed, end and winner.
void cakeFactory_GameMain(omObjData *obj) {
    s32 team[PLAYER_NUM] = { 0, 0, 1, 1 };
    s16 motion[2] = { 6, 7 };
    CakePlate *plate0 = cakeFactory_PlateObjs[team[0]]->data;
    CakePlate *plate1 = cakeFactory_PlateObjs[team[2]]->data;
    s32 i;
    s16 pitch;
    s8 vol;

    cakeFactory_SecondTimer--;
    if (cakeFactory_SecondTimer == 0) {
        cakeFactory_SecondTimer = 30;
        if (cakeFactory_TimeLeft > 0) {
            cakeFactory_TimeLeft--;
        }
    }
    switch (cakeFactory_Phase) {
        case GAME_WAIT:
            break;
        case GAME_START:
            for (i = 0; i < PLAYER_NUM; i++) {
                cakeFactory_IsMotionStart[i] = TRUE;
                cakeFactory_PlayerState[i] = PLAYER_IDLE;
            }
            cakeFactory_Phase = GAME_MAIN;
            break;
        case GAME_MAIN:
            GMesTimerValueSet(cakeFactory_TimeLeft);
            if (cakeFactory_SpeedLevel >= 5) {
                GMesTimerEnd();
                HuAudFXFadeOutAll(90);
                HuAudSeqFadeOut(40);
                GMesCreate(GMES_MES_FINISH_A);
                cakeFactory_Phase = GAME_FINISH;
            }
            if (cakeFactory_TimeLeft == 22) {
                cakeFactory_SpeedTimer = cakeFactory_SpeedTime = 30.0f;
                cakeFactory_SpeedLevel = 2;
            }
            if (cakeFactory_TimeLeft == 14) {
                cakeFactory_SpeedTimer = cakeFactory_SpeedTime = 30.0f;
                cakeFactory_SpeedLevel = 3;
            }
            if (cakeFactory_TimeLeft == 7) {
                cakeFactory_SpeedTimer = cakeFactory_SpeedTime = 30.0f;
                cakeFactory_SpeedLevel = 4;
            }
            if (cakeFactory_TimeLeft == 0 && cakeFactory_SpeedLevel == 4) {
                cakeFactory_SpeedTimer = cakeFactory_SpeedTime = 60.0f;
                cakeFactory_SpeedLevel = 5;
            }
            break;
        case GAME_FINISH:
            if (GMesStatGet() == 2) {
                cakeFactory_EndTimer = 180;
                cakeFactory_Phase = GAME_PLAYER_STOP;
            }
            break;
        case GAME_PLAYER_STOP: {
            u8 isMoving;

            cakeFactory_EndTimer--;
            isMoving = FALSE;
            for (i = 0; i < PLAYER_NUM; i++) {
                if (cakeFactory_PlayerState[i] != PLAYER_STOP_WAIT) {
                    isMoving = TRUE;
                }
            }
            if (!isMoving) {
                cakeFactory_EndTimer = 0;
                if (cakeFactory_IsCoaster == TRUE) {
                    cakeFactory_EndTimer = 75;
                    cakeFactory_Phase = GAME_COASTER_WIN;
                } else {
                    cakeFactory_EndTimer = 30;
                    cakeFactory_Phase = GAME_WIN;
                }
            } else if (cakeFactory_EndTimer == 0) {
                for (i = 0; i < PLAYER_NUM; i++) {
                    cakeFactory_PlayerState[i] = PLAYER_STOP_WAIT;
                    cakeFactory_IsMotionStart[i] = TRUE;
                }
                cakeFactory_EndTimer = 0;
                if (cakeFactory_IsCoaster == TRUE) {
                    cakeFactory_Phase = GAME_COASTER_WIN;
                } else {
                    cakeFactory_Phase = GAME_WIN;
                }
            }
            break;
        }
        case GAME_WIN: {
            u8 isDraw;
            s32 winner1, winner2;

            plate0 = cakeFactory_PlateObjs[team[0]]->data;
            plate1 = cakeFactory_PlateObjs[team[2]]->data;
            isDraw = FALSE;
            winner2 = -1;
            winner1 = -1;
            if (plate0->score > plate1->score) {
                cakeFactory_IsLoser[cakeFactory_TablePlayer[0]] = 0;
                cakeFactory_IsLoser[cakeFactory_TablePlayer[1]] = 0;
                winner1 = cakeFactory_TablePlayer[0];
                winner2 = cakeFactory_TablePlayer[1];
            } else if (plate0->score < plate1->score) {
                cakeFactory_IsLoser[cakeFactory_TablePlayer[2]] = 0;
                cakeFactory_IsLoser[cakeFactory_TablePlayer[3]] = 0;
                winner1 = cakeFactory_TablePlayer[2];
                winner2 = cakeFactory_TablePlayer[3];
            } else {
                isDraw = TRUE;
            }
            for (i = 0; i < PLAYER_NUM; i++) {
                if (cakeFactory_IsLoser[i] == 0) {
                    gPlayers[i].coins_mg_bonus += 10;
                    CharVoicePlay(cakeFactory_WinVoice[i]);
                }
                MgPlayerObjs[i]->rot.y = 0.0f;
                Hu3DMotionCopy(MgPlayerObjs[i]->model[0], MgPlayerObjs[i]->motion[motion[cakeFactory_IsLoser[i]]]);
            }
            if (isDraw) {
                GMesCreate(GMES_MES_DRAW);
                PlayMusic(87);
                cakeFactory_EndTimer = 120;
            } else {
                GMesCreate(GMES_MES_WINNERS_2, gPlayers[winner1].character, gPlayers[winner2].character);
                PlayMusic(82);
                cakeFactory_EndTimer = 168;
            }
            cakeFactory_Phase = GAME_END;
            break;
        }
        case GAME_WIN_WAIT:
            if (GMesStatGet() == 2) {
                cakeFactory_EndTimer = 90;
                cakeFactory_Phase = GAME_END;
            }
            break;
        case GAME_COASTER_WIN:
            plate0 = cakeFactory_PlateObjs[team[0]]->data;
            plate1 = cakeFactory_PlateObjs[team[2]]->data;
            if (plate0->score > plate1->score) {
                cakeFactory_IsLoser[cakeFactory_TablePlayer[0]] = 0;
                cakeFactory_IsLoser[cakeFactory_TablePlayer[1]] = 0;
            } else if (plate0->score < plate1->score) {
                cakeFactory_IsLoser[cakeFactory_TablePlayer[2]] = 0;
                cakeFactory_IsLoser[cakeFactory_TablePlayer[3]] = 0;
            }
            for (i = 0; i < PLAYER_NUM; i++) {
                if (cakeFactory_IsLoser[i] == 0) {
                    gPlayers[i].coins_mg_bonus += 10;
                }
            }
            cakeFactory_EndTimer = 15;
            cakeFactory_Phase = GAME_END;
            break;
        case GAME_END:
            if (--cakeFactory_EndTimer < 0) {
                InitFadeOut(0, 20);
                cakeFactory_Phase = GAME_LEAVE;
            }
            break;
        case GAME_LEAVE:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
            }
            break;
    }
    cakeFactory_StrawberryGap = rand8() & 1;
    cakeFactory_CreamGap = rand8() & 1;
    if (plate0->score < 10) {
        u8 num = plate0->score;

        SprBankSet(cakeFactory_ScoreDigitSprite, 0, num);
    } else {
        SprAttrReset(cakeFactory_ScoreDigitSprite, 1, HUSPR_ATTR_DISPOFF);
        SprBankSet(cakeFactory_ScoreDigitSprite, 0, plate0->score / 10);
        SprBankSet(cakeFactory_ScoreDigitSprite, 1, plate0->score % 10);
    }
    if (plate1->score < 10) {
        u8 num = plate1->score;

        SprBankSet(cakeFactory_ScoreDigitSprite, 2, num);
    } else {
        SprAttrReset(cakeFactory_ScoreDigitSprite, 3, HUSPR_ATTR_DISPOFF);
        SprBankSet(cakeFactory_ScoreDigitSprite, 2, plate1->score / 10);
        SprBankSet(cakeFactory_ScoreDigitSprite, 3, plate1->score % 10);
    }
    if (plate0->angle > 0.0f) {
        plate0->angle += 20.0f;
        if (plate0->angle > 180.0f) {
            plate0->angle = 0.0f;
        }
        plate0->scale = sindf(plate0->angle) / 2.0f + 1.0f;
    } else {
        plate0->scale = 1.0f;
        plate0->angle = 0.0f;
    }
    SprScaleSet(cakeFactory_Icon1Sprite, 0, plate0->scale, plate0->scale);
    if (plate1->angle != 0.0f) {
        plate1->angle += 20.0f;
        if (plate1->angle > 180.0f) {
            plate1->angle = 0.0f;
        }
        plate1->scale = sindf(plate1->angle) / 2.0f + 1.0f;
    } else {
        plate1->scale = 1.0f;
        plate1->angle = 0.0f;
    }
    SprScaleSet(cakeFactory_Icon2Sprite, 0, plate1->scale, plate1->scale);
    pitch = (s16)plate0->speed * 150;
    if (pitch > 300) {
        pitch = 300;
    }
    if (pitch <= 0) {
        pitch = 0;
        vol = 0;
    } else {
        vol = 127;
    }
    HuAudFXVolSet(cakeFactory_BeltSound[0], vol);
    HuAudFXPitchSet(cakeFactory_BeltSound[0], pitch);
    pitch = plate1->speed * 150.0f;
    if (pitch > 300) {
        pitch = 300;
    }
    if (pitch <= 0) {
        pitch = 0;
        vol = 0;
    } else {
        vol = 127;
    }
    HuAudFXVolSet(cakeFactory_BeltSound[1], vol);
    HuAudFXPitchSet(cakeFactory_BeltSound[1], pitch);
    if (cakeFactory_SpeedTimer != 0.0f) {
        cakeFactory_SpeedTimer -= 1.0f;
    }
}

// Shows the start text and waits until it is gone.
void cakeFactory_StartWait(omObjData *obj) {
    if (cakeFactory_StartTimer != 0) {
        cakeFactory_StartTimer--;
        if (cakeFactory_StartTimer == 0) {
            GMesCreate(GMES_MES_START_A);
        }
        if (cakeFactory_StartTimer == 55) {
            PlayMusic(33);
        }
    }
    if (GMesStatGet() == 2) {
        GMesCreate(GMES_MES_TIMER, cakeFactory_TimeLeft, 160, 28);
        cakeFactory_Phase = GAME_START;
        obj->func = cakeFactory_GameMain;
    }
}

// Sets the clock and adds the object of the rules.
void cakeFactory_RuleCreate(void) {
    cakeFactory_TimeLeft = 30;
    cakeFactory_SecondTimer = 30;
    cakeFactory_StartTimer = 60;
    cakeFactory_SpeedLevel = 1;
    omAddObj(0, 0, 0, -1, cakeFactory_StartWait);
}

// Loads the background and the displays of the score.
void cakeFactory_ScreenCreate(void) {
    u16 esp[8];
    s16 anim;
    s32 i;
    void *data;

    cakeFactory_BackSprite = SprCreate(espFileLoad(0x2E0005), 5);
    for (i = 0; i < 4; i++) {
        esp[i] = InitEspriteSlot(cakeFactory_BackSprite, 0, 1);
        espAttrSet(esp[i], 0x4008);
        espPosSet(esp[i], i * 80 + 40, 120);
        espDispOn(esp[i]);
        espScaleSet(esp[i], 1.0f, 1.0f);
    }
    cakeFactory_Icon1Sprite = SprCreate(1, 5);
    data = DataRead(0x2E0007);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(cakeFactory_Icon1Sprite, 0, anim, 0);
    SprPosSet(cakeFactory_Icon1Sprite, 0, cakeFactory_Icon1X, cakeFactory_DisplayY[0]);
    SprAttrReset(cakeFactory_Icon1Sprite, 0, 0xFFFF);
    SprAttrSet(cakeFactory_Icon1Sprite, 0, HUSPR_ATTR_BILERP);
    SprPrioSet(cakeFactory_Icon1Sprite, 0, 0x7000);
    cakeFactory_Icon2Sprite = SprCreate(1, 5);
    data = DataRead(0x2E0006);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(cakeFactory_Icon2Sprite, 0, anim, 0);
    SprPosSet(cakeFactory_Icon2Sprite, 0, cakeFactory_Icon2X, cakeFactory_DisplayY[2]);
    SprAttrReset(cakeFactory_Icon2Sprite, 0, 0xFFFF);
    SprAttrSet(cakeFactory_Icon2Sprite, 0, HUSPR_ATTR_BILERP);
    SprPrioSet(cakeFactory_Icon2Sprite, 0, 0x7000);
    data = DataRead(0x170010);
    anim = SprAnimRead(data);
    DataClose(data);
    cakeFactory_TimesSprite = SprCreate(2, 0);
    for (i = 0; i < TEAM_NUM; i++) {
        SprAnimSet(cakeFactory_TimesSprite, i, anim, 0);
        SprPosSet(cakeFactory_TimesSprite, i, cakeFactory_ScoreX[i], cakeFactory_ScoreY[i]);
        SprScaleSet(cakeFactory_TimesSprite, i, 1.0f, 1.0f);
        HuSprAlphaSet(cakeFactory_TimesSprite, i, 0x100);
        SprAttrSet(cakeFactory_TimesSprite, i, HUSPR_ATTR_XLU);
        HuSprAnmModeSet(cakeFactory_TimesSprite, i, HUSPR_ANM_STOP);
    }
    data = DataRead(0x43);
    anim = SprAnimRead(data);
    DataClose(data);
    cakeFactory_ScoreDigitSprite = SprCreate(4, 0);
    for (i = 0; i < 4; i++) {
        SprAnimSet(cakeFactory_ScoreDigitSprite, i, anim, 0);
        SprPosSet(cakeFactory_ScoreDigitSprite, i, cakeFactory_ScoreDigitX[i], cakeFactory_DisplayY[i]);
        SprScaleSet(cakeFactory_ScoreDigitSprite, i, 1.0f, 1.0f);
        HuSprAlphaSet(cakeFactory_ScoreDigitSprite, i, 0x100);
        SprAttrSet(cakeFactory_ScoreDigitSprite, i, HUSPR_ATTR_XLU);
        HuSprAnmModeSet(cakeFactory_ScoreDigitSprite, i, HUSPR_ANM_STOP);
    }
    SprAttrSet(cakeFactory_ScoreDigitSprite, 1, HUSPR_ATTR_DISPOFF);
    SprAttrSet(cakeFactory_ScoreDigitSprite, 3, HUSPR_ATTR_DISPOFF);
    cakeFactory_PlateCreate();
}

// Puts toppings on a cake and takes a finished or wrong cake away.
void cakeFactory_PlateMain(omObjData *obj) {
    f32 downSpeed[] = { 10.0f, 10.0f, 12.0f, 14.0f, 14.0f, 14.0f };
    f32 upSpeed[] = { 8.0f, 8.0f, 9.0f, 10.0f, 11.0f, 11.0f, 10.0f };
    s32 goodTime[] = { 15, 15, 8, 2, 5, 2 };
    s32 badTime[] = { 30, 30, 20, 10, 10, 2 };
    CakePlate *plate = obj->data;
    s32 num;
    s32 result;

    switch (plate->state) {
        case PLATE_MAIN:
            num = plate->toppingNum;
            result = 0;
            if (num == 0) {
                if (plate->request[0] & TOPPING_STRAWBERRY) {
                    plate->request[0] &= ~TOPPING_STRAWBERRY;
                    plate->topping[num] = TOPPING_STRAWBERRY;
                    num = 1;
                } else if (plate->request[0] & TOPPING_CREAM) {
                    if (num == 0) {
                        plate->request[0] &= ~TOPPING_CREAM;
                        plate->topping[num] = TOPPING_CREAM;
                        result = 1;
                        num = 1;
                    }
                }
            } else {
                if (plate->request[0] & TOPPING_CREAM) {
                    plate->topping[num] = TOPPING_CREAM;
                    plate->request[0] &= ~TOPPING_CREAM;
                    num = 2;
                    result = 2;
                } else if (plate->request[0] & TOPPING_STRAWBERRY) {
                    if (result == 0) {
                        plate->topping[num] = TOPPING_STRAWBERRY;
                        plate->request[0] &= ~TOPPING_STRAWBERRY;
                        num = 2;
                        result = 1;
                    }
                }
            }
            plate->toppingNum = num;
            if (result == 2) {
                plate->timer = goodTime[cakeFactory_SpeedLevel];
                plate->state = PLATE_GOOD;
            } else if (result == 1) {
                plate->timer = badTime[cakeFactory_SpeedLevel];
                plate->state = PLATE_BAD;
            }
            break;
        case PLATE_GOOD:
            if (!plate->isFalling) {
                plate->timer--;
            }
            plate->isFalling = FALSE;
            if (plate->timer == 0) {
                HuAudFXPlay(549);
                HuAudFXPlay(550);
                plate->result = 1;
                plate->state = PLATE_DOWN;
                plate->score++;
                plate->angle = 1.0f;
            }
            break;
        case PLATE_BAD:
            if (!plate->isFalling) {
                plate->timer--;
            }
            plate->isFalling = FALSE;
            if (plate->timer == 0) {
                plate->angle = 0.0f;
                HuAudFXPlay(553);
                HuAudFXPlay(549);
                plate->result = 2;
                plate->state = PLATE_DOWN;
            }
            break;
        case PLATE_DOWN:
            obj->trans.y = plate->y;
            if (plate->y < -80.0f) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            if (plate->y <= -160.0f) {
                plate->state = PLATE_CHANGE;
            }
            if (plate->y > -160.0f) {
                plate->y -= downSpeed[cakeFactory_SpeedLevel];
            }
            break;
        case PLATE_CHANGE:
            plate->y = -80.0f;
            plate->state = PLATE_UP;
            plate->toppingNum = 0;
            plate->topping[0] = 0;
            plate->topping[1] = 0;
            break;
        case PLATE_UP:
            obj->trans.y = plate->y;
            if (plate->y > -80.0f) {
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            }
            if (plate->y >= -10.0f) {
                plate->y = -10.0f;
                plate->toppingNum = 0;
                plate->state = PLATE_MAIN;
            }
            if (plate->y <= -10.0f) {
                plate->y += upSpeed[cakeFactory_SpeedLevel];
            }
            break;
        case 6:
            break;
    }
}

// Loads the cake of the first team.
void cakeFactory_Plate1Init(omObjData *obj) {
    CakePlate *plate;
    s32 i;

    plate = obj->data = HuMemAllocTag(sizeof(CakePlate), OM_OBJ_TAG);
    plate->scale = 1.0f;
    plate->angle = 0.0f;
    plate->y = 0.0f;
    plate->toppingNum = 0;
    plate->state = PLATE_MAIN;
    plate->result = 0;
    plate->score = 0;
    plate->isFalling = FALSE;
    for (i = 0; i < 2; i++) {
        plate->topping[i] = 0;
        plate->request[i] = 0;
        plate->unk10[i] = 0;
    }
    obj->model[0] = ModelRead3(0x2E0004, 0x689);
    obj->trans.x = 0.0f;
    obj->trans.y = -10.0f;
    obj->trans.z = cakeFactory_PlayerSetup[0].pos.z;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.3f;
    Hu3DModelAttrChange(obj->model[0], 0x40000000, 0x40000000);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->func = cakeFactory_PlateMain;
}

// Loads the cake of the second team.
void cakeFactory_Plate2Init(omObjData *obj) {
    CakePlate *plate;
    s32 i;

    plate = obj->data = HuMemAllocTag(sizeof(CakePlate), OM_OBJ_TAG);
    plate->scale = 1.0f;
    plate->angle = 0.0f;
    plate->y = 0.0f;
    plate->toppingNum = 0;
    plate->state = PLATE_MAIN;
    plate->result = 0;
    plate->score = 0;
    plate->isFalling = FALSE;
    for (i = 0; i < 2; i++) {
        plate->topping[i] = 0;
        plate->request[i] = 0;
        plate->unk10[i] = 0;
    }
    obj->model[0] = ModelRead3(0x2E0004, 0x689);
    obj->trans.x = 0.0f;
    obj->trans.y = -10.0f;
    obj->trans.z = cakeFactory_PlayerSetup[2].pos.z;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.3f;
    Hu3DModelAttrChange(obj->model[0], 0x40000000, 0x40000000);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->func = cakeFactory_PlateMain;
}

// Adds the cakes of both teams.
void cakeFactory_PlateCreate(void) {
    cakeFactory_PlateObjs[0] = omAddObj(1, 4, 0, -1, cakeFactory_Plate1Init);
    cakeFactory_PlateObjs[1] = omAddObj(1, 4, 0, -1, cakeFactory_Plate2Init);
}

// A computer player decides when to press the button.
void cakeFactory_ComMain(s32 playerNo) {
    s32 team[PLAYER_NUM] = { 0, 0, 1, 1 };
    s32 pickRate[] = { 3, 5, 5, 50 };
    s32 placeRate[] = { 30, 25, 18, 5 };
    s32 waitRate[] = { 100, 120, 160, 200 };
    u8 partner[PLAYER_NUM] = { 1, 0, 3, 2 };
    s32 tableNo = cakeFactory_PlayerTable[playerNo];
    CakePlate *plate = cakeFactory_PlateObjs[team[tableNo]]->data;
    s32 level;
    s8 isHold;

    switch (cakeFactory_ComLevel[playerNo]) {
        case 0:
            level = 0;
            break;
        case 1:
            level = 1;
            break;
        case 2:
            level = 2;
            break;
        case 3:
            level = 3;
            break;
    }
    switch (cakeFactory_PlayerState[playerNo]) {
        case PLAYER_READY:
            if (cakeFactory_Tables[tableNo].hit & TABLE_HIT_COM) {
                if (rand8() % (pickRate[level] + 1) != 0) {
                    cakeFactory_PadPress[playerNo] |= A_BUTTON;
                }
            }
            break;
        case PLAYER_HOLD:
            cakeFactory_PadHold[playerNo] |= A_BUTTON;
            if (cakeFactory_TableTopping[tableNo] == TOPPING_STRAWBERRY) {
                if (plate->toppingNum != 0) {
                    if (cakeFactory_PlayerState[cakeFactory_PlayerTable[partner[playerNo]]] == PLAYER_PLACE_WAIT) {
                        isHold = rand8() % (placeRate[level] + 1);
                    } else if (cakeFactory_PlayerState[cakeFactory_PlayerTable[partner[playerNo]]] == PLAYER_HOLD || cakeFactory_PlayerState[cakeFactory_PlayerTable[partner[playerNo]]] == PLAYER_READY) {
                        isHold = rand8() % (waitRate[level] + 1);
                    } else {
                        isHold = TRUE;
                    }
                } else {
                    isHold = FALSE;
                }
            } else {
                if (plate->toppingNum == 0) {
                    if (cakeFactory_PlayerState[cakeFactory_PlayerTable[partner[playerNo]]] == PLAYER_MISS) {
                        isHold = rand8() % (pickRate[level] + 1);
                    } else if (cakeFactory_PlayerState[cakeFactory_PlayerTable[partner[playerNo]]] == PLAYER_HOLD || cakeFactory_PlayerState[cakeFactory_PlayerTable[partner[playerNo]]] == PLAYER_READY) {
                        isHold = rand8() % (waitRate[level] + 1);
                    } else {
                        isHold = TRUE;
                    }
                } else {
                    isHold = (rand8() % (pickRate[level] + 1) == 0);
                }
            }
            if (!isHold) {
                cakeFactory_PadHold[playerNo] &= ~A_BUTTON;
                cakeFactory_ReleaseTimer[playerNo] = 10;
                cakeFactory_HoldFlags[playerNo] &= ~1;
            }
            break;
    }
    if (cakeFactory_ComWait[playerNo] != 0) {
        cakeFactory_ComWait[playerNo]--;
    }
}

// Reads the button of a player; a computer player gets its own.
void cakeFactory_PlayerPadRead(s32 playerNo) {
    cakeFactory_PadHold[playerNo] = 0;
    cakeFactory_PadPress[playerNo] = 0;
    if (cakeFactory_IsHuman[playerNo] == TRUE) {
        cakeFactory_PadHold[playerNo] = HuPadBtn[gPlayers[playerNo].port];
        cakeFactory_PadPress[playerNo] = HuPadBtnDown[gPlayers[playerNo].port];
    } else {
        cakeFactory_ComMain(playerNo);
    }
    if (cakeFactory_PadPress[playerNo] & A_BUTTON) {
        if (!(cakeFactory_HoldFlags[playerNo] & 1)) {
            if (cakeFactory_PlayerState[playerNo] == PLAYER_READY) {
                cakeFactory_IsMotionStart[playerNo] = TRUE;
                cakeFactory_PlayerState[playerNo] = PLAYER_PICK;
            }
        }
    }
    if (cakeFactory_PadHold[playerNo] & A_BUTTON) {
        cakeFactory_HoldFlags[playerNo] |= 1;
    } else {
        cakeFactory_HoldFlags[playerNo] &= ~1;
    }
}

// A player picks a topping and puts it on the cake.
void cakeFactory_PlayerMain(omObjData *obj) {
    s32 team[PLAYER_NUM] = { 0, 0, 1, 1 };
    s32 missTime[] = { 30, 20, 15, 10, 5 };
    s32 pan[PLAYER_NUM] = { 0x20, 0x60, 0x20, 0x60 };
    CakePlayer *player = obj->data;
    s32 playerNo = player->playerNo;
    s32 tableNo = cakeFactory_PlayerTable[playerNo];
    CakePlate *plate = cakeFactory_PlateObjs[team[tableNo]]->data;
    f32 time;
    f32 timeMax;

    if (cakeFactory_TimeLeft > 0) {
        cakeFactory_PlayerPadRead(playerNo);
    } else {
        cakeFactory_HoldFlags[playerNo] &= ~1;
    }
    time = Hu3DMotionTimeGet(obj->model[0]);
    timeMax = Hu3DModelMotionMaxTimeGet(obj->model[0]);
    Hu3DModelMotionGet(obj->model[0]);
    switch (cakeFactory_PlayerState[playerNo]) {
        case PLAYER_IDLE:
            if (cakeFactory_IsMotionStart[playerNo]) {
                cakeFactory_IsMotionStart[playerNo] = FALSE;
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[1]), 0, 15, 2);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_REV, 0);
            }
            if (player->timer == 0) {
                cakeFactory_PlayerState[playerNo] = PLAYER_READY;
            }
            break;
        case PLAYER_READY:
            if (cakeFactory_TimeLeft <= 0) {
                cakeFactory_IsMotionStart[playerNo] = TRUE;
                cakeFactory_PlayerState[playerNo] = PLAYER_STOP;
            }
            break;
        case PLAYER_PICK:
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, 0);
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[3]), 0, 8, 0);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, 0);
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            cakeFactory_Tables[tableNo].flags &= ~TABLE_FLAG_PICKED;
            cakeFactory_PlayerState[playerNo] = PLAYER_PICK_WAIT;
            break;
        case PLAYER_PICK_WAIT:
            if (cakeFactory_Tables[tableNo].flags & TABLE_FLAG_PICKED) {
                if (cakeFactory_Tables[tableNo].hit & TABLE_HIT_HAND) {
                    if (cakeFactory_TableTopping[tableNo] == TOPPING_STRAWBERRY) {
                        HuSndSePanSet(HuAudFXPlay(545), pan[tableNo]);
                    } else {
                        HuSndSePanSet(HuAudFXPlay(546), pan[tableNo]);
                    }
                    cakeFactory_ToppingModel[tableNo] = cakeFactory_Tables[tableNo].model[cakeFactory_Tables[tableNo].toppingNo];
                    Hu3DModelAttrChange(cakeFactory_ToppingModel[tableNo], HU3D_ATTR_DISPOFF, 0);
                    cakeFactory_Tables[tableNo].flags |= TABLE_FLAG_TAKE;
                    cakeFactory_Tables[tableNo].state[cakeFactory_Tables[tableNo].toppingNo] = TOPPING_HOLD;
                    cakeFactory_Tables[tableNo].flags |= TABLE_FLAG_HOLD;
                    cakeFactory_Tables[tableNo].takeNo = cakeFactory_Tables[tableNo].hitNo;
                    cakeFactory_ComWait[playerNo] = 120;
                    cakeFactory_PlayerState[playerNo] = PLAYER_HOLD;
                } else {
                    player->timer = 30;
                    cakeFactory_IsMotionStart[playerNo] = TRUE;
                    Hu3DMotionCopy(obj->model[0], obj->motion[5]);
                    cakeFactory_PlayerState[playerNo] = PLAYER_MISS;
                }
            }
            if (time == 24.0f) {
                cakeFactory_Tables[tableNo].flags |= TABLE_FLAG_PICKED;
            }
            break;
        case PLAYER_MISS:
            if (time == 8.0f) {
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                player->timer = missTime[cakeFactory_SpeedLevel - 1];
                cakeFactory_PlayerState[playerNo] = PLAYER_MISS_WAIT;
            }
            break;
        case PLAYER_MISS_WAIT:
            if (player->timer == 0) {
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_PAUSE, 0);
            }
            if (time == timeMax) {
                player->timer = 4;
                cakeFactory_IsMotionStart[playerNo] = TRUE;
                cakeFactory_PlayerState[playerNo] = PLAYER_IDLE;
            }
            break;
        case PLAYER_HOLD:
            if (time == timeMax) {
                cakeFactory_Tables[tableNo].flags &= ~TABLE_FLAG_HOLD;
            }
            if (cakeFactory_HoldFlags[playerNo] & 1) {
                cakeFactory_ReleaseTimer[playerNo] = 0;
            } else {
                cakeFactory_ReleaseTimer[playerNo]++;
            }
            if (cakeFactory_ReleaseTimer[playerNo] >= 3 && !(cakeFactory_Tables[tableNo].flags & TABLE_FLAG_HOLD) && plate->state == PLATE_MAIN) {
                plate->request[0] |= cakeFactory_TableTopping[tableNo];
                cakeFactory_PlayerState[playerNo] = PLAYER_REQUEST;
            }
            break;
        case PLAYER_REQUEST:
            if (!(cakeFactory_TableTopping[tableNo] & plate->request[0])) {
                cakeFactory_Tables[tableNo].flags &= ~TABLE_FLAG_HOLD;
                cakeFactory_IsMotionStart[playerNo] = TRUE;
                cakeFactory_PlayerState[playerNo] = PLAYER_PLACE;
            }
            break;
        case PLAYER_PLACE:
            if (cakeFactory_IsMotionStart[playerNo]) {
                cakeFactory_IsMotionStart[playerNo] = FALSE;
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[4]), 0, 8, 0);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, 0);
                cakeFactory_Tables[tableNo].state[cakeFactory_Tables[tableNo].toppingNo] = TOPPING_DROP;
                if (cakeFactory_Tables[tableNo].toppingNo < TOPPING_NUM - 1) {
                    cakeFactory_Tables[tableNo].toppingNo++;
                } else {
                    cakeFactory_Tables[tableNo].toppingNo = 0;
                }
                HmfModelData[obj->model[0]].motionSpeed = 2.0f;
            }
            if (time == timeMax) {
                player->timer = 4;
                HmfModelData[obj->model[0]].motionSpeed = 1.0f;
                cakeFactory_HoldFlags[playerNo] &= ~1;
                cakeFactory_IsMotionStart[playerNo] = TRUE;
                cakeFactory_PlayerState[playerNo] = PLAYER_IDLE;
            }
            break;
        case PLAYER_PLACE_WAIT:
            if (time == timeMax) {
                player->timer = 4;
                cakeFactory_HoldFlags[playerNo] &= ~1;
                cakeFactory_IsMotionStart[playerNo] = TRUE;
                cakeFactory_PlayerState[playerNo] = PLAYER_IDLE;
            }
            break;
        case PLAYER_STOP:
            if (cakeFactory_IsMotionStart[playerNo]) {
                cakeFactory_IsMotionStart[playerNo] = FALSE;
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 15, 2);
                player->timer = 15;
            }
            if (player->timer == 0) {
                cakeFactory_PlayerState[playerNo] = PLAYER_STOP_WAIT;
                cakeFactory_IsMotionStart[playerNo] = TRUE;
            }
            break;
        case PLAYER_STOP_WAIT:
            if (cakeFactory_IsMotionStart[playerNo]) {
                cakeFactory_IsMotionStart[playerNo] = FALSE;
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 15, 2);
            }
            break;
    }
    if (plate->result == 2) {
        if ((plate->toppingNum >= 2 && cakeFactory_TableTopping[tableNo] == TOPPING_STRAWBERRY) || (plate->toppingNum == 1 && cakeFactory_TableTopping[tableNo] == TOPPING_CREAM)) {
            omVibrate(playerNo, 2, 2, 20);
            plate->result = 0;
        }
    }
    if (player->timer > 0) {
        player->timer--;
    }
    if (player->unk14 > 0.0f) {
        player->unk14 -= 1.0f;
    }
}

// Loads one player.
void cakeFactory_PlayerInit(omObjData *obj) {
    // Unused in the game: never read, but the ROM fills it in.
    u8 partner[PLAYER_NUM] = { 1, 0, 3, 2 };
    // Unused in the game: never read, but the ROM fills it in.
    s32 team[PLAYER_NUM] = { 0, 0, 1, 1 };
    CakePlayer *player;
    s32 dir;

    obj->data = HuMemAllocTag(sizeof(CakePlayer), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(CakePlayer));
    player = obj->data;
    cakeFactory_PlayerInitTable = cakeFactory_PlayerTable[cakeFactory_PlayerInitNo];
    player->pos.x = cakeFactory_PlayerSetup[cakeFactory_PlayerInitTable].pos.x;
    player->pos.y = cakeFactory_PlayerSetup[cakeFactory_PlayerInitTable].pos.y;
    player->pos.z = cakeFactory_PlayerSetup[cakeFactory_PlayerInitTable].pos.z;
    player->rotY = cakeFactory_PlayerSetup[cakeFactory_PlayerInitTable].rotY;
    player->scale = cakeFactory_PlayerSetup[cakeFactory_PlayerInitTable].scale;
    player->unk14 = cakeFactory_PlayerSetup[cakeFactory_PlayerInitNo].unk14;
    player->playerNo = cakeFactory_PlayerSetup[cakeFactory_PlayerInitNo].playerNo;
    player->state = cakeFactory_PlayerSetup[cakeFactory_PlayerInitNo].state;
    player->timer = 4;
    cakeFactory_HoldFlags[cakeFactory_PlayerInitNo] = 0;
    cakeFactory_IsLoser[cakeFactory_PlayerInitNo] = 1;
    cakeFactory_ComWait[cakeFactory_PlayerInitNo] = 0;
    dir = CharFileNoTbl[(s8)gPlayers[cakeFactory_PlayerOrder[cakeFactory_PlayerInitNo]].character].motionDir;
    cakeFactory_PlayerModel[cakeFactory_PlayerInitNo] = obj->model[0] = ModelRead3(dir | CharFileNoTbl[(s8)gPlayers[cakeFactory_PlayerOrder[cakeFactory_PlayerInitNo]].character].model[1], 0x2D9);
    obj->model[1] = ModelRead2(13, 0x2D9);
    obj->work[0] = 0;
    MotionRead(obj, 0, dir);
    MotionRead(obj, 1, dir | 0x5A);
    MotionRead(obj, 3, dir | 0x49);
    MotionRead(obj, 4, dir | 0x4A);
    MotionRead(obj, 5, dir | 0x6B);
    if (!(rand8() & 1)) {
        MotionRead(obj, 6, dir | 0x50);
        MotionRead(obj, 7, dir | 0x57);
    } else {
        MotionRead(obj, 6, dir | 0x50);
        MotionRead(obj, 7, dir | 0x59);
    }
    cakeFactory_WinVoice[cakeFactory_PlayerInitNo] = dir | 0x50;
    cakeFactory_PlaceMotion[cakeFactory_PlayerInitNo] = obj->motion[3];
    obj->scale.x = player->scale;
    obj->scale.y = player->scale;
    obj->scale.z = player->scale;
    obj->trans.x = player->pos.x;
    obj->trans.y = 0.0f;
    obj->trans.z = player->pos.z;
    obj->rot.x = obj->rot.z = 0.0f;
    obj->rot.y = player->rotY;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    cakeFactory_PlayerInitNo++;
    obj->func = cakeFactory_PlayerMain;
}

// Adds the four players.
void cakeFactory_PlayerCreate(void) {
    s32 i;

    cakeFactory_PlayerInitNo = 0;
    MgPlayerNum = 0;
    for (i = 0; i < PLAYER_NUM; i++) {
        cakeFactory_PlayerPort[i] = gPlayers[i].port;
        cakeFactory_PlayerState[i] = cakeFactory_PlayerSetup[i].state;
        cakeFactory_IsMotionStart[i] = TRUE;
        MgPlayerObjs[i] = omAddObj(2, 2, 8, -1, cakeFactory_PlayerInit);
    }
}

// End of the game: the players stop, the winners cheer, coins and exit.
void cakeFactory_EndMain(omObjData *obj) {
    s32 team[PLAYER_NUM] = { 0, 0, 1, 1 };
    s16 motion[2] = { 6, 7 };
    CakePlate *plate0;
    CakePlate *plate1;
    s32 i;

    switch (cakeFactory_EndState) {
        case END_PLAYER_STOP: {
            u8 isMoving;

            cakeFactory_EndTimer--;
            isMoving = FALSE;
            for (i = 0; i < PLAYER_NUM; i++) {
                if (cakeFactory_PlayerState[i] != PLAYER_STOP_WAIT) {
                    isMoving = TRUE;
                }
            }
            if (!isMoving) {
                cakeFactory_EndTimer = 0;
                if (cakeFactory_IsCoaster == TRUE) {
                    cakeFactory_EndState = END_COASTER_WIN;
                } else {
                    cakeFactory_EndState++;
                }
            } else if (cakeFactory_EndTimer == 0) {
                for (i = 0; i < PLAYER_NUM; i++) {
                    cakeFactory_IsMotionStart[i] = TRUE;
                    cakeFactory_PlayerState[i] = PLAYER_STOP_WAIT;
                }
                cakeFactory_EndTimer = 0;
                if (cakeFactory_IsCoaster == TRUE) {
                    cakeFactory_EndState = END_COASTER_WIN;
                } else {
                    cakeFactory_EndState++;
                }
            }
            break;
        }
        case END_WIN: {
            u8 isDraw;
            s32 winner1, winner2;

            plate0 = cakeFactory_PlateObjs[team[0]]->data;
            plate1 = cakeFactory_PlateObjs[team[2]]->data;
            isDraw = FALSE;
            winner2 = -1;
            winner1 = -1;
            if (plate0->score > plate1->score) {
                cakeFactory_IsLoser[cakeFactory_TablePlayer[0]] = 0;
                cakeFactory_IsLoser[cakeFactory_TablePlayer[1]] = 0;
                winner1 = cakeFactory_TablePlayer[0];
                winner2 = cakeFactory_TablePlayer[1];
            } else if (plate0->score < plate1->score) {
                cakeFactory_IsLoser[cakeFactory_TablePlayer[2]] = 0;
                cakeFactory_IsLoser[cakeFactory_TablePlayer[3]] = 0;
                winner1 = cakeFactory_TablePlayer[2];
                winner2 = cakeFactory_TablePlayer[3];
            } else {
                isDraw = TRUE;
            }
            for (i = 0; i < PLAYER_NUM; i++) {
                if (cakeFactory_IsLoser[i] == 0) {
                    gPlayers[i].coins_mg_bonus += 10;
                    CharVoicePlay(cakeFactory_WinVoice[i]);
                }
                MgPlayerObjs[i]->rot.y = 0.0f;
                Hu3DMotionCopy(MgPlayerObjs[i]->model[0], MgPlayerObjs[i]->motion[motion[cakeFactory_IsLoser[i]]]);
            }
            if (isDraw) {
                GMesCreate(GMES_MES_DRAW);
                PlayMusic(87);
                cakeFactory_EndTimer = 120;
            } else {
                GMesCreate(GMES_MES_WINNERS_2, gPlayers[winner1].character, gPlayers[winner2].character);
                PlayMusic(82);
                cakeFactory_EndTimer = 135;
            }
            cakeFactory_EndState = END_FADE_OUT;
            break;
        }
        case END_WIN_WAIT:
            if (GMesStatGet() == 2) {
                cakeFactory_EndTimer = 90;
                cakeFactory_EndState += 2;
            }
            break;
        case END_COASTER_WIN:
            plate0 = cakeFactory_PlateObjs[team[0]]->data;
            plate1 = cakeFactory_PlateObjs[team[2]]->data;
            if (plate0->score > plate1->score) {
                cakeFactory_IsLoser[cakeFactory_TablePlayer[0]] = 0;
                cakeFactory_IsLoser[cakeFactory_TablePlayer[1]] = 0;
            } else if (plate0->score < plate1->score) {
                cakeFactory_IsLoser[cakeFactory_TablePlayer[2]] = 0;
                cakeFactory_IsLoser[cakeFactory_TablePlayer[3]] = 0;
            }
            for (i = 0; i < PLAYER_NUM; i++) {
                if (cakeFactory_IsLoser[i] == 0) {
                    gPlayers[i].coins_mg_bonus += 10;
                }
                MgPlayerObjs[i]->rot.y = 0.0f;
            }
            cakeFactory_EndTimer = 60;
            cakeFactory_EndState++;
            break;
        case END_FADE_OUT:
            if (--cakeFactory_EndTimer < 0) {
                InitFadeOut(0, 20);
                cakeFactory_EndState++;
            }
            break;
        case END_LEAVE:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
            }
            break;
    }
    if (cakeFactory_SpeedTimer != 0.0f) {
        cakeFactory_SpeedTimer -= 1.0f;
    }
}
