/*
 * Mini-Game Park: the camera and its paths, the hand cursor, lists of models and the pictures. Nearly the same as
 * 395340.c of overlay 5C.
 */
#include "common.h"
#include "game/malloc.h"
#include "game/board.h"
#include "game/mgmode.h"
#include "game/matrix.h"
#include "libfuncs.h"

#define WRAP_ANGLE(a)                  \
    if ((a) >= 360.0f) {               \
        (a) -= 360.0f;                 \
    } else if ((a) < 0.0f) {           \
        (a) += 360.0f;                 \
    }
typedef struct CameraPose {
    /* 0x00 */ Vec rot;
    /* 0x0C */ Vec center;
    /* 0x18 */ f32 zoom;
} CameraPose;

typedef struct FrameWork {
    /* 0x00 */ s16 frame;
    /* 0x02 */ s16 count;
    /* 0x04 */ char unk_04[0x28];
} FrameWork;

typedef struct CameraKey {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ Vec center;
    /* 0x10 */ Vec rot;
    /* 0x1C */ Vec pos;
    /* 0x28 */ f32 dist;
} CameraKey;

extern s16 mgmode_CursorDispF; // is the cursor shown
extern s16 mgmode_CursorSpr; // the cursor
extern s16 mgmode_CursorX; // x of the cursor
extern CursorPlace *mgmode_CursorPlaces; // places of the cursor
extern s16 mgmode_CursorY; // y of the cursor
extern s16 mgmode_CursorPlaceNo; // place of the cursor
extern s16 mgmode_CursorSpeed; // frames of a move of the cursor
extern s16 mgmode_PictureSpr; // sprite with this picture
extern void *mgmode_PictureDataSave; // first data of the sprite, put back at the end
extern s16 mgmode_PictureAnim; // picture of the minigame
extern u16 *mgmode_PictureBuf[3]; // three buffers for pictures
extern s16 mgmode_PictureBufNo; // buffer that is used next
extern s16 mgmode_Models[]; // models of the screen
extern s16 mgmode_Motions[]; // motions of the models
extern s8 mgmode_CameraFixF; // the camera doesn't move
extern Vec mgmode_CameraPos; // position of the camera
extern Vec mgmode_CameraAt; // what the camera looks at
// "CZoom  %f CFovy %f\n"
extern Vec mgmode_CameraRot; // direction of the camera
extern f32 mgmode_CameraFov; // field of view
extern f32 mgmode_CameraNear; // nearest distance that is drawn
extern f32 mgmode_CameraFar; // farthest distance that is drawn
extern CameraPose *mgmode_ViewWork; // places of the camera in use

void mgmode_ModelPoseSet(ModelPose *models, s16 index, s16 model);
void mgmode_CursorFadeProc(void);
void mgmode_WorldToScreen(s16 camera, Vec *pos, Vec *out);
void mgmode_ScreenToWorld(s16 index, f32 depth, Vec2f *screen, Vec *out);

// Puts the camera to a stored view.
void mgmode_CameraSet(s16 index) {
    f32 angle;

    angle = mgmode_ViewWork[index].rot.x;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    mgmode_CameraRot.x = CRot.x = angle;
    angle = mgmode_ViewWork[index].rot.y;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    mgmode_CameraRot.y = CRot.y = angle;
    angle = mgmode_ViewWork[index].rot.z;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    mgmode_CameraRot.z = CRot.z = angle;
    Center = mgmode_ViewWork[index].center;
    CZoom = mgmode_ViewWork[index].zoom;
}

