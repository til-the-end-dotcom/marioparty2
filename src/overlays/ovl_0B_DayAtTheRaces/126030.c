#include "common.h"
#include "types.h"
#include "game/mgsetup.h"
#include "game/object.h"
#include "game/hmfman.h"
#include "game/audio.h"
#include "game/data.h"
#include "engine/mallocblock.h"

typedef struct RaceSceneSetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ f32 scale;
    /* 0x14 */ s32 file;
    /* 0x18 */ s32 attr;
    /* 0x1C */ u16 func;
    /* 0x1E */ u16 modelNum;
    /* 0x20 */ s32 motionFile;
} RaceSceneSetup; // sizeof 0x24

typedef struct RaceSceneWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s16 step;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 angle;
    /* 0x18 */ f32 angleY;
    /* 0x1C */ s32 unk1C[2];
} RaceSceneWork; // sizeof 0x24

#define MODEL(id) D_800FC834_FD434[id]

#define OBJ_WORK(no) ((RaceSceneWork *)D_8010AC10_12E3F0_DayAtTheRaces[0][no]->data)

#define WRAP_ROT(value) \
    if ((value) > 360.0f) { \
        (value) -= 360.0f; \
    } \
    if ((value) < -360.0f) { \
        (value) += 360.0f; \
    }

#define CLAMP_POS(value) \
    if ((value) > 4000.0f) { \
        (value) = 4000.0f; \
    } \
    if ((value) < -4000.0f) { \
        (value) = -4000.0f; \
    }

void func_80103368_126B48_DayAtTheRaces(void);

extern RaceSceneSetup D_8010A060_12D840_DayAtTheRaces[];
extern omObjFunc D_8010A498_12DC78_DayAtTheRaces[];
extern omObjData **D_8010AC10_12E3F0_DayAtTheRaces[];
void func_80076BD0_777D0(u16 group, u16 num);
omObjData **func_80076D80_77980(s16 group);
omObjData *func_80076D98_77998(s16 group, u16 no);
void func_8002F1A4_2FDA4(void);

void func_80102850_126030_DayAtTheRaces(omObjData *obj) {
    RaceSceneWork *work = obj->data;

    switch (work->step) {
        case 0:
            func_80029FE4_2ABE4(obj->model[0], 0.0f);
            work->step++;
            break;
        case 2:
            func_80029FE4_2ABE4(obj->model[0], 1.0f);
            func_8007959C_7A19C(0x16C);
            work->step++;
            break;
        case 3:
            break;
    }
}

void func_801028CC_1260AC_DayAtTheRaces(omObjData *obj) {
    RaceSceneWork *work = obj->data;
    omObjData *door = D_8010AC10_12E3F0_DayAtTheRaces[0][5];

    switch (work->step) {
        case 1:
            if (obj->trans.y < 0.0f) {
                obj->trans.y += 0.5f;
                door->trans.y += 0.5f;
            }
            break;
        case 2:
            obj->trans.y = 0.0f;
            break;
    }
}

void func_80102940_126120_DayAtTheRaces(omObjData *obj) {
    RaceSceneWork *work = obj->data;

    switch (work->step) {
        case 0:
            func_80029E80_2AA80(obj->model[0], 2, 2);
            work->step++;
            break;
        case 2:
            func_80029BF0_2A7F0(obj->model[0], obj->motion[0], 0, 5, 0);
            work->step++;
            break;
    }
}

void func_801029C4_1261A4_DayAtTheRaces(omObjData *obj) {
    RaceSceneWork *work = obj->data;
    f32 x;
    f32 y;
    f32 z;

    switch (work->step) {
        case 0:
            func_80029E80_2AA80(obj->model[0], 2, 2);
            x = rand8() % 20 + obj->trans.x - 10.0f;
            y = obj->trans.y - rand8() % 5;
            z = obj->trans.z - rand8() % 5;
            func_800B3160_B3D60(&work->pos, x, y, z);
            work->step++;
            break;
        case 1:
            func_80029FE4_2ABE4(obj->model[0], rand8() % 100 * 0.01f);
            work->angle += rand8() % 10;
            if (work->angle > 360.0f) {
                work->angle -= 360.0f;
            }
            obj->trans.x = func_800B83C0_B8FC0(work->angle) * 30.0f + work->pos.x;
            obj->trans.z = func_800B83C0_B8FC0(work->angle) * 10.0f + work->pos.z;
            work->angleY += rand8() % 20;
            if (work->angleY > 360.0f) {
                work->angleY -= 360.0f;
            }
            obj->trans.y = func_800B83C0_B8FC0(work->angleY) * 10.0f + work->pos.y;
            break;
        case 2:
            func_80029FE4_2ABE4(obj->model[0], 0.0f);
            break;
    }
}

