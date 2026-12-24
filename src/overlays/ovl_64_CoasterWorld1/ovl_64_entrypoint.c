/*
 * Entry of world 1 of the Mini-Game Coaster: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint coasterWorld1_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void coasterWorld1_OvlEntry(void) {
    ovlEventCall(coasterWorld1_OvlEntryTbl, omovlevtno);
}
