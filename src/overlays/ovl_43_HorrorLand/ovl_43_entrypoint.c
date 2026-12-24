/*
 * Horror Land, the entry of the overlay: picks the start function by the number it was started with.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint mb3_overlayTable[]; // entry functions of the overlay

// Runs the entry that belongs to the number it was started with.
void mb3ev_OvlEntry(void) {
    ovlEventCall(mb3_overlayTable, omovlevtno);
}
