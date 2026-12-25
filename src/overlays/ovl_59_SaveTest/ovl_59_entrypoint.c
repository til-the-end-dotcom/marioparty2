/*
 * Entry of the test screen for the saved data: picks the start function by the event number.
 */
#include "common.h"
#include "game/board.h"

extern OvlEntrypoint eepromTest_OvlEntryTbl[]; // entries of the overlay

// First function of the overlay: calls the entry that was asked for.
void eepromTest_OvlEntry(void) {
    ovlEventCall(eepromTest_OvlEntryTbl, omovlevtno);
}
