/*
 * Start of the program (ultraMain and the idle thread), followed by the physics shared by the
 * minigames: items that can be carried and thrown (MgItem), collision with floors, walls, boxes,
 * cylinders and other players, and the per-frame movement of a minigame player (MgPlayerMain).
 *
 * Actions such as jumping and punching are in B6E0.c, setup functions in C8E0.c and motions in
 * 19BF0.c. Mario Party 3 has the start of the program in src/1060.c. No equivalent of this physics
 * code was found there.
 */
#include "common.h"
#include "PR/os.h"
#include "math.h"
#include "types.h"
#include "engine/input.h"
#include "engine/mallocblock.h"
#include "game/audio.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "engine/debug.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "libfuncs.h"
#include "game/mgplayer_defs.h"

#define VEC_IS_ZERO(v) ((v).x == 0.0f && (v).y == 0.0f && (v).z == 0.0f)
#define OBJ_IS_UNMOVED(obj) (VEC_IS_ZERO((obj)->trans) && VEC_IS_ZERO((obj)->rot))

#define STICK_DEAD_ZONE 8
#define STICK_IS_TILTED(x, y) (abs(x) > STICK_DEAD_ZONE || abs(y) > STICK_DEAD_ZONE)
#define STICK_IS_RELEASED(x, y) (abs(x) < STICK_DEAD_ZONE && abs(y) < STICK_DEAD_ZONE)

extern u8 idleThreadStack[2048];
extern OSThread idleThread;
extern OSThread mainThread;
extern Vec mgItemPosOld;
extern f32 MgItemFallSpeedMax; // limit of the fall speed of a grabbed or thrown item
extern f32 MgItemSpeedMax; // speed limit of an item
extern f32 MgItemTiltStep; // how far the tilt test of an item looks, in degrees
extern f32 MgItemGravity; // added to the vertical speed of an item every frame
extern s16 MgWallHitNum; // number of walls hit in this step, see MgWallNormals
extern f32 MgObjMtxInv[4][4];
extern f32 MgObjMtx[4][4];
extern Vec MgWallNormals[]; // normal of each wall that was hit

extern Vec mgPlayerPosOld;
extern Vec MgWallPos[]; // position of the player at each wall that was hit
extern s8 mgWallCode; // kind of the last wall that was touched, -1 for none

extern u8 MgDebugToggleF; // line 0 of the debug menu of MgDebugCamera; nothing else reads it
extern s8 MgDebugMenuNo; // line of the debug menu of MgDebugCamera

extern f32 MgDebugRadius; // line 8 of the debug menu of MgDebugCamera
extern f32 MgDebugHeight; // line 9 of the debug menu of MgDebugCamera

s8 MgPlayerWallCheck(omObjData *obj, HmfHitCircle *sphere, f32 speed);
void thread1_idle(void *arg);
f32 MgItemCollide(omObjData *obj, f32 x, f32 y, f32 z);
void MgItemRideUpdate(omObjData *obj, Vec *normal);
void MgItemTiltUpdate(omObjData *obj, Vec *normal);
void MgItemPushAdd(MgItemWork *work);
void MgItemSpeedUpdate(omObjData *obj);
void MgItemAngleUpdate(omObjData *obj);
f32 MgItemFloorCheck(omObjData *obj, HmfHitCircle *sphere);
void MgItemShadowUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 floorY, Vec *normal);
f32 MgItemFloorHeightGet(omObjData *obj, HmfHitCircle *sphere, Vec *normal);
void MgItemObjPush(omObjData *obj, f32 x, f32 y, f32 z);
void MgItemWallCheck(omObjData *obj, HmfHitCircle *sphere);
void MgItemWallBounce(omObjData *obj);
void MgItemTimerUpdate(omObjData *obj);
f32 MgTriHeightGet(f32 x, f32 y, f32 z, s16 (*verts)[3], s16 *face, Vec *dir, Vec *out);
s32 MgMeshWallCollideMtx();
void MgBoxCollide(omObjData *obj, HmfHitCircle *sphere);
void MgCircleInCollide(omObjData *obj, HmfHitCircle *sphere);
void MgCylinderCollide(omObjData *obj, HmfHitCircle *sphere, f32 height);
void MgBoxWallCollide(omObjData *obj, HmfHitCircle *sphere, f32 height);

f32 MgTopCollide(omObjData *obj, MgPlayerData *player, f32 y);
f32 MgUndersideCheck(omObjData *obj, MgPlayerData *player, f32 hitY, f32 y, Vec *normal);
s32 MgTriSideCheck(Vec *pos, s16 *face, s16 (*verts)[3]);
s32 MgSphereFaceHitSide(HmfHitCircle *sphere, s16 *face, s16 (*verts)[3]);
f32 MgEdgeSideGet(f32 x, f32 y, f32 z, s16 *a, s16 *b, Vec *dir);
s32 MgFaceInsideCheck(Vec *pos, s16 *face, s16 (*verts)[3], Vec *dir);
s32 MgFaceInsideCheckXZ(Vec *pos, s16 *face, s16 (*verts)[3]);
s32 MgPlayerPlayerCollide(omObjData *obj, f32 x, f32 y, f32 z);
void MgPlayerPushFace(omObjData *obj);
s32 MgBoxCornerCheck(HmfHitCircle *sphere, MgObjWork *work);
void MgPlayerBump(omObjData *obj, HmfHitCircle *sphere, f32 speed);
void MgPlayerTiltUpdate(omObjData *obj, Vec *normal);
void MgWallNormalSet(f32 x, f32 y, f32 z);
void MgWallPosSet(f32 x, f32 y, f32 z);

void MgItemGet(omObjData *playerObj, omObjData *obj);

f32 MgPlayerSpeedStepGet(f32 speed);
void MgPlayerSink(omObjData *obj, f32 x, f32 y, f32 z);

// Entry point: set up libultra, clear the frame buffers and start the first thread.
void ultraMain(void) {
    __osInitialize_common();
    InitSchedulerEvent();
    osCreateThread(&idleThread, 1, thread1_idle, NULL, &idleThreadStack[2048], 10);
    osStartThread(&idleThread);
}

// Start the game thread, then stay behind as the idle thread.
void thread1_idle(void *arg) {
    osCreateThread(&mainThread, 3, (void (*)(void *))HuMainThread, arg, &gThread3Stack, 2);
    osStartThread(&mainThread);
    osSetIntMask(0x3FFF01);
    osSetThreadPri(NULL, 0);

    // idle forever
    while (1) {}
}

/* moves an item for one frame */
void MgItemMain(omObjData *obj) {
    MgItemWork *work = obj->data;
    s32 result = 1;
    f32 x;
    f32 y;
    f32 z;
    f32 rotY;
    f32 floorY;

    if (work->flags & MG_ITEM_CARRY) {
        if (work->flags & MG_ITEM_HELD) {
            return;
        }
    }
    MgFloorPushX = MgFloorPushZ = 0.0f;
    mgItemPosOld.x = x = obj->trans.x;
    mgItemPosOld.y = y = obj->trans.y;
    mgItemPosOld.z = z = obj->trans.z;
    rotY = work->rotY;
    if (work->callbacks[0] == NULL || work->callbacks[0](obj) != 1) {
        x += sindf(rotY) * work->speed;
        z += cosdf(rotY) * work->speed;
        MgItemPushAdd(work);
        if (work->velY != VEL_Y_GROUNDED) {
            y += work->velY * work->velY * ((work->velY >= 0.0f) ? -35.0f : 35.0f);
            work->velY += MgItemGravity;
            if (work->velY > MgItemFallSpeedMax) {
                work->velY = MgItemFallSpeedMax;
            }
            floorY = MgItemCollide(obj, x, y, z);
            if (y < floorY) {
                if (work->callbacks[4] != NULL) {
                    result = work->callbacks[4](obj);
                }
                y = floorY;
                if (result != 1) {
                    work->velY = -work->velY * 0.7f;
                    if (work->velY >= -0.4f) {
                        work->velY = VEL_Y_GROUNDED;
                    }
                    // The original game passes the work data here where the object belongs.
                    MgItemSpeedUpdate((omObjData *)work);
                }
            }
        } else {
            y = MgItemCollide(obj, x, y, z);
            MgItemSpeedUpdate(obj);
            MgItemAngleUpdate(obj);
        }
        MgObjTransSet(obj, x + MgFloorPushX, y, z + MgFloorPushZ);
        MgItemTimerUpdate(obj);
        if (work->callbacks[1] != NULL) {
            work->callbacks[1](obj);
        }
    }
}

// Collides with players and walls, then returns the floor height.
f32 MgItemCollide(omObjData *obj, f32 x, f32 y, f32 z) {
    MgItemWork *work = obj->data;
    HmfHitCircle sphere;

    sphere.pos.x = x;
    sphere.pos.y = y;
    sphere.pos.z = z;
    sphere.radius = work->radius;
    MgItemObjPush(obj, x, y, z);
    MgItemWallCheck(obj, &sphere);
    return MgItemFloorCheck(obj, &sphere);
}

// An item on a floor object moves along with that floor's slope, and tilts with a floor that has MG_OBJ_TILT.
void MgItemRideUpdate(omObjData *obj, Vec *normal) {
    MgItemWork *work = obj->data;
    MgObjWork *floor;

    if (work->floorNo >= 0 && work->velY == VEL_Y_GROUNDED) {
        floor = MgFloorObjs[work->floorNo]->data;
        work->slope.x = normal->x * floor->tiltScale;
        work->slope.y = normal->y;
        work->slope.z = normal->z * floor->tiltScale;
        if (floor->flags & MG_OBJ_TILT) {
            MgItemTiltUpdate(obj, normal);
        }
    } else {
        work->slope.x = 0.0f;
        work->slope.y = 0.0f;
        work->slope.z = 0.0f;
    }
}

// Eases the object's tilt toward the floor normal.
void MgItemTiltUpdate(omObjData *obj, Vec *normal) {
    MgItemWork *work = obj->data;
    f32 rotX = -(atan2df(normal->y, normal->z) - 90.0f);
    f32 rotZ = atan2df(normal->y, normal->x) - 90.0f;
    f32 curX = work->tilt.x;
    f32 curZ = work->tilt.z;

    if (curX < rotX) {
        work->tilt.x = curX + MgItemTiltStep;
        if (work->tilt.x > rotX) {
            work->tilt.x = rotX;
        }
    } else if (curX > rotX) {
        work->tilt.x -= MgItemTiltStep;
        if (work->tilt.x < rotX) {
            work->tilt.x = rotX;
        }
    }
    if (curZ < rotZ) {
        work->tilt.z += MgItemTiltStep;
        if (work->tilt.z > rotZ) {
            work->tilt.z = rotZ;
        }
    } else if (curZ > rotZ) {
        work->tilt.z -= MgItemTiltStep;
        if (work->tilt.z < rotZ) {
            work->tilt.z = rotZ;
        }
    }
    obj->rot.x = work->tilt.x;
    obj->rot.z = work->tilt.z;
}

// Adds the slope of the floor, times the slip of the item, to this frame's movement.
void MgItemPushAdd(MgItemWork *work) {
    if (fabs(work->slope.x) > 1.0) {
        MgFloorPushX += work->slope.x * work->slip;
    }
    if (fabs(work->slope.z) > 1.0) {
        MgFloorPushZ += work->slope.z * work->slip;
    }
}

/* slows an item down on its floor */
void MgItemSpeedUpdate(omObjData *obj) {
    MgItemWork *work;
    MgObjWork *floor;

    // the original game reads this before the pointer is set
    if (work->floorNo == -1) {
        return;
    }
    work = obj->data;
    if (work->callbacks[2] != NULL && work->callbacks[2](obj) == 1) {
        return;
    }
    floor = MgFloorObjs[work->floorNo]->data;
    if (floor->slowdown != 0.0f) {
        work->speed -= floor->slowdown;
    } else {
        work->speed -= MgFriction;
    }
    if (work->speed < MgSpeedStop) {
        work->speed = MgSpeedStop;
    }
    if (work->speed > MgItemSpeedMax) {
        work->speed = MgItemSpeedMax;
    }
}

// Turns the object to face its movement.
void MgItemAngleUpdate(omObjData *obj) {
    MgItemWork *work = obj->data;
    Vec dir;

    if (work->callbacks[3] != NULL && work->callbacks[3](obj) == 1) {
        return;
    }
    dir.x = -MgFloorPushX;
    dir.y = 0.0f;
    dir.z = -MgFloorPushZ;
    HuVecNormalizeCheck(&dir);
    dir.x = sindf(work->rotY) - dir.x / 20.0f;
    dir.z = cosdf(work->rotY) - dir.z / 20.0f;
    work->rotY = atan2df(dir.x, dir.z);
}

// Finds the floor under the object and updates its shadow.
f32 MgItemFloorCheck(omObjData *obj, HmfHitCircle *sphere) {
    MgItemWork *work = obj->data;
    f32 y = sphere->pos.y;
    Vec normal;
    f32 floorY = MgItemFloorHeightGet(obj, sphere, &normal);
    f32 shadowY = floorY;

    if (floorY < y - work->height || floorY >= y + work->height) {
        if (work->velY == VEL_Y_GROUNDED) {
            work->velY = 0.0f;
        }
        floorY = y;
    }
    MgItemShadowUpdate(obj, sphere->pos.x, floorY, sphere->pos.z, shadowY, &normal);
    return floorY;
}

/* places the shadow of an item */
void MgItemShadowUpdate(omObjData *obj, f32 x, f32 y, f32 z, f32 floorY, Vec *normal) {
    MgItemWork *work = obj->data;
    f32 scale = 1.0f;

    if (obj->model[1] != 0) {
        f32 height = y - floorY;

        if (height != 0.0f) {
            if (height > 400.0f) {
                scale = 0.6f;
            } else {
                scale = 1.0 - fabs(height) / 1000.0;
            }
            work->floorNo = -1;
        }
        Hu3DModelPosSet(obj->model[1], x, floorY + 2.0f, z);
        Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
        Hu3DShadowConform(obj->model[1], normal);
    }
}

