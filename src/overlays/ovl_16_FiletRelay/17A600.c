/*
 * Filet Relay: the course and what is on it.
 * Objects: jumpers and throwers that get in the way, the audience, snow, and the map with the marker of each side.
 * Also the collision with the ground and the walls of the course.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_16.h"
#include "game/audio.h"
#include "game/mgobj.h"
#include "game/data.h"
#include "game/esprite.h"
#include "engine/mallocblock.h"
#include "libfuncs.h"

#define MODEL(id) HmfModelData[id]

#define OBJ_WORK(no) ((RelayObjWork *)filetRelay_StageObjs[0][no]->data)

typedef struct RelaySetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 scale;
    /* 0x1C */ s32 file;
    /* 0x20 */ s32 attr;
    /* 0x24 */ u16 flags;
    /* 0x26 */ u16 func;
} RelaySetup; // sizeof 0x28

typedef struct RelayObjWork {
    /* 0x00 */ s32 motion;
    /* 0x04 */ RelayMotion motions[3];
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec speed;
    /* 0x34 */ Vec accel;
    /* 0x40 */ s16 step;
    /* 0x42 */ s16 timer;
    /* 0x44 */ s16 wait;
    /* 0x46 */ s16 no;
    /* 0x48 */ f32 angle;
    /* 0x4C */ s32 unk4C[3];
} RelayObjWork; // sizeof 0x58

typedef struct RelaySpriteSetup {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s32 file;
    /* 0x08 */ s32 dispOn;
    /* 0x0C */ u16 prio;
} RelaySpriteSetup; // sizeof 0x10

typedef struct RelayHit {
    /* 0x00 */ Vec from;
    /* 0x0C */ Vec to;
    /* 0x18 */ Vec normal;
    /* 0x24 */ Vec pos;
} RelayHit;

typedef struct RelayFace {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 index[4];
} RelayFace;

typedef struct RelayVertex {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} RelayVertex;

extern HmfHitList filetRelay_FaceBuf;

extern RelaySetup filetRelay_StageSetup[];
extern RelaySpriteSetup filetRelay_SpriteSetup[];
extern RelayMotionSetup filetRelay_StageMotions[];
extern omObjFunc filetRelay_StageFuncs[];
extern omObjData **filetRelay_StageObjs[];
extern s16 filetRelay_MapSprites[];

s32 filetRelay_StageHit(RelayHit *hit, Hu3DAnimHitFunc func);
void filetRelay_StageCreate(void);
void filetRelay_MapCreate(void);
s32 filetRelay_WallHit(RelayHit *hit);
s32 filetRelay_GroundHit(RelayHit *hit);
s32 filetRelay_WallCheck(void *, u16 *face);
s32 filetRelay_GroundCheck(void *, u16 *face);

// Normal of the plane through three points.
void filetRelay_NormalGet(Vec *normal, Vec *a, Vec *b, Vec *c) {
    Vec ab;
    Vec ac;

    HuVecSubtract(&ab, b, a);
    HuVecSubtract(&ac, c, a);
    HuVecCross(normal, &ab, &ac);
    if (HuVecGetLength3F(normal) > 1e-5f) {
        HuVecNormalize3F(normal);
    }
}

// Whether a point on the plane of a face is inside of the face.
s32 filetRelay_PointInFace(s32 num, Vec *points, Vec *normal, Vec *pos) {
    Vec prev;
    Vec cur;
    Vec first;
    Vec cross;
    f32 dot;
    f32 sign;
    Vec *point = points;
    s32 i;

    HuVecSubtract(&first, point++, pos);
    HuVecSubtract(&cur, point++, pos);
    HuVecCross(&cross, &first, &cur);
    dot = HuVecDot3F(&cross, normal);
    if (dot == 0.0f) {
        return TRUE;
    }
    sign = (dot < 0.0f) ? -1.0f : 1.0f;
    for (i = 1; i < num - 1; i++) {
        HuVecCopy3F(&prev, &cur);
        HuVecSubtract(&cur, point++, pos);
        HuVecCross(&cross, &prev, &cur);
        dot = HuVecDot3F(&cross, normal);
        if (dot == 0.0f) {
            return TRUE;
        }
        if (dot * sign < 0.0f) {
            return FALSE;
        }
    }
    HuVecCross(&cross, &cur, &first);
    if (HuVecDot3F(&cross, normal) * sign < 0.0f) {
        return FALSE;
    }
    return TRUE;
}

