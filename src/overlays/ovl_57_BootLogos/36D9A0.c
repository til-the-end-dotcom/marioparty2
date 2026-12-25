/*
 * First function of the overlay with the logos at the start of the console.
 */
#include "common.h"
#include "game/board.h"

void boot_OvlEntry1(void);
void boot_OvlEntry2(void);

static OvlEntrypoint boot_OvlEntryTbl[] = {
    {0, &boot_OvlEntry1},
    {1, &boot_OvlEntry2},
    {-1, 0},
};

// First function of the overlay: calls the entry that was asked for.
void boot_OvlEntry(void) {
    ovlEventCall(boot_OvlEntryTbl, omovlevtno);
}
