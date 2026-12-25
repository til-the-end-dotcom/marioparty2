/*
 * Views of the minigames: a camera that orbits a center, scrolling background pictures, the timer that
 * ends an overlay in practice, and fades of music and effects.
 *
 * Mario Party 3: src/4BF40.c.
 */
#include "common.h"
#include "types.h"
#include "libfuncs.h"
#include "game/hmfman.h"

typedef struct HuSndFadeWork {
    /* 0x00 */ f32 *fadeVol;
    /* 0x04 */ f32 *fadeStep;
    /* 0x08 */ f32 *holdVol;
    /* 0x0C */ f32 *holdStep;
    /* 0x10 */ u8 *flags;
} HuSndFadeWork;

extern Vec HuScrollBgMultiWork[4];

extern omObjData *omPracticeQuitObj;
extern s32 omExitDelayTime;
extern HuAudSettings HuAudSndConfig;

void HuScrollBgCreateMultiOnPlane(u8, s32, s16 *, void (*)(HuScrollBg *), f32, Vec *, Vec *);
void HuViewPlaneHit(Vec *out, Vec *normal);

void omPracticeQuitUpdate(omObjData *obj);
void HuScrollBgUpdate(omObjData *object);
void HuScrollBgUpdateMulti(omObjData *object);
void HuAudFadeProc(omObjData *obj);

// Object function: builds camera 0 from the orbit values CZoom, CRot and Center.
void omOutView(omObjData *object) {
    Vec pos, at, up;
    f32 rot_x = CRot.x;
    f32 rot_y = CRot.y;

    pos.x = Center.x + sindf(rot_y) * cosdf(rot_x) * CZoom;
    pos.y = Center.y + -sindf(rot_x) * CZoom;
    pos.z = Center.z + cosdf(rot_y) * cosdf(rot_x) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rot_y) * sindf(rot_x);
    up.y = cosdf(rot_x);
    up.z = cosdf(rot_y) * sindf(rot_x);
    omOutViewDataSingle.x = pos.x;
    omOutViewDataSingle.z = pos.z;
    omOutViewDataSingle.rot = CRot.y;
    omOutViewDataSingle.fov = gCameraList->fov;
    omOutViewDataSingle.len = omOutViewDist;
    omOutViewDataSingle.dist = omOutViewBack;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}

