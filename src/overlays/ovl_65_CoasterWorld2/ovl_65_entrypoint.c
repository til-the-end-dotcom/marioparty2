/*
 * Entry of world 2 of the Mini-Game Coaster: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint coasterWorld2_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void coasterWorld2_OvlEntry(void) {
    ovlEventCall(coasterWorld2_OvlEntryTbl, omovlevtno);
}
