#ifndef _OVERLAYS_OVL_12_H
#define _OVERLAYS_OVL_12_H

#include "game/object.h"

/* bobOmbBarrage_GameState: phases of the game */
enum {
    BARRAGE_GAME_LOAD,
    BARRAGE_GAME_FADE_IN,
    BARRAGE_GAME_READY,
    BARRAGE_GAME_CAMERA,
    BARRAGE_GAME_START,
    BARRAGE_GAME_PLAY,
    BARRAGE_GAME_STOP,
    BARRAGE_GAME_TIME_UP,
    BARRAGE_GAME_LONE_HIT,
    BARRAGE_GAME_FINISH,
    BARRAGE_GAME_WIN,
    BARRAGE_GAME_RESULT,
    BARRAGE_GAME_FADE_OUT,
    BARRAGE_GAME_LEAVE_NOW,
    BARRAGE_GAME_WAIT_DARK = 15,
    BARRAGE_GAME_LEAVE,
};

/* BarrageWork.state: what a player does */
enum {
    BARRAGE_PLAYER_IDLE,
    BARRAGE_PLAYER_WAIT_BOMB = 2,
    BARRAGE_PLAYER_STAND = 5,
    BARRAGE_PLAYER_WIN_START,
    BARRAGE_PLAYER_WIN,
    BARRAGE_PLAYER_STOP,
    BARRAGE_PLAYER_STOPPED,
    BARRAGE_PLAYER_PICK_UP,
    BARRAGE_PLAYER_LIFT,
    BARRAGE_PLAYER_HOLD,
    BARRAGE_PLAYER_AIM_START,
    BARRAGE_PLAYER_AIM,
    BARRAGE_PLAYER_THROW,
    BARRAGE_PLAYER_BURNED,
    BARRAGE_PLAYER_LONE_HIT = 18,
    BARRAGE_PLAYER_LONE_OUT,
    BARRAGE_PLAYER_WIN_DONE = 25,
};

/* BarrageBomb.state */
enum {
    BARRAGE_BOMB_OFF,
    BARRAGE_BOMB_WAIT,
    BARRAGE_BOMB_ROLL,
    BARRAGE_BOMB_LIE,
    BARRAGE_BOMB_PICKED_UP,
    BARRAGE_BOMB_HELD,
    BARRAGE_BOMB_FLY,
    BARRAGE_BOMB_BLAST,
    BARRAGE_BOMB_BLASTING,
    BARRAGE_BOMB_GONE,
    BARRAGE_BOMB_HIT,
};

/* a camera move from one point to another */
typedef struct BarrageCameraMove {
    /* 0x00 */ s32 mode;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 length;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 type;
    /* 0x14 */ Vec from;
    /* 0x20 */ Vec to;
} BarrageCameraMove; // sizeof 0x2C

/* the seconds left on the clock, and the frames left in the current second */
typedef struct BarrageClock {
    /* 0x00 */ s32 seconds;
    /* 0x04 */ s32 frames;
} BarrageClock;

typedef struct BarrageObjects {
    /* 0x00 */ omObjData *main;
    /* 0x04 */ omObjData *camera;
    /* 0x08 */ omObjData *models;
    /* 0x0C */ omObjData *players;
    /* 0x10 */ omObjData *unk10; // object that does nothing
} BarrageObjects;

/* turn of the lone player, or their jump after a hit */
typedef struct BarrageMotion {
    /* 0x00 */ s32 mode;
    /* 0x04 */ f32 angleFrom;
    /* 0x08 */ f32 angleTo;
    /* 0x0C */ s32 time;
    /* 0x10 */ s32 length;
    /* 0x14 */ f32 height;
    /* 0x18 */ f32 maxHeight;
} BarrageMotion;

typedef struct BarrageBomb {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec speed;
    /* 0x18 */ s32 time;
    /* 0x1C */ s32 fuse;
    /* 0x20 */ s32 state;
    /* 0x24 */ s16 model;
    /* 0x26 */ s16 heldModel;
    /* 0x28 */ s16 shadowModel;
    /* 0x2A */ s16 blastModel;
    /* 0x2C */ s16 smokeModel;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s16 fuseAnim;
    /* 0x38 */ char unk38[0x20];
} BarrageBomb; // sizeof 0x58

