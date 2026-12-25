/*
 * Entry of the screen before a minigame of the free play: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint mgEnter_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void mgEnter_OvlEntry(void) {
    ovlEventCall(mgEnter_OvlEntryTbl, omovlevtno);
}
