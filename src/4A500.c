#include "common.h"
#include "game/board.h"
#include "game/util.h"

extern s16 D_800DF650_E0250;

s16 func_80029F04_2AB04(s16 modelId);

// Work of a particle that flies off and shrinks.
typedef struct StarGlowWork {
    /* 0x00 */ Object *obj;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec velocity;
    /* 0x1C */ Vec scale;
    /* 0x28 */ f32 time;
} StarGlowWork; // Size 0x2C

void func_80049900_4A500(void) {
    StarGlowWork *work = HuPrcCurrentGet()->user_data;
    Object *obj = work->obj;
    f32 angle;
    f32 scale;

    func_80044258_44E58(obj);
    func_800B3170_B3D70(&obj->coords, &work->pos);
    for (angle = 0.0f; D_800DF650_E0250 != 0;) {
        scale = func_800B7890_B8490(angle);
        func_800B3160_B3D60(&obj->scale, scale * work->scale.x, scale * work->scale.y, scale * work->scale.z);
        angle += 90.0f / work->time;
        if (angle >= 90.0f) {
            break;
        }
        HuPrcVSleep();
        obj->coords.x += work->velocity.x * work->scale.x;
        obj->coords.y += work->velocity.y * work->scale.y;
        obj->coords.z += work->velocity.z * work->scale.z;
    }
    func_8004430C_44F0C(obj);
    omDelPrcObj(NULL);
}

Process *func_80049A38_4A638(Object *obj, Vec *pos, Vec *velocity, Vec *scale, f32 time) {
    Process *process = omAddPrcObj(func_80049900_4A500, 0x4700, 0, 0x40);
    StarGlowWork *work = HuMemMemoryAlloc(process->heap, sizeof(StarGlowWork));

    process->user_data = work;
    work->obj = func_80043F7C_44B7C(obj);
    func_80029EDC_2AADC(work->obj->omObj1->model[0], func_80029F04_2AB04(obj->omObj1->model[0]));
    func_800B3170_B3D70(&work->pos, pos);
    func_800B3170_B3D70(&work->velocity, velocity);
    func_800B3170_B3D70(&work->scale, scale);
    work->time = time;
    return process;
}

void func_80049B2C_4A72C(void) {
    UnkStruct80049ED4 *work = HuPrcCurrentGet()->user_data;
    Process *process = HuPrcCurrentGet();
    Vec scale;
    Vec pos;
    Vec velocity;
    f32 offset;

    while (TRUE) {
        switch (work->unk1C) {
            case 2:
                HuPrcSleep(1);
                break;
            case 0:
            case 1:
            case 3:
                HuPrcSleep(0);
                break;
        }
        if (work->unk1E & 1) {
            break;
        }
        scale.x = work->target->scale.x;
        scale.y = work->target->scale.y;
        scale.z = work->target->scale.z;
        if (work->unk1C == 3) {
            func_800B3160_B3D60(&scale, 1.0f, 1.0f, 1.0f);
        }
        pos.x = work->unk0C.x * scale.x * work->unk18 + work->target->coords.x;
        pos.y = work->unk0C.y * scale.y * work->unk18 + work->target->coords.y + work->target->velocity.x;
        pos.z = work->unk0C.z * scale.z * work->unk18 + work->target->coords.z;
        offset = ((u8)(rand8() % 200) - 100) * 0.5f;
        pos.x += offset * scale.x * work->unk18;
        offset = ((u8)(rand8() % 200) - 100) * 0.5f;
        pos.y += offset * scale.y * work->unk18;
        offset = ((u8)(rand8() % 200) - 100) * 0.5f;
        pos.z += offset * scale.z * work->unk18;
        switch (work->unk1C) {
            case 1:
            case 2:
                func_800B3160_B3D60(&velocity, 0.0f, work->unk18 * -8.0f, 0.0f);
                HuPrcChildLink(process, func_80049A38_4A638(work->unk04, &pos, &velocity, &scale, 8.0f));
                break;
            case 0:
                func_800B3160_B3D60(&velocity, 0.0f, work->unk18 * -5.0f, 0.0f);
                HuPrcChildLink(process, func_80049A38_4A638(work->unk04, &pos, &velocity, &scale, 16.0f));
                break;
            case 3:
                func_800B3160_B3D60(&velocity, 0.0f, 0.0f, 0.0f);
                HuPrcChildLink(process, func_80049A38_4A638(work->unk04, &pos, &velocity, &scale, 16.0f));
                break;
        }
    }
    HuPrcChildWatch();
    func_8004430C_44F0C(work->unk04);
    HuMemMemoryFreeTemp(work);
    omDelPrcObj(NULL);
}

UnkStruct80049ED4 *func_80049ED4_4AAD4(Object *target, s16 arg1) {
    UnkStruct80049ED4 *work;

    D_800DF650_E0250 = 1;
    work = HuMemMemoryAllocTemp(sizeof(UnkStruct80049ED4));
    if (work != NULL) {
        work->process = omAddPrcObj(func_80049B2C_4A72C, 0x4700, 0, 0);
        work->process->user_data = work;
        work->unk04 = func_80043510_44110(0x1C, NULL);
        func_800442DC_44EDC(work->unk04);
        work->target = target;
        work->unk1C = arg1;
        func_800B3160_B3D60(&work->unk0C, 0.0f, -30.0f, 0.0f);
        work->unk1E = 0;
        work->unk18 = 1.0f;
    }
    return work;
}

void func_80049F90_4AB90(UnkStruct80049ED4 *work) {
    work->unk1E |= 1;
}

void func_80049FA0_4ABA0(void) {
    D_800DF650_E0250 = 0;
}
