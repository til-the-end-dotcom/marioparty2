#ifndef _GAME_MGMODE_H
#define _GAME_MGMODE_H

#include "ultra64.h"

/* screen position of the selection cursor */
typedef struct CursorPlace {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} CursorPlace;

/* a model of a selection scene; a list ends with file -1 */
typedef struct ModelPose {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 attr;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 motAttr;
    /* 0x0C */ u32 scene;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
} ModelPose; // sizeof 0x28

/* rotates (vx, vy, vz) by a degrees around the unit vector (x, y, z) */
#define MS_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define MS_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define MS_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

#endif
