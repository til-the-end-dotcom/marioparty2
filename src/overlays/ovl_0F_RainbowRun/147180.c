/*
 * Rainbow Run, helpers: camera, leaving the game early, shadow, the stick, the boxes for collisions,
 * and random numbers.
 */
#include "common.h"
#include "types.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "game/mgitem.h"
#include "game/careffect.h"
#include "overlays/ovl_0F.h"
#include "libfuncs.h"

extern s32 rainbowRun_randSeed; // seed of the random numbers
extern s8 rainbowRun_isExitStarted; // the overlay is left early

extern f32 rainbowRun_boxZ; // z of the box in which the runner can move
extern Vec2f rainbowRun_shakeOfs[4]; // offsets of the shaking screen
extern s8 rainbowRun_stickXs[8]; // last eight x values of the stick
extern s8 rainbowRun_stickYs[8]; // last eight y values of the stick
extern s8 rainbowRun_stickNo; // next entry in stickXs and stickYs
extern u16 rainbowRun_lastButtons; // buttons that were held when the input was cleared

s32 rainbowRun_RandStep(u32 seed);

// Sets the camera.
void rainbowRun_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    CZoom = rainbowRun_cameraZoom = zoom;
    CRot.x = rainbowRun_cameraRotX = rotX;
    CRot.y = rainbowRun_cameraRotY = rotY;
    CRot.z = rainbowRun_cameraRotZ = rotZ;
    Center.x = rainbowRun_cameraX = x;
    Center.y = rainbowRun_cameraY = y;
    Center.z = rainbowRun_cameraZ = z;
}

// Sets the camera, and shakes it after a hit.
void rainbowRun_CameraUpdate(void) {
    f32 shakeX;
    f32 shakeY;

    if (rainbowRun_isShaking == 1) {
        shakeX = rainbowRun_shakeOfs[rainbowRun_shakeTimer & 3].x;
        shakeY = rainbowRun_shakeOfs[rainbowRun_shakeTimer & 3].y;
        Center.x = shakeX + rainbowRun_cameraX;
        Center.y = shakeY + rainbowRun_cameraY;
        if (++rainbowRun_shakeTimer > 10) {
            rainbowRun_isShaking = 0;
            rainbowRun_shakeTimer = 0;
        }
    } else {
        Center.x = rainbowRun_cameraX;
        Center.y = rainbowRun_cameraY;
    }
    CZoom = rainbowRun_cameraZoom;
    CRot.x = rainbowRun_cameraRotX;
    CRot.y = rainbowRun_cameraRotY;
    CRot.z = rainbowRun_cameraRotZ;
    Center.z = rainbowRun_cameraZ;
}

// Leaves the game early.
void rainbowRun_ExitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        if (rainbowRun_isExitStarted == 0) {
            InitFadeOut(0, 20);
            rainbowRun_isExitStarted = 1;
        } else if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(40);
            GMesGlyphKill();
            omOvlReturnEx(1);
        }
    }
}

// Keeps the shadow under a player. Nothing calls it.
void rainbowRun_ShadowUpdate(omObjData *obj) {
    f32 size = 0.4f - obj->trans.y * 0.0015f;

    Hu3DModelScaleSet(obj->model[1], size, 0.0f, size);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.4f, obj->trans.z);
}

/* direction of the control stick averaged over eight frames, or -1 when it is near the centre. Nothing calls it. */
f32 rainbowRun_StickDirGet(void) {
    s8 port = ((MgPlayerData *)MgPlayerObjs[0]->data)->padNo;
    s8 y = HuPadStkY[port];
    s8 x = HuPadStkX[port];
    f32 sumX;
    f32 sumY;
    f32 direction;
    s16 i;

    if (x > 60) {
        x = 60;
    }
    if (y > 60) {
        y = 60;
    }
    if (x < -60) {
        x = -60;
    }
    if (y < -60) {
        y = -60;
    }
    rainbowRun_stickXs[rainbowRun_stickNo] = (f32)x;
    rainbowRun_stickYs[rainbowRun_stickNo] = (f32)y;
    rainbowRun_stickNo = (rainbowRun_stickNo + 1) & 7;
    sumX = 0.0f;
    sumY = 0.0f;
    for (i = 0; i < 8; i++) {
        sumX += rainbowRun_stickXs[i];
        sumY += rainbowRun_stickYs[i];
    }
    sumX /= 8.0f;
    sumY /= 8.0f;
    if (sumX * sumX + sumY * sumY > 100.0f) {
        direction = atan2df(sumX, -sumY) + 180.0f;
    } else {
        direction = -1.0f;
    }
    return direction;
}

/* matrix for a rotation around an axis that goes through a point. Nothing calls it. */
void rainbowRun_AxisMtxGet(Vec *point, Vec *axis, f32 angle, f32 (*mtx)[4]) {
    f32 sin;
    f32 cos;
    f32 t;
    f32 x;
    f32 y;
    f32 axisX;
    f32 axisY;
    f32 axisZ;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 xx;
    f32 yy;
    f32 zz;

    sincosdf(angle, &sin, &cos);
    t = 1.0f - cos;
    x = point->z;
    y = point->y;
    axisX = axis->x;
    axisY = axis->y;
    axisZ = axis->z;
    xy = axisX * axisY;
    yz = axisY * axisZ;
    zx = axisZ * axisX;
    xx = axisX * axisX;
    yy = axisY * axisY;
    zz = axisZ * axisZ;
    axisX *= sin;
    axisY *= sin;
    axisZ *= sin;
    mtx[3][3] = 1.0f;
    mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
    mtx[0][0] = t * xx + cos;
    mtx[0][1] = t * xy + axisZ;
    mtx[0][2] = t * zx - axisY;
    mtx[1][0] = t * xy - axisZ;
    mtx[1][1] = t * yy + cos;
    mtx[1][2] = t * yz + axisX;
    mtx[2][0] = t * zx + axisY;
    mtx[2][1] = t * yz - axisX;
    mtx[2][2] = t * zz + cos;
    mtx[3][0] = x * t * (1.0f - xx) + y * (axisZ - t * xy) - x * (t * zx + axisY);
    mtx[3][1] = -x * (t * xy + axisZ) + y * t * (1.0f - yy) + x * (axisX - t * yz);
    mtx[3][2] = x * (axisY - t * zx) - y * (t * yz + axisX) + x * t * (1.0f - zz);
}

// Clears the controller of a player, all but START.
void rainbowRun_PadClear(void *data) {
    MgPlayerData *player = data;
    u16 buttons = 0;

    if (HuPadBtn[player->padNo] & START_BUTTON) {
        buttons |= START_BUTTON;
    }
    HuPadBtnDown[player->padNo] = HuPadBtn[player->padNo] = buttons;
    HuPadBtnDown[player->padNo] = buttons & (buttons ^ rainbowRun_lastButtons);
    rainbowRun_lastButtons = buttons;
    HuPadStkX[player->padNo] = 0;
    HuPadStkY[player->padNo] = 0;
}

// Moves the box in which the runner can move.
void rainbowRun_BoxMove(omObjData *obj, f32 step) {
    rainbowRun_boxZ -= step;
    MgObjBoxSet(obj, -4000.0f, -800.0f, -1200.0f, 800.0f, rainbowRun_boxZ + 1200.0f);
    MgObjNoBounceSet(obj);
}

// One step of the random numbers.
s32 rainbowRun_RandStep(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= guRandom();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

// Next random number.
u32 rainbowRun_RandNext(void) {
    return rainbowRun_randSeed = rainbowRun_RandStep(rainbowRun_randSeed);
}
