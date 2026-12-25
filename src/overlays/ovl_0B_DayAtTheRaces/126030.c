/*
 * Day at the Races, the scene: the starting gate, the Goomba that gives the signal, the butterflies and
 * the confetti.
 */
#include "common.h"
#include "types.h"
#include "game/mgsetup.h"
#include "game/object.h"
#include "game/hmfman.h"
#include "game/audio.h"
#include "game/data.h"
#include "engine/mallocblock.h"
#include "overlays/ovl_0B.h"
#include "libfuncs.h"

#define MODEL(id) HmfModelData[id]

#define SCENE_OBJ_NUM 30
#define CONFETTI_NUM 22
#define OBJ_WORK(no) ((RaceSceneWork *)dayAtTheRaces_sceneObjs[0][no]->data)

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

/* objects of the scene that move */
enum {
    SCENE_GATE = 2,
    SCENE_FLAG = 3,
    SCENE_PODIUM = 4,
    SCENE_GOOMBA = 5,
    SCENE_BUTTERFLY = 10, /* the two at the goal */
    SCENE_CONFETTI = 27 /* three objects */
};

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

extern RaceSceneSetup dayAtTheRaces_sceneSetup[]; // models and function of the objects of the scene
extern omObjFunc dayAtTheRaces_sceneFuncs[]; // function for each type of object
extern omObjData **dayAtTheRaces_sceneObjs[]; // objects of the scene

void dayAtTheRaces_SceneCreate(void);

// Opens the starting gate.
void dayAtTheRaces_GateMain(omObjData *obj) {
    RaceSceneWork *work = obj->data;

    switch (work->step) {
        case 0:
            Hu3DMotionSpeedSet(obj->model[0], 0.0f);
            work->step++;
            break;
        case 2:
            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            HuAudFXPlay(0x16C);
            work->step++;
            break;
        case 3:
            break;
    }
}

// Lifts the podium with the Goomba on it.
void dayAtTheRaces_PodiumMain(omObjData *obj) {
    RaceSceneWork *work = obj->data;
    omObjData *goomba = dayAtTheRaces_sceneObjs[0][SCENE_GOOMBA];

    switch (work->step) {
        case 1:
            if (obj->trans.y < 0.0f) {
                obj->trans.y += 0.5f;
                goomba->trans.y += 0.5f;
            }
            break;
        case 2:
            obj->trans.y = 0.0f;
            break;
    }
}

// Moves the Goomba that gives the signal to start.
void dayAtTheRaces_GoombaMain(omObjData *obj) {
    RaceSceneWork *work = obj->data;

    switch (work->step) {
        case 0:
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            work->step++;
            break;
        case 2:
            Hu3DMotionShiftSet(obj->model[0], obj->motion[0], 0, 5, 0);
            work->step++;
            break;
    }
}

// Flutters around a point: flat models with two wings, probably butterflies.
void dayAtTheRaces_ButterflyMain(omObjData *obj) {
    RaceSceneWork *work = obj->data;
    f32 x;
    f32 y;
    f32 z;

    switch (work->step) {
        case 0:
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            x = rand8() % 20 + obj->trans.x - 10.0f;
            y = obj->trans.y - rand8() % 5;
            z = obj->trans.z - rand8() % 5;
            HuVecCopyXYZ(&work->pos, x, y, z);
            work->step++;
            break;
        case 1:
            Hu3DMotionSpeedSet(obj->model[0], rand8() % 100 * 0.01f);
            work->angle += rand8() % 10;
            if (work->angle > 360.0f) {
                work->angle -= 360.0f;
            }
            obj->trans.x = sindf(work->angle) * 30.0f + work->pos.x;
            obj->trans.z = sindf(work->angle) * 10.0f + work->pos.z;
            work->angleY += rand8() % 20;
            if (work->angleY > 360.0f) {
                work->angleY -= 360.0f;
            }
            obj->trans.y = sindf(work->angleY) * 10.0f + work->pos.y;
            break;
        case 2:
            Hu3DMotionSpeedSet(obj->model[0], 0.0f);
            break;
    }
}

