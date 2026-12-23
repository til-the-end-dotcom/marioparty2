#ifndef _GAME_MGACTOR_H
#define _GAME_MGACTOR_H

#include "game/object.h"

/* object list entry of the minigames built on the same skeleton (Totem Pole Pound, Rakin' 'Em In, ...) */
typedef struct UnkActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30[4];
    /* 0x38 */ f32 unk38[4];
} UnkActor; // sizeof 0x48

/* the longer entry used by Bumper Balloon Cars, Magnet Carta and Driver's Ed */
typedef struct UnkActorCar {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s16 unk20[2];
    /* 0x24 */ s32 unk24[2];
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ f32 unk30[4][4];
    /* 0x70 */ s16 unk70[7];
    /* 0x7E */ s16 unk7E;
    /* 0x80 */ s16 unk80[4];
    /* 0x88 */ s32 unk88[4];
} UnkActorCar; // sizeof 0x98

/* Lights Out has one more word */
typedef struct UnkActorCarLight {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s16 unk24[2];
    /* 0x28 */ s32 unk28[2];
    /* 0x30 */ s32 unk30;
    /* 0x34 */ f32 unk34[4][4];
    /* 0x74 */ s16 unk74[7];
    /* 0x82 */ s16 unk82;
    /* 0x84 */ s16 unk84[4];
    /* 0x8C */ s32 unk8C[4];
} UnkActorCarLight; // sizeof 0x9C

#endif
