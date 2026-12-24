/*
 * Entry of the Mini-Game Stadium: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint stadium_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void stadium_OvlEntry(void) {
    ovlEventCall(stadium_OvlEntryTbl, omovlevtno);
}
