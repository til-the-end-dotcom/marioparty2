/*
 * Sets up the cameras of a minigame and registers the functions that draw their views.
 *
 * Mario Party 3: src/C1F0.c.
 */
#include "common.h"
#include "game/mgobj.h"
#include "game/hmfman.h"

extern u8 omCameraViewNum;

extern u8 omCameraNum;

// Sets up count cameras and gives the first a 45 degree field of view.
void omCameraInit(s32 count) {
    omCameraNum = count;
    Hu3DCamInit(omCameraNum);
    gCameraList[0].fov = 45.0f;
    omCameraViewNum = 0;
}

// Registers the next camera's drawing callback and returns its index.
s32 omCameraViewAdd(void) {
    s32 camNo;

    camNo = omCameraViewNum;
    Hu3DCamModelHookSet(omCameraViewNum, (Hu3DCamModelHook)Hu3DGridDrawView, &omOutViewDataSingle);
    omCameraViewNum++;
    return camNo;
}

// Sets up count cameras, each with a 45 degree field of view.
void omCameraInitMulti(s32 count) {
    s32 i;

    omCameraNum = count;
    Hu3DCamInit(omCameraNum);

    for (i = 0; i < omCameraNum; i++) {
        gCameraList[i].fov = 45.0f;
    }

    omCameraViewNum = 0;
}

// Registers drawing callbacks for count cameras and returns the camera count used.
s32 omCameraViewAddMulti(s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        Hu3DCamModelHookSet(i, (Hu3DCamModelHook)Hu3DGridDrawView, &omOutViewData[i]);
        omCameraViewNum++;
    }

    return omCameraViewNum;
}