/* finds the floor below an item: returns its height and stores its number and its normal */
f32 MgItemFloorHeightGet(omObjData *obj, HmfHitCircle *sphere, Vec *normal) {
    f32 x = sphere->pos.x;
    f32 y = sphere->pos.y;
    f32 z = sphere->pos.z;
    MgItemWork *work = obj->data;
    f32 maxY = FLOOR_NONE;
    f32 floorY;
    omObjData *floorObj;
    MgObjWork *floor;
    s16 model;
    s16 (*verts)[3];
    s16 *face;
    HmfHitCircle pos;
    Vec unused1; // NO-EFFECT-REVIEW: unused1 and unused2 are never used. Only the size of the stack frame in the ROM asks for them.
    Vec unused2;
    Vec vec;
    Vec dir;
    s16 i;
    u8 moved;

    work->floorNo = -1;
    for (i = 0; i < MgFloorObjNum; i++) {
        floorObj = MgFloorObjs[i];
        floor = floorObj->data;
        if (work->floorFlags[i] & 1) {
            continue;
        }
        pos.pos.x = x;
        pos.pos.y = y;
        pos.pos.z = z;
        MgObjMtxInvGet(MgObjMtx, MgObjMtxInv, &pos.pos, floorObj);
        if ((floor->flags & MG_OBJ_AREA) && !MgAreaCheck(HmfModelData[floorObj->model[0]].hmf->objs, &pos.pos)) {
            continue;
        }
        if (floor->flags & MG_OBJ_SHAPE_ANY) {
            if ((floor->flags & (MG_OBJ_BOX_WALL | MG_OBJ_CYLINDER)) && !MgPlayerAreaCheck(&pos.pos, floor)) {
                continue;
            }
            floorY = floor->topY;
            if (!OBJ_IS_UNMOVED(floorObj)) {
                pos.pos.y = floorY;
                MgMtxMultVecY(MgObjMtx, &pos.pos);
                floorY = pos.pos.y;
                if (floorY >= maxY && floorY < y + 150.0f) {
                    maxY = floorY;
                    work->floorNo = i;
                    if (normal != NULL) {
                        vec.x = 0.0f;
                        vec.y = 1.0f;
                        vec.z = 0.0f;
                        MgMtxRotVec(MgObjMtx, &vec);
                        normal->x = vec.x;
                        normal->y = vec.y;
                        normal->z = vec.z;
                        HuVecNormalizeCheck(normal);
                    }
                }
            } else if (floorY >= maxY && floorY < y + 150.0f) {
                maxY = floorY;
                work->floorNo = i;
                if (normal != NULL) {
                    normal->x = 0.0f;
                    normal->y = 1.0f;
                    normal->z = 0.0f;
                }
            }
        } else {
            model = floorObj->model[0];
            verts = HmfModelData[model].hmf->srcVtx;
            Hu3DGridHitCheck(model, &MgHitList, MgFaceCallInsideCheck, &pos.pos);
            for (face = Hu3DGridHitListNext(&MgHitList); face != NULL; face = Hu3DGridHitListNext(&MgHitList)) {
                moved = FALSE;
                if (!(VEC_IS_ZERO(HmfModelData[model].pos) && VEC_IS_ZERO(HmfModelData[model].rot))) {
                    vec.x = x;
                    vec.y = y + 10.0f;
                    vec.z = z;
                    MgMtxMultVec(MgObjMtxInv, &vec);
                    dir.x = vec.x - pos.pos.x;
                    dir.y = vec.y - pos.pos.y;
                    dir.z = vec.z - pos.pos.z;
                    HuVecNormalizeCheck(&dir);
                    MgTriHeightGet(pos.pos.x, pos.pos.y, pos.pos.z, verts, face, &dir, &pos.pos);
                    MgMtxMultVecY(MgObjMtx, &pos.pos);
                    floorY = pos.pos.y;
                    moved = TRUE;
                } else {
                    floorY = HuFaceHeightGet(pos.pos.x, pos.pos.y, pos.pos.z, verts, face);
                }
                if (floorY >= maxY && floorY < y + 150.0f) {
                    maxY = floorY;
                    work->floorNo = i;
                    if (normal != NULL) {
                        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], normal);
                        if (moved == TRUE) {
                            vec.x = normal->x;
                            vec.y = normal->y;
                            vec.z = normal->z;
                            MgMtxRotVec(MgObjMtx, &vec);
                            normal->x = vec.x;
                            normal->y = vec.y;
                            normal->z = vec.z;
                            HuVecNormalizeCheck(normal);
                        }
                    }
                }
            }
        }
    }
    MgItemRideUpdate(obj, normal);
    return maxY;
}

/* pushes an item out of the players */
// NO-EFFECT-REVIEW: the one-pass "do { } while (0)" around the test does nothing. The ROM keeps 0.0f in another register than the
// compiler picks without it. The original may have been a macro: the same test in tipsyTourney_PlayerPush gives the
// same code with or without it.
void MgItemObjPush(omObjData *obj, f32 x, f32 y, f32 z) {
    MgItemWork *work = obj->data;
    omObjData *player;
    MgPlayerData *data;
    f32 dx;
    f32 dz;
    f32 dist;
    s32 i;

    if (work->type & 7) {
        return;
    }
    for (i = 0; i < MgPlayerNum; i++) {
        player = MgPlayerObjs[i];
        data = player->data;
        dx = player->trans.x - (x + MgFloorPushX);
        dz = player->trans.z - (z + MgFloorPushZ);
        dist = kmc_sqrtf(dx * dx + dz * dz) - (work->radius + data->radius);
        do {
            if (dist < 0.0f && work->velY == VEL_Y_GROUNDED && data->velY == VEL_Y_GROUNDED) {
                MgPlayerPushAdd(dx, dz, dist);
            }
        } while (0);
    }
}

/* tests an item against the walls of every floor object */
void MgItemWallCheck(omObjData *obj, HmfHitCircle *sphere) {
    MgItemWork *work = obj->data;
    HmfHitCircle world;
    HmfHitCircle local;
    Vec pos;
    omObjData *floorObj;
    MgObjWork *floor;
    s16 i;
    s16 count;

    world.pos.x = sphere->pos.x;
    world.pos.y = work->height / 2.0f + sphere->pos.y;
    world.pos.z = sphere->pos.z;
    world.radius = sphere->radius;
    MgWallHitNum = 0;
    for (i = 0; i < MgFloorObjNum; i++) {
        floorObj = MgFloorObjs[i];
        floor = floorObj->data;
        if ((floor->flags & MG_OBJ_NO_WALL) || (work->floorFlags[i] & 1)) {
            continue;
        }
        count = MgWallHitNum;
        local.pos.x = pos.x = sphere->pos.x;
        local.pos.y = pos.y = work->height / 2.0f + sphere->pos.y;
        local.pos.z = pos.z = sphere->pos.z;
        local.radius = world.radius = sphere->radius;
        MgObjMtxInvGet(MgObjMtx, MgObjMtxInv, &local.pos, floorObj);
        if ((floor->flags & MG_OBJ_AREA) && !MgAreaCheckMargin(HmfModelData[floorObj->model[0]].hmf->objs, &local.pos, work->radius)) {
            continue;
        }
        // The original game adds the push along Z to the height in all four cases.
        if (floor->flags & MG_OBJ_BOX) {
            local.pos.x += MgFloorPushX;
            local.pos.y += MgFloorPushZ;
            MgBoxCollide(floorObj, &local);
        } else if (floor->flags & MG_OBJ_BOX_WALL) {
            local.pos.x += MgFloorPushX;
            local.pos.y += MgFloorPushZ;
            MgBoxWallCollide(floorObj, &local, work->height / 2.0f);
        } else if (floor->flags & MG_OBJ_CIRCLE_IN) {
            local.pos.x += MgFloorPushX;
            local.pos.y += MgFloorPushZ;
            MgCircleInCollide(floorObj, &local);
        } else if (floor->flags & MG_OBJ_CYLINDER) {
            local.pos.x += MgFloorPushX;
            local.pos.y += MgFloorPushZ;
            MgCylinderCollide(floorObj, &local, work->height / 2.0f);
        } else {
            Hu3DGridHitCheck(MgFloorObjs[i]->model[0], &MgHitList, MgMeshWallCollideMtx, &local.pos);
        }
        if (count != MgWallHitNum) {
            MgMtxRotVec(MgObjMtx, &MgWallNormals[count]);
        }
    }
    MgItemWallBounce(obj);
}

/* lets an item bounce off the wall that it hit */
void MgItemWallBounce(omObjData *obj) {
    MgItemWork *work;
    Vec normal;
    Vec dir;
    Vec out;
    f32 dot;

    if (MgWallHitNum == 0) {
        return;
    }
    work = obj->data;
    if (work->callbacks[5] != NULL && work->callbacks[5](obj) == 1) {
        return;
    }
    normal.x = MgWallNormals[0].x;
    normal.y = dir.y = 0.0f;
    normal.z = MgWallNormals[0].z;
    dir.x = sindf(work->rotY + 180.0f);
    dir.z = cosdf(work->rotY + 180.0f);
    dot = HuVecDot3F(&normal, &dir);
    normal.x = dot * normal.x;
    normal.z = dot * normal.z;
    HuVecSubtract(&out, &normal, &dir);
    HuVecAdd(&out, &normal, &out);
    work->rotY = atan2df(out.x, out.z);
    work->speed *= 0.8f;
}

/* counts the life time of an item, which blinks before it disappears */
void MgItemTimerUpdate(omObjData *obj) {
    MgItemWork *work = obj->data;
    s32 left;

    work->timer++;
    if (work->callbacks[7] != NULL && work->callbacks[7](obj) == 1) {
        return;
    }
    if (work->lifeTime > 0) {
        left = work->lifeTime - work->timer;
        if (left < 45) {
            switch (left & 2) {
                case 0:
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    break;
                case 2:
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                    break;
            }
            if (work->lifeTime <= work->timer) {
                work->active = FALSE;
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
        }
    }
}

/* a player takes an item */
void MgItemGet(omObjData *playerObj, omObjData *obj) {
    MgItemWork *work = obj->data;
    MgPlayerData *player = playerObj->data;
    u8 sprite;
    u8 model;

    if (work->callbacks[8] != NULL && work->callbacks[8](playerObj) == 1) {
        return;
    }
    sprite = work->sprites[3];
    model = obj->model[3];
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    HmfSprFrameSet(sprite, 0);
    HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(model, 5.0f, 5.0f, 5.0f);
    switch (work->type) {
        case 3:
            gPlayers[player->playerNo].coins_mg += 1;
            HuAudFXPlay(9);
            break;
        case 4:
            gPlayers[player->playerNo].coins_mg += 3;
            HuAudFXPlay(10);
            break;
        case 5:
            gPlayers[player->playerNo].coins_mg += 2;
            HuAudFXPlay(17);
            break;
        case 6:
            gPlayers[player->playerNo].coins_mg += 5;
            HuAudFXPlay(21);
            omVibrate(player->playerNo, 2, 3, 10);
            break;
    }
    work->active = FALSE;
    work->timer = 0;
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
}

/* creates the work data and the models of an item */
void MgItemCreate(omObjData *obj, s32 type) {
    s32 attr = 0x299;
    MgItemWork *work;
    s32 i;

    OBJ_WORK_ALLOC(obj, MgItemWork);
    work = obj->data;
    work->work = HuMemAllocTag(4, OM_OBJ_TAG);
    switch (type) {
        case 3:
            MgObjSpriteModelSet(obj, 14, 0x689, 8);
            MgObjSpriteModelAdd(obj, 3, 20, attr | 0x400, 8);
            HmfSprAlphaSet(work->sprites[3], 240);
            HmfSprColorSet(work->sprites[3], 255, 255, 134);
            break;
    }
    if (MgShadowType == 0) {
        obj->model[1] = ModelRead2(1, attr);
    } else {
        obj->model[1] = ModelRead2(13, attr);
    }
    work->unk44 = 0.0f;
    work->radius = 20.0f;
    work->height = 50.0f;
    work->rotY = 0.0f;
    work->timer = 0;
    work->type = type;
    work->lifeTime = 300;
    work->flags = 0;
    work->speed = 0.0f;
    MgObjScaleSet(obj, 2.0f, 2.0f, 2.0f);
    for (i = 0; i < 9; i++) {
        work->callbacks[i] = NULL;
    }
}

/* a player throws the item that they hold */
void MgItemThrow(omObjData *playerObj, omObjData *obj) {
    MgItemWork *work = obj->data;
    MgPlayerData *player = playerObj->data;

    if (work->callbacks[6] != NULL && work->callbacks[6](playerObj) == 1) {
        return;
    }
    work->velY = -MgJumpSpeed * 0.6f;
    work->rotY = player->angle;
    work->speed = player->speed;
    if (work->speed < MgSpeedMax) {
        work->speed = MgSpeedMax;
    }
    work->holder = NULL;
    obj->trans.x = playerObj->trans.x;
    obj->trans.y = player->height + work->radius + playerObj->trans.y;
    obj->trans.z = playerObj->trans.z;
}

// Sets one of the nine callbacks that can replace a part of the item's behaviour. Mario Party 3: MgItemParamSet.
void MgItemCallbackSet(MgItemWork *work, s32 index, s32 (*callback)(omObjData *)) {
    if (index < 9) {
        work->callbacks[index] = callback;
    }
}

/* height of a flat floor. A player who hits it from below gets the height of its bottom */
f32 MgTopCollide(omObjData *obj, MgPlayerData *player, f32 y) {
    MgObjWork *floor = obj->data;
    f32 bottom;
    Vec pos;

    if (floor->flags & (MG_OBJ_BOX_WALL | MG_OBJ_CYLINDER)) {
        bottom = floor->topY - floor->height;
        if (bottom < y + player->height && bottom > y) {
            pos.x = 0.0f;
            pos.y = bottom;
            pos.z = 0.0f;
            if (!OBJ_IS_UNMOVED(obj)) {
                MgMtxMultVecY(MgObjMtx, &pos);
            }
            player->ceilingY = pos.y;
            player->headNo = floor->no;
        }
    }
    return floor->topY;
}

// Records the underside of a mesh as the ceiling above a player.
f32 MgUndersideCheck(omObjData *obj, MgPlayerData *player, f32 hitY, f32 y, Vec *normal) {
    MgObjWork *floor = obj->data;
    Vec pos;

    if (hitY < y + player->height && hitY > y && normal->y < 0.0f) {
        pos.x = 0.0f;
        pos.y = hitY;
        pos.z = 0.0f;
        player->ceilingY = pos.y;
        player->headNo = floor->no;
        return FLOOR_NONE;
    }
    return hitY;
}

/* moves a point along a direction to the plane of a face */
f32 MgTriHeightGet(f32 x, f32 y, f32 z, s16 (*verts)[3], s16 *face, Vec *dir, Vec *out) {
    s16 *v = verts[face[1]];
    f32 px = v[0];
    f32 py = v[1];
    f32 pz = v[2];
    f32 dx = dir->x;
    f32 dy = dir->y;
    f32 dz = dir->z;
    Vec n;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 d;
    f32 t;

    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &n);
    nx = n.x;
    ny = n.y;
    nz = n.z;
    d = nx * dx + ny * dy + nz * dz;
    t = (nx * (px - x) + ny * (py - y) + nz * (pz - z)) / d;
    x += dx * t;
    out->x = x;
    y += dy * t;
    out->y = y;
    z += dz * t;
    out->z = z;
    return y;
}