// Finds where a line goes through a face.
s32 filetRelay_FaceHit(RelayHit *hit, RelayVertex *vertices, RelayFace *face) {
    Vec points[4];
    Vec line;
    Vec offset;
    s32 result = FALSE;
    s32 num = (face->flags >> 14) + 2;
    f32 div;
    f32 dist;
    f32 rate;
    RelayVertex *vertex;
    s32 i;

    HANG_IF(num < 3);
    for (i = 0; i < num; i++) {
        vertex = &vertices[face->index[i]];
        HuVecCopyXYZ(&points[i], vertex->x, vertex->y, vertex->z);
    }
    filetRelay_NormalGet(&hit->normal, &points[0], &points[1], &points[2]);
    HuVecSubtract(&line, &hit->to, &hit->from);
    HuVecSubtract(&offset, &hit->from, &points[0]);
    div = HuVecDot3F(&line, &hit->normal);
    dist = HuVecDot3F(&offset, &hit->normal);
    if (div != 0.0f) {
        rate = -dist / div;
        if (rate >= 0.0f && rate <= 1.0f) {
            HuVecAddScaled(&hit->pos, &hit->from, rate, &line);
            result = filetRelay_PointInFace(num, points, &hit->normal, &hit->pos);
        }
    }
    return result;
}

// Whether a face is a wall.
s32 filetRelay_WallCheck(void *unused, u16 *face) {
    s32 type = face[-1] & 0x3F00;

    return type > 0x200;
}

// Whether a face is part of the ground.
s32 filetRelay_GroundCheck(void *unused, u16 *face) {
    s32 type = face[-1] & 0x3F00;

    return type <= 0x200;
}

// Finds the first face of the stage that a line goes through.
s32 filetRelay_StageHit(RelayHit *hit, Hu3DAnimHitFunc func) {
    f32 pos[3];
    Vec hitPos;
    Vec hitNormal;
    RelayVertex *vertices;
    RelayFace *face;
    f32 min = 100001.0f;
    f32 dist;
    s32 i;

    pos[0] = hit->to.x;
    pos[1] = hit->to.y;
    pos[2] = hit->to.z;
    for (i = 0; i < 30; i++) {
        if (filetRelay_StageSetup[i].flags & 1) {
            Hu3DGridHitCheck(filetRelay_StageObjs[0][i]->model[0], &filetRelay_FaceBuf, func, (Vec *)pos);
            vertices = MODEL(filetRelay_StageObjs[0][i]->model[0]).hmf->srcVtx;
            face = (RelayFace *)Hu3DGridHitListNext(&filetRelay_FaceBuf);
            while (face != NULL) {
                if (filetRelay_FaceHit(hit, vertices, face)) {
                    dist = HuVecDistance(&hit->from, &hit->pos);
                    if (dist < min) {
                        min = dist;
                        HuVecCopy3F(&hitPos, &hit->pos);
                        HuVecCopy3F(&hitNormal, &hit->normal);
                    }
                }
                face = (RelayFace *)Hu3DGridHitListNext(&filetRelay_FaceBuf);
            }
        }
    }
    if (min > 100000.0f) {
        return FALSE;
    }
    HuVecCopy3F(&hit->pos, &hitPos);
    HuVecCopy3F(&hit->normal, &hitNormal);
    return TRUE;
}

// Starts a motion of an object of the stage.
void filetRelay_ObjMotionSet(omObjData *obj, s32 motion, f32 speed) {
    RelayObjWork *work = obj->data;

    if (work->motion != motion) {
        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
        if (work->motions[motion].loopStart < 0) {
            Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, 5, 0);
        } else {
            Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, 5, 2);
            Hu3DMotionShiftStartSet(obj->model[0], work->motions[motion].loopStart);
        }
        Hu3DMotionSpeedSet(obj->model[0], speed);
        work->motion = motion;
    }
}

// Whether an object of the stage has finished its motion.
s32 filetRelay_ObjMotionDone(omObjData *obj) {
    RelayObjWork *work = obj->data;
    s32 time;

    if (work->motions[work->motion].loopStart < 0) {
        time = Hu3DMotionShiftTimeGet(obj->model[0]);
        if (time == -1) {
            time = Hu3DMotionTimeGet(obj->model[0]);
        }
        if (time >= work->motions[work->motion].length) {
            work->motion = -1;
            return TRUE;
        }
    }
    return FALSE;
}

