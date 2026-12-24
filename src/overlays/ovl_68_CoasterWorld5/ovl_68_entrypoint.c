/*
 * Entry of world 5 of the Mini-Game Coaster: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint coasterWorld5_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void coasterWorld5_OvlEntry(void) {
    ovlEventCall(coasterWorld5_OvlEntryTbl, omovlevtno);
}
