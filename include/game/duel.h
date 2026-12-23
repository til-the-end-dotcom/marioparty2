#ifndef _GAME_DUEL_H
#define _GAME_DUEL_H

#include "common.h"

/* types shared by the duel overlays of the six boards (3F, 42, 44, 46, 48, 4A) */

/* start and end places of the four player panels */
typedef struct PanelMove {
    /* 0x00 */ s16 pos[4][4];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 time;
} PanelMove;

typedef struct PanelWork {
    /* 0x00 */ s32 index;
    /* 0x04 */ s32 unk_04;
} PanelWork;

/* work of the object that shrinks another object away */
typedef struct ShrinkWork {
    /* 0x00 */ s32 time;
    /* 0x04 */ f32 scaleSpeed;
    /* 0x08 */ f32 rotSpeed;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
} ShrinkWork;

/* button presses of a CPU player in a menu */
typedef struct CpuKeyWork {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 cursor;
    /* 0x08 */ s32 target;
    /* 0x0C */ s32 mode;
} CpuKeyWork;

/* draws the right-aligned bet in its window; uses the locals number, pad, text, len, i, x and y */
#define BET_DRAW(win, bet)                          \
    sprintf(number, "%d", bet);                     \
    len = func_800A5610_A6210(number);              \
    for (i = 0; i < 3 - len; i++) {                 \
        pad[i] = 0x1A;                              \
    }                                               \
    pad[i] = 0;                                     \
    sprintf(text, "%c%c%s%d", 15, 6, pad, bet);     \
    func_800890CC_89CCC(win, (s32)text, x, y)

#endif