// Moves the camera to a stored view.
void mgmode_CameraMoveExec(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work)) {
    void (*func)(FrameWork *) = callback;
    Vec rotDiff;
    Vec centerDiff;
    Vec rot;
    Vec center;
    FrameWork work;
    f32 zoomDiff;
    f32 zoom;
    f32 diff;
    f32 rate;
    f32 angle;
    s16 i;

    diff = mgmode_ViewWork[index].rot.x - CRot.x;
    if (ABS(diff) > 180.0f) {
        if (mgmode_ViewWork[index].rot.x < CRot.x) {
            rotDiff.x = diff + 360.0f;
        } else {
            rotDiff.x = diff - 360.0f;
        }
    } else {
        rotDiff.x = diff;
    }
    diff = mgmode_ViewWork[index].rot.y - CRot.y;
    if (ABS(diff) > 180.0f) {
        if (mgmode_ViewWork[index].rot.y < CRot.y) {
            rotDiff.y = diff + 360.0f;
        } else {
            rotDiff.y = diff - 360.0f;
        }
    } else {
        rotDiff.y = diff;
    }
    diff = mgmode_ViewWork[index].rot.z - CRot.z;
    if (ABS(diff) > 180.0f) {
        if (mgmode_ViewWork[index].rot.z < CRot.z) {
            rotDiff.z = diff + 360.0f;
        } else {
            rotDiff.z = diff - 360.0f;
        }
    } else {
        rotDiff.z = diff;
    }
    centerDiff.x = mgmode_ViewWork[index].center.x - Center.x;
    centerDiff.y = mgmode_ViewWork[index].center.y - Center.y;
    centerDiff.z = mgmode_ViewWork[index].center.z - Center.z;
    zoomDiff = mgmode_ViewWork[index].zoom - CZoom;
    center = Center;
    rot = CRot;
    zoom = CZoom;
    work.count = count;
    if (mode == 1 || mode == 2) {
        for (i = 0; i <= count; i++) {
            if (mode != 2) {
                rate = sindf(i * 90.0f / count);
            } else if (i <= count / 2) {
                rate = (1.0f - cosdf(i * 180.0f / count)) * 0.5f;
            } else {
                rate = -cosdf(i * 180.0f / count) * 0.5f + 0.5f;
            }
            angle = rate * rotDiff.x + rot.x;
            WRAP_ANGLE(angle);
            mgmode_CameraRot.x = CRot.x = angle;
            angle = rate * rotDiff.y + rot.y;
            WRAP_ANGLE(angle);
            mgmode_CameraRot.y = CRot.y = angle;
            angle = rate * rotDiff.z + rot.z;
            WRAP_ANGLE(angle);
            mgmode_CameraRot.x = CRot.z = angle; // original bug: should be z
            Center.x = rate * centerDiff.x + center.x;
            Center.y = rate * centerDiff.y + center.y;
            Center.z = rate * centerDiff.z + center.z;
            CZoom = rate * zoomDiff + zoom;
            if (callback != (void *)-1) {
                work.frame = i;
                func(&work);
            }
            HuPrcVSleep();
        }
    } else {
        for (i = 0; i <= count; i++) {
            rate = 1.0f / count * i;
            angle = rate * rotDiff.x + rot.x;
            WRAP_ANGLE(angle);
            mgmode_CameraRot.x = CRot.x = angle;
            angle = rate * rotDiff.y + rot.y;
            WRAP_ANGLE(angle);
            mgmode_CameraRot.y = CRot.y = angle;
            angle = rate * rotDiff.z + rot.z;
            WRAP_ANGLE(angle);
            mgmode_CameraRot.x = CRot.z = angle; // original bug: should be z
            Center.x = rate * centerDiff.x + center.x;
            Center.y = rate * centerDiff.y + center.y;
            Center.z = rate * centerDiff.z + center.z;
            CZoom = rate * zoomDiff + zoom;
            if (callback != (void *)-1) {
                work.frame = i;
                func(&work);
            }
            HuPrcVSleep();
        }
    }
    mgmode_CameraSet(index);
}

