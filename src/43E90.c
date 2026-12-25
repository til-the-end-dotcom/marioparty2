/*
 * Board: models with their shadows, motions and turns. Motion files are counted, so models can share
 * them.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/ECA50.c.
 */
#include "common.h"
#include "game/board.h"
#include "game/hmfman.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

typedef struct MBModelWork {
    /* 0x00 */ Object *object;
    /* 0x04 */ f32 scale;
} MBModelWork;
typedef struct MBModelFile {
    /* 0x00 */ s32 modelFile;
    /* 0x04 */ s32 shadowFile;
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 shadowScale;
} MBModelFile;

extern s16 mbMotionUseTbl[128];
extern Object* mbModelHead;
extern u16 mbModelNum;
extern MBModelFile mbModelFileTbl[]; // model, shadow and scales of each model number

void MBModelAttrSetDispOn(Object *object);
void MBModelAttrSetDispOff(Object *object);
void sMBModelTurnMain(omObjData *obj);
void sMBModelMain(omObjData *omObj);
void sMBModelShadowMain(omObjData *obj);

// Marks every entry of the motion table as free.
static void sMBMotionUseInit(void) {
    s32 i;
    
    for (i = 0; i < ARRAY_COUNT(mbMotionUseTbl); i++) {
        mbMotionUseTbl[i] = 0;
    }
}

// Count one use of a motion.
static s16 MBMotionLock(s16 motion) {
    mbMotionUseTbl[motion]++;
    return motion;
}

// Load a motion file and count one use of it.
s16 MBMotionFileCreate(s32 dataNum) {
    s16 res = Hu3DMotionCreate(DataRead(dataNum), 8);
    mbMotionUseTbl[res]++;
    return res;
}

// Drop one use of a motion, freeing it at zero.
void MBMotionKill(s16 index) {
    if (mbMotionUseTbl[index] != 0) {
        if (--mbMotionUseTbl[index] == 0) {
            Hu3DMotionKill(index);
        }
    }
}

// Count another use of an already loaded motion.
static s16 sMBMotionLink(s16 motion) {
    if (mbMotionUseTbl[motion] != 0){
        mbMotionUseTbl[motion]++;
        return motion;
    }
    return -1;
}

// Empty the board model list and reset the motion table.
void MBModelInit(void) {
    mbModelHead = NULL;
    mbModelNum = 0;
    mbMapFullStat = 1;
    sMBMotionUseInit();
}

// Delete every board model still in the list.
void MBModelClose(void) {
    while (mbModelHead != NULL) {
        MBModelKill(mbModelHead);
    }
}

// Allocate a model entry with default values and link it into the list.
static Object *sMBModelAlloc(void) {
    Object *object;

    object = HuMemMemoryAllocTemp(sizeof(Object));
    if (object != NULL) {
        mbModelNum++;
        object->prev = mbModelHead;
        object->next = NULL;
        if (mbModelHead != NULL) {
            mbModelHead->next = object;
        }
        mbModelHead = object;
        object->flags = 8;
        HuVecCopyXYZ(&object->coords, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&object->rot, 0.0f, 0.0f, 1.0f);
        HuVecCopyXYZ(&object->scale, 1.0f, 1.0f, 1.0f);
        object->velocity.x = 0.0f;
        object->velocity.y = 0.0f;
        object->velocity.z = 0.0f;
        object->baseMotion = -1;
        object->motionNo = -1;
    }
    return object;
}

// Makes a model from the model table.
Object *MBModelCreate(u8 type, s32 *dataPtr) {
    Object *object;
    omObjData *objData;
    MBModelWork *work;
    s16 mdlIdx;
    u16 motionCnt;
    s16 i;

    motionCnt = 0;

    object = sMBModelAlloc();
    if (object != NULL) {
        object->modelNo = type;

        if (dataPtr != NULL) {
            motionCnt = dataPtr[0];
            dataPtr++;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, sMBModelMain);

        mdlIdx = ModelRead3(mbModelFileTbl[object->modelNo].modelFile, 0x6A9);
        omSetStatBit(objData, OM_STAT_NO_ALL_PAUSE);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);
        if (Hu3DModelMotionGet(mdlIdx) != 0xFF) {
            object->baseMotion = MBMotionLock(Hu3DModelMotionGet(mdlIdx));
        }

        work = HuMemMemoryAllocTemp(sizeof(MBModelWork));
        objData->data = work;
        work->object = object;
        work->scale = mbModelFileTbl[object->modelNo].scale;

        for (i = 0; i < (s16)motionCnt; i++) {
            objData->motion[i] = MBMotionFileCreate(*dataPtr++);
        }

        if (mbModelFileTbl[object->modelNo].shadowScale > 0.0f) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBModelShadowMain);
            if (_CheckFlag(FLAG_STADIUM) == 0) {
                mdlIdx = ModelRead3(mbModelFileTbl[object->modelNo].shadowFile, 0x229);
            } else {
                mdlIdx = ModelRead3(mbModelFileTbl[object->modelNo].shadowFile, 0x2A9);
            }
            omSetStatBit(objData, OM_STAT_NO_ALL_PAUSE);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(MBModelWork));
            objData->data = work;
            work->object = object;
            work->scale = mbModelFileTbl[object->modelNo].shadowScale;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Make a model and its shadow from data files, with an optional motion list (the first word of the list is the count).
