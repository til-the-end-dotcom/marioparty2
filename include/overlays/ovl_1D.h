#ifndef _OVERLAYS_OVL_1D_H
#define _OVERLAYS_OVL_1D_H

#include "game/mgsetup.h"
#include "game/object.h"

typedef struct HockeyRect {
    /* 0x00 */ f32 minX;
    /* 0x04 */ f32 maxX;
    /* 0x08 */ f32 minZ;
    /* 0x0C */ f32 maxZ;
} HockeyRect;

typedef struct HockeyEdge {
    /* 0x00 */ Vec start;
    /* 0x0C */ Vec end;
    /* 0x18 */ s32 paddle;
} HockeyEdge; // sizeof 0x1C

/* work of the paddles (0-3), the puck (4) and its two shadows (5, 6) */
typedef struct HockeyWork {
    /* 0x00 */ omObjData *target;
    /* 0x04 */ s32 goal;
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 hit;
    /* 0x10 */ s16 timer;
    /* 0x12 */ s8 score[2];
    /* 0x14 */ Vec pos;
    /* 0x20 */ Vec prevPos;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ Vec dir;
    /* 0x3C */ f32 speed;
    /* 0x40 */ f32 rotSpeed;
} HockeyWork; // sizeof 0x44

#endif
