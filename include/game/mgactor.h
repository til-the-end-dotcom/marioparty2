#ifndef _GAME_MGACTOR_H
#define _GAME_MGACTOR_H

#include "game/object.h"

/* object list entry of the minigames built on the same skeleton (Totem Pole Pound, Rakin' 'Em In, ...) */
typedef struct MgActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 sprite;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 z;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ u16 comF;
    /* 0x2E */ u16 no;
    /* 0x30 */ s16 workS[4];
    /* 0x38 */ f32 workF[4];
} MgActor; // sizeof 0x48

/* the longer entry used by Bumper Balloon Cars, Magnet Carta and Driver's Ed */
typedef struct MgCarActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 sprite;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 z;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s16 unk20[2];
    /* 0x24 */ s32 unk24[2];
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ f32 unk30[4][4];
    /* 0x70 */ u16 work[7];
    /* 0x7E */ u16 comTimer;
    /* 0x80 */ s16 workS[4];
    /* 0x88 */ f32 workF[4];
} MgCarActor; // sizeof 0x98

/* Lights Out has one more word */
typedef struct MgLightActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 sprite;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 z;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s16 pathNum[2];
    /* 0x28 */ HuMtx4F *path[2];
    /* 0x30 */ f32 reachY;
    /* 0x34 */ f32 mtx[4][4];
    /* 0x74 */ u16 work[7];
    /* 0x82 */ u16 no;
    /* 0x84 */ s16 workS[4];
    /* 0x8C */ f32 workF[4];
} MgLightActor; // sizeof 0x9C

#endif
