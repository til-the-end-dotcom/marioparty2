#ifndef _GAME_COASTER_H
#define _GAME_COASTER_H

#include "common.h"

/* progress of the Mini-Game Coaster, saved to EEPROM as one block */
typedef struct CoasterWork {
    /* 0x00 */ s8 character[2];
    /* 0x02 */ s8 world;
    /* 0x03 */ s8 lives;
    /* 0x04 */ s8 difficulty;
    /* 0x05 */ s8 flags[7];
    /* 0x0C */ s8 winStreak;
    /* 0x0D */ s8 coins;
    /* 0x0E */ s8 chainIndex;
    /* 0x0F */ s8 spaceIndex;
    /* 0x10 */ s8 minigame;
    /* 0x11 */ s8 mgLevel;
} CoasterWork; // sizeof 0x12

extern CoasterWork coasterWork;
extern CoasterWork coasterWorkSave; // copy of coasterWork that is written to the EEPROM

#endif