void func_80102D08_1264E8_DayAtTheRaces(Vec *pos, Vec *rot) {
    if (pos->y > 150.0f) {
        rot->x += rand8() % 20 - 10.0f;
        rot->y += rand8() % 20 - 10.0f;
        rot->z += rand8() % 20 - 10.0f;
        WRAP_ROT(rot->x);
        WRAP_ROT(rot->y);
        WRAP_ROT(rot->z);
        pos->x += rand8() % 30 * 0.1f;
        pos->y -= rand8() % 150 * 0.1f;
        pos->z += rand8() % 30 * 0.1f;
        CLAMP_POS(pos->x);
        CLAMP_POS(pos->y);
        CLAMP_POS(pos->z);
    } else {
        pos->x -= 35.0f;
        CLAMP_POS(pos->x);
        pos->y += 300.0f;
        CLAMP_POS(pos->y);
    }
}

void func_801031EC_1269CC_DayAtTheRaces(omObjData *obj) {
    RaceSceneWork *work = obj->data;
    Vec pos;
    Vec rot;
    s32 i;

    if (work->step == 1) {
        func_800B3160_B3D60(&pos, obj->trans.x, obj->trans.y, obj->trans.z);
        func_800B3160_B3D60(&rot, obj->rot.x, obj->rot.y, obj->rot.z);
        func_80102D08_1264E8_DayAtTheRaces(&pos, &rot);
        omSetRot(obj, rot.x, rot.y, rot.z);
        omSetTra(obj, pos.x, pos.y, pos.z);
        for (i = 1; i < 22; i++) {
            func_800B3160_B3D60(&pos, MODEL(obj->model[i]).pos.x, MODEL(obj->model[i]).pos.y, MODEL(obj->model[i]).pos.z);
            func_800B3160_B3D60(&rot, MODEL(obj->model[i]).rot.x, MODEL(obj->model[i]).rot.y, MODEL(obj->model[i]).rot.z);
            func_80102D08_1264E8_DayAtTheRaces(&pos, &rot);
            func_8002979C_2A39C(obj->model[i], rot.x, rot.y, rot.z);
            func_80029714_2A314(obj->model[i], pos.x, pos.y, pos.z);
        }
    }
}

void func_80103368_126B48_DayAtTheRaces(void) {
    omObjData *obj;
    RaceSceneWork *work;
    s32 i;
    s32 j;

    func_80076BD0_777D0(1, 30);
    D_8010AC10_12E3F0_DayAtTheRaces[0] = func_80076D80_77980(1);
    for (i = 0; i < 30; i++) {
        obj = omAddObj(2, D_8010A060_12D840_DayAtTheRaces[i].modelNum, 1, 1, D_8010A498_12DC78_DayAtTheRaces[D_8010A060_12D840_DayAtTheRaces[i].func]);
        for (j = 0; j < D_8010A060_12D840_DayAtTheRaces[i].modelNum; j++) {
            obj->model[j] = func_80018A30_19630(D_8010A060_12D840_DayAtTheRaces[i].file, D_8010A060_12D840_DayAtTheRaces[i].attr);
            if (D_8010A060_12D840_DayAtTheRaces[i].func == 1) {
                func_80029E80_2AA80(obj->model[j], 2, 2);
            }
        }
        if (D_8010A060_12D840_DayAtTheRaces[i].motionFile != 0) {
            obj->motion[0] = func_8002C8B8_2D4B8(DataRead(D_8010A060_12D840_DayAtTheRaces[i].motionFile), 0x18);
        }
        omSetTra(obj, D_8010A060_12D840_DayAtTheRaces[i].pos.x, D_8010A060_12D840_DayAtTheRaces[i].pos.y, D_8010A060_12D840_DayAtTheRaces[i].pos.z);
        omSetSca(obj, D_8010A060_12D840_DayAtTheRaces[i].scale, D_8010A060_12D840_DayAtTheRaces[i].scale, D_8010A060_12D840_DayAtTheRaces[i].scale);
        obj->rot.y = D_8010A060_12D840_DayAtTheRaces[i].rotY;
        for (j = 0; j < D_8010A060_12D840_DayAtTheRaces[i].modelNum; j++) {
            func_80029714_2A314(obj->model[j], D_8010A060_12D840_DayAtTheRaces[i].pos.x, D_8010A060_12D840_DayAtTheRaces[i].pos.y, D_8010A060_12D840_DayAtTheRaces[i].pos.z);
            func_800297E8_2A3E8(obj->model[j], D_8010A060_12D840_DayAtTheRaces[i].scale, D_8010A060_12D840_DayAtTheRaces[i].scale, D_8010A060_12D840_DayAtTheRaces[i].scale);
            func_8002979C_2A39C(obj->model[j], 0.0f, D_8010A060_12D840_DayAtTheRaces[i].rotY, 0.0f);
        }
        work = func_80027154_27D54(sizeof(RaceSceneWork), 0x7918);
        HANG_IF(work == NULL);
        func_800B0EF0_B1AF0(work, 0, sizeof(RaceSceneWork));
        D_8010AC10_12E3F0_DayAtTheRaces[0][i]->data = work;
        D_8010AC10_12E3F0_DayAtTheRaces[0][i] = obj;
    }
}