// Object function: the same for each camera in split screen, work[0] cameras.
void omOutViewMulti(omObjData *object) {
    u8 i;

    for (i = 0; i < object->work[0]; i++) {
        Vec pos, at, up;
        f32 rot_x = CRotM[i].x;
        f32 rot_y = CRotM[i].y;

        pos.x = CenterM[i].x + sindf(rot_y) * cosdf(rot_x) * CZoomM[i];
        pos.y = CenterM[i].y + -sindf(rot_x) * CZoomM[i];
        pos.z = CenterM[i].z + cosdf(rot_y) * cosdf(rot_x) * CZoomM[i];
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        up.x = sindf(rot_y) * sindf(rot_x);
        up.y = cosdf(rot_x);
        up.z = cosdf(rot_y) * sindf(rot_x);
        omOutViewData[i].x = pos.x;
        omOutViewData[i].z = pos.z;
        omOutViewData[i].rot = CRotM[i].y;
        omOutViewData[i].fov = gCameraList[i].fov;
        omOutViewData[i].len = omOutViewDistM[i];
        omOutViewData[i].dist = omOutViewBackM[i];
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

// HuScrollBgCreateOnPlane with the reference plane set to the ground (normal pointing up).
void HuScrollBgCreate(s32 priority, s16 sprite, void (*drawFunc)(HuScrollBg *), f32 fov, Vec *eye, Vec *target) {
    HuScrollBgWork.x = 0;
    HuScrollBgWork.y = 1.0f;
    HuScrollBgWork.z = 0;
    HuScrollBgCreateOnPlane(priority, sprite, drawFunc, fov, eye, target);
}

// Creates a background object for one camera, showing the given sprite group. drawFunc draws it; fov, eye and target set up the camera.
void HuScrollBgCreateOnPlane(s32 priority, s16 sprite, void (*drawFunc)(HuScrollBg *), f32 fov, Vec *eye, Vec *target) {
    omObjData *obj;
    HuScrollBg *w;
    HuCamera *cam;
    Mtx unused; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it, in Mario Party 3 as well.

    obj = omAddObj(priority, 0, 0, -1, HuScrollBgUpdate);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    w = HuMemAllocTag(sizeof(HuScrollBg), OM_OBJ_TAG);
    obj->data = w;
    w->draw = drawFunc;
    w->sprite = sprite;
    HuCamOrbitFromEye(eye, target, &CZoom, &CRot, &Center);
    Hu3DCamSetPerspective(0, fov, 80.0f, 8000.0f);
    cam = gCameraList;
    HuViewPlaneHit(&w->pos, &HuScrollBgWork);
    w->zoom = CZoom;
    w->baseScaleX = cam->screenScale.x / 640.0f;
    w->baseScaleY = cam->screenScale.y / 480.0f;
    w->scaleX = w->baseScaleX;
    w->scaleY = w->baseScaleY;
    w->cam = cam;
}

// HuScrollBgCreateMultiOnPlane with every camera's reference plane set to the ground.
void HuScrollBgCreateMulti(u8 count, s32 priority, s16 *sprites, void (*draw)(HuScrollBg *), f32 fov, Vec *eye, Vec *target) {
    s32 i;

    for (i = 0; i < 4; i++) {
        HuScrollBgMultiWork[i].x = 0;
        HuScrollBgMultiWork[i].y = 1.0f;
        HuScrollBgMultiWork[i].z = 0;
    }
    HuScrollBgCreateMultiOnPlane(count, priority, sprites, draw, fov, eye, target);
}

// Same as HuScrollBgCreateOnPlane for several cameras.
void HuScrollBgCreateMultiOnPlane(u8 count, s32 priority, s16 *sprites, void (*draw)(HuScrollBg *), f32 fov, Vec *eye, Vec *target) {
    omObjData *obj;
    HuScrollBg *w;
    HuCamera *cam;
    s32 i;
    Mtx unused; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it, in Mario Party 3 as well.
    f32 near;
    f32 far;

    obj = omAddObj((s16)priority, 0, 0, -1, HuScrollBgUpdateMulti);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    w = obj->data = HuMemAllocTag(count * sizeof(HuScrollBg), OM_OBJ_TAG);
    HuCamOrbitFromEye(eye, target, &CZoom, &CRot, &Center);
    near = 80.0f;
    far = 8000.0f;
    obj->work[0] = count;
    for (i = 0; i < count; i++, w++) {
        Hu3DCamSetPerspective(i, fov, near, far);
        w->draw = draw;
        w->sprite = sprites[i];
        CZoomM[i] = CZoom;
        CRotM[i] = CRot;
        CenterM[i] = Center;
        cam = &gCameraList[i];
        HuViewPlaneHit(&w->pos, &HuScrollBgMultiWork[i]);
        w->zoom = CZoom;
        w->baseScaleX = cam->screenScale.x / 640.0f;
        w->baseScaleY = cam->screenScale.y / 480.0f;
        w->scaleX = w->baseScaleX;
        w->scaleY = w->baseScaleY;
        w->cam = cam;
    }
}

// Sets the RDP state used to draw the background.
void HuScrollBgSetupGfx(void) {
    gDPPipeSync(gMainGfxPos++);
    gDPSetCycleType(gMainGfxPos++, G_CYC_1CYCLE);
    gDPSetCombineLERP(gMainGfxPos++, TEXEL0, 0, TEXEL0_ALPHA, 0, TEXEL0, 0, PRIM_LOD_FRAC, 0, TEXEL0, 0, TEXEL0_ALPHA, 0, TEXEL0, 0, PRIM_LOD_FRAC, 0);
    gDPSetRenderMode(gMainGfxPos++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
    gDPSetTextureFilter(gMainGfxPos++, G_TF_BILERP);
    gDPSetTexturePersp(gMainGfxPos++, G_TP_NONE);
}

// Draws the background image in strips, scaled and offset to follow the camera.
void HuScrollBgDraw(HuScrollBg *bg) {
    HuSprite *spr;
    u16 width;
    u16 height;
    u16 rows;
    s16 ulx;
    s16 uly;
    s16 lrx;
    s16 lry;
    s32 t;
    f32 hw;
    f32 hh;
    f32 x0;
    f32 y;
    f32 x1;
    f32 y1;
    f32 step;
    f32 yEnd;

    spr = HuSprGet(bg->sprite, 0);
    width = spr->res->width;
    height = spr->res->height;
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->res->palette);
    ulx = bg->cam->screenLeft;
    uly = bg->cam->screenTop;
    lrx = bg->cam->screenRight;
    lry = bg->cam->screenBottom;
    gDPSetScissorFrac(gMainGfxPos++, G_SC_NON_INTERLACE, ulx * 4.0f, uly * 4.0f, lrx * 4.0f, lry * 4.0f);
    hw = width / 2.0f * bg->scaleX;
    hh = height / 2.0f * bg->scaleY;
    x0 = (lrx - ulx) / 2.0f - hw - bg->x + ulx;
    y = (lry - uly) / 2.0f - hh - bg->y + uly;
    x1 = (lrx - ulx) / 2.0f + hw - bg->x + ulx;
    y1 = (lry - uly) / 2.0f + hh - bg->y + uly;
    rows = 0x800 / width - 1;
    x1 -= 1.0f;
    y1 -= 1.0f;
    step = (f32)fabs((f64)y1 - y) / (u16)(height / rows);
    for (t = 0; t < height - 1; t += rows) {
        if (t + rows >= height - 1) {
            rows = height - t - 1;
        }
        yEnd = y + step;
        if (uly <= yEnd) {
            if (y1 < yEnd) {
                step = y1 - y;
            }
            gDPLoadTextureTile(gMainGfxPos++, spr->res->firstPixels, G_IM_FMT_CI, G_IM_SIZ_8b, width, height, 0, t, width,
                               t + rows, 0, G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(gMainGfxPos++, (s32)(x0 * 4.0f), (s32)(y * 4.0f), (s32)(x1 * 4.0f),
                                    (s32)((y + step) * 4.0f), G_TX_RENDERTILE, 0, t << 5,
                                    (s32)(1024.0f / bg->scaleX), (s32)(1024.0f / bg->scaleY));
        }
        y += step;
        if (lry <= y) {
            break;
        }
    }
}

// Updates the camera, works out the image scale and offset from how far the view has moved, and calls the draw function.
void HuScrollBgUpdate(omObjData *object) {
    HuScrollBg *w = object->data;
    Vec pos, at, up;
    Vec hit;
    Vec2f a;
    Vec2f b;
    f32 dist;
    f32 rot_x = CRot.x;
    f32 rot_y = CRot.y;

    pos.x = Center.x + CZoom * (sindf(rot_y) * cosdf(rot_x));
    pos.y = Center.y + -sindf(rot_x) * CZoom;
    pos.z = Center.z + cosdf(rot_y) * cosdf(rot_x) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rot_y) * sindf(rot_x);
    up.y = cosdf(rot_x);
    up.z = cosdf(rot_y) * sindf(rot_x);
    omOutViewDataSingle.x = pos.x;
    omOutViewDataSingle.z = pos.z;
    omOutViewDataSingle.rot = CRot.y;
    omOutViewDataSingle.fov = gCameraList->fov;
    omOutViewDataSingle.len = omOutViewDist;
    omOutViewDataSingle.dist = omOutViewBack;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
    dist = kmc_sqrtf((Center.x - pos.x) * (Center.x - pos.x) + (Center.y - pos.y) * (Center.y - pos.y) + (Center.z - pos.z) * (Center.z - pos.z));
    w->scaleX = w->zoom / dist * w->baseScaleX;
    w->scaleY = w->zoom / dist * w->baseScaleY;
    HuViewPlaneHit(&hit, &HuScrollBgWork);
    Hu3DCam3DToViewport(0, &hit, &a);
    Hu3DCam3DToViewport(0, &w->pos, &b);
    w->x = (a.x - b.x) * w->baseScaleX;
    w->y = (a.y - b.y) * w->baseScaleY;
    if (w->draw != NULL) {
        HuScrollBgSetupGfx();
        w->draw(w);
        gSPEndDisplayList(gMainGfxPos++);
    }
}

// HuScrollBgUpdate for each camera.
void HuScrollBgUpdateMulti(omObjData *object) {
    HuScrollBg *w = object->data;
    s32 i;

    HuScrollBgSetupGfx();
    for (i = 0; i < object->work[0]; i++, w++) {
        Vec pos, at, up;
        Vec hit;
        Vec2f a;
        Vec2f b;
        f32 dist;
        f32 rot_x = CRotM[i].x;
        f32 rot_y = CRotM[i].y;

        pos.x = CenterM[i].x + sindf(rot_y) * cosdf(rot_x) * CZoomM[i];
        pos.y = CenterM[i].y + -sindf(rot_x) * CZoomM[i];
        pos.z = CenterM[i].z + CZoomM[i] * (cosdf(rot_y) * cosdf(rot_x));
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        up.x = sindf(rot_y) * sindf(rot_x);
        up.y = cosdf(rot_x);
        up.z = cosdf(rot_y) * sindf(rot_x);
        omOutViewData[i].x = pos.x;
        omOutViewData[i].z = pos.z;
        omOutViewData[i].rot = CRotM[i].y;
        omOutViewData[i].fov = gCameraList[i].fov;
        omOutViewData[i].len = omOutViewDistM[i];
        omOutViewData[i].dist = omOutViewBackM[i];
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
        dist = kmc_sqrtf((CenterM[i].x - pos.x) * (CenterM[i].x - pos.x) + (CenterM[i].y - pos.y) * (CenterM[i].y - pos.y) + (CenterM[i].z - pos.z) * (CenterM[i].z - pos.z));
        w->scaleX = w->zoom / dist * w->baseScaleX;
        w->scaleY = w->zoom / dist * w->baseScaleY;
        HuViewPlaneHit(&hit, &HuScrollBgMultiWork[i]);
        Hu3DCam3DToViewport(0, &hit, &a);
        Hu3DCam3DToViewport(0, &w->pos, &b);
        w->x = (a.x - b.x) * w->baseScaleX;
        w->y = (a.y - b.y) * w->baseScaleY;
        if (w->draw != NULL) {
            w->draw(w);
            if (i != object->work[0] - 1) {
                gDPPipeSync(gMainGfxPos++);
            }
        }
    }
    gSPEndDisplayList(gMainGfxPos++);
}

// Finds where the camera's view line meets the plane through the origin with the given normal.
void HuViewPlaneHit(Vec *out, Vec *normal) {
    Vec eye;
    f32 rotX;
    f32 rotY;
    f32 dx, dy, dz;
    f32 dist;
    f32 t;

    rotX = CRot.x;
    rotY = CRot.y;
    eye.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    eye.y = -sindf(rotX) * CZoom + Center.y;
    eye.z = cosdf(rotY) * cosdf(rotX) * CZoom + Center.z;
    dist = kmc_sqrtf((Center.x - eye.x) * (Center.x - eye.x) + (Center.y - eye.y) * (Center.y - eye.y) + (Center.z - eye.z) * (Center.z - eye.z));
    dx = (eye.x - Center.x) / dist;
    dy = (eye.y - Center.y) / dist;
    dz = (eye.z - Center.z) / dist;
    dist = dx * normal->x + dy * normal->y + dz * normal->z;
    t = (-eye.x * normal->x + -eye.y * normal->y + -eye.z * normal->z) / dist;
    out->x = dx * t + eye.x;
    out->y = dy * t + eye.y;
    out->z = dz * t + eye.z;
}

// Converts a camera position and target into zoom, rotation and center.
void HuCamOrbitFromEye(Vec *eye, Vec *target, f32 *zoom, Vec *rot, Vec *center) {
    f32 m[4][4];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    f32 x;
    f32 y;

    dx = eye->x - target->x;
    dy = eye->y - target->y;
    dz = eye->z - target->z;
    *zoom = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
    angle = atan2df(dz, dx);
    rot->y = -(angle - 90.0f);
    angle = -angle;
    m[0][0] = m[2][2] = cosdf(angle);
    m[2][0] = -sindf(angle);
    m[0][2] = sindf(angle);
    m[1][1] = m[3][3] = 1.0f;
    m[1][0] = m[3][0] = m[0][1] = m[2][1] = m[3][1] = m[1][2] = m[3][2] = m[0][3] = m[1][3] = m[2][3] = 0.0f;
    x = dx * m[0][0] + dy * m[1][0] + dz * m[2][0];
    y = dx * m[0][1] + dy * m[1][1] + dz * m[2][1];
    rot->x = -atan2df(y, x);
    rot->z = 0.0f;
    center->x = target->x;
    center->y = target->y;
    center->z = target->z;
}

// Creates an object that ends the overlay after a number of updates, for practice games.
void omPracticeQuitCreate(void) {
    omPracticeQuitObj = omAddObj(0x7FD8, 0, 0, -1, omPracticeQuitUpdate);
    omSetStatBit(omPracticeQuitObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    *OM_GET_WORK_PTR(omPracticeQuitObj, u32) = omExitDelayTime;
}

// Counts down and then asks the overlay to end.
void omPracticeQuitUpdate(omObjData *obj) {
    u32 *timer = OM_GET_WORK_PTR(obj, u32);

    if (*timer == 0) {
        omSysExitReq = 1;
        return;
    }
    *timer -= 1;
}

// Creates the object that runs sound and music fades, with per-channel work arrays.
void HuAudFadeCreate(void) {
    HuSndFadeWork *w;
    s32 i;

    HuAudFadeObj = omAddObj(0x7FD8, 0, 0, -1, HuAudFadeProc);
    HuAudFadeObj->data = HuMemAllocTag(sizeof(HuSndFadeWork), OM_OBJ_TAG);
    w = HuAudFadeObj->data;
    HuSndConfigCopy(&HuAudSndConfig);
    HuAudFXChanNum = HuAudSndConfig.fxChannelNum;
    w->fadeVol = HuMemAllocTag(HuAudFXChanNum * 4, OM_OBJ_TAG);
    w->fadeStep = HuMemAllocTag(HuAudFXChanNum * 4, OM_OBJ_TAG);
    w->holdVol = HuMemAllocTag(HuAudFXChanNum * 4, OM_OBJ_TAG);
    w->holdStep = HuMemAllocTag(HuAudFXChanNum * 4, OM_OBJ_TAG);
    w->flags = HuMemAllocTag(HuAudFXChanNum, OM_OBJ_TAG);
    omSetStatBit(HuAudFadeObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    for (i = 0; i < HuAudFXChanNum; i++) {
        w->flags[i] = 0;
    }
}

// Object function: steps the fades of the sound effect channels: fades of a pause (flags 2 and 4) and fades out (flag 1).
void HuAudFadeProc(omObjData *obj) {
    HuSndFadeWork *w;
    s16 i;
    u8 flags;
    s32 playing;

    w = HuAudFadeObj->data;
    for (i = 0; i < HuAudFXChanNum; i++) {
        flags = w->flags[i];
        playing = HuSndSeStateGet(i);
        if (flags & 2) {
            if (playing == 0) {
                w->flags[i] &= ~1;
                w->flags[i] &= ~4;
            } else if (flags & 4) {
                w->holdVol[i] -= w->holdStep[i];
                if (w->holdVol[i] <= 0.0f) {
                    w->holdVol[i] = 0.0f;
                    HuSndSeVolSet(i, 0);
                    w->flags[i] &= ~4;
                } else {
                    HuSndSeVolSet(i, (s16)w->holdVol[i]);
                }
            }
        } else if (w->flags[i] & 1) {
            if (playing == 0) {
                w->flags[i] &= ~1;
            } else {
                w->fadeVol[i] -= w->fadeStep[i];
                if (w->fadeVol[i] <= 0.0f) {
                    w->fadeVol[i] = 0.0f;
                    HuSndSeVolSet(i, 0);
                    HuSndSeStop(i);
                    w->flags[i] &= ~1;
                } else {
                    HuSndSeVolSet(i, (s16)w->fadeVol[i]);
                }
            }
        }
    }
}
