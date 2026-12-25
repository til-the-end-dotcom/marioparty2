/*
 * Pirate Land, the entry of the overlay: picks the start function by the number it was started with.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint mb2_overlayTable[]; // entry functions of the overlay

// Runs the entry that belongs to the number it was started with.
void mb2ev_OvlEntry(void) {
    ovlEventCall(mb2_overlayTable, omovlevtno);
}
