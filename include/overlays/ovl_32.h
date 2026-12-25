#ifndef _OVERLAYS_OVL_32_H
#define _OVERLAYS_OVL_32_H

#include "types.h"
#include "game/object.h"
#include "game/mgplayer.h"

/* flags in work[0] of a player */
enum { PLAYER_AWAY = 1, PLAYER_SEEN = 2, PLAYER_CAUGHT = 4 };

extern s8 sneakNSnore_ChompWaking; // the chain chomp wakes up
extern s8 sneakNSnore_SwitchState[4]; // the switches: 0 not ready, 1 ready, 2 pressed
extern s8 sneakNSnore_HasWalked[4]; // the player is in the barrel
extern omObjData *sneakNSnore_ChompObj; // the chain chomp

void sneakNSnore_StageCreate(void);
void sneakNSnore_PlayerCreate(void);

#endif
