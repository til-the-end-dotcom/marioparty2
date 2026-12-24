#ifndef _GAME_CAREFFECT_H
#define _GAME_CAREFFECT_H

#include "common_structs.h"
#include "types.h"

/* a sprite effect of the car minigames, such as smoke; an object holds up to 20 of them */
typedef struct CarEffect {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 alpha;
    /* 0x08 */ Vec pos;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 velY;
    /* 0x1C */ s16 sprite;
    /* 0x1E */ u8 owner;
} CarEffect; // sizeof 0x20

typedef struct CarEffectWork {
    /* 0x000 */ CarEffect effect[20];
    /* 0x280 */ u8 mode[20];
} CarEffectWork; // sizeof 0x294

extern HmfSprModel *HmfSprData;

#endif
