/*
 * Day at the Races, the entry of the overlay.
 */
#include "common.h"
#include "types.h"

void dayAtTheRaces_RunnerCreate(void);
void dayAtTheRaces_CursorCreate(void);
void dayAtTheRaces_SystemInit(void);
void dayAtTheRaces_CameraCreate(void);
void dayAtTheRaces_LightInit(void);
void dayAtTheRaces_GameCreate(void);
void dayAtTheRaces_SceneInit(void);

// Starts the minigame.
void dayAtTheRaces_OvlEntry(void) {
    dayAtTheRaces_SystemInit();
    dayAtTheRaces_CameraCreate();
    dayAtTheRaces_LightInit();
    dayAtTheRaces_SceneInit();
    dayAtTheRaces_RunnerCreate();
    dayAtTheRaces_CursorCreate();
    dayAtTheRaces_GameCreate();
}