// Step of one of the four things that jump at the players.
s32 filetRelay_JumperStepGet(s32 no) {
    return OBJ_WORK(no)->step;
}

// Lets one of the four things jump.
void filetRelay_JumperStart(s32 no) {
    omObjData *obj = filetRelay_StageObjs[0][no];
    RelayObjWork *work = obj->data;

    if (work->step == 0) {
        HuVecCopy3F(&work->pos, &filetRelay_StageSetup[no].pos);
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
        HuVecCopyXYZ(&work->accel, 0.0f, 0.0f, 0.0f);
        work->wait ^= 1;
        if (work->wait == 0) {
            HuVecCopyXYZ(&work->speed, 13.0f / 3.0f, 10.0f, 0.0f);
        } else {
            HuVecCopyXYZ(&work->speed, 2.8f, 10.0f, 0.0f);
        }
        if (work->timer == 1) {
            work->speed.x = -work->speed.x;
        }
        work->step = 1;
    }
}

// A thing that jumps over the course and falls back into the water.
void filetRelay_JumperMain(omObjData *obj) {
    RelayObjWork *work = obj->data;
    Vec center;
    s32 volume;
    s32 i;

    switch (work->step) {
        case 1:
            HuVecMulScalar(&work->speed, 0.992f, &work->speed);
            HuVecCopyXYZ(&work->accel, 0.0f, -0.45f, 0.0f);
            HuVecAdd(&work->speed, &work->speed, &work->accel);
            HuVecAdd(&work->pos, &work->pos, &work->speed);
            if (work->pos.y < -100.0f) {
                if (filetRelay_ModeGet() == GAME_PLAY) {
                    for (i = 0; i < 2; i++) {
                        filetRelay_CameraCenterGet(i, &center);
                        volume = (s32)ABS(center.z - work->pos.z) / 3 - 50;
                        if (volume < 127) {
                            if (volume < 0) {
                                volume = 0;
                            }
                            HuAudFXVolSet(HuAudFXPlay(0x1D5), 127 - volume);
                        }
                    }
                }
                HuVecCopyXYZ(&work->speed, 0.0f, 0.0f, 0.0f);
                work->step = 2;
            }
            omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
            break;
        case 2:
            HuVecMulScalar(&work->speed, 0.992f, &work->speed);
            HuVecCopyXYZ(&work->accel, 0.0f, -0.45f * 0.1f, 0.0f);
            HuVecAdd(&work->speed, &work->speed, &work->accel);
            HuVecAdd(&work->pos, &work->pos, &work->speed);
            if (work->pos.y < -150.0f) {
                work->step = 0;
            }
            omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
            break;
    }
}

// An object of the stage that lets a jumper start after a random time.
void filetRelay_ThrowerMain(omObjData *obj) {
    RelayObjWork *work = obj->data;

    switch (work->step) {
        case 0:
            work->wait = rand8() % 30 + 60;
            work->step++;
        case 1:
            if (work->timer++ > work->wait && filetRelay_JumperStepGet(work->no) == 0) {
                work->step++;
            }
            break;
        case 2:
            filetRelay_ObjMotionSet(obj, 1, 0.5f);
            work->step++;
            break;
        case 3:
            if (filetRelay_ObjMotionDone(obj)) {
                work->step++;
            }
            break;
        case 4:
            filetRelay_ObjMotionSet(obj, 2, 0.5f);
            work->timer = 0;
            work->step++;
            break;
        case 5:
            if (filetRelay_ObjMotionDone(obj)) {
                filetRelay_ObjMotionSet(obj, 0, 0.5f);
                work->timer = 0;
                work->step = 0;
            }
            if (++work->timer == 10) {
                filetRelay_JumperStart(work->no);
            }
            break;
    }
}

// An object at the goal that hops up and down after the end.
void filetRelay_CheerMain(omObjData *obj) {
    RelayObjWork *work = obj->data;

    switch (work->step) {
        case 0:
            break;
        case 1:
            HuAudFXPlay(0x1D6);
            work->speed.y = rand8() % 10 * 0.1f + 5.6f;
            work->pos.y = obj->trans.y;
            work->wait = rand8() % 15;
            work->step++;
            break;
        case 2:
            if (work->timer++ > work->wait) {
                work->step++;
            }
            break;
        case 3:
            work->speed.y += -0.6f;
            work->pos.y += work->speed.y;
            if (work->pos.y < -95.0f) {
                work->speed.y = -work->speed.y;
                work->pos.y = -95.0f;
            }
            obj->trans.y = work->pos.y;
            break;
    }
}

