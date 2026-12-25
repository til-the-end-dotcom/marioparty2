/*
 * Board: the trail of small pieces that a moving model leaves behind.
 */
#include "common.h"
#include "game/board.h"
#include "game/util.h"
#include "libfuncs.h"

// Work of a particle that flies off and shrinks.
typedef struct StarGlowWork {
    /* 0x00 */ Object *obj;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec velocity;
    /* 0x1C */ Vec scale;
    /* 0x28 */ f32 time;
} StarGlowWork; // Size 0x2C

extern s16 mbTrailF; // MBTrailKillAll clears it to end every trail

// One piece of the trail: it drifts, turns and shrinks, then goes away.
void sMBTrailPieceProc(void) {
    StarGlowWork *work = HuPrcCurrentGet()->user_data;
    Object *obj = work->obj;
    f32 angle;
    f32 scale;

    MBModelDispOn(obj);
    HuVecCopy3F(&obj->coords, &work->pos);
    for (angle = 0.0f; mbTrailF != 0;) {
        scale = cosdf(angle);
        HuVecCopyXYZ(&obj->scale, scale * work->scale.x, scale * work->scale.y, scale * work->scale.z);
        angle += 90.0f / work->time;
        if (angle >= 90.0f) {
            break;
        }
        HuPrcVSleep();
        obj->coords.x += work->velocity.x * work->scale.x;
        obj->coords.y += work->velocity.y * work->scale.y;
        obj->coords.z += work->velocity.z * work->scale.z;
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Starts one piece of the trail at a position.
Process *sMBTrailPieceCreate(Object *obj, Vec *pos, Vec *velocity, Vec *scale, f32 time) {
    Process *process = omAddPrcObj(sMBTrailPieceProc, 0x4700, 0, 0x40);
    StarGlowWork *work = HuMemMemoryAlloc(process->heap, sizeof(StarGlowWork));

    process->user_data = work;
    work->obj = MBModelLinkCreate(obj);
    Hu3DModelCameraSet(work->obj->omObj1->model[0], Hu3DModelCameraGet(obj->omObj1->model[0]));
    HuVecCopy3F(&work->pos, pos);
    HuVecCopy3F(&work->velocity, velocity);
    HuVecCopy3F(&work->scale, scale);
    work->time = time;
    return process;
}

// Leaves pieces around a model while it moves, until the trail is stopped.
void sMBTrailProc(void) {
    MBTrail *work = HuPrcCurrentGet()->user_data;
    Process *process = HuPrcCurrentGet();
    Vec scale;
    Vec pos;
    Vec velocity;
    f32 offset;

    while (TRUE) {
        switch (work->type) {
            case 2:
                HuPrcSleep(1);
                break;
            case 0:
            case 1:
            case 3:
                HuPrcSleep(0);
                break;
        }
        if (work->flags & 1) {
            break;
        }
        scale.x = work->target->scale.x;
        scale.y = work->target->scale.y;
        scale.z = work->target->scale.z;
        if (work->type == 3) {
            HuVecCopyXYZ(&scale, 1.0f, 1.0f, 1.0f);
        }
        pos.x = work->ofs.x * scale.x * work->scale + work->target->coords.x;
        pos.y = work->ofs.y * scale.y * work->scale + work->target->coords.y + work->target->velocity.x;
        pos.z = work->ofs.z * scale.z * work->scale + work->target->coords.z;
        offset = ((u8)(rand8() % 200) - 100) * 0.5f;
        pos.x += offset * scale.x * work->scale;
        offset = ((u8)(rand8() % 200) - 100) * 0.5f;
        pos.y += offset * scale.y * work->scale;
        offset = ((u8)(rand8() % 200) - 100) * 0.5f;
        pos.z += offset * scale.z * work->scale;
        switch (work->type) {
            case 1:
            case 2:
                HuVecCopyXYZ(&velocity, 0.0f, work->scale * -8.0f, 0.0f);
                HuPrcChildLink(process, sMBTrailPieceCreate(work->object, &pos, &velocity, &scale, 8.0f));
                break;
            case 0:
                HuVecCopyXYZ(&velocity, 0.0f, work->scale * -5.0f, 0.0f);
                HuPrcChildLink(process, sMBTrailPieceCreate(work->object, &pos, &velocity, &scale, 16.0f));
                break;
            case 3:
                HuVecCopyXYZ(&velocity, 0.0f, 0.0f, 0.0f);
                HuPrcChildLink(process, sMBTrailPieceCreate(work->object, &pos, &velocity, &scale, 16.0f));
                break;
        }
    }
    HuPrcChildWatch();
    MBModelKill(work->object);
    HuMemMemoryFreeTemp(work);
    omDelPrcObj(NULL);
}

// Starts a trail behind a model. type sets the pace and the direction of the pieces.
MBTrail *MBTrailCreate(Object *target, s16 type) {
    MBTrail *work;

    mbTrailF = 1;
    work = HuMemMemoryAllocTemp(sizeof(MBTrail));
    if (work != NULL) {
        work->process = omAddPrcObj(sMBTrailProc, 0x4700, 0, 0);
        work->process->user_data = work;
        work->object = MBModelCreate(0x1C, NULL);
        MBModelDispOff(work->object);
        work->target = target;
        work->type = type;
        HuVecCopyXYZ(&work->ofs, 0.0f, -30.0f, 0.0f);
        work->flags = 0;
        work->scale = 1.0f;
    }
    return work;
}

// Lets a trail end.
void MBTrailStop(MBTrail *work) {
    work->flags |= 1;
}

// Ends every piece of every trail at once.
void MBTrailKillAll(void) {
    mbTrailF = 0;
}
