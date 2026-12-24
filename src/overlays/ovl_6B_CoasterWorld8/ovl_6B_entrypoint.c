/*
 * Entry of world 8 of the Mini-Game Coaster: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint coasterWorld8_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void coasterWorld8_OvlEntry(void) {
    ovlEventCall(coasterWorld8_OvlEntryTbl, omovlevtno);
}
