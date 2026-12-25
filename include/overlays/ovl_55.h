#ifndef _OVL_55_H
#define _OVL_55_H

#include "common.h"
#include "game/board.h"
#include "game/camera.h"

/* the intro of a board, one entry of every table per board */
#define INTRO_BOARD_MAX 7

/* a model that walks from start to end */
typedef struct IntroPath {
    /* 0x00 */ Vec start;
    /* 0x0C */ Vec end;
} IntroPath; // sizeof 0x18

extern u16 opBoard_BoardNo; /* the board */
extern u16 opBoard_SkipSpr; // sprite that is removed after the intro
extern u16 opBoard_TitleSpr; // title of the board
extern Object *opBoard_Run1GuideObj; // the guide on the first way; in Bowser Land Bowser on the second
extern omObjData *opBoard_SkipObj; /* work[0] is set when the player skips the intro */
extern Object *opBoard_GuideObj; // the guide of the board
extern void *opBoard_Picture; /* sprites of the board picture */
extern s16 opBoard_SkipF; /* the intro can be skipped from now on */

#endif
