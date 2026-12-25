/*
 * Cameras: position, perspective, viewport and scissor, their matrices, and conversion between world
 * and screen positions.
 *
 * Mario Party 3: src/camera.c.
 */
#include "common.h"
#include "libfuncs.h"

extern Vec cameraViewportScaleDef;
extern Vec cameraViewportTransDef;
extern RectF cameraScissorDef;
extern HuCamMtxs *Hu3DCamMtxP;

// Allocate the cameras and give each a default field of view, viewport and scissor box.
void Hu3DCamInit(u32 mode) {
    s16 cam;
    s16 buf;

    Hu3DCamNum = mode;
    Hu3DCamBufNo = 0;
    if (gCameraList != NULL) {
        HuMemFree(gCameraList);
    }
    gCameraList = HuMemAlloc(HU3D_CAMERA_MAX * sizeof(HuCamera));
    for (cam = 0; cam < HU3D_CAMERA_MAX; cam++) {
        gCameraList[cam].fov = 45.0f;
        gCameraList[cam].near = 80.0f;
        gCameraList[cam].far = 8000.0f;
        gCameraList[cam].unk2 = 0;
        CameraViewportSet(cam, &cameraViewportScaleDef, &cameraViewportTransDef);
        CameraScissorSet(cam, &cameraScissorDef);
        gCameraList[cam].modelHook = NULL;
        gCameraList[cam].preDrawHook = NULL;
        gCameraList[cam].postDrawHook = NULL;
        for (buf = 0; buf < Hu3DBufNum; buf++) {
            HuMtxIdent(&gCameraList[cam].mtxs[buf].perspMtx);
            HuMtxIdent(&gCameraList[cam].mtxs[buf].lookAtMtx);
        }
    }
    Hu3DCameraCur = gCameraList;
    Hu3DCamMtxP = gCameraList->mtxs;
}

// Use the matrix set of the current frame buffer.
void Hu3DCamBufSync(void) {
    Hu3DCamBufNo = Hu3DBufNo;
}

// Set a camera's position, target and up vector.
void Hu3DCamSetPositionOrientation(s16 camIndex, Vec *pos, Vec *at, Vec *up) {
    HuCamera *camera = &gCameraList[camIndex];
    camera->pos = *pos;
    camera->at = *at;
    camera->up = *up;
}

// Set a camera's field of view and near and far planes.
void Hu3DCamSetPerspective(s16 camIndex, f32 fov, f32 near, f32 far) {
    HuCamera *camera = &gCameraList[camIndex];
    camera->fov = fov;
    camera->near = near;
    camera->far = far;
    camera->perspNorm = 1;
}

// Set a camera's scissor box.
void CameraScissorSet(s16 camIndex, RectF *rect) {
    HuCamera *camera = &gCameraList[camIndex];
    camera->screenLeft = rect->x1;
    camera->screenTop = rect->y1;
    camera->screenRight = rect->x2;
    camera->screenBottom = rect->y2;
}

// Set a camera's viewport scale and position.
void CameraViewportSet(s16 camIndex, Vec *scale, Vec *pos) {
    HuCamera *camera = &gCameraList[camIndex];
    camera->screenScale = *scale;
    camera->screenPos = *pos;
}

