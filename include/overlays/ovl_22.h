#ifndef _OVL_22_H
#define _OVL_22_H

#include "ultra64.h"
#include "common_structs.h"
#include "game/object.h"
#include "game/hmfman.h"

#define TANK_MAX 4
#define TANK_SHELL_MAX 4

/* states of the main object */
enum {
    MAIN_FADE_IN_START,
    MAIN_FADE_IN,
    MAIN_FADE_IN_WAIT,
    MAIN_START_MES,
    MAIN_PLAY,
    MAIN_WIN_WAIT,
    MAIN_FINISH_MES,
    MAIN_TIME_UP,
    MAIN_WINNER_CAMERA,
    MAIN_WINNER_MES,
    MAIN_WINNER_WAIT,
    MAIN_FADE_OUT,
    MAIN_FADE_OUT_WAIT,
    MAIN_END,
    MAIN_QUIT = 15,
    MAIN_QUIT_WAIT,
    MAIN_QUIT_END
};

/* shellShocked_Cameras[].mode: what the camera of a player does */
enum {
    TANK_CAM_INIT = 0,
    TANK_CAM_MIDDLE = 2,         // looks from the middle at the tank
    TANK_CAM_MIDDLE_TO_TANK = 3,
    TANK_CAM_AROUND = 4,         // once around the tank
    TANK_CAM_FOLLOW = 5,
    TANK_CAM_OFFSET = 6,
    TANK_CAM_CIRCLE_START = 8,
    TANK_CAM_CIRCLE = 9,
    TANK_CAM_TOP = 14,
    TANK_CAM_TO_FOLLOW = 17,
    TANK_CAM_WINNER = 20,
    TANK_CAM_WINNER_GROW = 21,   // the picture of the winner fills the screen
    TANK_CAM_WINNER_END = 22
};

/* Tank.state */
enum { TANK_DRIVE = 2, TANK_STOP, TANK_EXPLODE, TANK_EXPLODE_END };

/* TankShell.state */
enum { SHELL_RESET, SHELL_READY, SHELL_AIM, SHELL_LOB, SHELL_SHOT, SHELL_HIT, SHELL_EXPLODE };

/* result of a move */
enum { TANK_BLOCKED, TANK_MOVED = 4, TANK_SLID = 5 };

/* TankAi.mode */
enum {
    AI_WAIT = 1,
    AI_SEARCH = 8,
    AI_MOVE,
    AI_AWAY,
    AI_CHASE,
    AI_KEEP_RANGE,
    AI_DODGE = 15,
    AI_NONE
};

/* where something is, seen from a tank */
enum {
    TANK_DIR_LEFT = 6,
    TANK_DIR_RIGHT,
    TANK_DIR_FRONT = 9,
    TANK_DIR_BACK,
    TANK_DIR_WALL
};

/* a shell fired by a tank */
typedef struct TankShell {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec speed;
    /* 0x18 */ s32 state;
    /* 0x1C */ s32 isActive;
    /* 0x20 */ s32 timer;
    /* 0x24 */ s16 model;
    /* 0x26 */ s16 hitModel;
    /* 0x28 */ HmfNodeData *shadow;
} TankShell; // sizeof 0x2C

typedef struct TankExplode {
    /* 0x00 */ s16 model;
    /* 0x04 */ Vec pos;
} TankExplode; // sizeof 0x10

