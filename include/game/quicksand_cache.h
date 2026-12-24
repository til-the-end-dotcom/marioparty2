#ifndef _GAME_QUICKSAND_CACHE_H
#define _GAME_QUICKSAND_CACHE_H

#include "ultra64.h"
#include "game/object.h"
#include "game/mgitem.h"

// quicksandCache_phase
enum QUICKSAND_CACHE_PHASE {
    PHASE_INIT,
    PHASE_WAIT,
    PHASE_DEMO, // a figure falls into the sand
    PHASE_DEMO_END,
    PHASE_START,
    PHASE_PLAY,
    PHASE_FINISH,
    PHASE_RESULT,
    PHASE_RESULT_WAIT,
    PHASE_FADE_OUT
};

/* the three rings of quicksand that turn around the centre */
typedef struct SandRingWork {
    /* 0x00 */ f32 angle[3];
    /* 0x0C */ f32 scroll[3];
    /* 0x18 */ f32 speed[3];
    /* 0x24 */ f32 input;
} SandRingWork; // sizeof 0x28

/* what this minigame adds to the work data of a player */
typedef struct SandPlayerWork {
    /* 0x00 */ s8 sunk;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ s8 unk02;
    /* 0x04 */ f32 unk04[3];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ Vec offset;
    /* 0x28 */ f32 dist;
    /* 0x2C */ f32 speed;
    /* 0x30 */ s8 dir;
    /* 0x31 */ u8 unk31;
    /* 0x32 */ u8 unk32;
    /* 0x33 */ s8 mode;
    /* 0x34 */ s8 ring;
    /* 0x35 */ s8 stickX;
    /* 0x36 */ s8 stickY;
    /* 0x38 */ u16 unk38;
    /* 0x3A */ u16 unk3A;
    /* 0x3C */ u16 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ u16 unk48;
    /* 0x4A */ s16 unk4A[4];
    /* 0x52 */ s16 unk52[4];
} SandPlayerWork; // sizeof 0x5C

#endif