// A flake that drifts through the picture.
void filetRelay_SnowMain(omObjData *obj) {
    RelayObjWork *work = obj->data;
    Vec center;
    f32 x;
    f32 z;
    f32 scale;

    work->angle += 10.0f;
    if (work->angle > 360.0f) {
        work->angle -= 360.0f;
    }
    work->speed.x = sindf(work->angle) * 0.3f;
    work->speed.y += -0.05f;
    work->speed.z -= -0.05f;
    HuVecAdd(&work->pos, &work->pos, &work->speed);
    if (work->pos.y < -150.0f) {
        filetRelay_CameraCenterGet(rand8() & 1, &center);
        z = center.z - rand8() % 30 * 10 - 200.0f;
        if (z < -1150.0f) {
            z -= 550.0f;
        }
        x = 250 - rand8() % 25 * 20;
        HuVecCopyXYZ(&work->pos, x, rand8() % 100 + -20.0f, z);
        HuVecMulScalar(&work->speed, 0.5f, &work->speed);
        scale = rand8() % 100 * 0.005f + 1.5f;
        work->angle = rand8() % 36 * 10.0f;
        omSetSca(obj, scale, scale, scale);
    }
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
}

// Loads the 30 objects of the stage.
void filetRelay_StageCreate(void) {
    omObjData *obj;
    RelayObjWork *work;
    s32 motionNum;
    s32 i;
    s32 j;

    omMakeGroup(1, 30);
    filetRelay_StageObjs[0] = omGetGroupMemberList(1);
    for (i = 0; i < 30; i++) {
        if (i == 5 || i == 6 || i == 7 || i == 8) {
            motionNum = 3;
        } else {
            motionNum = 0;
        }
        obj = omAddObj(2, 1, motionNum, 1, filetRelay_StageFuncs[filetRelay_StageSetup[i].func]);
        obj->model[0] = ModelRead(filetRelay_StageSetup[i].file, filetRelay_StageSetup[i].attr);
        omSetTra(obj, filetRelay_StageSetup[i].pos.x, filetRelay_StageSetup[i].pos.y, filetRelay_StageSetup[i].pos.z);
        omSetRot(obj, filetRelay_StageSetup[i].rot.x, filetRelay_StageSetup[i].rot.y, filetRelay_StageSetup[i].rot.z);
        omSetSca(obj, filetRelay_StageSetup[i].scale, filetRelay_StageSetup[i].scale, filetRelay_StageSetup[i].scale);
        work = HuMemAllocTag(sizeof(RelayObjWork), OM_OBJ_TAG);
        HANG_IF(work == NULL);
        memset(work, 0, sizeof(RelayObjWork));
        filetRelay_StageObjs[0][i]->data = work;
        filetRelay_StageObjs[0][i] = obj;
        if (i == 1 || i == 3) {
            work->timer = 1;
        } else if (i == 2 || i == 4) {
            work->wait = 1;
        }
        if (motionNum == 3) {
            for (j = 0; j < 3; j++) {
                obj->motion[j] = Hu3DMotionCreate(DataRead(filetRelay_StageMotions[j].file), 0x18);
                HANG_IF(obj->motion[j] < 0);
                work->motions[j].length = Hu3DMotionMaxTimeGet(obj->motion[j]);
                work->motions[j].loopStart = filetRelay_StageMotions[j].time;
            }
            work->no = i - 4;
            filetRelay_ObjMotionSet(obj, 0, 0.5f);
        }
    }
}

// Loads the sprite of the map.
void filetRelay_MapCreate(void) {
    s16 id;
    s32 i;

    for (i = 0; i < 1; i++) {
        id = InitEspriteSlot(espFileLoad(filetRelay_SpriteSetup[i].file), 0, 0);
        HANG_IF(id == -1);
        espPosSet(id, filetRelay_SpriteSetup[i].x, filetRelay_SpriteSetup[i].y);
        espPriSet(id, filetRelay_SpriteSetup[i].prio);
        if (filetRelay_SpriteSetup[i].dispOn == 0) {
            espDispOff(id);
        }
        filetRelay_MapSprites[i] = id;
    }
}

