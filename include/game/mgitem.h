#ifndef _GAME_MGITEM_H
#define _GAME_MGITEM_H

#include "ultra64.h"
#include "game/object.h"

/* work data of an item */
typedef struct MgItemWork {
    /* 0x00 */ u8 floorFlags[0x21];
    /* 0x21 */ u8 sprites[0x13];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ u16 flags;
    /* 0x52 */ u8 type;
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ u8 active;
    /* 0x55 */ u8 sprModel;
    /* 0x56 */ s16 no;
    /* 0x58 */ f32 slip;
    /* 0x5C */ Vec slope;
    /* 0x68 */ Vec tilt;
    /* 0x74 */ f32 holdSpeedScale;
    /* 0x78 */ s32 timer;
    /* 0x7C */ s32 lifeTime;
    /* 0x80 */ omObjData *holder;
    /* 0x84 */ s32 (*callbacks[9])(omObjData *);
    /* 0xA8 */ s32 *work;
} MgItemWork; // sizeof 0xAC

#endif