/* finds the floor below a player: returns its height and stores its number and its normal */
f32 MgFloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal) {
    MgPlayerData *player = obj->data;
    f32 maxY = FLOOR_NONE;
    f32 floorY;
    omObjData *floorObj;
    MgObjWork *floor;
    s16 (*verts)[3];
    s16 *face;
    HmfHitCircle pos;
    Vec vec;
    Vec dir;
    s16 i;
    u8 moved;

    pos.radius = 10.0f;
    player->floorNo = -1;
    for (i = 0; i < MgFloorObjNum; i++) {
        floorObj = MgFloorObjs[i];
        floor = floorObj->data;
        if (i == MgStageObjNo || (player->hitFlags[i] & 1)) {
            continue;
        }
        pos.pos.x = x;
        pos.pos.y = y;
        pos.pos.z = z;
        MgObjMtxInvGet(MgObjMtx, MgObjMtxInv, &pos.pos, floorObj);
        if ((floor->flags & MG_OBJ_AREA) && !MgAreaCheck(HmfModelData[floorObj->model[0]].hmf->objs, &pos.pos)) {
            continue;
        }
        if (floor->flags & MG_OBJ_SHAPE_ANY) {
            if ((floor->flags & (MG_OBJ_BOX_WALL | MG_OBJ_CYLINDER)) && !MgPlayerAreaCheck(&pos.pos, floor)) {
                continue;
            }
            floorY = MgTopCollide(floorObj, player, pos.pos.y);
            if (!OBJ_IS_UNMOVED(floorObj)) {
                pos.pos.y = floorY;
                MgMtxMultVecY(MgObjMtx, &pos.pos);
                floorY = pos.pos.y;
                if (floorY >= maxY && floorY < y + 150.0f) {
                    maxY = floorY;
                    player->floorNo = MgFloorNoCur = i;
                    if (normal != NULL) {
                        normal->z = normal->x = 0.0f;
                        normal->y = 1.0f;
                        MgMtxRotVec(MgObjMtx, normal);
                        HuVecNormalizeCheck(normal);
                    }
                }
            } else if (floorY >= maxY && floorY < y + 150.0f) {
                maxY = floorY;
                MgFloorNoCur = i;
                player->floorNo = i;
                if (normal != NULL) {
                    normal->x = 0.0f;
                    normal->y = 1.0f;
                    normal->z = 0.0f;
                }
            }
        } else {
            verts = HmfModelData[floorObj->model[0]].hmf->srcVtx;
            Hu3DGridHitCheck(floorObj->model[0], &MgHitList, MgFaceCallInsideCheck, &pos.pos);
            face = Hu3DGridHitListNext(&MgHitList);
            while (face != NULL) {
                moved = FALSE;
                if (!OBJ_IS_UNMOVED(floorObj)) {
                    vec.x = x;
                    vec.y = y + 101.23f;
                    vec.z = z;
                    MgMtxMultVec(MgObjMtxInv, &vec);
                    dir.x = vec.x - pos.pos.x;
                    dir.y = vec.y - pos.pos.y;
                    dir.z = vec.z - pos.pos.z;
                    HuVecNormalizeCheck(&dir);
                    MgTriHeightGet(pos.pos.x, pos.pos.y, pos.pos.z, verts, face, &dir, &pos.pos);
                    MgMtxMultVecY(MgObjMtx, &pos.pos);
                    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &dir);
                    MgMtxRotVec(MgObjMtx, &dir);
                    floorY = MgUndersideCheck(floorObj, player, pos.pos.y, y, &dir);
                    moved = TRUE;
                } else {
                    floorY = HuFaceHeightGet(pos.pos.x, pos.pos.y, pos.pos.z, verts, face);
                }
                if (floorY >= maxY && floorY < y + 150.0f) {
                    maxY = floorY;
                    MgFloorNoCur = i;
                    player->floorNo = i;
                    if (normal != NULL) {
                        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], normal);
                        if (moved == TRUE) {
                            vec.x = normal->x;
                            vec.y = normal->y;
                            vec.z = normal->z;
                            MgMtxRotVec(MgObjMtx, &vec);
                            normal->x = vec.x;
                            normal->y = vec.y;
                            normal->z = vec.z;
                            HuVecNormalizeCheck(normal);
                        }
                    }
                }
                face = Hu3DGridHitListNext(&MgHitList);
            }
        }
    }
    return maxY;
}

/* moves a player in the air for one frame. Returns the new height */
f32 MgFloorFallCheck(omObjData *obj, f32 x, f32 y, f32 z, f32 prevY) {
    HmfHitCircle sphere;
    Vec faceNormal;
    Vec floorNormal;
    MgPlayerData *player = obj->data;
    MgObjWork *floor;
    s16 (*verts)[3];
    s16 *face;
    Vec *normal;
    f32 newX;
    f32 newZ;
    f32 shadowY;
    f32 maxY;
    f32 floorY;
    f32 speed;
    f32 slip;
    f32 weight;
    f32 step;
    s16 model;

    player->floorNo = player->hitObjNo = -1;
    player->ceilingY = MG_HEIGHT_NONE;
    speed = player->speed;
    slip = player->airSpeedScale;
    weight = player->speedScale;
    if (player->stateFlags & MG_PLAYER_SLOW) {
        step = speed * 0.6f * slip * weight;
    } else {
        step = speed * slip * weight;
    }
    newX = x + sindf(player->angle) * step + MgFloorPushX;
    newZ = z + cosdf(player->angle) * step + MgFloorPushZ;
    maxY = shadowY = FLOOR_NONE;
    if (MgPlayerPlayerCollide(obj, newX, y, newZ) != 2) {
        MgPlayerPushFace(obj);
        speed = player->speed;
        slip = player->airSpeedScale;
        weight = player->speedScale;
        if (player->stateFlags & MG_PLAYER_SLOW) {
            step = speed * 0.6f * slip * weight;
        } else {
            step = speed * slip * weight;
        }
        newX = x + sindf(player->angle) * step;
        newZ = z + cosdf(player->angle) * step;
        sphere.pos.x = newX;
        sphere.pos.y = y;
        sphere.pos.z = newZ;
        sphere.radius = player->radius;
        MgPlayerWallCheck(obj, &sphere, 0.0f);
        MgPlayerPushFace(obj);
        sphere.pos.x = newX + MgFloorPushX;
        sphere.pos.y = y;
        sphere.pos.z = newZ + MgFloorPushZ;
        if (!(player->hitFlags[MgStageObjNo] & 1)) {
            floor = MgFloorObjs[MgStageObjNo]->data;
            if (floor->flags & MG_OBJ_SHAPE_ANY) {
                if (MgPlayerAreaCheck(&sphere.pos, floor) == 1) {
                    floorY = floor->topY;
                    if (floorY > maxY && floorY < y + 150.0f) {
                        maxY = floorY;
                        MgFloorNoCur = MgStageObjNo;
                        if (maxY > shadowY && shadowY < y + 35.0f) {
                            shadowY = maxY;
                            faceNormal.x = 0.0f;
                            faceNormal.y = 1.0f;
                            faceNormal.z = 0.0f;
                            normal = &faceNormal;
                        }
                    }
                }
            } else {
                model = MgFloorObjs[MgStageObjNo]->model[0];
                verts = HmfModelData[model].hmf->srcVtx;
                Hu3DGridHitCheck(model, &MgHitList, MgFaceCallInsideCheck, &sphere.pos);
                face = Hu3DGridHitListNext(&MgHitList);
                while (face != NULL) {
                    floorY = HuFaceHeightGet(newX + MgFloorPushX, y, newZ + MgFloorPushZ, verts, face);
                    if (floorY > maxY && floorY < y + 150.0f) {
                        maxY = floorY;
                        MgFloorNoCur = MgStageObjNo;
                    }
                    if (floorY > shadowY && shadowY < y + 35.0f) {
                        shadowY = floorY;
                        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &faceNormal);
                        normal = &faceNormal;
                    }
                    face = Hu3DGridHitListNext(&MgHitList);
                }
                // Changes nothing, but the game does it.
                if (maxY == FLOOR_NONE) {
                    maxY = FLOOR_NONE;
                }
            }
        }
        floorY = MgFloorHeightGet(obj, newX + MgFloorPushX, y, newZ + MgFloorPushZ, &floorNormal);
        if (floorY > maxY && floorY < y + 150.0f) {
            maxY = floorY;
        } else {
            player->floorNo = -1;
        }
        if (floorY > shadowY && floorY < y + 150.0f) {
            shadowY = floorY;
            normal = &floorNormal;
        }
        if (maxY == FLOOR_NONE) {
            shadowY = FLOOR_NONE;
            player->airSpeedScale = mgAirSpeedScaleDef;
            if (player->velY < 0.0f) {
                player->velY = 0.0f;
            }
            player->floorNo = -1;
            if (player->ceilingY != MG_HEIGHT_NONE) {
                y = player->ceilingY - player->height;
                MgPlayerFallStart(obj, y);
            }
        } else if (maxY > y) {
            player->floorNo = MgFloorNoCur;
            y = MgFloorHeightSelect(obj, maxY);
            player->velY = VEL_Y_GROUNDED;
            player->stateFlags &= ~MG_PLAYER_STUMBLE;
            if (player->hitFlags[(s8)MgFloorNoCur] & 8) {
                MgPlayStatFinishSet();
            }
        } else {
            player->floorNo = -1;
            if (player->ceilingY != MG_HEIGHT_NONE) {
                y = player->ceilingY - player->height;
                MgPlayerFallStart(obj, y);
            }
        }
    } else {
        sphere.pos.x = newX + MgFloorPushX;
        sphere.pos.y = y;
        sphere.pos.z = newZ + MgFloorPushZ;
        sphere.radius = player->radius;
        MgPlayerWallCheck(obj, &sphere, 0.0f);
    }
    if (obj->model[1] != 0) {
        MgPlayerShadowUpdate(obj, newX, y, newZ, shadowY, normal);
    }
    player->slopeX = player->slopeY = player->slopeZ = 0.0f;
    player->tiltX = player->tiltZ = 0.0f;
    obj->rot.x = obj->rot.z = 0.0f;
    return y;
}

/* moves a player on the ground for one frame. Returns the new height, or MG_HEIGHT_NONE if they start to fall */
f32 MgFloorStandCheck(omObjData *obj, f32 rotY, f32 x, f32 y, f32 z) {
    s8 floorNo = -1;
    HmfHitCircle sphere;
    Vec faceNormal;
    Vec floorNormal;
    Vec *normal = NULL;
    MgPlayerData *player = obj->data;
    MgObjWork *floor;
    MgObjWork *ground;
    s16 (*verts)[3];
    s16 *face;
    f32 newX;
    f32 newZ;
    f32 shadowY;
    f32 maxY;
    f32 floorY;
    f32 speed;
    f32 weight;
    f32 step;
    s16 model;

    player->floorNo = player->hitObjNo = floorNo;
    player->ceilingY = MG_HEIGHT_NONE;
    speed = player->speed;
    weight = player->speedScale;
    if (player->stateFlags & MG_PLAYER_SLOW) {
        step = speed * 0.6f * weight;
    } else {
        step = speed * weight;
    }
    if (fabs(player->slopeX) > 1.0) {
        MgFloorPushX += player->slopeX;
    }
    if (fabs(player->slopeZ) > 1.0) {
        MgFloorPushZ += player->slopeZ;
    }
    newX = x + sindf(rotY) * step + MgFloorPushX;
    newZ = z + cosdf(rotY) * step + MgFloorPushZ;
    maxY = shadowY = FLOOR_NONE;
    if (MgPlayerPlayerCollide(obj, newX, y, newZ) != 2) {
        MgPlayerPushFace(obj);
        speed = player->speed;
        weight = player->speedScale;
        if (player->stateFlags & MG_PLAYER_SLOW) {
            step = speed * 0.6f * weight;
        } else {
            step = speed * weight;
        }
        newX = x + sindf(rotY) * step;
        newZ = z + cosdf(rotY) * step;
        sphere.pos.x = newX + MgFloorPushX;
        sphere.pos.y = y;
        sphere.pos.z = newZ + MgFloorPushZ;
        sphere.radius = player->radius;
        MgPlayerWallCheck(obj, &sphere, 0.0f);
        MgPlayerPushFace(obj);
        sphere.pos.x = newX + MgFloorPushX;
        sphere.pos.y = y;
        sphere.pos.z = newZ + MgFloorPushZ;
        if (!(player->hitFlags[MgStageObjNo] & 1)) {
            floor = MgFloorObjs[MgStageObjNo]->data;
            if (floor->flags & MG_OBJ_SHAPE_ANY) {
                if (MgPlayerAreaCheck(&sphere.pos, floor) == 1) {
                    floorY = floor->topY;
                    if (floorY > maxY && floorY < y + 150.0f) {
                        maxY = floorY;
                        floorNo = MgStageObjNo;
                        if (maxY > shadowY && shadowY < y + 35.0f) {
                            shadowY = maxY;
                            faceNormal.x = 0.0f;
                            faceNormal.y = 1.0f;
                            faceNormal.z = 0.0f;
                            normal = &faceNormal;
                        }
                    }
                }
            } else {
                model = MgFloorObjs[MgStageObjNo]->model[0];
                verts = HmfModelData[model].hmf->srcVtx;
                Hu3DGridHitCheck(model, &MgHitList, MgFaceCallInsideCheck, &sphere.pos);
                face = Hu3DGridHitListNext(&MgHitList);
                while (face != NULL) {
                    floorY = HuFaceHeightGet(newX, y, newZ, verts, face);
                    if (floorY > maxY) {
                        maxY = floorY;
                        floorNo = MgStageObjNo;
                    }
                    if (floorY > shadowY && shadowY < y + 35.0f) {
                        shadowY = floorY;
                        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &faceNormal);
                        normal = &faceNormal;
                    }
                    face = Hu3DGridHitListNext(&MgHitList);
                }
                // Changes nothing, but the game does it.
                if (maxY == FLOOR_NONE) {
                    maxY = FLOOR_NONE;
                }
            }
        }
        floorY = MgFloorHeightGet(obj, newX + MgFloorPushX, y, newZ + MgFloorPushZ, &floorNormal);
        if (floorY > maxY && floorY < y + 35.0f) {
            floorNo = MgFloorNoCur;
            maxY = floorY;
        } else {
            if (floorY < y + 150.0f && floorY > y + 35.0f) {
                maxY = MG_HEIGHT_NONE;
            }
            player->floorNo = -1;
        }
        if (floorY > shadowY && floorY < y + 35.0f) {
            shadowY = floorY;
            normal = &floorNormal;
        }
        // Steps of up to 35 units are walked up and down, anything deeper starts a fall.
        if (maxY > y - 35.0f && maxY < y + 35.0f) {
            if (floorNo != -1) {
                player->floorNo = floorNo;
            }
            y = MgFloorHeightSelect(obj, maxY);
            if (player->hitFlags[floorNo] & 8) {
                MgPlayStatFinishSet();
            }
            player->velY = VEL_Y_GROUNDED;
            if (player->ceilingY != MG_HEIGHT_NONE) {
                MgPlayerFallStart(obj, y);
            }
        } else {
            MgPlayerMotionSet(obj, MG_MOTION_JUMP);
            player->velY = MgFallSpeedStart;
            player->floorNo = -1;
            MgPlayerSePlay2(player, MG_SE_FALL);
            return MG_HEIGHT_NONE;
        }
    } else {
        sphere.pos.x = newX + MgFloorPushX;
        sphere.pos.y = y;
        sphere.pos.z = newZ + MgFloorPushZ;
        sphere.radius = player->radius;
        MgPlayerWallCheck(obj, &sphere, 0.0f);
    }
    if (obj->model[1] != 0) {
        MgPlayerShadowUpdate(obj, newX, y, newZ, shadowY, normal);
    }
    if (player->floorNo >= 0) {
        ground = MgFloorObjs[player->floorNo]->data;
        player->slopeX = normal->x * ground->tiltScale;
        player->slopeY = normal->y;
        player->slopeZ = normal->z * ground->tiltScale;
        if (ground->flags & MG_OBJ_TILT) {
            MgPlayerTiltUpdate(obj, normal);
        }
    } else {
        player->slopeX = player->slopeY = player->slopeZ = 0.0f;
        player->tiltX = player->tiltZ = 0.0f;
        obj->rot.x = obj->rot.z = 0.0f;
    }
    return y;
}

// Returns the floor's height if the player's hit flag 0x2 is set for the floor object stood on, else the player's own height.
f32 MgFloorHeightSelect(omObjData *obj, f32 y) {
    MgPlayerData *player = obj->data;
    f32 curY = obj->trans.y;

    if (player->hitFlags[(u8)player->floorNo] & 2) {
        curY = y;
    }
    return curY;
}

