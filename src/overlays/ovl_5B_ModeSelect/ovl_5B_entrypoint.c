/*
 * Entry of the main menu: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint modesel_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void modesel_OvlEntry(void) {
    ovlEventCall(modesel_OvlEntryTbl, omovlevtno);
}
