/*
 * Bob-omb Barrage, one against three: entry of the minigame.
 * Sets up the memory and the objects. The camera is in 160C10.c, the rules in 1610C0.c, the players and the bombs in
 * 161980.c.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_12.h"
#include "game/board.h"
#include "game/effect.h"

void bobOmbBarrage_Init(void *ptr);
void bobOmbBarrage_OvlEntry(void *ptr);

// Starts the minigame.
void bobOmbBarrage_OvlEntry(void *ptr) {
    bobOmbBarrage_Init(ptr);
}

// Sets up the objects, the models and the lights.
void bobOmbBarrage_Init(void *ptr) {
    Hu3DCamInit(1);
    Hu3DAnimInit(20);
    omInitObjMan(30, 0);
    HmfSprInit(32);
    omInitObjMan(50, 20);
    omSysObjInit();
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 128, 128, 128);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(1, 0.0f, 64.0f, 192.0f);
    bobOmbBarrage_ObjectsCreate();
    pauseInfoDispF = 0;
}