// Moves one piece of confetti.
void dayAtTheRaces_ConfettiMove(Vec *pos, Vec *rot) {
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

// Runs the confetti.
void dayAtTheRaces_ConfettiMain(omObjData *obj) {
    RaceSceneWork *work = obj->data;
    Vec pos;
    Vec rot;
    s32 i;

    if (work->step == 1) {
        HuVecCopyXYZ(&pos, obj->trans.x, obj->trans.y, obj->trans.z);
        HuVecCopyXYZ(&rot, obj->rot.x, obj->rot.y, obj->rot.z);
        dayAtTheRaces_ConfettiMove(&pos, &rot);
        omSetRot(obj, rot.x, rot.y, rot.z);
        omSetTra(obj, pos.x, pos.y, pos.z);
        for (i = 1; i < CONFETTI_NUM; i++) {
            HuVecCopyXYZ(&pos, MODEL(obj->model[i]).pos.x, MODEL(obj->model[i]).pos.y, MODEL(obj->model[i]).pos.z);
            HuVecCopyXYZ(&rot, MODEL(obj->model[i]).rot.x, MODEL(obj->model[i]).rot.y, MODEL(obj->model[i]).rot.z);
            dayAtTheRaces_ConfettiMove(&pos, &rot);
            Hu3DModelRotSet(obj->model[i], rot.x, rot.y, rot.z);
            Hu3DModelPosSet(obj->model[i], pos.x, pos.y, pos.z);
        }
    }
}

// Loads the objects of the scene.
void dayAtTheRaces_SceneCreate(void) {
    omObjData *obj;
    RaceSceneWork *work;
    s32 i;
    s32 j;

    omMakeGroup(1, SCENE_OBJ_NUM);
    dayAtTheRaces_sceneObjs[0] = omGetGroupMemberList(1);
    for (i = 0; i < SCENE_OBJ_NUM; i++) {
        obj = omAddObj(2, dayAtTheRaces_sceneSetup[i].modelNum, 1, 1, dayAtTheRaces_sceneFuncs[dayAtTheRaces_sceneSetup[i].func]);
        for (j = 0; j < dayAtTheRaces_sceneSetup[i].modelNum; j++) {
            obj->model[j] = ModelRead(dayAtTheRaces_sceneSetup[i].file, dayAtTheRaces_sceneSetup[i].attr);
            if (dayAtTheRaces_sceneSetup[i].func == 1) {
                Hu3DMotionAttrChange(obj->model[j], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            }
        }
        if (dayAtTheRaces_sceneSetup[i].motionFile != 0) {
            obj->motion[0] = Hu3DMotionCreate(DataRead(dayAtTheRaces_sceneSetup[i].motionFile), 0x18);
        }
        omSetTra(obj, dayAtTheRaces_sceneSetup[i].pos.x, dayAtTheRaces_sceneSetup[i].pos.y, dayAtTheRaces_sceneSetup[i].pos.z);
        omSetSca(obj, dayAtTheRaces_sceneSetup[i].scale, dayAtTheRaces_sceneSetup[i].scale, dayAtTheRaces_sceneSetup[i].scale);
        obj->rot.y = dayAtTheRaces_sceneSetup[i].rotY;
        for (j = 0; j < dayAtTheRaces_sceneSetup[i].modelNum; j++) {
            Hu3DModelPosSet(obj->model[j], dayAtTheRaces_sceneSetup[i].pos.x, dayAtTheRaces_sceneSetup[i].pos.y, dayAtTheRaces_sceneSetup[i].pos.z);
            Hu3DModelScaleSet(obj->model[j], dayAtTheRaces_sceneSetup[i].scale, dayAtTheRaces_sceneSetup[i].scale, dayAtTheRaces_sceneSetup[i].scale);
            Hu3DModelRotSet(obj->model[j], 0.0f, dayAtTheRaces_sceneSetup[i].rotY, 0.0f);
        }
        work = HuMemAllocTag(sizeof(RaceSceneWork), OM_OBJ_TAG);
        HANG_IF(work == NULL);
        memset(work, 0, sizeof(RaceSceneWork));
        dayAtTheRaces_sceneObjs[0][i]->data = work;
        dayAtTheRaces_sceneObjs[0][i] = obj;
    }
}

// Sets the start values of the scene.
void dayAtTheRaces_SceneInit(void) {
    Hu3DAnimInit(40);
    dayAtTheRaces_SceneCreate();
    Hu3DBGColorSet(84, 96, 128);
    Hu3DBackClearSet(1);
}

// Removes the objects of the scene.
void dayAtTheRaces_SceneKill(void) {
    s32 i;

    for (i = 0; i < SCENE_OBJ_NUM; i++) {
        omDelObj(omGetGroupMember(1, i));
    }
    Hu3DGridKillAll();
    Hu3DBGColorSet(0, 0, 0);
    Hu3DBackClearSet(1);
}

// The Goomba gives the signal.
void dayAtTheRaces_GoombaStart(void) {
    OBJ_WORK(SCENE_GOOMBA)->step++;
}

// Starts to lift the podium.
void dayAtTheRaces_PodiumStart(void) {
    OBJ_WORK(SCENE_PODIUM)->step++;
}

// Starts to open the gate.
void dayAtTheRaces_GateStart(void) {
    OBJ_WORK(SCENE_GATE)->step++;
}

// Starts the confetti.
void dayAtTheRaces_ConfettiStart(void) {
    omObjData *objA = dayAtTheRaces_sceneObjs[0][SCENE_CONFETTI];
    omObjData *objB = dayAtTheRaces_sceneObjs[0][SCENE_CONFETTI + 1];
    omObjData *objC = dayAtTheRaces_sceneObjs[0][SCENE_CONFETTI + 2];
    s32 i;

    omSetTra(objA, 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, 100.0f);
    omSetTra(objB, 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, 100.0f);
    omSetTra(objC, 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, 100.0f);
    for (i = 0; i < CONFETTI_NUM; i++) {
        Hu3DModelAttrChange(objA->model[i], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(objB->model[i], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(objC->model[i], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(objA->model[i], 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, rand8() % 30 + 100.0f);
        Hu3DModelPosSet(objB->model[i], 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, rand8() % 30 + 100.0f);
        Hu3DModelPosSet(objC->model[i], 1330.0f - rand8() % 250, rand8() % 300 + 300.0f, rand8() % 30 + 100.0f);
        ((RaceSceneWork *)objA->data)->step = 1;
        ((RaceSceneWork *)objB->data)->step = 1;
        ((RaceSceneWork *)objC->data)->step = 1;
    }
}

// Hides the confetti.
void dayAtTheRaces_ConfettiHide(void) {
    omObjData *objA = dayAtTheRaces_sceneObjs[0][SCENE_CONFETTI];
    omObjData *objB = dayAtTheRaces_sceneObjs[0][SCENE_CONFETTI + 1];
    omObjData *objC = dayAtTheRaces_sceneObjs[0][SCENE_CONFETTI + 2];
    s32 i;

    omSetTra(objA, 0.0f, 500.0f, 0.0f);
    omSetTra(objB, 0.0f, 500.0f, 0.0f);
    omSetTra(objC, 0.0f, 500.0f, 0.0f);
    for (i = 0; i < CONFETTI_NUM; i++) {
        Hu3DModelAttrChange(objA->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(objB->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(objC->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(objA->model[i], 0.0f, 500.0f, 0.0f);
        Hu3DModelPosSet(objB->model[i], 0.0f, 500.0f, 0.0f);
        Hu3DModelPosSet(objC->model[i], 0.0f, 500.0f, 0.0f);
    }
}

// Stops or continues the flag, the butterflies at the goal and the confetti.
void dayAtTheRaces_ScenePause(s32 stop) {
    RaceSceneWork *work;
    s32 i;

    if (stop) {
        Hu3DMotionSpeedSet(dayAtTheRaces_sceneObjs[0][SCENE_FLAG]->model[0], 0.0f);
        OBJ_WORK(SCENE_BUTTERFLY)->step = 2;
        OBJ_WORK(SCENE_BUTTERFLY + 1)->step = 2;
        for (i = SCENE_CONFETTI; i < SCENE_CONFETTI + 3; i++) {
            work = OBJ_WORK(i);
            if (work->step != 0) {
                work->step = 2;
            }
        }
    } else {
        Hu3DMotionSpeedSet(dayAtTheRaces_sceneObjs[0][SCENE_FLAG]->model[0], 1.0f);
        OBJ_WORK(SCENE_BUTTERFLY)->step = 1;
        OBJ_WORK(SCENE_BUTTERFLY + 1)->step = 1;
        for (i = SCENE_CONFETTI; i < SCENE_CONFETTI + 3; i++) {
            work = OBJ_WORK(i);
            if (work->step != 0) {
                work->step = 1;
            }
        }
    }
}
