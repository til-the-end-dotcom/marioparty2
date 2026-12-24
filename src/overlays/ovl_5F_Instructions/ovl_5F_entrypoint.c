/*
 * Entry of the instructions of the minigames 1 to 29: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint inst_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void inst_OvlEntry(void) {
    ovlEventCall(inst_OvlEntryTbl, omovlevtno);
}
