/*
 * Bowl Over, helpers: camera, leaving the game early, shadow, holding and releasing the shell, and its
 * walls. The functions for the stick and for random numbers are never called.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "types.h"
#include "game/mgitem.h"
#include "game/careffect.h"
#include "overlays/ovl_0E.h"
#include "game/mgobj.h"
#include "game/mgplayer_defs.h"
#include "libfuncs.h"

extern s8 bowlOver_isExitStarted; // the overlay is left early

extern u16 bowlOver_isGutter; // the ball has fallen into the gutter
extern f32 bowlOver_gravity; // used for the first speed of the ball
extern s8 bowlOver_stickXs[8]; // last eight x values of the stick
extern s8 bowlOver_stickYs[8]; // last eight y values of the stick
extern s8 bowlOver_stickNo; // next entry in stickXs and stickYs

extern s32 bowlOver_randSeed; // seed of the random numbers

void bowlOver_CameraSet(s16 camera, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void bowlOver_BallRelease(omObjData *obj, f32 x, f32 y, f32 z);
s16 bowlOver_BallWallCheck(omObjData *obj, f32 *velX, f32 *velZ);
void bowlOver_ExitCheck(omObjData *obj);
s32 bowlOver_BallHold(omObjData *obj, omObjData *other);

s32 bowlOver_RandStep(u32 seed);

// Sets the camera.
void bowlOver_CameraSet(s16 camera, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    CZoomM[camera] = zoom;
    CRotM[camera].x = rotX;
    CRotM[camera].y = rotY;
    CRotM[camera].z = rotZ;
    CenterM[camera].x = x;
    CenterM[camera].y = y;
    CenterM[camera].z = z;
}

// Leaves the game early.
void bowlOver_ExitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        if (bowlOver_isExitStarted == 0) {
            InitFadeOut(0, 20);
            bowlOver_isExitStarted = 1;
        } else if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(40);
            GMesGlyphKill();
            omOvlReturnEx(1);
        }
    }
}

// Keeps the shadow under a pin, smaller when it jumps.
void bowlOver_ShadowUpdate(omObjData *obj) {
    f32 size = 0.4f - obj->trans.y * 0.0015f;

    Hu3DModelScaleSet(obj->model[1], size * 2.5, 1.0f, size * 2.5);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.0f, obj->trans.z);
}

// The bowler lets the shell go.
void bowlOver_BallRelease(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *data = obj->data;
    omObjData *ball = data->holdObj;
    MgItemWork *ballWork = ball->data;

    data->stateFlags &= ~MG_PLAYER_HOLD;
    ballWork->flags &= ~MG_ITEM_HELD;
    Hu3DModelAttrChange(ball->model[0], HU3D_ATTR_HOOK, 0);
    Hu3DMotionOverlayClear(obj->model[0]);
    ballWork->velY = -bowlOver_gravity * 0.8f;
    ballWork->rotY = data->angle;
    ball->trans.x = x;
    ball->trans.y = y;
    ball->trans.z = z;
    data->holdObj = NULL;
    data->speedScale = 1.0f;
}

// The bowler holds the shell.
s32 bowlOver_BallHold(omObjData *obj, omObjData *other) {
    MgPlayerData *work = obj->data;
    MgItemWork *otherWork = other->data;

    if (!(otherWork->flags & MG_ITEM_CARRY)) {
        return FALSE;
    }
    if (otherWork->flags & MG_ITEM_HELD) {
        return FALSE;
    }
    if (work->stateFlags & MG_PLAYER_HOLD) {
        return FALSE;
    }
    work->stateFlags |= MG_PLAYER_HOLD;
    otherWork->flags |= MG_ITEM_HELD;
    work->holdObj = other;
    Hu3DModelHookSet(other->model[0], obj->model[0], "item_hook");
    Hu3DModelAttrChange(other->model[0], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    work->speedScale = otherWork->holdSpeedScale;
    return TRUE;
}

/* start of a constant table; no code reads these three values */
const f32 bowlOver_unusedTable[] = { 259.2260132f, -281.0872498f, -354.0884399f };

