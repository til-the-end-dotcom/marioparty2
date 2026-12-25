/*
 * Entry of the start of the Mini-Game Coaster: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint coasterBoot_OvlEntryTbl[]; // entries of the overlay

// Overlay entry: calls the function for the event number that the overlay was started with.
void coasterBoot_OvlEntry(void) {
    ovlEventCall(coasterBoot_OvlEntryTbl, omovlevtno);
}