// Moves the camera along a list of views.
void mgmode_CameraPathExec(CameraKey *keys, f32 speed, void (*callback)(s16 count, s16 index, s16 frame)) {
    f32 values[4];
    f32 times[4];
    CameraKey *prev = NULL;
    void (*func)(s16, s16, s16) = callback;
    f32 total = 0.0f;
    CameraKey *key;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    s16 i;
    s16 index;

    for (i = 0, key = keys; key->zoom != 0.0f; i++, key = &keys[i]) {
        key->pos.x = sindf(key->rot.y) * cosdf(key->rot.x) * key->zoom + key->center.x;
        key->pos.y = -sindf(key->rot.x) * key->zoom + key->center.y;
        key->pos.z = cosdf(key->rot.y) * cosdf(key->rot.x) * key->zoom + key->center.z;
        if (i > 0) {
            dx = prev->pos.x - key->pos.x;
            dy = prev->pos.y - key->pos.y;
            dz = prev->pos.z - key->pos.z;
            len = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            if (len == 0.0f) {
                len = speed * 10.0f;
            }
            total += len / speed;
            key->dist = total;
        }
        prev = key;
    }
    total -= 10.0f;
    index = 1;
    for (i = 10; i < total; i++) {
        if (i > keys[index + 1].dist) {
            index++;
        }
        times[0] = keys[index - 1].dist;
        times[1] = keys[index].dist;
        times[2] = keys[index + 1].dist;
        times[3] = keys[index + 2].dist;
        values[0] = keys[index - 1].center.x;
        values[1] = keys[index].center.x;
        values[2] = keys[index + 1].center.x;
        values[3] = keys[index + 2].center.x;
        Center.x = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].center.y;
        values[1] = keys[index].center.y;
        values[2] = keys[index + 1].center.y;
        values[3] = keys[index + 2].center.y;
        Center.y = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].center.z;
        values[1] = keys[index].center.z;
        values[2] = keys[index + 1].center.z;
        values[3] = keys[index + 2].center.z;
        Center.z = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].rot.x;
        values[1] = keys[index].rot.x;
        values[2] = keys[index + 1].rot.x;
        values[3] = keys[index + 2].rot.x;
        mgmode_CameraRot.x = CRot.x = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].rot.y;
        values[1] = keys[index].rot.y;
        values[2] = keys[index + 1].rot.y;
        values[3] = keys[index + 2].rot.y;
        mgmode_CameraRot.y = CRot.y = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].rot.z;
        values[1] = keys[index].rot.z;
        values[2] = keys[index + 1].rot.z;
        values[3] = keys[index + 2].rot.z;
        mgmode_CameraRot.z = CRot.z = HuCurveInterp(values, times, i);
        values[0] = keys[index - 1].zoom;
        values[1] = keys[index].zoom;
        values[2] = keys[index + 1].zoom;
        values[3] = keys[index + 2].zoom;
        CZoom = HuCurveInterp(values, times, i);
        if (CZoom >= 700.0f) {
            Hu3DCamSetPerspective(0, mgmode_CameraFov, mgmode_CameraNear, mgmode_CameraFar);
        }
        if (callback != (void *)-1) {
            func(total, index, i);
        }
        HuPrcVSleep();
    }
    index++;
    mgmode_CameraRot.x = CRot.x = keys[index].rot.x;
    mgmode_CameraRot.y = CRot.y = keys[index].rot.y;
    mgmode_CameraRot.z = CRot.z = keys[index].rot.z;
    CZoom = keys[index].zoom;
    Center.x = keys[index].center.x;
    Center.y = keys[index].center.y;
    Center.z = keys[index].center.z;
    HuWinPauseF = 0;
}

