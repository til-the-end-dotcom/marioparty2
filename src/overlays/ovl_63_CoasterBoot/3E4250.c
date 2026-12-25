/*
 * The start of the Mini-Game Coaster: entry 1 chooses the coaster as the board and prepares it, entry 2 goes on to the
 * overlay of the world. Mario Party 3 has no coaster.
 */
#include "common.h"
#include "game/ovlno.h"

void coaster_OvlCallInit(void);
void coaster_OvlCallExec(void);

// Chooses the coaster as the board, prepares it and goes to the second entry.
void coasterBoot_OvlEntry1(void) {
    GwSystem.current_board_index = 7;
    omInitObjMan(10, 0);
    coaster_OvlCallInit();
    omOvlGotoEx(OVL_COASTER_BOOT, 1, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
    omOvlHisChg(0, OVL_COASTER_BOOT, 1, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
}

// Second entry: goes to the next overlay of the coaster.
void coasterBoot_OvlEntry2(void) {
    omInitObjMan(10, 0);
    coaster_OvlCallExec();
}