/* tells on which side of a face a point is */
s32 MgTriSideCheck(Vec *pos, s16 *face, s16 (*verts)[3]) {
    Vec n;
    s16 *v;
    f32 dx;
    f32 dy;
    f32 dz;

    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &n);
    v = verts[face[1]];
    dx = v[0];
    dy = v[1];
    dz = v[2];
    dx -= pos->x;
    dy -= pos->y;
    dz -= pos->z;
    if (!(dx * n.x + dy * n.y + dz * n.z < 0.0f)) {
        return 1;
    }
    return -1;
}

/* puts the center of a sphere on the plane of a face if it touches it. Returns the side, or 0 */
s32 MgSphereFaceHitSide(HmfHitCircle *sphere, s16 *face, s16 (*verts)[3]) {
    Vec n;
    s16 *v;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 move;
    s32 side = -1;

    if ((face[0] & 0x3F00) > 0x200) {
        HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &n);
        v = verts[face[1]];
        x = v[0];
        y = v[1];
        z = v[2];
        dx = x - sphere->pos.x;
        dy = y - sphere->pos.y;
        dz = z - sphere->pos.z;
        dist = dx * n.x + dy * n.y + dz * n.z;
        if (dist >= 0.0f) {
            side = 1;
        }
        dist = fabs(dist);
        if (dist > sphere->radius) {
            return 0;
        }
        move = dx * n.x + dy * n.y + dz * n.z;
        sphere->pos.x += move * n.x;
        sphere->pos.y += move * n.y;
        sphere->pos.z += move * n.z;
        return side;
    }
    return 0;
}

/* scalar product of a direction and the normal of the triangle between a point and an edge */
f32 MgEdgeSideGet(f32 x, f32 y, f32 z, s16 *a, s16 *b, Vec *dir) {
    f32 ax = a[0] - x;
    f32 ay = a[1] - y;
    f32 az = a[2] - z;
    f32 bx = b[0] - x;
    f32 by = b[1] - y;
    f32 bz = b[2] - z;

    return (ay * bz - az * by) * dir->x + (az * bx - ax * bz) * dir->y + (ax * by - ay * bx) * dir->z;
}

