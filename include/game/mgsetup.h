#ifndef _GAME_MGSETUP_H
#define _GAME_MGSETUP_H

#include "types.h"

#define HANG_IF(cond)      \
    if (cond) {            \
        while (TRUE) {     \
        }                  \
    }

/* setup records shared by the minigames built on the same skeleton (Coffin Congestion, Speed Hockey, ...) */

typedef struct PadSave {
    /* 0x00 */ u16 press;
    /* 0x02 */ u16 hold;
    /* 0x04 */ s8 stickX;
    /* 0x05 */ s8 stickY;
} PadSave;

typedef struct CameraSetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 fov;
    /* 0x1C */ s16 viewport[4];
    /* 0x24 */ s16 scissor[4];
    /* 0x2C */ s32 file;
    /* 0x30 */ s16 espId;
} CameraSetup; // sizeof 0x34

typedef struct LightSetup {
    /* 0x00 */ u8 dir[4];
    /* 0x04 */ f32 color[3];
} LightSetup;

#endif
