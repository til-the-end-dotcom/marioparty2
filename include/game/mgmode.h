#ifndef _GAME_MGMODE_H
#define _GAME_MGMODE_H

#include "ultra64.h"

/* screen position of the selection cursor */
typedef struct MgmodePair {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
} MgmodePair;

/* a model of a selection scene; a list ends with file -1 */
typedef struct ModelPose {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 attr;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 motAttr;
    /* 0x0C */ char unk0C[0x1C];
} ModelPose; // sizeof 0x28

/* rotates (vx, vy, vz) by a degrees around the unit vector (x, y, z) */
#define MS_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * func_800B7890_B8490(a)) + (vy) * ((x) * (y) * (1.0f - func_800B7890_B8490(a)) - (z) * func_800B83C0_B8FC0(a)) + (vz) * ((x) * (z) * (1.0f - func_800B7890_B8490(a)) + (y) * func_800B83C0_B8FC0(a)))
#define MS_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - func_800B7890_B8490(a)) + (z) * func_800B83C0_B8FC0(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * func_800B7890_B8490(a)) + (vz) * ((y) * (z) * (1.0f - func_800B7890_B8490(a)) - (x) * func_800B83C0_B8FC0(a)))
#define MS_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - func_800B7890_B8490(a)) - (y) * func_800B83C0_B8FC0(a)) + (vy) * ((y) * (z) * (1.0f - func_800B7890_B8490(a)) + (x) * func_800B83C0_B8FC0(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * func_800B7890_B8490(a)))

#endif