/* tests if a ray goes through a face */
s32 MgFaceInsideCheck(Vec *pos, s16 *face, s16 (*verts)[3], Vec *dir) {
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    s32 count = ((u16)face[0] >> 14) + 2;
    s32 i;
    s32 next;

    face++;
    if (MgEdgeSideGet(x, y, z, verts[face[0]], verts[face[1]], dir) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            if (MgEdgeSideGet(x, y, z, verts[face[i]], verts[face[next]], dir) < 0.0f) {
                return FALSE;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            if (MgEdgeSideGet(x, y, z, verts[face[i]], verts[face[next]], dir) > 0.0f) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

/* tests if a point is above or below a face */
s32 MgFaceInsideCheckXZ(Vec *pos, s16 *face, s16 (*verts)[3]) {
    f32 x;
    f32 z;
    s32 count;
    s32 i;
    s32 next;

    if ((u32)(face[0] & 0x3F00) > 0x200) {
        return FALSE;
    }
    x = pos->x;
    z = pos->z;
    count = ((u16)face[0] >> 14) + 2;
    face++;
    if (HuTriSideXZ(x, z, verts[face[0]], verts[face[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            if (HuTriSideXZ(x, z, verts[face[i]], verts[face[next]]) < 0.0f) {
                return FALSE;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            if (HuTriSideXZ(x, z, verts[face[i]], verts[face[next]]) > 0.0f) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

/* tests a player against the items and the other players. Returns 2 if they jumped on someone */
s32 MgPlayerPlayerCollide(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *player = obj->data;
    f32 radius = player->radius;
    f32 step = player->speed;
    omObjData *item;
    MgItemWork *itemWork;
    omObjData *other;
    MgPlayerData *otherPlayer;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 flatDist;
    f32 dot;
    f32 bottom;
    f32 xx;
    f32 zz;
    u16 i;

    if (player->stateFlags & MG_PLAYER_SLOW) {
        step *= 0.6f;
    }
    if (player->velY != VEL_Y_GROUNDED) {
        step *= player->airSpeedScale * player->speedScale;
    } else {
        step *= player->speedScale;
    }
    x += sindf(player->angle) * step;
    z += cosdf(player->angle) * step;
    player->punchF = 0;
    for (i = 0; i < MgObjNum; i++) {
        item = MgObjs[i];
        itemWork = item->data;
        if (itemWork->active == 0) {
            continue;
        }
        dx = item->trans.x - (x + MgFloorPushX);
        dy = item->trans.y - y;
        dz = item->trans.z - (z + MgFloorPushZ);
        flatDist = 100.0f;
        if (itemWork->height != 0.0f && item->trans.y <= y && y <= item->trans.y + itemWork->height) {
            flatDist = kmc_sqrtf(dx * dx + dz * dz) - (radius + itemWork->radius);
        }
        dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (radius + itemWork->radius);
        if (dist < 0.0f || flatDist < 0.0f) {
            if (player->hitFunc != NULL && player->hitFunc(obj, item) == 1) {
                continue;
            }
            // Type 7 hurts. The player blinks and is safe for the next 105 frames.
            if (itemWork->type == 7) {
                if (player->blinkTime != 0) {
                    mgBlinkHoldCnt++;
                } else if (!(player->stateFlags & MG_PLAYER_STEADY)) {
                    dot = sindf(player->angle);
                    dot = MgDirDot(dot, cosdf(player->angle), dx, dz);
                    if (player->stateFlags & MG_PLAYER_HOLD) {
                        MgPlayerThrow(obj, MgSpeedWalk);
                    }
                    if (dot > 0.0f) {
                        MgPlayerMotionSet(obj, MG_MOTION_HURT_FRONT);
                        player->speed = -MgSpeedMax;
                    } else {
                        MgPlayerMotionSet(obj, MG_MOTION_HURT_BACK);
                        player->speed = MgSpeedMax;
                    }
                    player->velY = -MgJumpSpeed * 0.7f;
                    player->blinkTime = 105;
                    MgPlayerEffectPlay(obj, MG_EFFECT_HURT, item->trans.x, y, item->trans.z, 0.0f, atan2df(dx, dz) + 180.0f);
                    MgPlayerSePlay2(player, MG_SE_HIT);
                    omVibrate(player->playerNo, 20, 0, 20);
                }
            } else if (itemWork->flags & MG_ITEM_CARRY) {
                if (itemWork->flags & MG_ITEM_HELD) {
                    continue;
                }
                dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (itemWork->radius + player->radius);
                if (dist < 0.0f) {
                    if (itemWork->velY < VEL_Y_GROUNDED) {
                        itemWork->velY = -MgJumpSpeed * 0.6f;
                        dot = sindf(itemWork->rotY);
                        if (MgDirDot(dot, cosdf(itemWork->rotY), dx, dz) < 0.0f) {
                            itemWork->speed = -MgSpeedSlow;
                        } else {
                            itemWork->speed = MgSpeedSlow;
                        }
                    } else if (itemWork->speed == MgSpeedStop) {
                        if (player->velY != VEL_Y_GROUNDED) {
                            MgPlayerStumble(obj, dx, dz);
                            MgPlayerSePlay(player, MG_SE_STOMP);
                        } else {
                            if (dx == 0.0f && dz == 0.0f) {
                                dx = sindf(player->angle);
                                dz = cosdf(player->angle);
                            }
                            MgPlayerPushAdd(dx, dz, dist);
                        }
                    } else {
                        itemWork->speed = -itemWork->speed;
                    }
                }
            } else if (player->blinkTime != 0) {
                mgBlinkHoldCnt++;
            } else {
                MgItemGet(obj, item);
            }
        }
    }
    y += player->radius;
    if (player->stateFlags & MG_PLAYER_GHOST) {
        return 0;
    }
    for (i = 0; i < MgPlayerNum; i++) {
        other = MgPlayerObjs[i];
        otherPlayer = other->data;
        if (player == otherPlayer) {
            continue;
        }
        dx = other->trans.x - (x + MgFloorPushX);
        dy = other->trans.y + otherPlayer->radius - y;
        dz = other->trans.z - (z + MgFloorPushZ);
        if (otherPlayer->stateFlags & MG_PLAYER_GHOST) {
            continue;
        }
        xx = dx * dx;
        zz = dz * dz;
        dist = kmc_sqrtf(xx + zz) - (player->radius + otherPlayer->radius) * 0.6f;
        flatDist = kmc_sqrtf(xx + dy * dy + zz) - (otherPlayer->radius + player->radius);
        if ((dist < 0.0f || flatDist < 0.0f) && player->velY != VEL_Y_GROUNDED && !(player->stateFlags & MG_PLAYER_NO_STOMP)) {
            // Landing on the head: the feet must be within the height of the other player.
            bottom = y - (otherPlayer->height + otherPlayer->radius);
            if (bottom <= other->trans.y && other->trans.y <= y - player->radius + player->height) {
                if (!(otherPlayer->stateFlags & MG_PLAYER_SQUASH_ANY) && player->blinkTime == 0 && otherPlayer->blinkTime == 0) {
                    if (otherPlayer->velY != VEL_Y_GROUNDED) {
                        if (player->actionFlags & MG_STATE_HIPDROP) {
                            if (dist < 0.0f && dy < -player->height * 0.5f) {
                                MgPlayerEffectPlay(obj, MG_EFFECT_POUND, x, y, z, 0.0f, 0.0f);
                                if (!(otherPlayer->stateFlags & MG_PLAYER_STEADY)) {
                                    MgPlayerSquashStart(other, 1);
                                    MgPlayerMotionSet(other, MG_MOTION_HIT_FRONT);
                                    if (otherPlayer->stateFlags & MG_PLAYER_HOLD) {
                                        MgPlayerThrow(other, MgSpeedSlow);
                                    }
                                }
                                otherPlayer->velY = player->velY;
                                otherPlayer->speed = MgSpeedStop;
                                MgPlayerStumble(obj, dx, dz);
                                MgPlayerSePlay(player, MG_SE_STOMP);
                            } else {
                                if (MgKnockbackF == 1) {
                                    MgPlayerKnockbackPair(obj, other);
                                } else {
                                    dist = kmc_sqrtf(dx * dx + dz * dz) - (otherPlayer->radius + player->radius);
                                    MgPlayerPushAdd(dx, dz, dist);
                                }
                                return 0;
                            }
                        } else {
                            if (dist < 0.0f && dy < -player->height * 0.2) {
                                if (!(otherPlayer->stateFlags & MG_PLAYER_STEADY)) {
                                    MgPlayerEffectPlay(obj, MG_EFFECT_HIT, x, y, z, -90.0f, 0.0f);
                                    MgPlayerSquashStart(other, 2);
                                    if (otherPlayer->stateFlags & MG_PLAYER_HOLD) {
                                        MgPlayerThrow(other, MgSpeedSlow);
                                    }
                                }
                                if (otherPlayer->velY < 0.0f) {
                                    otherPlayer->velY = 0.0f;
                                }
                                otherPlayer->speed = MgSpeedStop;
                                MgPlayerStumble(obj, dx, dz);
                                MgPlayerSePlay(player, MG_SE_STOMP);
                            } else {
                                if (MgKnockbackF == 1) {
                                    MgPlayerKnockbackPair(obj, other);
                                } else {
                                    dist = kmc_sqrtf(dx * dx + dz * dz) - (otherPlayer->radius + player->radius);
                                    MgPlayerPushAdd(dx, dz, dist);
                                }
                                return 0;
                            }
                        }
                        omVibrate(player->playerNo, 2, 3, 10);
                        omVibrate(otherPlayer->playerNo, 2, 3, 10);
                        return 2;
                    }
                    if (dist < 0.0f && dy < 0.0f) {
                        if (!(otherPlayer->stateFlags & MG_PLAYER_STEADY)) {
                            if (player->actionFlags & MG_STATE_HIPDROP) {
                                MgPlayerSquashStart(other, 1);
                                MgPlayerMotionSet(other, MG_MOTION_IDLE);
                                MgPlayerEffectPlay(obj, MG_EFFECT_POUND, x, y, z, 0.0f, 0.0f);
                                if (otherPlayer->stateFlags & MG_PLAYER_HOLD) {
                                    MgPlayerThrow(other, MgSpeedSlow);
                                }
                            } else {
                                MgPlayerEffectPlay(obj, MG_EFFECT_HIT, x, y, z, -90.0f, 0.0f);
                                MgPlayerSquashStart(other, 2);
                                if (otherPlayer->stateFlags & MG_PLAYER_HOLD) {
                                    MgPlayerThrow(other, MgSpeedSlow);
                                }
                            }
                        }
                        MgPlayerStumble(obj, dx, dz);
                        MgPlayerSePlay(player, MG_SE_STOMP);
                        omVibrate(player->playerNo, 2, 3, 10);
                        omVibrate(otherPlayer->playerNo, 20, 0, 20);
                        return 2;
                    }
                    MgPlayerStumble(obj, dx, dz);
                    player->velY = -MgJumpSpeed * 0.6f;
                    player->speed = player->speed * 0.5;
                    MgPlayerSePlay(player, MG_SE_STOMP);
                    omVibrate(player->playerNo, 2, 3, 10);
                    omVibrate(otherPlayer->playerNo, 20, 0, 20);
                } else if (player->velY != VEL_Y_GROUNDED && otherPlayer->velY != VEL_Y_GROUNDED) {
                    if (player->blinkTime != 0 || otherPlayer->blinkTime != 0) {
                        if (MgKnockbackF == 1) {
                            MgPlayerKnockbackPair(obj, other);
                            omVibrate(player->playerNo, 2, 3, 10);
                            return 0;
                        }
                        MgPlayerPushAdd(dx, dz, flatDist);
                        return 0;
                    }
                } else {
                    if (player->actionFlags & MG_STATE_HIPDROP) {
                        MgPlayerEffectPlay(obj, MG_EFFECT_POUND, x, y, z, 0.0f, 0.0f);
                        omVibrate(player->playerNo, 2, 3, 10);
                        MgPlayerStumble(obj, dx, dz);
                        MgPlayerSePlay(player, MG_SE_STOMP);
                    } else {
                        MgPlayerEffectPlay(obj, MG_EFFECT_HIT, x, y, z, -90.0f, 0.0f);
                        omVibrate(player->playerNo, 2, 3, 10);
                        MgPlayerStumble(obj, dx, dz);
                        MgPlayerSePlay(player, MG_SE_STOMP);
                    }
                }
            } else if (flatDist < 0.0f) {
                if (MgKnockbackF == 1) {
                    MgPlayerKnockbackPair(obj, other);
                } else {
                    MgPlayerPushAdd(dx, dz, flatDist);
                }
            }
        } else {
            dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (otherPlayer->radius + player->radius);
            if (dist < 0.0f) {
                if (otherPlayer->velY != VEL_Y_GROUNDED && player->velY == VEL_Y_GROUNDED) {
                    continue;
                }
                MgPlayerPushAdd(dx, dz, dist);
                player->hitObjNo = i;
            }
        }
    }
    return 0;
}

/* a push that is longer than the radius becomes a step back */
void MgPlayerPushFace(omObjData *obj) {
    MgPlayerData *player = obj->data;
    f32 radius = player->radius;
    f32 rotY;

    if (kmc_sqrtf(MgFloorPushX * MgFloorPushX + MgFloorPushZ * MgFloorPushZ) > radius
        || fabs(MgFloorPushX) > radius || fabs(MgFloorPushZ) > radius) {
        rotY = player->angle;
        MgFloorPushX = -sindf(rotY) * player->speed;
        MgFloorPushZ = -cosdf(rotY) * player->speed;
    }
}

// Face callback that calls MgFaceInsideCheckXZ.
s32 MgFaceCallInsideCheck(s32 model, s16 *face, s16 (*verts)[3], Vec *pos) {
    return MgFaceInsideCheckXZ(pos, face - 1, verts);
}

/* tests a sphere against a wall of the floor that players stand on */
s32 MgMeshWallCollide(s32 model, s16 *face, s16 (*verts)[3], HmfHitCircle *sphere) {
    HmfHitCircle pos;
    Vec center;
    Vec hit;
    Vec quad[4];
    Vec tri[3];
    Vec dir;
    f32 dx;
    f32 dz;
    f32 push;
    s32 result;
    s32 side;
    s16 *type;

    center.x = pos.pos.x = sphere->pos.x + MgFloorPushX;
    center.y = pos.pos.y = sphere->pos.y;
    center.z = pos.pos.z = sphere->pos.z + MgFloorPushZ;
    pos.radius = sphere->radius;
    type = face - 1;
    side = MgSphereFaceHitSide(&pos, type, verts);
    if (side == 0) {
        return 0;
    }
    if (((u16)*type >> 14) + 2 == 4) {
        quad[0].x = verts[face[0]][0];
        quad[0].y = verts[face[0]][1];
        quad[0].z = verts[face[0]][2];
        quad[1].x = verts[face[1]][0];
        quad[1].y = verts[face[1]][1];
        quad[1].z = verts[face[1]][2];
        quad[2].x = verts[face[2]][0];
        quad[2].y = verts[face[2]][1];
        quad[2].z = verts[face[2]][2];
        quad[3].x = verts[face[3]][0];
        quad[3].y = verts[face[3]][1];
        quad[3].z = verts[face[3]][2];
        result = ColQuadNearest(quad, &center, pos.radius, &hit);
    } else {
        tri[0].x = verts[face[0]][0];
        tri[0].y = verts[face[0]][1];
        tri[0].z = verts[face[0]][2];
        tri[1].x = verts[face[1]][0];
        tri[1].y = verts[face[1]][1];
        tri[1].z = verts[face[1]][2];
        tri[2].x = verts[face[2]][0];
        tri[2].y = verts[face[2]][1];
        tri[2].z = verts[face[2]][2];
        result = ColTriangleNearest(tri, &center, pos.radius, &hit);
    }
    if (result == 1) {
        MgWallPosSet(hit.x, hit.y, hit.z);
        HuVecFaceNormal(verts[face[0]], verts[face[1]], verts[face[2]], &MgWallNormals[MgWallHitNum]);
        MgWallHitNum++;
        dx = hit.x - center.x;
        dz = hit.z - center.z;
        push = pos.radius - kmc_sqrtf(dx * dx + dz * dz);
        if (side > 0) {
            face--;
            if (MgTriSideCheck(&mgPlayerPosOld, face, verts) < 0) {
                dir.x = mgPlayerPosOld.x - center.x;
                dir.y = mgPlayerPosOld.y - center.y;
                dir.z = mgPlayerPosOld.z - center.z;
                HuVecNormalizeCheck(&dir);
                if (MgFaceInsideCheck(&center, face, verts, &dir) == 1) {
                    push = kmc_sqrtf(dx * dx + dz * dz) + pos.radius;
                }
            } else {
                push = 0.0f;
            }
        }
        MgPlayerPushAdd(-dx, -dz, push);
    }
    return result;
}

/* tests a sphere against a wall of a floor object that can move */
s32 MgMeshWallCollideMtx(s32 model, s16 *face, s16 (*verts)[3], MgWallSphere *sphere) {
    HmfHitCircle pos;
    HmfHitCircle center;
    Vec hit;
    Vec quad[4];
    Vec tri[3];
    Vec dir;
    f32 dx;
    f32 dz;
    f32 push;
    s32 result;
    s32 side;
    s16 *type;

    center.pos.x = pos.pos.x = sphere->local.pos.x + MgFloorPushX;
    center.pos.y = pos.pos.y = sphere->local.pos.y;
    center.pos.z = pos.pos.z = sphere->local.pos.z + MgFloorPushZ;
    pos.radius = center.radius = sphere->local.radius;
    type = face - 1;
    side = MgSphereFaceHitSide(&pos, type, verts);
    if (side == 0) {
        return 0;
    }
    if (((u16)*type >> 14) + 2 == 4) {
        quad[0].x = verts[face[0]][0];
        quad[0].y = verts[face[0]][1];
        quad[0].z = verts[face[0]][2];
        quad[1].x = verts[face[1]][0];
        quad[1].y = verts[face[1]][1];
        quad[1].z = verts[face[1]][2];
        quad[2].x = verts[face[2]][0];
        quad[2].y = verts[face[2]][1];
        quad[2].z = verts[face[2]][2];
        quad[3].x = verts[face[3]][0];
        quad[3].y = verts[face[3]][1];
        quad[3].z = verts[face[3]][2];
        result = ColQuadNearest(quad, &center.pos, pos.radius, &hit);
    } else {
        tri[0].x = verts[face[0]][0];
        tri[0].y = verts[face[0]][1];
        tri[0].z = verts[face[0]][2];
        tri[1].x = verts[face[1]][0];
        tri[1].y = verts[face[1]][1];
        tri[1].z = verts[face[1]][2];
        tri[2].x = verts[face[2]][0];
        tri[2].y = verts[face[2]][1];
        tri[2].z = verts[face[2]][2];
        result = ColTriangleNearest(tri, &center.pos, pos.radius, &hit);
    }
    if (result == 1) {
        center.pos.x = sphere->world.x + MgFloorPushX;
        center.pos.y = sphere->world.y;
        center.pos.z = sphere->world.z + MgFloorPushZ;
        MgMtxMultVec(MgObjMtx, &hit);
        MgWallPosSet(hit.x, hit.y, hit.z);
        HuVecFaceNormal(verts[face[0]], verts[face[1]], verts[face[2]], &MgWallNormals[MgWallHitNum]);
        MgWallHitNum++;
        dx = hit.x - center.pos.x;
        dz = hit.z - center.pos.z;
        push = pos.radius - kmc_sqrtf(dx * dx + dz * dz);
        if (side > 0) {
            pos.pos.x = mgPlayerPosOld.x;
            pos.pos.y = mgPlayerPosOld.y;
            pos.pos.z = mgPlayerPosOld.z;
            MgMtxMultVec(MgObjMtxInv, &pos.pos);
            face--;
            if (MgTriSideCheck(&pos.pos, face, verts) < 0) {
                dir.x = pos.pos.x - center.pos.x;
                dir.y = pos.pos.y - center.pos.y;
                dir.z = pos.pos.z - center.pos.z;
                HuVecNormalizeCheck(&dir);
                if (MgFaceInsideCheck(&center.pos, face, verts, &dir) == 1) {
                    push = kmc_sqrtf(dx * dx + dz * dz) + pos.radius;
                }
            } else {
                push = 0.0f;
            }
        }
        if (push >= 0.0f) {
            MgPlayerPushAdd(-dx, -dz, push);
        }
    }
    return result;
}

/* pushes a sphere out of the walls of a box from the inside */
void MgBoxCollide(omObjData *obj, HmfHitCircle *sphere) {
    s32 i = MgWallHitNum;
    MgObjWork *work = obj->data;
    f32 x1 = work->minX + sphere->radius;
    f32 z1 = work->minZ + sphere->radius;
    f32 x2 = work->maxX - sphere->radius;
    f32 z2 = work->maxZ - sphere->radius;
    f32 dist;
    f32 half;

    if (sphere->pos.x <= x1) {
        MgWallPosSet(work->minX, sphere->pos.y, sphere->pos.z);
        MgWallNormalSet(1.0f, 0.0f, 0.0f);
        MgWallHitNum++;
    }
    if (sphere->pos.x >= x2) {
        MgWallPosSet(work->maxX, sphere->pos.y, sphere->pos.z);
        MgWallNormalSet(-1.0f, 0.0f, 0.0f);
        MgWallHitNum++;
    }
    if (sphere->pos.z <= z1) {
        MgWallPosSet(sphere->pos.x, sphere->pos.y, work->minZ);
        MgWallNormalSet(0.0f, 0.0f, 1.0f);
        MgWallHitNum++;
    }
    if (sphere->pos.z >= z2) {
        MgWallPosSet(sphere->pos.x, sphere->pos.y, work->maxZ);
        MgWallNormalSet(0.0f, 0.0f, -1.0f);
        MgWallHitNum++;
    }
    if (i == MgWallHitNum) {
        half = sphere->radius * 0.5f;
        if (sphere->pos.x <= x1 - half) {
            MgWallPosSet(work->minX, sphere->pos.y, sphere->pos.z);
            MgWallNormalSet(1.0f, 0.0f, 0.0f);
            MgWallHitNum++;
        }
        if (sphere->pos.x >= x2 + half) {
            MgWallPosSet(work->maxX, sphere->pos.y, sphere->pos.z);
            MgWallNormalSet(-1.0f, 0.0f, 0.0f);
            MgWallHitNum++;
        }
        if (sphere->pos.z <= z1 - half) {
            MgWallPosSet(sphere->pos.x, sphere->pos.y, work->minZ);
            MgWallNormalSet(0.0f, 0.0f, 1.0f);
            MgWallHitNum++;
        }
        if (sphere->pos.z >= z2 + half) {
            MgWallPosSet(sphere->pos.x, sphere->pos.y, work->maxZ);
            MgWallNormalSet(0.0f, 0.0f, -1.0f);
            MgWallHitNum++;
        }
    }
    for (; i < MgWallHitNum; i++) {
        x1 = MgWallPos[i].x - sphere->pos.x;
        z1 = MgWallPos[i].z - sphere->pos.z;
        dist = kmc_sqrtf(x1 * x1 + z1 * z1);
        MgPlayerPushAdd(-x1, -z1, sphere->radius - dist);
        if (!OBJ_IS_UNMOVED(obj)) {
            MgMtxMultVec(MgObjMtx, &MgWallPos[i]);
        }
    }
}

/* keeps a sphere inside a cylinder */
void MgCircleInCollide(omObjData *obj, HmfHitCircle *sphere) {
    MgObjWork *work = obj->data;
    f32 x = sphere->pos.x;
    f32 z = sphere->pos.z;
    f32 dist = work->radius - (kmc_sqrtf(x * x + z * z) + sphere->radius);
    Vec dir;

    if (dist <= 0.0f) {
        MgPlayerPushAdd(x, z, dist);
        dir.x = x;
        dir.y = 0.0f;
        dir.z = z;
        HuVecNormalizeCheck(&dir);
        MgWallPosSet(sphere->pos.x * dir.x, sphere->pos.y, sphere->pos.z * dir.z);
        MgWallNormalSet(-sphere->pos.x, 0.0f, -sphere->pos.z);
        MgWallHitNum++;
    }
}

/* keeps a sphere outside a cylinder */
void MgCylinderCollide(omObjData *obj, HmfHitCircle *sphere, f32 height) {
    MgObjWork *work = obj->data;
    f32 x = sphere->pos.x;
    f32 z = sphere->pos.z;
    f32 dist;
    Vec dir;

    if (sphere->pos.y < height + work->topY && sphere->pos.y > work->topY - work->height - height) {
        dist = kmc_sqrtf(x * x + z * z) - work->radius;
        if (dist >= 0.0f && dist <= sphere->radius) {
            MgPlayerPushAdd(x, z, sphere->radius - dist);
            dir.x = x;
            dir.y = 0.0f;
            dir.z = z;
            HuVecNormalizeCheck(&dir);
            MgWallPosSet(-sphere->pos.x * dir.x, sphere->pos.y, -sphere->pos.z * dir.z);
            MgWallNormalSet(sphere->pos.x, 0.0f, sphere->pos.z);
            MgWallHitNum++;
        }
    }
}

/* tests a sphere against the corners of a box. Returns FALSE if it touches one */
s32 MgBoxCornerCheck(HmfHitCircle *sphere, MgObjWork *work) {
    f32 x = sphere->pos.x;
    f32 y = sphere->pos.y;
    f32 z = sphere->pos.z;
    f32 dx;
    f32 dz;

    if (x <= work->minX) {
        dx = work->minX - x;
        if (z <= work->minZ) {
            dz = work->minZ - z;
            if (kmc_sqrtf(dx * dx + dz * dz) - sphere->radius < 0.0f) {
                MgWallPosSet(work->minX, y, work->minZ);
                MgWallNormalSet(x - work->minX, 0.0f, z - work->minZ);
                MgWallHitNum++;
                return FALSE;
            }
        } else if (z >= work->maxZ) {
            dz = work->maxZ - z;
            if (kmc_sqrtf(dx * dx + dz * dz) - sphere->radius < 0.0f) {
                MgWallPosSet(work->minX, y, work->maxZ);
                MgWallNormalSet(x - work->minX, 0.0f, z - work->maxZ);
                MgWallHitNum++;
                return FALSE;
            }
        }
    } else if (sphere->pos.x >= work->maxX) {
        dx = work->maxX - x;
        if (z <= work->minZ) {
            dz = work->minZ - z;
            if (kmc_sqrtf(dx * dx + dz * dz) - sphere->radius < 0.0f) {
                MgWallPosSet(work->maxX, y, work->minZ);
                MgWallNormalSet(x - work->maxX, 0.0f, z - work->minZ);
                MgWallHitNum++;
                return FALSE;
            }
        } else if (z >= work->maxZ) {
            dz = work->maxZ - z;
            if (kmc_sqrtf(dx * dx + dz * dz) - sphere->radius < 0.0f) {
                MgWallPosSet(work->maxX, y, work->maxZ);
                MgWallNormalSet(x - work->maxX, 0.0f, z - work->maxZ);
                MgWallHitNum++;
                return FALSE;
            }
        }
    }
    return TRUE;
}

/* pushes a sphere out of a box */
void MgBoxWallCollide(omObjData *obj, HmfHitCircle *sphere, f32 height) {
    s32 i = MgWallHitNum;
    MgObjWork *work = obj->data;
    f32 x = sphere->pos.x;
    f32 z = sphere->pos.z;
    f32 x1;
    f32 z1;
    f32 x2;
    f32 z2;
    f32 edgeX;
    f32 edgeZ;
    f32 dist;

    if (sphere->pos.y < height + work->topY && sphere->pos.y > work->topY - work->height - height) {
        x1 = work->minX - sphere->radius;
        z1 = work->minZ - sphere->radius;
        x2 = work->maxX + sphere->radius;
        z2 = work->maxZ + sphere->radius;
        if (x1 <= x && x < x2 && z1 < z && z < z2) {
            if (MgBoxCornerCheck(sphere, work) == 1) {
                if (x >= x1 && x <= work->minX) {
                    if (work->minZ <= sphere->pos.z && sphere->pos.z <= work->maxZ) {
                        edgeX = work->minX;
                        if (edgeX == sphere->pos.x) {
                            edgeX += 1.0f;
                        }
                        MgWallPosSet(edgeX, sphere->pos.y, sphere->pos.z);
                        MgWallNormalSet(-1.0f, 0.0f, 0.0f);
                        MgWallHitNum++;
                    }
                } else if (x <= x2 && x >= work->maxX) {
                    if (work->minZ <= sphere->pos.z && sphere->pos.z <= work->maxZ) {
                        edgeX = work->maxX;
                        if (edgeX == sphere->pos.x) {
                            edgeX -= 1.0f;
                        }
                        MgWallPosSet(edgeX, sphere->pos.y, sphere->pos.z);
                        MgWallNormalSet(1.0f, 0.0f, 0.0f);
                        MgWallHitNum++;
                    }
                } else if (z >= z1 && z <= work->minZ) {
                    if (work->minX <= sphere->pos.x && sphere->pos.x <= work->maxX) {
                        edgeZ = work->minZ;
                        if (edgeZ == sphere->pos.z) {
                            edgeZ += 1.0f;
                        }
                        MgWallPosSet(sphere->pos.x, sphere->pos.y, edgeZ);
                        MgWallNormalSet(0.0f, 0.0f, -1.0f);
                        MgWallHitNum++;
                    }
                } else if (z <= z2 && z >= work->maxZ) {
                    if (work->minX <= sphere->pos.x && sphere->pos.x <= work->maxX) {
                        edgeZ = work->maxZ;
                        if (edgeZ == sphere->pos.z) {
                            edgeZ -= 1.0f;
                        }
                        MgWallPosSet(sphere->pos.x, sphere->pos.y, edgeZ);
                        MgWallNormalSet(0.0f, 0.0f, 1.0f);
                        MgWallHitNum++;
                    }
                }
            }
            for (; i < MgWallHitNum; i++) {
                x1 = MgWallPos[i].x - sphere->pos.x;
                z1 = MgWallPos[i].z - sphere->pos.z;
                dist = kmc_sqrtf(x1 * x1 + z1 * z1);
                MgPlayerPushAdd(x1, z1, dist - sphere->radius);
                if (!OBJ_IS_UNMOVED(obj)) {
                    MgMtxMultVec(MgObjMtx, &MgWallPos[i]);
                }
            }
        }
    }
}

/* a player who runs into a wall bounces back */
void MgPlayerBump(omObjData *obj, HmfHitCircle *sphere, f32 speed) {
    MgPlayerData *player;
    f32 step;
    f32 rate;
    f32 weight;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 x;
    f32 z;
    f32 limit;
    s32 i;

    if (MgWallHitNum == 0) {
        return;
    }
    player = obj->data;
    if (player->motionLockF == 0) {
        rate = player->speed;
        weight = player->speedScale;
        if (player->stateFlags & MG_PLAYER_SLOW) {
            step = rate * 0.6f * weight;
        } else {
            step = rate * weight;
        }
    } else {
        step = player->speed;
    }
    if (player->velY != VEL_Y_GROUNDED) {
        step *= player->airSpeedScale;
    }
    for (i = 0; i < MgWallHitNum; i++) {
        dx = MgWallPos[i].x - sphere->pos.x;
        dy = MgWallPos[i].y - sphere->pos.y;
        dz = MgWallPos[i].z - sphere->pos.z;
        kmc_sqrtf(dx * dx + dy * dy + dz * dz);
        x = sindf(player->angle) * step;
        x += MgFloorPushX;
        z = cosdf(player->angle) * step + MgFloorPushZ;
        if (MgDirDot(x, z, dx, dz) > 0.9f && player->velY != VEL_Y_GROUNDED && player->speed > MgSpeedRun) {
            limit = player->speed;
            if (player->stateFlags & MG_PLAYER_SLOW) {
                limit *= 0.6f;
            }
            limit *= player->airSpeedScale * player->speedScale * 0.98f;
            if (kmc_sqrtf(MgFloorPushX * MgFloorPushX + MgFloorPushZ * MgFloorPushZ) < limit) {
                if (player->stateFlags & MG_PLAYER_STUMBLE) {
                    player->speed = -MgSpeedMax;
                } else {
                    player->speed = -MgSpeedSlow;
                }
                MgPlayerMotionSet(obj, MG_MOTION_HIT_FRONT);
                MgPlayerSePlay2(player, MG_SE_BUMP);
                omVibrate(player->playerNo, 5, 0, 5);
                return;
            }
        }
        if (speed != 0.0f) {
            player->speed = speed;
            MgPlayerSePlay2(player, MG_SE_BUMP);
            omVibrate(player->playerNo, 2, 3, 10);
            return;
        }
    }
}

/* tests a player against the walls of every floor object. Returns the owner of the last one that was hit */
s8 MgPlayerWallCheck(omObjData *obj, HmfHitCircle *sphere, f32 speed) {
    MgPlayerData *player = obj->data;
    HmfHitCircle world;
    MgWallSphere local;
    omObjData *floorObj;
    MgObjWork *floor;
    s16 i;
    s16 count = 0;

    world.pos.x = sphere->pos.x;
    world.pos.y = player->height / 2.0f + sphere->pos.y;
    world.pos.z = sphere->pos.z;
    world.radius = sphere->radius;
    mgWallCode = -1;
    MgWallHitNum = 0;
    if (!(player->hitFlags[MgStageObjNo] & 1)) {
        floorObj = MgFloorObjs[MgStageObjNo];
        floor = floorObj->data;
        // As in MgItemWallCheck, the push along Z is added to the height.
        if (floor->flags & MG_OBJ_BOX) {
            world.pos.x += MgFloorPushX;
            world.pos.y += MgFloorPushZ;
            MgBoxCollide(floorObj, &world);
        } else if (floor->flags & MG_OBJ_BOX_WALL) {
            world.pos.x += MgFloorPushX;
            world.pos.y += MgFloorPushZ;
            MgBoxWallCollide(floorObj, &world, player->height / 2.0f);
        } else if (floor->flags & MG_OBJ_CIRCLE_IN) {
            world.pos.x += MgFloorPushX;
            world.pos.y += MgFloorPushZ;
            MgCircleInCollide(floorObj, &world);
        } else if (floor->flags & MG_OBJ_CYLINDER) {
            world.pos.x += MgFloorPushX;
            world.pos.y += MgFloorPushZ;
            MgCylinderCollide(floorObj, &world, player->height / 2.0f);
        } else if (!(floor->flags & MG_OBJ_NO_WALL)) {
            Hu3DGridHitCheck(MgFloorObjs[MgStageObjNo]->model[0], &MgHitList, MgMeshWallCollide, &world.pos);
        }
        if (count != MgWallHitNum) {
            mgWallCode = floor->no;
        }
    }
    for (i = 0; i < MgFloorObjNum; i++) {
        floorObj = MgFloorObjs[i];
        floor = floorObj->data;
        if (i == MgStageObjNo || (floor->flags & MG_OBJ_NO_WALL) || (player->hitFlags[i] & 1)) {
            continue;
        }
        count = MgWallHitNum;
        local.local.pos.x = local.world.x = sphere->pos.x;
        local.local.pos.y = local.world.y = player->height / 2.0f + sphere->pos.y;
        local.local.pos.z = local.world.z = sphere->pos.z;
        local.local.radius = world.radius = sphere->radius;
        MgObjMtxInvGet(MgObjMtx, MgObjMtxInv, &local.local.pos, floorObj);
        if ((floor->flags & MG_OBJ_AREA) && !MgAreaCheckMargin(HmfModelData[floorObj->model[0]].hmf->objs, &local.local.pos, player->radius)) {
            continue;
        }
        if (floor->flags & MG_OBJ_BOX) {
            local.local.pos.x += MgFloorPushX;
            local.local.pos.y += MgFloorPushZ;
            MgBoxCollide(floorObj, &local.local);
        } else if (floor->flags & MG_OBJ_BOX_WALL) {
            local.local.pos.x += MgFloorPushX;
            local.local.pos.y += MgFloorPushZ;
            MgBoxWallCollide(floorObj, &local.local, player->height / 2.0f);
        } else if (floor->flags & MG_OBJ_CIRCLE_IN) {
            local.local.pos.x += MgFloorPushX;
            local.local.pos.y += MgFloorPushZ;
            MgCircleInCollide(floorObj, &local.local);
        } else if (floor->flags & MG_OBJ_CYLINDER) {
            local.local.pos.x += MgFloorPushX;
            local.local.pos.y += MgFloorPushZ;
            MgCylinderCollide(floorObj, &local.local, player->height / 2.0f);
        } else {
            Hu3DGridHitCheck(MgFloorObjs[i]->model[0], &MgHitList, MgMeshWallCollideMtx, &local.local.pos);
        }
        if (count != MgWallHitNum) {
            mgWallCode = floor->no;
            MgMtxRotVec(MgObjMtx, &MgWallNormals[MgWallHitNum - 1]);
        }
    }
    world.pos.x = sphere->pos.x + MgFloorPushX;
    world.pos.y = player->height / 2.0f + sphere->pos.y;
    world.pos.z = sphere->pos.z + MgFloorPushZ;
    world.radius = sphere->radius;
    if (MgWallBumpCheck(mgWallCode) == 1) {
        MgPlayerBump(obj, &world, speed);
    }
    return mgWallCode;
}

/* tilts a player to the slope that they stand on */
void MgPlayerTiltUpdate(omObjData *obj, Vec *normal) {
    MgPlayerData *player = obj->data;
    f32 rotX;
    f32 rotZ;
    f32 curX;
    f32 curZ;

    if (player->speed > MgSpeedRun) {
        rotX = -(atan2df(normal->y, normal->z) - 90.0f);
        rotZ = atan2df(normal->y, normal->x) - 90.0f;
        curX = player->tiltX;
        curZ = player->tiltZ;
        if (curX < rotX) {
            player->tiltX = curX + 4.0f;
            if (player->tiltX > rotX) {
                player->tiltX = rotX;
            }
        } else if (curX > rotX) {
            player->tiltX -= 4.0f;
            if (player->tiltX < rotX) {
                player->tiltX = rotX;
            }
        }
        if (curZ < rotZ) {
            player->tiltZ += 4.0f;
            if (player->tiltZ > rotZ) {
                player->tiltZ = rotZ;
            }
        } else if (curZ > rotZ) {
            player->tiltZ -= 4.0f;
            if (player->tiltZ < rotZ) {
                player->tiltZ = rotZ;
            }
        }
    } else {
        if (fabs(player->tiltX) > 2.0) {
            obj->rot.x = player->tiltX = player->tiltX * 0.3;
        }
        if (fabs(player->tiltZ) > 2.0) {
            obj->rot.z = player->tiltZ = player->tiltZ * 0.3;
        }
    }
    obj->rot.x = player->tiltX;
    obj->rot.z = player->tiltZ;
}

// Remembers the position at the start of the frame.
void MgPlayerPosSave(omObjData *obj) {
    mgPlayerPosOld.x = obj->trans.x;
    mgPlayerPosOld.y = obj->trans.y;
    mgPlayerPosOld.z = obj->trans.z;
}

/* moves a player for one frame, from the stick and buttons and from what the player is doing */
void MgPlayerMain(omObjData *obj) {
    MgPlayerData *player = obj->data;
    s8 pad = player->padNo;
    f32 speed = 0.0f;
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    s16 stickX;
    s16 stickY;
    s16 model;
    u16 pressed;
    u16 held;
    s32 flags;
    s32 idle;
    f32 startVelY;
    f32 newY;
    f32 dustX;

    MgPlayerPosSave(obj);
    model = obj->model[0];
    startVelY = player->velY;
    MgFloorPushX = MgFloorPushZ = 0.0f;
    mgBlinkHoldCnt = 0;
    mgWallCode = player->wallNo = -1;
    if (player->cb.f.preMain != NULL) {
        player->cb.f.preMain(obj);
    }
    if (mgPlayStat == MG_PLAY_GAME && pad >= 0 && !(player->stateFlags & MG_PLAYER_FLAT)) {
        stickX = HuPadStkX[pad];
        stickY = HuPadStkY[pad];
        if (stickX > 60) {
            stickX = 60;
        }
        if (stickY > 60) {
            stickY = 60;
        }
        if (stickX < -60) {
            stickX = -60;
        }
        if (stickY < -60) {
            stickY = -60;
        }
        MgStickClamp(&stickX, &stickY);
        if (!(player->stateFlags & MG_PLAYER_SLOW)) {
            pressed = HuPadBtnDown[pad];
            held = HuPadBtn[pad];
        } else {
            pressed = held = 0;
        }
    } else {
        stickX = stickY = 0;
        pressed = held = 0;
    }
    flags = MgPlayerStateGet(obj);
    // The motion is over: stand still, or fall if the floor is gone.
    if (flags & MG_STATE_END) {
        idle = 1;
        if (player->velY == VEL_Y_GROUNDED) {
            if (MgFloorStandCheck(obj, player->angle, x, y, z) != MG_HEIGHT_NONE) {
                if (pressed & A_BUTTON) {
                    MgPlayerButtonA(obj, player);
                    idle = 0;
                }
            }
        } else {
            f32 velY = player->velY;

            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            newY = y + FALL_STEP(player, velY);
            player->velY += MgGravity;
            if (MgPlayerMotionSet(obj, MG_MOTION_JUMP) == 1) {
                MgPlayerSePlay2(player, MG_SE_JUMP);
                idle = 0;
            }
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (player->velY == VEL_Y_GROUNDED) {
                omObjData *floorObj = MgFloorObjs[player->floorNo];
                MgObjWork *floor = floorObj->data;

                if (floor->type == 2) {
                    MgPlayerSink(obj, x, floorObj->trans.y, z);
                }
            }
        }
        if (idle == 1) {
            MgPlayerMotionSet(obj, MG_MOTION_IDLE);
        }
        player->actionTime = 0;
    } else if (flags & MG_STATE_DIZZY) {
        // Dizzy: spins until the timer runs out. The last 52 frames it faces the front.
        player->spinTime--;
        if (player->spinTime == 0) {
            MgPlayerMotionSet(obj, MG_MOTION_RECOVER);
        }
        if (player->spinTime - 52 < 0) {
            player->speed = MgSpeedStop;
            obj->rot.y = 0.0f;
        } else {
            obj->rot.y = HuAngleWrap(player->spinTime * 45.0f);
            SPEED_TO_REST(player, MgFriction * 0.2f);
        }
        newY = MgFloorStandCheck(obj, player->angle, x, y, z);
        if (newY != MG_HEIGHT_NONE) {
            y = newY;
        }
    } else if (flags & (MG_STATE_8 | MG_STATE_10 | MG_STATE_HURT_FRONT | MG_STATE_HURT_BACK | MG_STATE_RECOVER | MG_STATE_LAND)) {
        // Hit, getting up or landing: slides to a stop.
        f32 velY;

        if (flags & MG_STATE_LAND) {
            if (pressed & A_BUTTON) {
                MgPlayerButtonA(obj, player);
            }
        } else if (player->speed == MgSpeedStop) {
            if (flags & MG_STATE_HURT_FRONT) {
                MgPlayerMotionSet(obj, MG_MOTION_GETUP_FRONT);
            } else if (flags & MG_STATE_10) {
                MgPlayerMotionSet(obj, MG_MOTION_HIPDROP_END);
            } else if (flags & MG_STATE_HURT_BACK) {
                MgPlayerMotionSet(obj, MG_MOTION_GETUP_BACK);
            } else if (flags & MG_STATE_8) {
                MgPlayerMotionSet(obj, MG_MOTION_RECOVER);
            } else {
                MgPlayerMotionSet(obj, MG_MOTION_IDLE);
            }
        } else {
            SPEED_TO_REST(player, MgFriction * 2.0f);
        }
        velY = player->velY;
        if (velY == VEL_Y_GROUNDED) {
            if (flags & MG_STATE_10) {
                if (player->speed > MgSpeedMax) {
                    player->angle += -(f32) stickX / MgTurnDiv;
                } else {
                    f32 turnSpeed = player->speed <= MgSpeedSlow ? MgSpeedSlow : player->speed;

                    player->angle += -(stickX / MgTurnDiv) * (turnSpeed / MgSpeedMax);
                }
            }
            newY = MgFloorStandCheck(obj, player->angle, x, y, z);
            if (newY != MG_HEIGHT_NONE) {
                y = newY;
            }
        } else {
            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            newY = y + FALL_STEP(player, velY);
            player->velY += MgGravity;
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (player->velY == VEL_Y_GROUNDED) {
                omObjData *floorObj = MgFloorObjs[player->floorNo];
                MgObjWork *floor = floorObj->data;

                if (floor->type == 2) {
                    MgPlayerSink(obj, x, floorObj->trans.y, z);
                } else if (flags & MG_STATE_10) {
                    MgPlayerMotionSet(obj, MG_MOTION_HIPDROP_END);
                } else if (flags & MG_STATE_8) {
                    MgPlayerMotionSet(obj, MG_MOTION_RECOVER);
                } else if (!(flags & (MG_STATE_HURT_FRONT | MG_STATE_HURT_BACK))) {
                    MgPlayerMotionSet(obj, MG_MOTION_IDLE);
                }
            }
        }
        player->actionTime = 0;
    } else if (flags & (MG_STATE_BRAKE | MG_STATE_TURN)) {
        // Braking and turning round.
        f32 frame;
        f32 rate;
        MgStickSmooth(obj, stickX, stickY);
        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(model);
        }
        if (flags & MG_STATE_TURN) {
            player->angle += 25.0f;
            if (frame >= 14.0f) {
                MgPlayerMotionSet(obj, MG_MOTION_WALK);
                player->speed = MgSpeedSlow;
                MgPlayerSePlay2(player, MG_SE_RUN);
            }
        } else if (frame >= 10.0f) {
            if (STICK_IS_TILTED(stickX, stickY)) {
                if (player->speed < MgSpeedSlow) {
                    if (MgDirDot(stickX, -stickY, sindf(player->angle), cosdf(player->angle)) < 0.0f) {
                        MgPlayerMotionSet(obj, MG_MOTION_TURN);
                    }
                }
            }
            if (frame >= 15.0f) {
                if (player->speed < MgSpeedSlow) {
                    if (STICK_IS_TILTED(stickX, stickY)) {
                        if (player->speed < MgSpeedSlow) {
                            if (MgDirDot(stickX, -stickY, sindf(player->angle), cosdf(player->angle)) < 0.0f) {
                                MgPlayerMotionSet(obj, MG_MOTION_TURN);
                            } else {
                                MgPlayerMotionSet(obj, MG_MOTION_RUN);
                                player->speed = MgSpeedRun;
                                MgPlayerSePlay2(player, MG_SE_RUN);
                            }
                        }
                    } else {
                        MgPlayerMotionSet(obj, MG_MOTION_IDLE);
                    }
                }
            }
        }
        if (player->floorNo >= 0) {
            rate = ((MgObjWork *) MgFloorObjs[player->floorNo]->data)->slowdown;
        } else {
            rate = MgFriction;
        }
        rate *= 2.0f;
        if (player->speed < MgSpeedStop) {
            player->speed += rate;
            if (player->speed >= MgSpeedStop) {
                player->speed = MgSpeedStop;
            }
        } else if (player->speed >= MgSpeedStop) {
            player->speed -= rate;
            if (player->speed <= MgSpeedStop) {
                player->speed = MgSpeedStop;
            }
        }
        newY = MgFloorStandCheck(obj, player->angle, x, y, z);
        if (newY != MG_HEIGHT_NONE) {
            y = newY;
            if (pressed & A_BUTTON) {
                MgPlayerButtonA(obj, player);
            } else if (pressed & B_BUTTON) {
                MgPlayerButtonB(obj, player);
                MgStickSmoothReset(obj);
            }
        }
        player->actionTime = 0;
    } else if (flags & (MG_STATE_JUMP | MG_STATE_AIR_ATTACK | MG_STATE_HIPDROP)) {
        // In the air.
        f32 frame;
        f32 velY;
        frame = Hu3DMotionShiftTimeGet(model);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(model);
        }
        velY = player->velY;
        if (!(flags & (MG_STATE_AIR_ATTACK | MG_STATE_HIPDROP))) {
            if (frame > 5.0f && frame < 7.0f && !(held & A_BUTTON)) {
                if (!(player->stateFlags & MG_PLAYER_STUMBLE) && velY < 0.0f) {
                    // Letting go of A early makes the jump lower.
                    player->velY = -MgJumpSpeed * 0.2f;
                }
            }
            if (STICK_IS_TILTED(stickX, stickY)) {
                f32 angle;
                f32 length;

                MgFloorPushX = stickX / MgAirStickDiv * player->speedScale;
                MgFloorPushZ = -(f32) stickY / MgAirStickDiv * player->speedScale;
                length = kmc_sqrtf(MgFloorPushX * MgFloorPushX + MgFloorPushZ * MgFloorPushZ);
                angle = atan2df(MgFloorPushX, MgFloorPushZ) + player->cameraYaw;
                MgFloorPushX = sindf(angle) * length;
                MgFloorPushZ = cosdf(angle) * length;
                if (player->stateFlags & MG_PLAYER_STUMBLE) {
                    MgFloorPushX *= 0.2f;
                    MgFloorPushZ *= 0.2f;
                }
            }
            if (pressed & B_BUTTON) {
                MgPlayerAirAttack(obj, player);
            }
            if (pressed & Z_TRIG) {
                if (!(player->stateFlags & MG_PLAYER_STUMBLE)) {
                    MgPlayerHipDrop(obj, player);
                }
            }
            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            newY = y + FALL_STEP(player, velY);
            player->velY += MgGravity;
        } else {
            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            if (frame > 26.0f) {
                newY = y + FALL_STEP(player, velY);
                player->velY += MgGravity * 2.0f;
            } else if (flags & MG_STATE_AIR_ATTACK) {
                newY = y + FALL_STEP(player, velY);
                player->velY += MgGravity / 2.0f;
            } else {
                newY = y;
            }
            if (flags & MG_STATE_AIR_ATTACK) {
                MgPlayerPunchHitCall(obj, x, newY, z);
            }
        }
        y = MgFloorFallCheck(obj, x, newY, z, y);
        if (player->velY == VEL_Y_GROUNDED) {
            omObjData *floorObj = MgFloorObjs[player->floorNo];
            MgObjWork *floor = floorObj->data;

            if (floor->type == 2) {
                MgPlayerSink(obj, x, floorObj->trans.y, z);
            } else if (flags & MG_STATE_HIPDROP) {
                if (!(player->stateFlags & MG_PLAYER_POUNDED) && player->blinkTime == 0) {
                    MgPlayerStomped(obj, player, floor, x, y, z);
                } else {
                    MgPlayerLand(obj, player, floor, x, y, z);
                }
            } else {
                MgPlayerStickAction(obj, player, floor, stickX, stickY);
            }
        }
        player->actionTime = 0;
    } else if (flags & (MG_STATE_PUNCH | MG_STATE_THROW)) {
        // Punching or throwing, on the ground or in the air.
        MgPlayerActionUpdateCall(obj, flags, x, y, z);
        if (player->velY == VEL_Y_GROUNDED) {
            if (player->speed < MgSpeedStop) {
                player->speed += MgFriction * 2.0f;
                if (player->speed > MgSpeedStop) {
                    player->speed = MgSpeedStop;
                }
            } else if (player->speed > MgSpeedStop) {
                player->speed += -MgFriction * 2.0f;
                if (player->speed < MgSpeedStop) {
                    player->speed = MgSpeedStop;
                }
            }
            newY = MgFloorStandCheck(obj, player->angle, x, y, z);
            if (newY != MG_HEIGHT_NONE) {
                y = newY;
            }
        } else {
            f32 velY = player->velY;
            f32 frame;

            if (velY > MgFallTimeMax) {
                velY = MgFallTimeMax;
            }
            frame = Hu3DMotionShiftTimeGet(model);
            if (frame == -1.0f) {
                frame = Hu3DMotionTimeGet(model);
            }
            newY = y + FALL_STEP(player, velY);
            if (frame > 30.0f) {
                player->velY += MgGravity * 2.0f;
            } else {
                player->velY += MgGravity / 2.0f;
            }
            y = MgFloorFallCheck(obj, x, newY, z, y);
            if (player->velY == VEL_Y_GROUNDED) {
                omObjData *floorObj = MgFloorObjs[player->floorNo];
                MgObjWork *floor = floorObj->data;

                if (floor->type == 2) {
                    MgPlayerSink(obj, x, floorObj->trans.y, z);
                } else if (STICK_IS_RELEASED(stickX, stickY)) {
                    player->speed = MgSpeedStop;
                    MgPlayerMotionSet(obj, MG_MOTION_LAND);
                    MgPlayerSePlay2(player, MG_SE_LAND);
                } else {
                    MgPlayerMotionSet(obj, MG_MOTION_WALK);
                    player->speed = MgSpeedWalk;
                    MgPlayerSePlay2(player, MG_SE_RUN);
                }
            }
        }
        player->actionTime = 0;
    } else if (flags & (MG_STATE_IDLE | MG_STATE_MOVE)) {
        // Standing, walking and running.
        s32 stick;
        s16 moveX;
        s16 moveY;
        stick = MgStickSmooth(obj, stickX, stickY);
        moveX = stick >> 16;
        moveY = stick;
        speed = kmc_sqrtf(moveX * moveX + moveY * moveY) / MgStickSpeedDiv;
        if (player->floorNo >= 0) {
            MgObjWork *floor = MgFloorObjs[player->floorNo]->data;

            if (floor->grip != 0.0f) {
                player->speed += speed / floor->grip;
            } else {
                player->speed += speed / MgAccelDiv;
            }
            if (stickX | stickY) {
                player->speed -= floor->slowdown;
            } else {
                player->speed += -floor->slowdown * 3.0f;
            }
        } else {
            player->speed += speed / MgAccelDiv;
            if (stickX | stickY) {
                player->speed -= MgFriction;
            } else {
                player->speed += -MgFriction * 3.0f;
            }
        }
        speed = MgPlayerSpeedStepGet(speed);
        if (player->speed > speed) {
            player->speed = speed;
        }
        if (player->speed < MgSpeedStop) {
            player->speed = MgSpeedStop;
        }
        if (STICK_IS_TILTED(moveX, moveY)) {
            player->angle = atan2df(moveX, -moveY) + player->cameraYaw;
        }
        newY = MgFloorStandCheck(obj, player->angle, x, y, z);
        if (newY != MG_HEIGHT_NONE) {
            y = newY;
            if (!(MgPlayerStateGet(obj) & (MG_STATE_HURT_FRONT | MG_STATE_HURT_BACK))) {
                if (pressed & A_BUTTON) {
                    MgPlayerButtonA(obj, player);
                } else if (pressed & B_BUTTON) {
                    MgPlayerButtonB(obj, player);
                } else {
                    f32 dx = stickX - moveX;
                    f32 dz = stickY - moveY;

                    // The stick was pulled round, or let go, at full speed: brake.
                    if (kmc_sqrtf(dx * dx + dz * dz) > 65.0f) {
                        if (fabs(player->speed) >= MgSpeedRun) {
                            MgPlayerMotionSet(obj, MG_MOTION_BRAKE);
                            player->speed = MgSpeedWalk;
                            MgPlayerSePlay2(player, MG_SE_BRAKE);
                            dustX = x + sindf(player->angle) * 70.0f;
                            MgPlayerEffectPlay(obj, MG_EFFECT_BRAKE, dustX, y, z + cosdf(player->angle) * 70.0f, 0.0f, player->angle + 180.0f);
                        }
                    } else if (kmc_sqrtf(moveX * moveX + moveY * moveY) > 43.0f && STICK_IS_RELEASED(stickX, stickY)) {
                        if (fabs(player->speed) >= MgSpeedRun) {
                            MgPlayerMotionSet(obj, MG_MOTION_BRAKE);
                            player->speed = MgSpeedWalk;
                            MgPlayerSePlay2(player, MG_SE_BRAKE);
                            dustX = x + sindf(player->angle) * 70.0f;
                            MgPlayerEffectPlay(obj, MG_EFFECT_BRAKE, dustX, y, z + cosdf(player->angle) * 70.0f, 0.0f, player->angle + 180.0f);
                        }
                    } else if (player->speed == MgSpeedStop) {
                        player->actionTime = 0;
                        MgPlayerMotionSet(obj, MG_MOTION_IDLE);
                        if (player->soundState > 0) {
                            HuAudFXStop(player->soundNo);
                            player->soundState = -1;
                        }
                    } else if (speed > MgSpeedRun) {
                        s32 motion = MG_MOTION_RUN;
                        // Lean into a curve that lasts for more than 12 frames.
                        s16 turn = MgStickRotateGet(player->playerNo, 12, stickX, stickY);

                        if (turn > 0) {
                            player->actionTime++;
                            if (player->actionTime >= 0) {
                                if (player->actionTime > 12) {
                                    player->actionTime = 12;
                                    motion = MG_MOTION_RUN_TURN_R;
                                }
                            }
                        } else if (turn < 0) {
                            player->actionTime--;
                            if (player->actionTime < 0) {
                                if (player->actionTime < -12) {
                                    player->actionTime = -12;
                                    motion = MG_MOTION_RUN_TURN_L;
                                }
                            }
                        } else {
                            player->actionTime = 0;
                        }
                        if (MgPlayerMotionSet(obj, motion) == 1) {
                            MgPlayerSePlay(player, MG_SE_RUN);
                        } else {
                            f32 frame = Hu3DMotionShiftTimeGet(model);

                            if (frame == -1.0f) {
                                frame = Hu3DMotionTimeGet(model);
                            }
                            if (frame == 0.0f) {
                                MgPlayerSePlay(player, MG_SE_RUN);
                            }
                        }
                        if (player->runTime < 60) {
                            dustX = x - sindf(player->angle) * 20.0f;
                            MgPlayerEffectPlay(obj, MG_EFFECT_DUST, dustX, y, z - cosdf(player->angle) * 20.0f, 0.0f, player->angle);
                        }
                        player->runTime++;
                        if (player->runTime > 200) {
                            player->runTime = 200;
                        }
                        if (player->slopeX > MgSpeedWalk || player->slopeZ > MgSpeedWalk) {
                            dustX = x - sindf(player->angle) * 20.0f;
                            MgPlayerEffectPlay(obj, MG_EFFECT_DUST, dustX, y, z - cosdf(player->angle) * 20.0f, 0.0f, player->angle);
                        }
                    } else {
                        player->actionTime = 0;
                        if (MgPlayerMotionSet(obj, MG_MOTION_WALK) == 1) {
                            MgPlayerSePlay(player, MG_SE_WALK);
                        } else {
                            f32 frame = Hu3DMotionShiftTimeGet(model);

                            if (frame == -1.0f) {
                                frame = Hu3DMotionTimeGet(model);
                            }
                            if (frame == 0.0f) {
                                MgPlayerSePlay(player, MG_SE_WALK);
                            }
                        }
                        player->runTime = 0;
                    }
                }
            }
        }
    } else if (flags & MG_STATE_SINK) {
        // Goes down to 75 units below the surface.
        omObjData *floorObj = MgFloorObjs[player->floorNo];

        y -= 20.0f;
        if (y < floorObj->trans.y - 75.0f) {
            y = floorObj->trans.y - 75.0f;
        }
        if (player->speed > MgSpeedStop) {
            player->speed -= MgFriction;
            if (player->speed <= MgSpeedStop) {
                player->speed = MgSpeedStop;
            }
        } else if (player->speed < MgSpeedStop) {
            player->speed += MgFriction;
            if (player->speed >= MgSpeedStop) {
                player->speed = MgSpeedStop;
            }
        }
        if (obj->model[2] != 0) {
            Hu3DModelPosSet(obj->model[2], x, floorObj->trans.y - 64.0f, z);
            Hu3DModelScaleSet(obj->model[2], 6.0f, 6.0f, 6.0f);
        }
    } else if (flags & (MG_STATE_SWING_DOWN | MG_STATE_SWING_ROUND)) {
        if (flags & MG_STATE_SWING_DOWN) {
            MgPlayerSwingDownUpdate(obj, x, y, z);
        } else {
            MgPlayerSwingRoundUpdate(obj, x, y, z);
        }
        if (player->speed < MgSpeedStop) {
            player->speed += MgFriction * 2.0f;
            if (player->speed > MgSpeedStop) {
                player->speed = MgSpeedStop;
            }
        } else if (player->speed > MgSpeedStop) {
            player->speed += -MgFriction * 2.0f;
            if (player->speed < MgSpeedStop) {
                player->speed = MgSpeedStop;
            }
        }
        newY = MgFloorStandCheck(obj, player->angle, x, y, z);
        if (newY != MG_HEIGHT_NONE) {
            y = newY;
        }
    } else if (flags & MG_STATE_STOP) {
        player->speed = MgSpeedStop;
    } else if (flags & MG_STATE_FREE) {
        if (player->cb.f.posCheck != NULL) {
            player->cb.f.posCheck(obj, &x, &y, &z);
        }
    }
    speed = player->speed;
    if (player->stateFlags & MG_PLAYER_SLOW) {
        speed *= 0.6f;
    }
    if (startVelY != VEL_Y_GROUNDED) {
        speed *= player->airSpeedScale * player->speedScale;
    } else {
        speed *= player->speedScale;
    }
    x += sindf(player->angle) * speed + MgFloorPushX;
    z += cosdf(player->angle) * speed + MgFloorPushZ;
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, player->angle, 0.0f);
    MgObjTransSet(obj, x, y, z);
    if (player->cb.f.postMain != NULL) {
        player->cb.f.postMain(obj);
    }
    MgPlayerMotionUpdate(obj);
    MgPlayerSquashUpdate(obj);
}

/* adds a push of a given length to the movement of this frame */
void MgPlayerPushAdd(f32 dx, f32 dz, f32 dist) {
    Vec dir;

    dir.x = dx;
    dir.y = 0.0f;
    dir.z = dz;
    HuVecNormalizeCheck(&dir);
    MgFloorPushX += dist * dir.x;
    MgFloorPushZ += dist * dir.z;
}

/* rounds a speed up to the next step */
f32 MgPlayerSpeedStepGet(f32 speed) {
    if (speed < MgSpeedSlow) {
        return MgSpeedSlow;
    }
    if (speed < MgSpeedWalk) {
        return MgSpeedWalk;
    }
    if (speed < MgSpeedRun) {
        return MgSpeedRun;
    }
    return speed;
}

// The player landed on a floor of type 2, probably water: starts the sinking motion, restarts the sprite of the splash and stops the movement.
void MgPlayerSink(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *player = obj->data;
    u8 sprite;

    MgPlayerMotionSet(obj, MG_MOTION_SINK);
    sprite = player->spriteNos[2];
    HmfSprRestart(sprite);
    HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
    Hu3DModelPosSet(obj->model[2], x, y, z);
    player->speed = MgSpeedStop;
    MgPlayStatFinishSet();
}

// Throws what the player holds at frames 28 to 29 of the throwing motion.
void MgPlayerHitDownUpdate(omObjData *obj) {
    MgPlayerData *player = obj->data;
    f32 frame = Hu3DMotionShiftTimeGet(obj->model[0]);

    if (frame == -1.0f) {
        frame = Hu3DMotionTimeGet(obj->model[0]);
    }
    if (frame >= 28.0f && frame <= 29.0f) {
        MgPlayerThrow(obj, (player->speed + MgSpeedWalk) * player->throwScale);
    }
}

/* a player hits what is in front of them */
void MgPlayerPunchHitCheck(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *player = obj->data;
    f32 frame = Hu3DMotionShiftTimeGet(obj->model[0]);
    omObjData *other;
    MgPlayerData *otherPlayer;
    MgItemWork *itemWork;
    HmfHitCircle sphere;
    f32 rotY;
    f32 hitX;
    f32 hitY;
    f32 hitZ;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 angle;
    u16 i;

    if (frame == -1.0f) {
        frame = Hu3DMotionTimeGet(obj->model[0]);
    }
    if (frame < 16.0f || frame > 20.0f) {
        return;
    }
    if (player->blinkTime != 0) {
        mgBlinkHoldCnt++;
        return;
    }
    if (player->stateFlags & MG_PLAYER_GHOST) {
        return;
    }
    dist = player->punchReach + player->radius;
    rotY = player->angle;
    hitX = x + sindf(rotY) * dist;
    hitY = y;
    hitZ = z + cosdf(rotY) * dist;
    player->punchF = 1;
    for (i = 0; i < MgPlayerNum; i++) {
        other = MgPlayerObjs[i];
        otherPlayer = other->data;
        if (otherPlayer->actionFlags & (MG_STATE_HURT_FRONT | MG_STATE_HURT_BACK | MG_STATE_RECOVER)) {
            continue;
        }
        if (otherPlayer->stateFlags & MG_PLAYER_SQUASH_ANY) {
            continue;
        }
        if (otherPlayer->blinkTime != 0) {
            continue;
        }
        if (otherPlayer->stateFlags & MG_PLAYER_GHOST) {
            continue;
        }
        if (player == otherPlayer) {
            continue;
        }
        if (MgPlayerCanHitCheck(obj, other) != 1) {
            continue;
        }
        dx = other->trans.x - hitX;
        dy = other->trans.y - hitY;
        dz = other->trans.z - hitZ;
        if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < otherPlayer->radius + 30.0f) {
            MgPlayerHit(obj, other, dx, dz, i);
        }
    }
    if (!(player->stateFlags & (MG_PLAYER_SQUASH_ANY | MG_PLAYER_HOLD))) {
        for (i = 0; i < MgObjNum; i++) {
            other = MgObjs[i];
            itemWork = other->data;
            if (!(itemWork->flags & MG_ITEM_CARRY)) {
                continue;
            }
            if (itemWork->flags & MG_ITEM_HELD) {
                continue;
            }
            if (player->blinkTime != 0) {
                mgBlinkHoldCnt++;
                continue;
            }
            dx = other->trans.x - hitX;
            dy = other->trans.y - hitY;
            dz = other->trans.z - hitZ;
            dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (itemWork->radius + player->radius);
            if (dist < 0.0f) {
                if (player->hitFunc != NULL && player->hitFunc(obj, other) == 1) {
                    continue;
                }
                MgPlayerGrab(obj, other);
            }
        }
    }
    sphere.pos.x = sindf(rotY) * player->radius + obj->trans.x;
    sphere.pos.y = hitY;
    sphere.pos.z = cosdf(rotY) * player->radius + obj->trans.z;
    sphere.radius = player->punchReach;
    player->wallNo = MgPlayerWallCheck(obj, &sphere, -MgSpeedMax);
    if (MgWallHitNum != 0 && MgWallBumpCheck(mgWallCode) == 1) {
        angle = atan2df(MgWallPos[0].x - obj->trans.x, MgWallPos[0].z - obj->trans.z);
        MgPlayerEffectPlay(obj, MG_EFFECT_HIT, hitX, hitY, hitZ, 0.0f, angle + 180.0f);
    }
    MgWallHitNum = 0;
    MgFloorPushX = MgFloorPushZ = 0.0f;
}

// Stores the current wall's normal.
void MgWallNormalSet(f32 x, f32 y, f32 z) {
    MgWallNormals[MgWallHitNum].x = x;
    MgWallNormals[MgWallHitNum].y = y;
    MgWallNormals[MgWallHitNum].z = z;
    HuVecNormalizeCheck(&MgWallNormals[MgWallHitNum]);
}

// Stores the current wall's contact point.
void MgWallPosSet(f32 x, f32 y, f32 z) {
    MgWallPos[MgWallHitNum].x = x;
    MgWallPos[MgWallHitNum].y = y;
    MgWallPos[MgWallHitNum].z = z;
}

/* lets the first controller tune the camera and the player movement while a minigame runs */
void MgDebugCamera(omObjData *obj, s32 playerNo) {
    MgPlayerData *player;
    f32 height;
    f32 step;
    s32 i;

    if (playerNo != 0) {
        return;
    }
    if (HuPadBtn[playerNo] & R_TRIG) {
        CZoom -= 20.0f;
    }
    if (HuPadBtn[playerNo] & L_TRIG) {
        CZoom += 20.0f;
    }
    if (HuPadBtn[playerNo] & U_CBUTTONS) {
        CRot.x += 0.3f;
    }
    if (HuPadBtn[playerNo] & D_CBUTTONS) {
        CRot.x -= 0.3f;
    }
    if (HuPadBtn[playerNo] & R_CBUTTONS) {
        CRot.y += 1.0f;
    }
    if (HuPadBtn[playerNo] & L_CBUTTONS) {
        CRot.y -= 1.0f;
    }
    if (HuPadBtnDown[playerNo] & U_JPAD) {
        MgDebugMenuNo--;
    } else if (HuPadBtnDown[playerNo] & D_JPAD) {
        MgDebugMenuNo++;
    }
    if (MgDebugMenuNo < 0) {
        MgDebugMenuNo = 0;
    }
    if (MgDebugMenuNo > 0) {
        MgDebugMenuNo = 0;
    }
    switch (MgDebugMenuNo) {
        case 0:
            if (HuPadBtnDown[playerNo] & (L_JPAD | R_JPAD)) {
                if (MgDebugToggleF) {
                    MgDebugToggleF = 0;
                } else {
                    MgDebugToggleF = 1;
                }
            }
            break;
        case 2:
            if (HuPadBtn[playerNo] & R_JPAD) {
                MgAccelDiv += 0.1f;
            }
            if (HuPadBtn[playerNo] & L_JPAD) {
                MgAccelDiv -= 0.1f;
            }
            if (MgAccelDiv > 50.0f) {
                MgAccelDiv = 50.0f;
            }
            if (MgAccelDiv < 1.0f) {
                MgAccelDiv = 1.0f;
            }
            break;
        case 3:
            if (HuPadBtn[playerNo] & R_JPAD) {
                MgFriction += 0.001f;
            }
            if (HuPadBtn[playerNo] & L_JPAD) {
                MgFriction -= 0.001f;
            }
            if (MgFriction > 0.999f) {
                MgFriction = 0.999f;
            }
            if (MgFriction < 0.001f) {
                MgFriction = 0.001f;
            }
            break;
        case 4:
            if (HuPadBtn[playerNo] & R_JPAD) {
                MgJumpSpeed += 0.01f;
            }
            if (HuPadBtn[playerNo] & L_JPAD) {
                MgJumpSpeed -= 0.01f;
            }
            if (MgJumpSpeed > 2.0f) {
                MgJumpSpeed = 2.0f;
            }
            if (MgJumpSpeed < 0.7f) {
                MgJumpSpeed = 0.7f;
            }
            break;
        case 5:
            if (HuPadBtn[playerNo] & R_JPAD) {
                MgGravity += 0.001f;
            }
            if (HuPadBtn[playerNo] & L_JPAD) {
                MgGravity -= 0.001f;
            }
            if (MgGravity > 0.2f) {
                MgGravity = 0.2f;
            }
            if (MgGravity < 0.01f) {
                MgGravity = 0.01f;
            }
            break;
        case 6:
            if (HuPadBtn[playerNo] & R_JPAD) {
                MgAirStickDiv += 0.1f;
            }
            if (HuPadBtn[playerNo] & L_JPAD) {
                MgAirStickDiv -= 0.1f;
            }
            if (MgAirStickDiv > 30.0f) {
                MgAirStickDiv = 30.0f;
            }
            if (MgAirStickDiv < 0.0f) {
                MgAirStickDiv = 0.0f;
            }
            break;
        case 7:
            if (HuPadBtn[playerNo] & R_JPAD) {
                MgTurnDiv += 0.1f;
            }
            if (HuPadBtn[playerNo] & L_JPAD) {
                MgTurnDiv -= 0.1f;
            }
            if (MgTurnDiv > 100.0f) {
                MgTurnDiv = 100.0f;
            }
            if (MgTurnDiv < 20.0f) {
                MgTurnDiv = 20.0f;
            }
            break;
        case 8:
            if (HuPadBtn[playerNo] & R_JPAD) {
                MgSpeedMax += 0.1f;
            }
            if (HuPadBtn[playerNo] & L_JPAD) {
                MgSpeedMax -= 0.1f;
            }
            if (MgSpeedMax > 30.0f) {
                MgSpeedMax = 30.0f;
            }
            if (MgSpeedMax < 10.0f) {
                MgSpeedMax = 10.0f;
            }
            MgSpeedSlow = MgSpeedMax / 4.0f;
            MgSpeedWalk = MgSpeedMax / 2.0f;
            MgSpeedRun = MgSpeedSlow * 3.0f;
            MgStickSpeedDiv = 60.0f / MgSpeedMax;
            break;
        case 9:
            if (HuPadBtn[playerNo] & R_JPAD) {
                MgDebugRadius += 0.1f;
            }
            if (HuPadBtn[playerNo] & L_JPAD) {
                MgDebugRadius -= 0.1f;
            }
            if (MgDebugRadius > 100.0f) {
                MgDebugRadius = 100.0f;
            }
            if (MgDebugRadius < 40.0f) {
                MgDebugRadius = 40.0f;
            }
            for (i = 0; i < MgPlayerNum; i++) {
                player = MgPlayerObjs[i]->data;
                player->radius = MgDebugRadius;
            }
            break;
        case 10:
            if (HuPadBtn[playerNo] & R_JPAD) {
                MgDebugHeight += 0.1f;
            }
            if (HuPadBtn[playerNo] & L_JPAD) {
                MgDebugHeight -= 0.1f;
            }
            if (MgDebugHeight > 100.0f) {
                MgDebugHeight = 100.0f;
            }
            if (MgDebugHeight < 10.0f) {
                MgDebugHeight = 40.0f;
            }
            for (i = 0; i < MgPlayerNum; i++) {
                player = MgPlayerObjs[i]->data;
                player->punchReach = MgDebugHeight;
            }
            break;
    }
    fontcolor = 15;
    sprintf(omDbgStrBuf, "*");
    DrawDebugText(16, (MgDebugMenuNo + 2) * 8, omDbgStrBuf);
    sprintf(omDbgStrBuf, "CAMERA :[%s]", MgDebugToggleF ? "HOMING" : "LOCK");
    DrawDebugText(24, 16, omDbgStrBuf);
    if (MgDebugToggleF) {
        height = HmfModelData[obj->model[1]].pos.y;
        if (height != Center.y) {
            step = (height - Center.y) / 20.0f;
            height = step + Center.y;
        }
        Center.x = HmfModelData[obj->model[1]].pos.x;
        Center.y = height;
        Center.z = HmfModelData[obj->model[1]].pos.z;
        player->cameraYaw = CRot.y;
    }
}
