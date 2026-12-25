/*
 * Speed Hockey, two against two: entry of the minigame.
 * Sets up the memory and starts the game. The puck is in 1B49A0.c, the players in 1B68F0.c, the rules in 1B7900.c.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_1D.h"

// Starts the minigame.
void speedHockey_OvlEntry(void) {
    speedHockey_SystemInit();
    speedHockey_CameraCreate();
    speedHockey_LightInit();
    speedHockey_StageInit();
    speedHockey_PlayersCreate();
    speedHockey_GameCreate();
}
