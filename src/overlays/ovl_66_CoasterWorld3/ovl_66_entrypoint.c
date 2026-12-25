/*
 * Entry of world 3 of the Mini-Game Coaster: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint coasterWorld3_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void coasterWorld3_OvlEntry(void) {
    ovlEventCall(coasterWorld3_OvlEntryTbl, omovlevtno);
}
