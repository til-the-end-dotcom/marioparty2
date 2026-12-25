/*
 * Entry of world 6 of the Mini-Game Coaster: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint coasterWorld6_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void coasterWorld6_OvlEntry(void) {
    ovlEventCall(coasterWorld6_OvlEntryTbl, omovlevtno);
}
