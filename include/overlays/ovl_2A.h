#ifndef _OVL_2A_H
#define _OVL_2A_H

#include "common.h"
#include "game/object.h"

/* bumperBalls_Stage: the three stages */
enum { BALL_STAGE_LAVA, BALL_STAGE_ICE, BALL_STAGE_WATER };

/* bumperBalls_Phase: phases of the game */
enum { BALL_GAME_INTRO, BALL_GAME_PLAY, BALL_GAME_END };

/* states of a player */
enum {
    BALL_STAND,
    BALL_WALK,
    BALL_RUN,
    BALL_FALL, // falls into the water
    BALL_OUT,
    BALL_CAUGHT, // the fish carries the player away
    BALL_LEFT_OVER // still on the stage at the end
};

/* what a computer player does */
enum {
    BALL_COM_NONE,
    BALL_COM_PUSH_EDGE, // rolls against the player nearest to the edge
    BALL_COM_WAIT,
    BALL_COM_PUSH_TARGET, // rolls against one player
    BALL_COM_AVOID // rolls into a direction without other players
};

/* surface of the stage below a player */
#define SURFACE_ROUGH 0x200
#define SURFACE_SLOW 0x900

/* work data of a player on a ball */
typedef struct BallWork {
    /* 0x00 */ u16 state;
    /* 0x02 */ s16 character;
    /* 0x04 */ u16 player;
    /* 0x08 */ f32 height;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ f32 prevRotY;
    /* 0x14 */ f32 targetRotY;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ f32 unk1C; // always 0
    /* 0x20 */ f32 radius;
    /* 0x24 */ Vec vel;
    /* 0x30 */ Vec ballRot;
    /* 0x3C */ u16 dustTimer;
    /* 0x3E */ u16 splashed;
    /* 0x40 */ u8 dust[2];
    /* 0x42 */ s16 surface;
    /* 0x44 */ Vec slope;
    /* 0x50 */ u16 cpuState;
    /* 0x52 */ u16 cpuRange;
    /* 0x54 */ u16 cpuWait;
    /* 0x56 */ u16 cpuTime;
    /* 0x58 */ u16 aimTime;
    /* 0x5A */ u16 unk5A; // only written
    /* 0x5C */ f32 angle;
    /* 0x60 */ omObjData *target;
    /* 0x64 */ u16 first;
    /* 0x66 */ u16 waitCount;
    /* 0x68 */ Vec lightPos;
    /* 0x74 */ u8 red;
    /* 0x75 */ u8 green;
    /* 0x76 */ u8 blue;
    /* 0x77 */ u8 unk77; // only written
    /* 0x78 */ u16 smokeTimer;
    /* 0x7A */ u8 smoke[4];
    /* 0x80 */ f32 smokeScale[4];
    /* 0x90 */ s32 winMotion;
    /* 0x94 */ s32 loseMotion;
} BallWork; // sizeof 0x98

void bumperBalls_PadUnused(omObjData *obj);
void bumperBalls_GameExit(s32);
void bumperBalls_WaterInit(const char *name1, const char *name2, s32 unused);
void bumperBalls_WaterMain(omObjData *obj);
void bumperBalls_LavaLightSet(omObjData *obj);

#endif
