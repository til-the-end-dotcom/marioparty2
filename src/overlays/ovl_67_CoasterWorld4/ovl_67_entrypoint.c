/*
 * Entry of world 4 of the Mini-Game Coaster: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint coasterWorld4_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void coasterWorld4_OvlEntry(void) {
    ovlEventCall(coasterWorld4_OvlEntryTbl, omovlevtno);
}