// Moves the hand cursor to its place.
void mgmode_CursorProc(void) {
    s16 prev;
    s16 i;
    s16 x0;
    s16 dx;
    s16 y0;
    s16 dy;
    f32 s;

    prev = -1;
    mgmode_CursorDispF = 0;
    mgmode_CursorSpr = InitEspriteSlot(espFileLoad(0x900F8), 0, 1);
    espPriSet(mgmode_CursorSpr, 1);
    espPosSet(mgmode_CursorSpr, 160, 120);
    espDispOff(mgmode_CursorSpr);
    mgmode_CursorX = 160;
    mgmode_CursorY = 120;
    mgmode_CursorSpeed = 10;
    omAddPrcObj(mgmode_CursorFadeProc, 0x3F00, 0x100, 0);
    while (TRUE) {
        HuPrcVSleep();
        if (mgmode_CursorDispF != 0) {
            if (prev != mgmode_CursorPlaceNo && mgmode_CursorPlaceNo != -1) {
                x0 = mgmode_CursorX;
                y0 = mgmode_CursorY;
                dx = mgmode_CursorPlaces[mgmode_CursorPlaceNo].x - mgmode_CursorX;
                dy = mgmode_CursorPlaces[mgmode_CursorPlaceNo].y - mgmode_CursorY;
                for (i = 1; i <= mgmode_CursorSpeed; i++) {
                    s = sindf(90.0f / mgmode_CursorSpeed * i);
                    mgmode_CursorX = x0 + dx * s;
                    mgmode_CursorY = y0 + dy * s;
                    espPosSet(mgmode_CursorSpr, mgmode_CursorX, mgmode_CursorY);
                    HuPrcVSleep();
                }
                prev = mgmode_CursorPlaceNo;
            }
        } else {
            prev = mgmode_CursorPlaceNo;
        }
        espPosSet(mgmode_CursorSpr, mgmode_CursorX, mgmode_CursorY);
    }
}

// Shows and hides the hand cursor.
void mgmode_CursorFadeProc(void) {
    s16 prev;
    s16 i;

    prev = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (prev == mgmode_CursorDispF) {
            continue;
        }
        if (mgmode_CursorDispF != 0) {
            espDispOn(mgmode_CursorSpr);
            for (i = 0; i < 5; i++) {
                espTPLvlSet(mgmode_CursorSpr, i * 63.75f);
                HuPrcVSleep();
            }
        } else {
            for (i = 0; i < 5; i++) {
                espTPLvlSet(mgmode_CursorSpr, 255.0f - i * 63.75f);
                HuPrcVSleep();
            }
            espDispOff(mgmode_CursorSpr);
        }
        prev = mgmode_CursorDispF;
    }
}

// Puts the cursor to a place.
void mgmode_CursorJump(s16 index) {
    mgmode_CursorX = mgmode_CursorPlaces[index].x;
    mgmode_CursorY = mgmode_CursorPlaces[index].y;
    mgmode_CursorPlaceNo = index;
}

// Sets the list of places for the cursor.
void mgmode_CursorTableSet(CursorPlace *points) {
    mgmode_CursorPlaces = points;
}

// Frames for a move of the cursor.
void mgmode_CursorSpeedSet(s16 time) {
    mgmode_CursorSpeed = time;
}

// Chooses the place of the cursor.
void mgmode_CursorPlaceSet(s16 point) {
    mgmode_CursorPlaceNo = point;
}

