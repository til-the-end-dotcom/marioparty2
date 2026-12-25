/*
 * One setter for the parameter table of a minigame player's motion. It belongs to the physics code of
 * 1060.c.
 */
#include "common.h"
#include "game/mgplayer.h"

// Sets one of the functions of the minigame that the common code calls (MG_CB_...).
void MgPlayerMotionParamSet(MgPlayerData *work, s32 index, void *func) {
    if (index < ARRAY_COUNT(work->cb.table)) {
        work->cb.table[index] = func;
    }
}
