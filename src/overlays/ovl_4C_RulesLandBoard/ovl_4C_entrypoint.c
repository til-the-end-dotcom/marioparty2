/*
 * Entry of the rules board: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint w10_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void w10_OvlEntry(void) {
    ovlEventCall(w10_OvlEntryTbl, omovlevtno);
}