// Sets up the stage and the map.
void filetRelay_StageInit(void) {
    Hu3DAnimInit(40);
    Hu3DGridHitListInit(&filetRelay_FaceBuf, 192);
    filetRelay_StageCreate();
    filetRelay_MapCreate();
    Hu3DBGColorSet(84, 96, 128);
    Hu3DBackClearSet(1);
}

// Removes the stage and the map.
void filetRelay_StageKill(void) {
    s32 i;

    for (i = 0; i < 30; i++) {
        omDelObj(omGetGroupMember(1, i));
    }
    for (i = 0; i < 1; i++) {
        espKill(filetRelay_MapSprites[i]);
    }
    filetRelay_SpriteClear();
    Hu3DGridKillAll();
    Hu3DBGColorSet(0, 0, 0);
    Hu3DBackClearSet(1);
}

// Whether a player touches a jumper: 1 in the air, 2 in the water.
s32 filetRelay_JumperHit(Vec *pos, f32 radius, Vec *hitPos) {
    omObjData *obj;
    RelayObjWork *work;
    s32 i;

    for (i = 1; i < 5; i++) {
        obj = filetRelay_StageObjs[0][i];
        work = obj->data;
        HuVecCopyXYZ(hitPos, obj->trans.x, obj->trans.y, obj->trans.z);
        if (HuVecDistance(pos, hitPos) < radius + 25.0f) {
            if (work->step == 1) {
                return 1;
            }
            if (work->step == 2 && hitPos->y > -125.0f) {
                return 2;
            }
        }
    }
    return 0;
}

// Starts the hopping at the goal.
void filetRelay_CheerStart(void) {
    s32 i;

    for (i = 9; i < 15; i++) {
        OBJ_WORK(i)->step = 1;
    }
}

// Finds the first wall that a line goes through.
s32 filetRelay_WallHit(RelayHit *hit) {
    return filetRelay_StageHit(hit, filetRelay_WallCheck);
}

// Finds the ground that a line goes through.
s32 filetRelay_GroundHit(RelayHit *hit) {
    return filetRelay_StageHit(hit, filetRelay_GroundCheck);
}

// Keeps a player out of the walls and on the ground; returns whether a wall was hit.
s32 filetRelay_StageMove(Vec *pos, Vec *nextPos, Vec *speed, Vec *normal, f32 *move) {
    RelayHit hit;
    Vec groundPos;
    Vec dir;
    Vec wallDir;
    s32 result = FALSE;
    f32 dist;

    HuVecCopy3F(&hit.from, pos);
    HuVecCopy3F(&hit.to, nextPos);
    if (filetRelay_WallHit(&hit)) {
        HuVecSubtract(&dir, &hit.pos, &hit.from);
        dir.y = 0.0f;
        dist = HuVecGetLength3F(&dir);
        if (dist != 0.0f) {
            HuVecMulScalar(&dir, -(1.0f / dist), &dir);
            HuVecAdd(&hit.to, &hit.pos, &dir);
        }
        HuVecCopy3F(&dir, speed);
        HuVecCopy3F(&wallDir, &hit.normal);
        dir.y = wallDir.y = 0.0f;
        filetRelay_VecNormalize(&dir);
        filetRelay_VecNormalize(&wallDir);
        HuVecMulScalar(&wallDir, 1.5f, &wallDir);
        HuVecAdd(&dir, &wallDir, &dir);
        *move *= 0.3f;
        if (*move < 1.25f) {
            *move = 1.25f;
        }
        HuVecMulScalar(speed, *move, &dir);
        result = TRUE;
    }
    HuVecCopy3F(&groundPos, &hit.to);
    HuVecCopyXYZ(&hit.from, hit.to.x, hit.to.y + 100.0f, hit.to.z);
    HuVecCopyXYZ(&hit.to, hit.to.x, hit.to.y - 500.0f, hit.to.z);
    if (filetRelay_GroundHit(&hit)) {
        hit.pos.y += 1.0f;
        HuVecCopy3F(nextPos, &hit.pos);
    } else {
        HuVecCopy3F(nextPos, &groundPos);
    }
    HuVecCopy3F(normal, &hit.normal);
    return result;
}

// Place and size of the map sprite, not called in these files.
void filetRelay_MapSet(s32 no, s16 x, s16 y, f32 scale) {
    if (no < 0 || no >= 1) {
        return;
    }
    espPosSet(filetRelay_MapSprites[no], x, y);
    espScaleSet(filetRelay_MapSprites[no], scale, scale);
}
