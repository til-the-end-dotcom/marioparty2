/*
 * Coffin Congestion, the entry of the overlay. The game itself is in F3F70.c.
 */
#include "common.h"
#include "types.h"
#include "game/mgplayer.h"

void coffinCongestion_SystemInit(void);
void coffinCongestion_CameraInit(void);
void coffinCongestion_LightInit(void);
void coffinCongestion_StageInit(void);
void coffinCongestion_PlayerCreate(void);
void coffinCongestion_MainCreate(void);

// Starts the minigame.
void coffinCongestion_OvlEntry(void) {
    coffinCongestion_SystemInit();
    MgFloorObjNum = 0;
    MgPlayerNum = 0;
    MgObjNum = 0;
    coffinCongestion_CameraInit();
    coffinCongestion_LightInit();
    coffinCongestion_StageInit();
    coffinCongestion_PlayerCreate();
    coffinCongestion_MainCreate();
}