// Moves the camera with controller 2.
void mgmode_DebugCameraControl(void) {
    f32 spd;
    f32 rx;
    f32 ry;
    f32 len;
    f32 s;

    if (HuPadBtn[1] & D_CBUTTONS) {
        CZoom = (HuPadBtn[0] & Z_TRIG) ? CZoom + 30.0f : CZoom + 10.0f;
    }
    if ((HuPadBtn[1] & U_CBUTTONS) && CZoom - 10.0f != 0.0f) {
        CZoom = (HuPadBtn[1] & Z_TRIG) ? CZoom - 30.0f : CZoom - 10.0f;
    }
    rx = mgmode_CameraRot.x;
    ry = mgmode_CameraRot.y;
    spd = (HuPadBtn[1] & Z_TRIG) ? 5.0f : 2.0f;
    ry += (-HuPadStkX[1] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    mgmode_CameraRot.y = ry;
    rx += (HuPadStkY[1] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    mgmode_CameraRot.x = rx;
    CRot.x = (s16)mgmode_CameraRot.x;
    CRot.y = (s16)mgmode_CameraRot.y;
    spd = (HuPadBtn[1] & Z_TRIG) ? 10.0f : 2.0f;
    if (HuPadBtn[1] & U_JPAD) {
        Center.x += sindf(ry) * sindf(rx) * -spd;
        Center.y += cosdf(rx) * -spd;
        Center.z += cosdf(ry) * sindf(rx) * -spd;
    } else if (HuPadBtn[1] & D_JPAD) {
        Center.x += sindf(ry) * sindf(rx) * spd;
        Center.y += cosdf(rx) * spd;
        Center.z += cosdf(ry) * sindf(rx) * spd;
    } else if (HuPadBtn[1] & L_JPAD) {
        rx = gCameraList->pos.z - Center.z;
        s = -(gCameraList->pos.x - Center.x);
        len = 1.0f / kmc_sqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    } else if (HuPadBtn[1] & R_JPAD) {
        rx = -(gCameraList->pos.z - Center.z);
        s = gCameraList->pos.x - Center.x;
        len = 1.0f / kmc_sqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    }
    if (HuPadBtn[1] & L_CBUTTONS) {
        mgmode_CameraFov += 1.0f;
    }
    if (HuPadBtn[1] & R_CBUTTONS) {
        mgmode_CameraFov -= 1.0f;
    }
    Hu3DCamSetPerspective(0, mgmode_CameraFov, mgmode_CameraNear, mgmode_CameraFar);
    if (HuPadBtnDown[1] & B_BUTTON) {
        osSyncPrintf("CRot   (%f,%f,%f)\n", CRot.x, CRot.y, CRot.z);
        osSyncPrintf("Center (%f,%f,%f)\n", Center.x, Center.y, Center.z);
        osSyncPrintf("CZoom  %f CFovy %f\n", CZoom, mgmode_CameraFov);
    }
}

// Sets the camera each frame.
void mgmode_CameraProc(void) {
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    while (TRUE) {
        if (mgmode_CameraFixF == 0) {
            rx = CRot.x;
            ry = CRot.y;
            rz = CRot.z;
            pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
            pos.y = -sindf(rx) * CZoom + Center.y;
            pos.z = cosdf(ry) * cosdf(rx) * CZoom + Center.z;
            at.x = Center.x;
            at.y = Center.y;
            at.z = Center.z;
            ux = sindf(ry) * sindf(rx);
            uy = cosdf(rx);
            uz = cosdf(ry) * sindf(rx);
            dx = at.x - pos.x;
            dy = at.y - pos.y;
            dz = at.z - pos.z;
            len = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            dx /= len;
            dy /= len;
            dz /= len;
            up.x = MS_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            up.y = MS_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            up.z = MS_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            pos = mgmode_CameraPos;
            at = mgmode_CameraAt;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
        }
        omOutViewDataSingle.x = pos.x;
        omOutViewDataSingle.z = pos.z;
        omOutViewDataSingle.rot = CRot.y;
        omOutViewDataSingle.fov = gCameraList->fov;
        omOutViewDataSingle.len = omOutViewDist;
        omOutViewDataSingle.dist = omOutViewBack;
        Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
        Hu3DCamUpdateMtx(0);
        HuPrcVSleep();
    }
}

// Loads a list of models.
void mgmode_ModelListCreate(ModelPose *models) {
    ModelPose *entry = models;
    s16 model;
    s16 i;

    for (i = 0; entry->file != -1; entry++, i++) {
        model = ModelRead3(entry->file, entry->attr | 0x288);
        mgmode_Models[i] = model;
        mgmode_ModelPoseSet(models, i, model);
        mgmode_Motions[i] = Hu3DModelMotionGet(model);
        if (mgmode_Motions[i] != -1) {
            Hu3DMotionAttrChange(model, -1, entry->motAttr);
        }
    }
}

// Places a model of the list.
void mgmode_ModelPoseSet(ModelPose *models, s16 index, s16 model) {
    ModelPose *entry = &models[index];

    Hu3DModelPosSet(model, entry->pos.x * 5.0f * 0.5f, entry->pos.y * 5.0f * 0.5f, entry->pos.z * 5.0f * 0.5f);
    Hu3DModelRotSet(model, entry->rot.x, entry->rot.y, entry->rot.z);
    Hu3DModelScaleSet(model, 0.5f, 0.5f, 0.5f);
}

// Shows the models of one scene.
void mgmode_ModelSceneShow(ModelPose *models, s16 scene) {
    s32 i;

    for (i = 0; models->file != -1; models++, i++) {
        if (models->scene == scene && !(models->attr & 4) && HmfModelData[mgmode_Models[(s16)i]].hmf->srcVtxNum != 0) {
            Hu3DModelAttrChange(mgmode_Models[(s16)i], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(mgmode_Models[(s16)i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Position of a node in the world.
void mgmode_HookPosGet(s16 model, Vec *out, f32 (*mtx)[4]) {
    f32 xform[4][4];
    f32 world[4][4];
    HmfModel *m;

    m = &HmfModelData[model];
    HuMtxTransF(xform, m->pos.x, m->pos.y, m->pos.z);
    Hu3DMtxRotApply(xform, m->rot.x, m->rot.y, m->rot.z);
    Hu3DMtxScaleApply(xform, m->scale.x, m->scale.y, m->scale.z);
    Hu3DMtxCat(mtx, xform, world);
    out->x = world[0][0] + world[1][0] + world[2][0] + world[3][0];
    out->y = world[0][1] + world[1][1] + world[2][1] + world[3][1];
    out->z = world[0][2] + world[1][2] + world[2][2] + world[3][2];
}

// Position of a node on the screen.
void mgmode_HookScreenPosGet(s16 model, Vec *out, f32 (*mtx)[4]) {
    Vec pos;

    mgmode_HookPosGet(model, &pos, mtx);
    mgmode_WorldToScreen(0, &pos, out);
}

// Position of a point on the screen.
void mgmode_WorldToScreen(s16 camera, Vec *point, Vec *out) {
    f32 view[4][4];
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;

    rx = CRot.x;
    ry = CRot.y;
    pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
    pos.y = Center.y + -sindf(rx) * CZoom;
    pos.z = Center.z + cosdf(ry) * cosdf(rx) * CZoom;
    at = Center;
    up.x = sindf(ry) * sindf(rx);
    up.y = cosdf(rx);
    up.z = cosdf(ry) * sindf(rx);
    HuMtxLookAtF(view, pos.x, pos.y, pos.z, at.x, at.y, at.z, up.x, up.y, up.z);
    x = point->x;
    y = point->y;
    z = point->z;
    x -= pos.x;
    y -= pos.y;
    z -= pos.z;
    vx = x * view[0][0] + y * view[1][0] + z * view[2][0];
    vy = x * view[0][1] + y * view[1][1] + z * view[2][1];
    vz = x * view[0][2] + y * view[1][2] + z * view[2][2];
    x = sindf(mgmode_CameraFov / 2.0f) / cosdf(mgmode_CameraFov / 2.0f) * vz * (4.0f / 3.0f);
    y = sindf(mgmode_CameraFov / 2.0f) / cosdf(mgmode_CameraFov / 2.0f) * vz;
    if (vz < 0.0f) {
        out->x = vx * (160.0f / -x) + 160.0f;
        out->y = vy * (120.0f / y) + 120.0f;
    } else {
        out->x = out->y = -200.0f;
    }
}

// Point in the world behind a place on the screen.
void mgmode_ScreenToWorld(s16 index, f32 depth, Vec2f *screen, Vec *out) {
    f32 view[4][4];
    Vec pos;
    Vec at;
    Vec up;
    CameraPose *pose;
    f32 rx;
    f32 ry;
    f32 zoom;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 u;
    f32 v;

    pose = &mgmode_ViewWork[index];
    rx = pose->rot.x;
    ry = pose->rot.y;
    zoom = pose->zoom;
    pos.x = sindf(ry) * cosdf(rx) * zoom + pose->center.x;
    pos.y = -sindf(rx) * zoom + pose->center.y;
    pos.z = cosdf(ry) * cosdf(rx) * zoom + pose->center.z;
    at = pose->center;
    up.x = sindf(ry) * sindf(rx);
    up.y = cosdf(rx);
    up.z = cosdf(ry) * sindf(rx);
    z = -depth;
    HuMtxLookAtF(view, pos.x, pos.y, pos.z, at.x, at.y, at.z, up.x, up.y, up.z);
    y = sindf(mgmode_CameraFov / 2.0f) / cosdf(mgmode_CameraFov / 2.0f) * z;
    x = y * (4.0f / 3.0f);
    vx = 320.0f - screen->x;
    vy = 240.0f - screen->y;
    u = vx / 320.0f;
    v = (240.0f - vy) / 240.0f;
    vx = 2.0f * x * u - x;
    vy = 2.0f * y * v - y;
    out->x = vx * view[0][0] + vy * view[0][1] + z * view[0][2] + pos.x;
    out->y = vx * view[1][0] + vy * view[1][1] + z * view[1][2] + pos.y;
    out->z = vx * view[2][0] + vy * view[2][1] + z * view[2][2] + pos.z;
}

// Creates the picture and memory for it.
s16 mgmode_PictureCreate(void) {
    s16 sprGrp;
    s16 i;

    mgmode_PictureAnim = espFileLoad(0x900C9);
    sprGrp = InitEspriteSlot(mgmode_PictureAnim, 0, 1);
    mgmode_PictureSpr = sprGrp;
    for (i = 0; i < ARRAY_COUNT(mgmode_PictureBuf); i++) {
        mgmode_PictureBuf[i] = HuMemAllocTag(0x6000, OM_OBJ_TAG);
    }
    mgmode_PictureDataSave = HuSprGet(espData[sprGrp].sprGrp, 0)->res->images->pixels;
    mgmode_PictureBufNo = 0;
    espDispOff(sprGrp);
    return sprGrp;
}

// Loads and unpacks a picture.
void mgmode_PictureLoad(s16 file) {
    HvqImageHeader *imageData;
    HvqFileHeader *decodeData;
    u8 *workBuffer;

    imageData = DataRead(file | 0xB0000);
    decodeData = DataRead((file + 1) | 0xB0000);
    hvqMpsInit1(0xFF);
    hvqMpsDecodeStart1(decodeData);
    workBuffer = HuMemMemoryAllocPerm(0xC00);
    hvqMpsDecode1(imageData, mgmode_PictureBuf[mgmode_PictureBufNo], 0x80, workBuffer);
    HuMemMemoryFreePerm(workBuffer);
    DataClose(imageData);
    DataClose(decodeData);
    HuSprGet(espData[mgmode_PictureSpr].sprGrp, 0)->res->images->pixels =
        mgmode_PictureBuf[mgmode_PictureBufNo];
    mgmode_PictureBufNo++;
    if (mgmode_PictureBufNo >= ARRAY_COUNT(mgmode_PictureBuf)) {
        mgmode_PictureBufNo = 0;
    }
    espDispOn(mgmode_PictureSpr);
}

// Removes the picture.
void mgmode_PictureKill(void) {
    s16 i;

    HuSprGet(espData[mgmode_PictureSpr].sprGrp, 0)->res->images->pixels = mgmode_PictureDataSave;
    espKill(mgmode_PictureSpr);
    SprAnimKill(mgmode_PictureAnim);
    for (i = 0; i < ARRAY_COUNT(mgmode_PictureBuf); i++) {
        HuMemFree(mgmode_PictureBuf[i]);
    }
}
