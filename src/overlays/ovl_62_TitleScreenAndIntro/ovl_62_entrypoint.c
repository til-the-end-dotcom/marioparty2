/*
 * Entry of the title screen: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint opening_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void opening_OvlEntry(void) {
    ovlEventCall(opening_OvlEntryTbl, omovlevtno);
}
