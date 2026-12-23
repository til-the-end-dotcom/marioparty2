#ifndef _OVERLAYS_OVL_29_H
#define _OVERLAYS_OVL_29_H

#include "game/object.h"

/* object list entry of overlay 29 (Totem Pole Pound) */
typedef struct UnkActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s16 unk20[7];
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30[4];
    /* 0x38 */ s32 unk38[4];
} UnkActor; // sizeof 0x48

#endif
