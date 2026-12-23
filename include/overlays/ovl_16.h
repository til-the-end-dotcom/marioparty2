#ifndef _OVERLAYS_OVL_16_H
#define _OVERLAYS_OVL_16_H

#include "game/mgsetup.h"
#include "game/object.h"

/* one node of the sprite list drawn by func_80107380 */
typedef struct RelaySprite {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 id;
    /* 0x04 */ void (*func)(struct RelaySprite *);
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec speed;
    /* 0x20 */ Vec accel;
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 alpha;
    /* 0x34 */ struct RelaySprite *next;
    /* 0x38 */ struct RelaySprite *prev;
} RelaySprite; // sizeof 0x3C

#endif
