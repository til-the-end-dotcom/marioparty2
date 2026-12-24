#ifndef _OVL_4F_H
#define _OVL_4F_H

#include "common.h"
#include "game/board.h"

/* the scene after the last turn of a board: the hero of the board gets the star */
#define HERO (gPlayers[boardEnding1_HeroNo])

/* a model that walks from start to end */
typedef struct ScenePath {
    /* 0x00 */ Vec start;
    /* 0x0C */ Vec end;
} ScenePath; // sizeof 0x18

extern s16 boardEnding1_MusicNo; /* the music that plays */
extern Vec boardEnding1_HeroEndPos; // place of the winner at the end
extern Object *boardEnding1_GuideObj; // the guide
extern u16 boardEnding1_HeroNo; /* the player that won */
extern Object *boardEnding1_KoopaObj; // the Koopa Troopa
extern Object *boardEnding1_StarObj; /* the star */
extern u16 boardEnding1_BoardNo; /* the board */
extern u16 boardEnding1_LastNo; /* the player on the last place */
extern Object *boardEnding1_BowserObj; // Bowser
extern u16 boardEnding1_BowserItemModel; // what Bowser holds
extern s16 boardEnding1_MesSize[2]; /* size of the message window */
extern u16 boardEnding1_HeroItemModel; // what the winner holds

omObjData *boardEnding1_SparkDrawCreate(void);
void boardEnding1_SparkDrawStart(omObjData *arg0, f32 x, f32 y, f32 z, u8 time);
omObjData *boardEnding1_DiscCreate(void);
void boardEnding1_DiscStart(omObjData *arg0, f32 x, f32 y, f32 z, f32 rotY);
void boardEnding1_DiscStop(omObjData *arg0);

#endif
