#ifndef _OVL_50_H
#define _OVL_50_H

#include "common.h"
#include "game/board.h"

/* the scene after the last turn of a board: the hero of the board gets the star */
#define HERO (gPlayers[boardEnding2_HeroNo])

/* a model that walks from start to end */
typedef struct ScenePath {
    /* 0x00 */ Vec start;
    /* 0x0C */ Vec end;
} ScenePath; // sizeof 0x18

extern s16 boardEnding2_MusicNo; /* the music that plays */
extern Vec boardEnding2_HeroEndPos; // place of the winner at the end
extern Object *boardEnding2_GuideObj; // the guide
extern u16 boardEnding2_HeroNo; /* the player that won */
extern Object *boardEnding2_KoopaObj; // the Koopa Troopa
extern Object *boardEnding2_StarObj; /* the star */
extern u16 boardEnding2_BoardNo; /* the board */
extern u16 boardEnding2_LastNo; /* the player on the last place */
extern Object *boardEnding2_BowserObj; // Bowser
extern u16 boardEnding2_BowserItemModel; // staff of Bowser
extern s16 boardEnding2_MesSize[2]; /* size of the message window */
extern u16 boardEnding2_HeroItemModel; // wand of the winner

#endif
