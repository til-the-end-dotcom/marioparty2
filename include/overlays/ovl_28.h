#ifndef _OVERLAYS_OVL_28_H
#define _OVERLAYS_OVL_28_H

#include "types.h"
#include "game/object.h"
#include "game/mgplayer.h"

/* states of a platform */
enum { PLATFORM_READY = 2, PLATFORM_SHAKE, PLATFORM_FALL };

/* kinds of platforms and other parts of the course */
enum {
    PLATFORM_WIDE,
    PLATFORM_NARROW,
    PLATFORM_SLIDE, // moves from side to side
    PLATFORM_SMALL,
    PLATFORM_BELT_BACK, // carries the players back
    PLATFORM_BELT_FORWARD,
    PLATFORM_WIDE_BELT_BACK,
    PLATFORM_WIDE_BELT_FORWARD,
    PLATFORM_GOAL, // the start, and later the goal
    PLATFORM_GROUND = 11
};

/* work[1] of a player */
enum {
    PERIL_PLAYER_WAIT,
    PERIL_PLAYER_START, // runs and jumps by itself
    PERIL_PLAYER_RUN,
    PERIL_PLAYER_JUMP, // a computer player holds the button
    PERIL_PLAYER_HOP, // a short jump
    PERIL_PLAYER_OUT,
    PERIL_PLAYER_GOAL
};

typedef struct PerilPlatform {
    /* 0x0 */ u8 state;
    /* 0x1 */ u8 type;
    /* 0x2 */ u8 timer;
    /* 0x3 */ u8 fallSpeed;
    /* 0x4 */ f32 z;
    /* 0x8 */ f32 radius;
    /* 0xC */ s8 dirX;
    /* 0xD */ char unkD[1];
    /* 0xE */ s8 belt;
    /* 0xF */ s8 isGoal;
} PerilPlatform; // sizeof 0x10

/* the platform that is closest to a player */
typedef struct PerilNearest {
    /* 0x0 */ omObjData *obj;
    /* 0x4 */ u8 type;
    /* 0x8 */ f32 dist;
    /* 0xC */ u8 platform;
} PerilNearest; // sizeof 0x10

extern s16 platformPeril_IsCoaster;
extern PerilPlatform platformPeril_Platforms[]; // state of each platform
extern PerilNearest platformPeril_Nearest[]; // the platform that is closest to each player

void platformPeril_PadClear(s32);
void platformPeril_ComInit(u16 difficulty, u8 player);
void platformPeril_ComMain(omObjData *);

#endif
