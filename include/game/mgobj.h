#ifndef _GAME_MGOBJ_H
#define _GAME_MGOBJ_H

#include "ultra64.h"
#include "game/object.h"

/* work data of a minigame object (not a player) */
typedef struct MgObjWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[1];
    /* 0x06 */ u16 flags;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[0x80];
    /* 0x98 */ f32 unk98;
    /* 0x9C */ f32 radius;
    /* 0xA0 */ f32 minX;
    /* 0xA4 */ f32 minZ;
    /* 0xA8 */ f32 maxX;
    /* 0xAC */ f32 maxZ;
    /* 0xB0 */ char unkB0[4];
} MgObjWork; // sizeof 0xB4

void func_8000BE8C_CA8C(omObjData *, f32);
void func_8000BEA4_CAA4(omObjData *, f32);
void func_8000BF24_CB24(omObjData *, f32, f32, f32, f32, f32);
void func_8000BF54_CB54(omObjData *, f32, f32, f32, f32, f32, f32);
void func_8000BF8C_CB8C(omObjData *, f32, f32);
void func_8000BFA8_CBA8(omObjData *, f32, f32, f32);
void func_8000BFF0_CBF0(omObjData *);

#endif