// Rebuild a camera's projection and view matrices.
void Hu3DCamUpdateMtx(s16 camIndex) {
    HuCamera *camera;
    HuCamMtxs *mtxs;

    camera = &gCameraList[camIndex];
    mtxs = &camera->mtxs[Hu3DCamBufNo];

    guPerspective(&mtxs->perspMtx, &camera->perspNorm, camera->fov, (SCREEN_WIDTH / SCREEN_HEIGHT), camera->near, camera->far, 1.0f);
    guLookAt(&mtxs->lookAtMtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
}

// Load a camera's viewport and matrices into the display list.
void Hu3DCamDisplayListSet(s16 camIndex, Gfx **dispList) {
    HuCamMtxs *camMtx;
    HuCamera *camera;

    camera = &gCameraList[camIndex];
    camMtx = &camera->mtxs[Hu3DCamBufNo];
    camera->viewports[Hu3DCamBufNo].vp.vscale[0] = (s16)camera->screenScale.x;
    camera->viewports[Hu3DCamBufNo].vp.vscale[1] = (s16)camera->screenScale.y;
    camera->viewports[Hu3DCamBufNo].vp.vscale[2] = (s16)camera->screenScale.z;
    camera->viewports[Hu3DCamBufNo].vp.vtrans[0] = (s16)camera->screenPos.x;
    camera->viewports[Hu3DCamBufNo].vp.vtrans[1] = (s16)camera->screenPos.y;
    camera->viewports[Hu3DCamBufNo].vp.vtrans[2] = (s16)camera->screenPos.z;

    gSPViewport((*dispList)++, &camera->viewports[Hu3DCamBufNo].vp);
    gSPPerspNormalize((*dispList)++, camera->perspNorm);
    gSPMatrix((*dispList)++, osVirtualToPhysical(&camMtx->perspMtx), G_MTX_PROJECTION | G_MTX_LOAD);
    gSPMatrix((*dispList)++, OS_PHYSICAL_TO_K0(&camMtx->lookAtMtx), G_MTX_LOAD);
}

// Load a camera's scissor box into the display list.
void Hu3DCamScissorApply(s16 camIndex, Gfx **dispList) {
    HuCamera *camera = &gCameraList[camIndex];
    gDPSetScissor((*dispList)++, G_SC_NON_INTERLACE, camera->screenLeft, camera->screenTop, camera->screenRight, camera->screenBottom);
}

// Store a callback, taking a model, and its argument in the camera.
void Hu3DCamModelHookSet(s16 camIndex, Hu3DCamModelHook func, void *data) {
    HuCamera *camera = &gCameraList[camIndex];
    camera->modelHook = func;
    camera->modelHookData = data;
}

// Set a function to call before the camera's view is drawn.
void Hu3DCamPreDrawHookSet(s16 camIndex, void (*func)(s16)) {
    gCameraList[camIndex].preDrawHook = func;
}

// Set a function to call after the camera's view is drawn.
void Hu3DCamPostDrawHookSet(s16 camIndex, void (*func)(s16)) {
    gCameraList[camIndex].postDrawHook = func;
}

// World position to screen coordinates, for a full screen 320x240 view.
void Hu3DCam3DToScreen(s16 camIndex, Vec *worldPos, Vec2f *outPos) {
    f32 x;
    f32 y;
    f32 z;
    f32 projectedX;
    f32 projectedY;
    f32 projectedZ;
    HuCamera *camera;
    HuMtx4F viewMtx;

    camera = &gCameraList[camIndex];
    HuMtxLookAtF(
        viewMtx,
        camera->pos.x,
        camera->pos.y,
        camera->pos.z,
        camera->at.x,
        camera->at.y,
        camera->at.z,
        camera->up.x,
        camera->up.y,
        camera->up.z);

    x = worldPos->x;
    y = worldPos->y;
    z = worldPos->z;
    x -= camera->pos.x;
    y -= camera->pos.y;
    z -= camera->pos.z;
    projectedX = ((x * viewMtx[0][0]) + (y * viewMtx[1][0])) + (z * viewMtx[2][0]);
    projectedY = ((x * viewMtx[0][1]) + (y * viewMtx[1][1])) + (z * viewMtx[2][1]);
    projectedZ = ((x * viewMtx[0][2]) + (y * viewMtx[1][2])) + (z * viewMtx[2][2]);
    x = sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f) * projectedZ * ASPECT_RATIO;
    y = (sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f)) * projectedZ;
    outPos->x = (projectedX * (SCREEN_WIDTH_CENTER / (-x))) + SCREEN_WIDTH_CENTER;
    outPos->y = ((projectedY * (SCREEN_HEIGHT_CENTER / y)) + SCREEN_HEIGHT_CENTER);
}

// Like Hu3DCam3DToScreen, but for the camera's own viewport size and position.
void Hu3DCam3DToViewport(s16 camIndex, Vec *worldPos, Vec2f *outPos) {
    f32 x;
    f32 y;
    f32 z;
    f32 projectedX;
    f32 projectedY;
    f32 projectedZ;
    HuCamera *camera;
    HuMtx4F viewMtx;
    f32 centerX;
    f32 centerY;

    camera = &gCameraList[camIndex];
    HuMtxLookAtF(
        viewMtx,
        camera->pos.x,
        camera->pos.y,
        camera->pos.z,
        camera->at.x,
        camera->at.y,
        camera->at.z,
        camera->up.x,
        camera->up.y,
        camera->up.z);

    x = worldPos->x;
    y = worldPos->y;
    z = worldPos->z;
    x -= camera->pos.x;
    y -= camera->pos.y;
    z -= camera->pos.z;
    projectedX = ((x * viewMtx[0][0]) + (y * viewMtx[1][0])) + (z * viewMtx[2][0]);
    projectedY = ((x * viewMtx[0][1]) + (y * viewMtx[1][1])) + (z * viewMtx[2][1]);
    projectedZ = ((x * viewMtx[0][2]) + (y * viewMtx[1][2])) + (z * viewMtx[2][2]);
    x = sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f) * projectedZ * (camera->screenScale.x / camera->screenScale.y);
    y = (sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f)) * projectedZ;
    centerX = camera->screenPos.x / 4.0f;
    outPos->x = (projectedX * (centerX / (-x))) + centerX;
    centerY = camera->screenPos.y / 4.0f;
    outPos->y = ((projectedY * (centerY / y)) + centerY);
}

// Screen point to x and y in camera space at distance dist in front of the camera.
void Hu3DCamScreenTo3D(s16 camIndex, f32 dist, Vec2f *screen, Vec2f *out) {
    HuCamera *camera;
    HuMtx4F viewMtx;
    f32 x;
    f32 y;
    f32 sx;
    f32 sy;

    camera = &gCameraList[camIndex];
    HuMtxLookAtF(
        viewMtx,
        camera->pos.x,
        camera->pos.y,
        camera->pos.z,
        camera->at.x,
        camera->at.y,
        camera->at.z,
        camera->up.x,
        camera->up.y,
        camera->up.z);
    y = sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f) * dist;
    x = y * ASPECT_RATIO;
    sx = screen->x / SCREEN_WIDTH;
    sy = (SCREEN_HEIGHT - screen->y) / SCREEN_HEIGHT;
    out->x = (x + x) * sx - x;
    out->y = (y + y) * sy - y;
}