Object *MBModelFileCreate(s32 dataNum, s32 shadowDataNum, f32 scale, f32 shadowScale, s32 *motionList) {
    Object *object;
    omObjData *objData;
    MBModelWork *work;
    s32 *dataPtr;
    s16 mdlIdx;
    s16 motionCnt;
    s16 i;

    dataPtr = motionList;
    motionCnt = 0;

    object = sMBModelAlloc();
    if (object != NULL) {
        object->modelNo = 0xFF;

        if (dataPtr != NULL) {
            motionCnt = dataPtr[0];
            dataPtr++;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, sMBModelMain);

        mdlIdx = ModelRead3(dataNum, 0x6A9);
        omSetStatBit(objData, OM_STAT_NO_ALL_PAUSE);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(mdlIdx, 1);
        if (Hu3DModelMotionGet(mdlIdx) != 0xFF) {
            object->baseMotion = MBMotionLock(Hu3DModelMotionGet(mdlIdx));
        }

        work = HuMemMemoryAllocTemp(sizeof(MBModelWork));
        objData->data = work;
        work->object = object;
        work->scale = scale;

        for (i = 0; i < motionCnt; i++) {
            objData->motion[i] = MBMotionFileCreate(*dataPtr++);
        }

        if ((shadowDataNum >= 0) && (shadowScale > 0.0f)) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBModelShadowMain);
            mdlIdx = ModelRead3(shadowDataNum, 0x229);
            omSetStatBit(objData, OM_STAT_NO_ALL_PAUSE);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);

            work = HuMemMemoryAllocTemp(sizeof(MBModelWork));
            objData->data = work;
            work->object = object;
            work->scale = shadowScale;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Per-frame update: apply the jump height (velocity.x/y/z are height, speed and gravity), copy position and scale to the object and hide it when off screen.
void sMBModelMain(omObjData *omObj) {
    MBModelWork *work = omObj->data;
    Object *obj = work->object;
    Vec2f pos;

    if (omAllPauseF == 0 || (obj->flags & 0x10)) {
        if (obj->velocity.z != 0.0f) {
            obj->velocity.y += obj->velocity.z;
            obj->velocity.x += obj->velocity.y;
            if (obj->velocity.x < 0.0f) {
                obj->velocity.x = 0.0f;
                obj->velocity.y = 0.0f;
                obj->velocity.z = 0.0f;
            }
        }
    }
    if (!(mbMapFullStat & 1) || !(obj->flags & 8)) {
        MBModelAttrSetDispOff(obj);
        return;
    }
    if (obj->flags & 2) {
        MBCamera3Dto2D(&obj->coords, &pos);
        if (pos.x > 370.0f || pos.x < -50.0f || pos.y > 290.0f || pos.y < -20.0f) {
            MBModelAttrSetDispOff(obj);
            return;
        }
    }
    MBModelAttrSetDispOn(obj);
    if (!(obj->flags & 4)) {
        omObj->rot.y = MBVecAngleGet(&obj->rot);
    }
    omObj->trans.x = obj->coords.x;
    omObj->trans.y = obj->coords.y + obj->velocity.x;
    omObj->trans.z = obj->coords.z;
    omObj->scale.x = obj->scale.x * work->scale * MBBackMdlScaleGet();
    omObj->scale.y = obj->scale.y * work->scale * MBBackMdlScaleGet();
    omObj->scale.z = obj->scale.z * work->scale * MBBackMdlScaleGet();
}

// Keep the shadow under its model, shrinking it as the model rises.
void sMBModelShadowMain(omObjData* obj) {
    f32 shrink;
    Object* object;
    MBModelWork* work;

    work = (MBModelWork*)obj->data;
    object = work->object;
    shrink = 1.0f;
    obj->rot.y = MBVecAngleGet(&object->rot);
    if (object->flags & 1) {
        shrink = 0.0f;
    } else {
        if (object->velocity.x != 0.0f) {
            shrink = 1.0f - (object->velocity.x / 700.0f);
            if (shrink <= 0.0f) {
                shrink = 0.0f;
            }
            if (shrink >= 1.0f) {
                shrink = 1.0f;
            }
        }
    }
    obj->scale.x = shrink * object->scale.x * work->scale * MBBackMdlScaleGet();
    obj->scale.y = MBBackMdlScaleGet();
    obj->scale.z = shrink * object->scale.z * work->scale * MBBackMdlScaleGet();
    obj->trans.x = object->coords.x;
    obj->trans.y = object->coords.y;
    obj->trans.z = object->coords.z;
}

