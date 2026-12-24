/*
 * Entry of the picture for a broken save memory: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint slError_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void slError_OvlEntry(void) {
    ovlEventCall(slError_OvlEntryTbl, omovlevtno);
}
