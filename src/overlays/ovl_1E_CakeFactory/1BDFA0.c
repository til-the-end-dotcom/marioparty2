/*
 * Cake Factory: sets the camera.
 */
#include "common.h"
#include "types.h"
#include "game/object.h"
void cakeFactory_CameraSet(s16 camNo, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);

// Sets the angles, the distance and the target of a camera.
void cakeFactory_CameraSet(s16 camNo, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    CZoomM[camNo] = zoom;
    CRotM[camNo].x = rotX;
    CRotM[camNo].y = rotY;
    CRotM[camNo].z = rotZ;
    CenterM[camNo].x = x;
    CenterM[camNo].y = y;
    CenterM[camNo].z = z;
}
