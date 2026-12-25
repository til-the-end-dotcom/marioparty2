/*
 * Filet Relay, one against three: entry of the minigame.
 * Sets up the memory and starts the game. The course is in 17A600.c, the players and the fish in 17C100.c, the rules,
 * cameras and sprites in 17EFA0.c.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_16.h"

// Starts the minigame.
void filetRelay_OvlEntry(void) {
    filetRelay_SystemInit();
    filetRelay_CameraCreate();
    filetRelay_LightInit();
    filetRelay_StageInit();
    filetRelay_PlayersCreate();
    filetRelay_FishCreate();
    filetRelay_GameCreate();
}
