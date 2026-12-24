/*
 * Western Land, the entry of the overlay: picks the start function by the number it was started with.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint mb1_overlayTable[]; // entry functions of the overlay

// Runs the entry that belongs to the number it was started with.
void mb1ev_OvlEntry(void) {
    ovlEventCall(mb1_overlayTable, omovlevtno);
}