void func_80103688_126E68_DayAtTheRaces(void) {
    func_8002D4D0_2E0D0(40);
    func_80103368_126B48_DayAtTheRaces();
    func_8002CA48_2D648(84, 96, 128);
    func_80029708_2A308(1);
}

void func_801036C4_126EA4_DayAtTheRaces(void) {
    s32 i;

    for (i = 0; i < 30; i++) {
        omDelObj(func_80076D98_77998(1, i));
    }
    func_8002F1A4_2FDA4();
    func_8002CA48_2D648(0, 0, 0);
    func_80029708_2A308(1);
}

void func_80103728_126F08_DayAtTheRaces(void) {
    OBJ_WORK(5)->step++;
}

void func_80103748_126F28_DayAtTheRaces(void) {
    OBJ_WORK(4)->step++;
}

void func_80103768_126F48_DayAtTheRaces(void) {
    OBJ_WORK(2)->step++;
}

void func_80103788_126F68_DayAtTheRaces(void) {
    omObjData *objA = D_8010AC10_12E3F0_DayAtTheRaces[0][27];
    omObjData *objB = D_8010AC10_12E3F0_DayAtTheRaces[0][28];
    omObjData *objC = D_8010AC10_12E3F0_DayAtTheRaces[0][29];
    s32 i;

    omSetTra(objA, 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, 100.0f);
    omSetTra(objB, 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, 100.0f);
    omSetTra(objC, 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, 100.0f);
    for (i = 0; i < 22; i++) {
        func_800298A4_2A4A4(objA->model[i], 4, 0);
        func_800298A4_2A4A4(objB->model[i], 4, 0);
        func_800298A4_2A4A4(objC->model[i], 4, 0);
        func_80029714_2A314(objA->model[i], 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, rand8() % 30 + 100.0f);
        func_80029714_2A314(objB->model[i], 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, rand8() % 30 + 100.0f);
        func_80029714_2A314(objC->model[i], 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, rand8() % 30 + 100.0f);
        ((RaceSceneWork *)objA->data)->step = 1;
        ((RaceSceneWork *)objB->data)->step = 1;
        ((RaceSceneWork *)objC->data)->step = 1;
    }
}

void func_80103D5C_12753C_DayAtTheRaces(void) {
    omObjData *objA = D_8010AC10_12E3F0_DayAtTheRaces[0][27];
    omObjData *objB = D_8010AC10_12E3F0_DayAtTheRaces[0][28];
    omObjData *objC = D_8010AC10_12E3F0_DayAtTheRaces[0][29];
    s32 i;

    omSetTra(objA, 0.0f, 500.0f, 0.0f);
    omSetTra(objB, 0.0f, 500.0f, 0.0f);
    omSetTra(objC, 0.0f, 500.0f, 0.0f);
    for (i = 0; i < 22; i++) {
        func_800298A4_2A4A4(objA->model[i], 4, 4);
        func_800298A4_2A4A4(objB->model[i], 4, 4);
        func_800298A4_2A4A4(objC->model[i], 4, 4);
        func_80029714_2A314(objA->model[i], 0.0f, 500.0f, 0.0f);
        func_80029714_2A314(objB->model[i], 0.0f, 500.0f, 0.0f);
        func_80029714_2A314(objC->model[i], 0.0f, 500.0f, 0.0f);
    }
}

void func_80103EC4_1276A4_DayAtTheRaces(s32 stop) {
    RaceSceneWork *work;
    s32 i;

    if (stop) {
        func_80029FE4_2ABE4(D_8010AC10_12E3F0_DayAtTheRaces[0][3]->model[0], 0.0f);
        OBJ_WORK(10)->step = 2;
        OBJ_WORK(11)->step = 2;
        for (i = 27; i < 30; i++) {
            work = OBJ_WORK(i);
            if (work->step != 0) {
                work->step = 2;
            }
        }
    } else {
        func_80029FE4_2ABE4(D_8010AC10_12E3F0_DayAtTheRaces[0][3]->model[0], 1.0f);
        OBJ_WORK(10)->step = 1;
        OBJ_WORK(11)->step = 1;
        for (i = 27; i < 30; i++) {
            work = OBJ_WORK(i);
            if (work->step != 0) {
                work->step = 1;
            }
        }
    }
}
