/*
 * Honeycomb Havoc: helpers.
 * Camera and leaving the game.
 */
#include "common.h"
#include "engine/pad.h"
#include "game/mgobj.h"

// Sets the camera.
void honeycombHavoc_CameraSet(f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    omCameraViewAdd();
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    gCameraList->fov = fov;
}

// Has no effect: a loop over the controllers without anything in it.
void honeycombHavoc_PadUnused(void) {
    s32 i;

    for (i = 0; i < gNumOfControllers; i++) {
    }
}

// Leaves the minigame.
void honeycombHavoc_GameExit(void) {
    omOvlReturnEx(1);
}