typedef struct Tank {
    /* 0x000 */ s32 character;
    /* 0x004 */ s32 hitTimer;
    /* 0x008 */ s32 life;
    /* 0x00C */ s32 level;
    /* 0x010 */ s32 isAlive;
    /* 0x014 */ char unk14[0xC];
    /* 0x020 */ Vec pos;
    /* 0x02C */ Vec rot;
    /* 0x038 */ Vec scale;
    /* 0x044 */ f32 unk44; // only written
    /* 0x048 */ f32 unk48; // only written
    /* 0x04C */ s32 state;
    /* 0x050 */ s32 unk50; // only written
    /* 0x054 */ s32 explodeTimer;
    /* 0x058 */ s32 stopTimer;
    /* 0x05C */ f32 barrelAngle;
    /* 0x060 */ HmfNodeData *head;
    /* 0x064 */ HmfNodeData *body;
    /* 0x068 */ HmfNodeData *barrel;
    /* 0x06C */ HmfNodeData *driver;
    /* 0x070 */ HmfNodeData *shadow;
    /* 0x074 */ char unk74[8];
    /* 0x07C */ TankShell shell[TANK_SHELL_MAX];
    /* 0x12C */ TankExplode explode;
    /* 0x13C */ char unk13C[4];
    /* 0x140 */ u16 lifeSpr;
    /* 0x142 */ s16 lifeFile;
    /* 0x144 */ s32 lifeTimer;
    /* 0x148 */ s32 isMoveSe;
    /* 0x14C */ s32 moveSeOn;
    /* 0x150 */ s32 moveSe;
} Tank; // sizeof 0x154

/* what a computer player is doing; also used as the order for its next move */
typedef struct TankAi {
    /* 0x00 */ s32 mode;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 chaseTime; // frames of the chase, never read
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10[4]; // only written
    /* 0x20 */ s32 orderedBy; // number of the computer player that had its turn when the order was given
    /* 0x24 */ s32 target;
    /* 0x28 */ s32 time;
    /* 0x2C */ union {
        s32 isForward;
        s32 side; // while it chases another tank: one of TANK_DIR_...
        f32 minRange;
    } option;
    /* 0x30 */ union {
        Vec start;
        f32 range;
    } place;
    /* 0x3C */ Vec goal;
    /* 0x48 */ char unk48[0x74];
    /* 0xBC */ s32 missNum;
    /* 0xC0 */ s32 missTarget;
    /* 0xC4 */ s32 gridX;
    /* 0xC8 */ s32 gridZ;
    /* 0xCC */ s32 stillTime;
} TankAi; // sizeof 0xD0

typedef struct TankStage {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 wallNum;
    /* 0x08 */ Vec *wallPos;
} TankStage; // sizeof 0xC

typedef struct TankStart {
    /* 0x00 */ f32 *rotY;
    /* 0x04 */ Vec *pos;
} TankStart; // sizeof 8

typedef struct TankTimer {
    /* 0x00 */ s32 time;
    /* 0x04 */ s32 frame;
} TankTimer; // sizeof 8

extern TankAi shellShocked_Coms[];
extern Tank shellShocked_Tanks[];
extern f32 shellShocked_HighRange;
extern s32 shellShocked_ComNow; // computer player that takes its turn
extern s32 shellShocked_StageNo;
extern TankStage *shellShocked_Stage;

omObjData *shellShocked_TankObjGet(s32 no);
s32 shellShocked_PhaseGet(void);
s32 shellShocked_WinnerGet(void);
s32 shellShocked_TimerGet(void);
s32 shellShocked_TeamGameCheck(void);
s32 shellShocked_CharacterGet(s32 no);
s32 shellShocked_ComLevelGet(s32 no);
s32 *shellShocked_StartPlaceShuffle(void);
void shellShocked_CameraInit(omObjData *obj);
void shellShocked_CameraModeSet(s32 no, s32 mode);
s32 shellShocked_CameraDemoCheck(s32 no);
void shellShocked_CameraShake(s32 no, s32 x, s32 y);
void shellShocked_ComInit(void);
void shellShocked_ComSeenClear(void);
void shellShocked_ComMain(s32 no);
void shellShocked_ComOrderSet(s32 no, s32, TankAi *order);
void shellShocked_ComWarn(s32 no);
void shellShocked_TankLoadEnd(omObjData *obj);
void shellShocked_StageLoad(omObjData *obj);
void shellShocked_TankInit(omObjData *obj);
s32 shellShocked_TankLifeGet(s32 no);
s32 shellShocked_TankOutCheck(s32 no);
s32 shellShocked_TankHitCheck(s32 no, Vec *pos, f32 rotY);
void shellShocked_EngineSoundOnAll(void);
void shellShocked_EngineSoundOffAll(void);
void shellShocked_EngineSoundStopAll(void);
f32 shellShocked_ShellRandom(void);

#endif