// Free the data only needed to rebuild the model and its shadow.
void MBModelTempAllocFree(Object* object) {
    Hu3DModelDynamicFree(object->omObj1->model[0]);
    
    if (object->omObj2 != NULL) {
        Hu3DModelDynamicFree(object->omObj2->model[0]);
    }
}

// Swaps the model of a board object.
void MBModelChange(Object *object, u8 type) {
    MBModelWork *work;
    s16 mdlIdx;

    object->modelNo = type;
    Hu3DMotionSet(object->omObj1->model[0], -1);
    Hu3DModelKill(object->omObj1->model[0]);
    if (object->baseMotion != -1) {
        MBMotionKill(object->baseMotion);
    }
    mdlIdx = ModelRead3(mbModelFileTbl[object->modelNo].modelFile, 0x6A9);
    object->omObj1->model[0] = mdlIdx;
    Hu3DMotionAttrChange(mdlIdx, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(mdlIdx, 1);
    work = object->omObj1->data;
    work->scale = mbModelFileTbl[object->modelNo].scale;
    if (Hu3DModelMotionGet(mdlIdx) != 0xFF) {
        object->baseMotion = MBMotionLock(Hu3DModelMotionGet(mdlIdx));
    } else {
        object->baseMotion = -1;
    }
    if (object->omObj2 != NULL) {
        Hu3DModelKill(object->omObj2->model[0]);
        mdlIdx = ModelRead3(mbModelFileTbl[object->modelNo].shadowFile, 0x229);
        object->omObj2->model[0] = mdlIdx;
        Hu3DModelCameraSet(mdlIdx, 1);
        work = object->omObj2->data;
        work->scale = mbModelFileTbl[object->modelNo].shadowScale;
    }
}

// Make a second model that shares the data of an existing one.
Object *MBModelLinkCreate(Object *src) {
    Object *object;
    omObjData *objData;
    MBModelWork *work;
    s16 mdlIdx;
    s16 i;

    object = sMBModelAlloc();
    if (object != NULL) {
        object->modelNo = src->modelNo;

        objData = object->omObj1 = omAddObj(0x4000, 1, src->omObj1->mtncnt, -1, sMBModelMain);

        mdlIdx = Hu3DModelLink(src->omObj1->model[0]);
        omSetStatBit(objData, OM_STAT_NO_ALL_PAUSE);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(mdlIdx, 1);
        if (Hu3DModelMotionGet(mdlIdx) != 0xFF) {
            object->baseMotion = sMBMotionLink(Hu3DModelMotionGet(mdlIdx));
        }

        work = HuMemMemoryAllocTemp(sizeof(MBModelWork));
        objData->data = work;
        work->object = object;
        work->scale = mbModelFileTbl[object->modelNo].scale;

        for (i = 0; i < src->omObj1->mtncnt; i++) {
            objData->motion[i] = sMBMotionLink(src->omObj1->motion[i]);
        }

        if (mbModelFileTbl[object->modelNo].shadowScale > 0.0f) {
            objData = object->omObj2= omAddObj(0x4000, 1, 0, -1, sMBModelShadowMain);

            mdlIdx = Hu3DModelLink(src->omObj2->model[0]);
            omSetStatBit(objData, OM_STAT_NO_ALL_PAUSE);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);

            work = HuMemMemoryAllocTemp(sizeof(MBModelWork));
            objData->data = work;
            work->object = object;
            work->scale = mbModelFileTbl[object->modelNo].shadowScale;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Show the drawn model and shadow without changing the shown flag.
void MBModelAttrSetDispOn(Object* object) {
    Hu3DModelAttrChange(object->omObj1->model[0], HU3D_ATTR_DISPOFF, 0);
    if (object->omObj2 != NULL) {
        Hu3DModelAttrChange(object->omObj2->model[0], HU3D_ATTR_DISPOFF, 0);
    }
}

// Show a board model and its shadow and set its shown flag.
void MBModelDispOn(Object *object) {
    MBModelAttrSetDispOn(object);
    object->flags |= 8;
}

// Hide the drawn model and shadow without changing the shown flag.
void MBModelAttrSetDispOff(Object* object) {
    Hu3DModelAttrChange(object->omObj1->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    if (object->omObj2 != NULL) {
        Hu3DModelAttrChange(object->omObj2->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Hide a board model and its shadow and clear its shown flag.
void MBModelDispOff(Object* object) {
    MBModelAttrSetDispOff(object);
    object->flags &= ~8;
}

// Take a board model out of the list and free its models, motions, shadow and objects.
void MBModelKill(Object* object) {
    s32 i;

    if (object->prev != NULL) {
        object->prev->next = object->next;
    }
    if (object->next != NULL) {
        object->next->prev = object->prev;
    } else {
        mbModelHead = object->prev;
    }
    Hu3DMotionSet(object->omObj1->model[0], -1);
    Hu3DModelKill(object->omObj1->model[0]);
    if (object->omObj2 != NULL) {
        Hu3DModelKill(object->omObj2->model[0]);
    }

    for (i = 0; i < object->omObj1->mtncnt; i++) {
        MBMotionKill(object->omObj1->motion[i]);
    }
    
    if (object->baseMotion != -1) {
        MBMotionKill(object->baseMotion);
    }
    
    HuMemMemoryFreeTemp(object->omObj1->data);
    
    object->omObj1->data = NULL;
    omDelObj(object->omObj1);
    
    if (object->omObj2 != NULL) {
        HuMemMemoryFreeTemp(object->omObj2->data);
        object->omObj2->data = NULL;
        omDelObj(object->omObj2);
    }
    HuMemMemoryFreeTemp(object);
    mbModelNum -= 1;
}

// Unused in the game: 1 if the object is in the list of models, 0 if not.
s32 MBModelCheck(Object* object) {
    Object* cur;

    cur = mbModelHead;
    
    while (cur != NULL) {
        if (cur == object) {
            return 1;
        }
        cur = cur->prev;       
    }
    
    return 0;
}

// Switch motion at once. -1 selects the model's own motion.
void MBMotionSet(Object *object, s16 motionNo, u16 attr) {
    u16 motion;

    if (motionNo == -1) {
        motion = object->baseMotion;
        object->motionNo = motionNo;
    } else {
        motion = object->omObj1->motion[motionNo];
        object->motionNo = motionNo;
    }
    Hu3DMotionSet(object->omObj1->model[0], motion);
    Hu3DMotionAttrChange(object->omObj1->model[0], -1, attr);
}

// Switch motion with a blend.
void MBMotionShiftSet(Object* object, s16 motionNo, s32 start, s32 blendTime, u16 attr) {
    s16 var;
    
    if (motionNo == -1) {
        var = object->baseMotion;
        object->motionNo = motionNo;
    } else {
        var = object->omObj1->motion[motionNo];
        object->motionNo = motionNo;
    }
    Hu3DMotionShiftSet(object->omObj1->model[0], var, start, blendTime, attr);
}

// 1 when the current motion has reached its end.
u16 MBMotionCheck(Object *obj) {
    s32 done = FALSE;
    s16 model = obj->omObj1->model[0];

    if (Hu3DMotionTimeGet(model) == Hu3DModelMotionMaxTimeGet(model)) {
        done = TRUE;
    }
    return done;
}

// Turn a model by a step each frame, then set the final direction.
void sMBModelTurnMain(omObjData* obj) {
    Object* model;

    model = obj->data;
    
    obj->work[1]--;
    if (obj->work[1] == 0) {
        model->rot.x = obj->rot.x;
        model->rot.y = obj->rot.y;
        model->rot.z = obj->rot.z;
        obj->data = NULL;
        omDelObj(obj);
        return;
    }
    
    obj->scale.y += obj->scale.x;
    model->rot.x = sindf(obj->scale.y);
    model->rot.y = 0.0f;
    model->rot.z = cosdf(obj->scale.y);
}

// Turn a model to face a point over a number of frames.
omObjData* MBModelTurnCreate(Object* model, Vec* target, s32 frames) {
    Vec dir;
    f32 from;
    f32 to;
    omObjData* obj;

    MBVecDirGet(&model->coords, target, &dir);
    obj = omAddObj(0x1000, 0, 0, -1, sMBModelTurnMain);
    obj->work[1] = frames;
    obj->rot.x = dir.x;
    obj->rot.y = dir.y;
    obj->rot.z = dir.z;
    from = MBVecAngleGet(&model->rot);
    to = MBVecAngleGet(&dir);
    if ((to < from)) {
        if ((from - to) >= 180.0f) {
            to += 360.0f;
        }
    } else if ((to - from ) >= 180.0f) {
        from += 360.0f;
    }
    obj->scale.y = from;
    obj->scale.x = (to - from) / (f32) frames;
    obj->data = model;
    return obj;
}
