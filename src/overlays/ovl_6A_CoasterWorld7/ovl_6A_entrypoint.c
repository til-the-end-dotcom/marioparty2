/*
 * Entry of world 7 of the Mini-Game Coaster: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint coasterWorld7_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void coasterWorld7_OvlEntry(void) {
    ovlEventCall(coasterWorld7_OvlEntryTbl, omovlevtno);
}