/* direction of the control stick averaged over eight frames, or -1 when it is near the centre. Nothing calls it. */
f32 bowlOver_StickDirGet(void) {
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
    bowlOver_stickXs[bowlOver_stickNo] = (f32)x;
    bowlOver_stickYs[bowlOver_stickNo] = (f32)y;
    bowlOver_stickNo = (bowlOver_stickNo + 1) & 7;
    sumX = 0.0f;
    sumY = 0.0f;
    for (i = 0; i < 8; i++) {
        sumX += bowlOver_stickXs[i];
        sumY += bowlOver_stickYs[i];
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

/* direction of the control stick, or -1 when it is near the centre. Nothing calls it. */
f32 bowlOver_StickDirGet2(void) {
    s8 port = ((MgPlayerData *)MgPlayerObjs[0]->data)->padNo;
    s8 y = HuPadStkY[port];
    s8 x = HuPadStkX[port];
    f32 stickX;
    f32 stickY;
    f32 direction;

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
    stickX = x;
    stickY = y;
    if (stickX * stickX + stickY * stickY > 100.0f) {
        direction = atan2df(stickX, -stickY) + 180.0f;
    } else {
        direction = -1.0f;
    }
    return direction;
}

/* the walls beside the pins on each lane */
const BowlRange bowlOver_laneRanges[3] = {
    { -435.3308105f, 369.9980164f },
    { -325.0f, 437.3025208f },
    { -450.1575012f, 322.1704712f },
};

/* the ball against the walls at the start, the gutters along the lane and the walls beside the pins */
s16 bowlOver_BallWallCheck(omObjData *obj, f32 *velX, f32 *velZ) {
    f32 pos[4];
    s32 hit = 0;

    if (bowlOver_isGutter == 0) {
        if (obj->trans.z > -4650.0f) {
            if (obj->trans.z < -1020.0f) {
                pos[0] = obj->trans.x;
                pos[1] = obj->trans.y;
                pos[2] = obj->trans.z;
                pos[3] = 0.0f;
                Hu3DGridHitCheck(MgFloorObjs[0]->model[0], &MgHitList, MgFaceCallInsideCheck, (Vec *)pos);
                if (Hu3DGridHitListNext(&MgHitList) == NULL && bowlOver_isGutter == 0) {
                    HuAudFXPlay(0x180);
                    bowlOver_isGutter = 1;
                }
            } else {
                pos[0] = obj->trans.x + 80.0f;
                pos[1] = obj->trans.y;
                pos[2] = obj->trans.z;
                pos[3] = 0.0f;
                Hu3DGridHitCheck(MgFloorObjs[0]->model[0], &MgHitList, MgFaceCallInsideCheck, (Vec *)pos);
                if (Hu3DGridHitListNext(&MgHitList) == NULL) {
                    *velX = -20.0f;
                    hit = 1;
                    HuAudFXPlay(0x187);
                } else {
                    pos[0] = obj->trans.x - 80.0f;
                    pos[1] = obj->trans.y;
                    pos[2] = obj->trans.z;
                    pos[3] = 0.0f;
                    Hu3DGridHitCheck(MgFloorObjs[0]->model[0], &MgHitList, MgFaceCallInsideCheck, (Vec *)pos);
                    if (Hu3DGridHitListNext(&MgHitList) == NULL) {
                        *velX = 20.0f;
                        hit = 1;
                        HuAudFXPlay(0x187);
                    }
                }
            }
        } else {
            if (bowlOver_laneRanges[bowlOver_lane].min + 50.0f > obj->trans.x + *velX) {
                obj->trans.x = bowlOver_laneRanges[bowlOver_lane].min + 50.0f;
                *velX = 30.0f;
                hit = 1;
                HuAudFXPlay(0x187);
            } else if (bowlOver_laneRanges[bowlOver_lane].max - 50.0f < obj->trans.x + *velX) {
                obj->trans.x = bowlOver_laneRanges[bowlOver_lane].max - 50.0f;
                *velX = -30.0f;
                hit = 1;
                HuAudFXPlay(0x187);
            }
        }
    }
    return hit;
}

/* matrix for a rotation around an axis that goes through a point */
void bowlOver_AxisMtxGet(Vec *point, Vec *axis, f32 angle, f32 (*mtx)[4]) {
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

// One step of the random numbers. Nothing calls this and the next function.
s32 bowlOver_RandStep(u32 seed) {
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
void bowlOver_RandNext(void) {
    bowlOver_randSeed = bowlOver_RandStep(bowlOver_randSeed);
}
