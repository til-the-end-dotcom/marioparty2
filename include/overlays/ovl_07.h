#ifndef _OVERLAYS_OVL_07_H
#define _OVERLAYS_OVL_07_H

#include "game/mgitem.h"
#include "game/mgplayer.h"
#include "game/object.h"

#define BAG_PLAYER_MAX 4
#define BAG_MUSHROOM_MAX 5
/* index of the golden mushroom behind the mushrooms and their glitter */
#define BAG_GOLDEN_MODEL (BAG_MUSHROOM_MAX * 2)

/* part of a player in a grab */
enum {
    BAG_ROLE_NONE = 0,
    BAG_ROLE_THIEF = 1,
    BAG_ROLE_VICTIM = 2
};

/* steps of the players after the game */
enum {
    BAG_END_STOP = 0,
    BAG_END_TURN_HOME = 1,
    BAG_END_START_WALK = 2,
    BAG_END_WALK_HOME = 3,
    BAG_END_TURN_CENTER = 4,
    BAG_END_WAIT = 5,
    BAG_END_COUNT = 6,
    BAG_END_WINNER = 7,
    BAG_END_RESULT = 8
};

typedef struct BagPlayer {
    /* 0x000 */ MgPlayerData base;
    /* 0x15C */ s8 spot;
    /* 0x15D */ s8 control; /* -1 for a computer player, 1 for a person */
    /* 0x15E */ s8 role;
    /* 0x15F */ s8 partner;
    /* 0x160 */ s8 unk160;
    /* 0x161 */ s8 isStealing; /* 1 while a mushroom is taken out of the bag */
    /* 0x162 */ s8 grabbing;
    /* 0x163 */ s8 presses;
    /* 0x164 */ u8 grabTime;
    /* 0x165 */ s8 unk165;
    /* 0x166 */ u8 unk166;
    /* 0x168 */ s16 mushrooms; /* with the golden one */
    /* 0x16A */ s16 golden; /* 1 with the golden mushroom */
    /* 0x16C */ s16 coins;
    /* 0x16E */ s16 score; /* the golden mushroom counts as 3 */
    /* 0x170 */ s16 startMushrooms;
    /* 0x172 */ s16 startCoins;
    /* 0x174 */ s16 startScore;
    /* 0x176 */ s16 idleTime; /* set to 0 but never counted */
} BagPlayer; // sizeof 0x178

/* a mushroom in the air, or the row of mushrooms of a player before the start and at the end */
typedef struct BagItem {
    /* 0x00 */ MgItemWork base;
    /* 0xAC */ s8 from;
    /* 0xAD */ s8 to;
    /* 0xAE */ s8 type; /* 0 a mushroom, 1 the golden mushroom, -1 none */
} BagItem; // sizeof 0xB0

#endif
