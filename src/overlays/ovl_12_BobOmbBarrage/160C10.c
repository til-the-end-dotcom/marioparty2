/*
 * Bob-omb Barrage: the camera.
 * Moves the camera from the opening view to the view of the game.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_12.h"
#include "game/board.h"
#include "libfuncs.h"

extern Vec bobOmbBarrage_Viewport[2];
extern RectF bobOmbBarrage_Scissor;

void bobOmbBarrage_CameraInit(omObjData *obj);
void bobOmbBarrage_CameraMain(omObjData *obj);
void bobOmbBarrage_CameraMoveUpdate(void);

// Adds the camera object and places the camera.
omObjData *bobOmbBarrage_CameraCreate(void) {
    Vec up;
    omObjData *obj;
    f32 scale;

    CRot.x = CRot.y = CRot.z = 0.0f;
    CZoom = 800.0f;
    Center.x = Center.y = Center.z = 0.0f;
    gCameraList->fov = bobOmbBarrage_CameraFov = 45.0f;
    gCameraList->near = bobOmbBarrage_CameraNear = 80.0f;
    gCameraList->far = bobOmbBarrage_CameraFar = 8000.0f;
    HuVecCopyXYZ(&bobOmbBarrage_CameraPos, 0.0f, 500.0f, 477.2727f);
    HuVecCopyXYZ(&bobOmbBarrage_CameraAt, 0.0f, 200.0f, 250.0f);
    up.x = 0.0f;
    up.y = -(bobOmbBarrage_CameraAt.z - bobOmbBarrage_CameraPos.z);
    up.z = bobOmbBarrage_CameraAt.y - bobOmbBarrage_CameraPos.y;
    scale = 1.0f / kmc_sqrtf(up.y * up.y + up.z * up.z);
    HuVecCopyXYZ(&bobOmbBarrage_CameraUp, scale * up.x, scale * up.y, scale * up.z);
    obj = omAddObj(0x7FDA, 16, 0, -1, bobOmbBarrage_CameraInit);
    ScissorSet(0, bobOmbBarrage_Scissor.x1, bobOmbBarrage_Scissor.y1, bobOmbBarrage_Scissor.x2, bobOmbBarrage_Scissor.y2);
    ViewportSet(0, bobOmbBarrage_Viewport[0].x, bobOmbBarrage_Viewport[0].y, bobOmbBarrage_Viewport[0].z, bobOmbBarrage_Viewport[1].x, bobOmbBarrage_Viewport[1].y, bobOmbBarrage_Viewport[1].z);
    Hu3DCamSetPositionOrientation(0, &bobOmbBarrage_CameraPos, &bobOmbBarrage_CameraAt, &bobOmbBarrage_CameraUp);
    Hu3DCamSetPerspective(0, bobOmbBarrage_CameraFov, bobOmbBarrage_CameraNear, bobOmbBarrage_CameraFar);
    bobOmbBarrage_CameraInit(obj);
    return obj;
}

// Starts the camera without a move.
void bobOmbBarrage_CameraInit(omObjData *obj) {
    obj->func = bobOmbBarrage_CameraMain;
    bobOmbBarrage_CameraMoveClear();
}

// Moves the camera and passes it on.
void bobOmbBarrage_CameraMain(omObjData *obj) {
    switch (bobOmbBarrage_CameraMove.mode) {
        case 1:
        case 2:
            break;
        case 3:
            bobOmbBarrage_CameraMoveUpdate();
            if (bobOmbBarrage_CameraMove.length <= bobOmbBarrage_CameraMove.time) {
                bobOmbBarrage_CameraMove.mode = 1;
            } else {
                bobOmbBarrage_CameraMove.time++;
            }
            break;
    }
    Hu3DCamSetPerspective(0, 60.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(0, &bobOmbBarrage_CameraPos, &bobOmbBarrage_CameraAt, &bobOmbBarrage_CameraUp);
    Hu3DCamUpdateMtx(0);
}

// Starts a camera move from one point to another.
void bobOmbBarrage_CameraMoveStart(Vec *from, Vec *to, s32 length, s32 type) {
    bobOmbBarrage_CameraMove.mode = 3;
    bobOmbBarrage_CameraMove.time = 0;
    bobOmbBarrage_CameraMove.length = length;
    bobOmbBarrage_CameraMove.type = type;
    HuVecCopy3F(&bobOmbBarrage_CameraMove.from, from);
    HuVecCopy3F(&bobOmbBarrage_CameraMove.to, to);
}

// Clears the type of the camera move.
void bobOmbBarrage_CameraMoveClear(void) {
    bobOmbBarrage_CameraMove.type = -1;
}

// Places the camera between the two points of its move.
void bobOmbBarrage_CameraMoveUpdate(void) {
    Vec pos;
    f32 rate;

    rate = (f32) bobOmbBarrage_CameraMove.time / bobOmbBarrage_CameraMove.length;
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    switch (bobOmbBarrage_CameraMove.type) {
        case 0:
            break;
        case 1:
            rate = -(rate - 1.0f) * (rate - 1.0f) + 1.0f;
            if (rate < 0.0f) {
                rate = 0.0f;
            }
            break;
    }
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    pos.x = (bobOmbBarrage_CameraMove.to.x - bobOmbBarrage_CameraMove.from.x) * rate + bobOmbBarrage_CameraMove.from.x;
    pos.y = (bobOmbBarrage_CameraMove.to.y - bobOmbBarrage_CameraMove.from.y) * rate + bobOmbBarrage_CameraMove.from.y;
    pos.z = (bobOmbBarrage_CameraMove.to.z - bobOmbBarrage_CameraMove.from.z) * rate + bobOmbBarrage_CameraMove.from.z;
    HuVecCopy3F(&bobOmbBarrage_CameraPos, &pos);
}

// Not used.
s32 bobOmbBarrage_Unused(s32 unused) {
    return 0;
}
