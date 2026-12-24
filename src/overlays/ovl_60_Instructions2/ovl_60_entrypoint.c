/*
 * Entry of the instructions of the minigames from 30 on: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint inst2_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void inst2_OvlEntry(void) {
    ovlEventCall(inst2_OvlEntryTbl, omovlevtno);
}