/* the part of a player that changes during the game */
typedef struct BarrageWork {
    /* 0x000 */ s32 result;
    /* 0x004 */ s32 time;
    /* 0x008 */ s32 unk08; // only written
    /* 0x00C */ s32 state;
    /* 0x010 */ s32 hitTime;
    /* 0x014 */ s32 heldBomb; // for the lone player: nonzero until hit
    /* 0x018 */ s32 newBomb;
    /* 0x01C */ union {
        BarrageBomb bombs[8];
        s16 dust[10]; // the lone player throws no bombs
    } u;
    /* 0x2DC */ s32 unk2DC[2];
} BarrageWork; // sizeof 0x2E4

/* the stick of a computer player */
typedef struct BarrageStick {
    /* 0x00 */ s32 mode;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ s32 time;
    /* 0x10 */ s32 length;
} BarrageStick;

typedef struct BarragePlayer {
    /* 0x000 */ s32 character;
    /* 0x004 */ s32 port;
    /* 0x008 */ s32 unk08;
    /* 0x00C */ s32 level;
    /* 0x010 */ s32 isComputer;
    /* 0x014 */ BarrageWork work;
    /* 0x2F8 */ Vec pos;
    /* 0x304 */ Vec speed;
    /* 0x310 */ Vec unk310;
    /* 0x31C */ f32 rotY;
    /* 0x320 */ f32 angle;
    /* 0x324 */ f32 nextAngle;
    /* 0x328 */ f32 power;
    /* 0x32C */ s32 unk32C;
    /* 0x330 */ s16 motions[12];
    /* 0x348 */ char unk348[0x24];
    /* 0x36C */ BarrageStick stick;
    /* 0x380 */ f32 comPower;
    /* 0x384 */ s32 unk384;
} BarragePlayer; // sizeof 0x388

/* the camera: fov, near, far, position, target and up vector */
extern f32 bobOmbBarrage_CameraFov;
extern f32 bobOmbBarrage_CameraNear;
extern f32 bobOmbBarrage_CameraFar;
extern Vec bobOmbBarrage_CameraPos;
extern Vec bobOmbBarrage_CameraAt;
extern Vec bobOmbBarrage_CameraUp;
extern BarrageCameraMove bobOmbBarrage_CameraMove;
extern s32 bobOmbBarrage_IntroTimer;
extern s32 bobOmbBarrage_StartWait;
extern s32 bobOmbBarrage_StartTimer;
extern s16 bobOmbBarrage_CheerSound;
extern BarrageClock bobOmbBarrage_Clock; // the time that is left
extern s32 bobOmbBarrage_WaitTime;
extern s32 bobOmbBarrage_IsCoaster;
extern f32 bobOmbBarrage_WaterScrollX;
extern f32 bobOmbBarrage_WaterScrollY;
extern s32 bobOmbBarrage_DustTimer;
extern s32 bobOmbBarrage_DustNo;
extern f32 bobOmbBarrage_FuseAngle;
extern s32 bobOmbBarrage_PlayerOrder[4]; // player number for each place in the order
extern BarragePlayer *bobOmbBarrage_CurPlayer; // the player that is worked on
extern BarrageMotion bobOmbBarrage_LoneMotion; // turn or jump of the lone player
extern s32 bobOmbBarrage_GameState; // state of the rules
extern BarragePlayer bobOmbBarrage_Players[4]; // the four players
extern s32 bobOmbBarrage_CurPlayerNo; // number of the current player: 0 is the lone player
extern s32 bobOmbBarrage_ReadyTimer;
extern BarrageObjects bobOmbBarrage_Objects; // the objects of the minigame

omObjData *bobOmbBarrage_CameraCreate(void);
void bobOmbBarrage_CameraMoveStart(Vec *from, Vec *to, s32 length, s32 type);
void bobOmbBarrage_CameraMoveClear(void);
void bobOmbBarrage_ObjectsCreate(void);
s32 bobOmbBarrage_ClockGet(void);
omObjData *bobOmbBarrage_ModelsCreate(void);
omObjData *bobOmbBarrage_EmptyCreate(void);
omObjData *bobOmbBarrage_PlayersCreate(void);
void bobOmbBarrage_LoneWin(void);
void bobOmbBarrage_TeamWin(void);
void bobOmbBarrage_GameStop(void);
s32 bobOmbBarrage_PlayerNoGet(s32 index);

#endif
