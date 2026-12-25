/*
 * Chance Time: the ground. In Mario Party 3: overlay "chancetime".
 */
#include "common.h"
#include "game/esprite.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "types.h"
#include "overlays/ovl_34.h"
#include "libfuncs.h"
extern s16 chanceTime_BackSprite;
extern s16 chanceTime_BackAnim;
extern s8 chanceTime_IsStageSet;
void chanceTime_StageInit(omObjData *obj);
void chanceTime_StageMain(omObjData *obj);
void chanceTime_GroundInit(omObjData *obj);

/* makes the ground and the wall that the player can not leave */
void chanceTime_StageInit(omObjData *obj) {
    MgObjWork *work;
    s32 attr = 0xAB9;
    s32 i;

    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    work->slowdown = 0.5f;
    MgObjBoxSet(obj, 10.0f, -250.0f, 1320.0f, 250.0f, 1480.0f);
    MgObjNoBounceSet(obj);
    if (chanceTime_IsKoopaTime != 0) {
        chanceTime_BackAnim = espFileLoad(0x440005);
    } else {
        chanceTime_BackAnim = espFileLoad(0x440004);
    }
    chanceTime_BackSprite = InitEspriteSlot(chanceTime_BackAnim, 0, 1);
    espAttrSet(chanceTime_BackSprite, 0x4000);
    espScaleSet(chanceTime_BackSprite, 1.0f, 1.0f);
    espDispOn(chanceTime_BackSprite);
    espPosSet(chanceTime_BackSprite, 160, 120);
    for (i = 0; i < 3; i++) {
        if (chanceTime_IsKoopaTime != 0) {
            obj->model[i] = ModelRead2(0x440007, attr & 0xFFFF);
        } else {
            obj->model[i] = ModelRead2(0x440006, attr & 0xFFFF);
        }
    }
    obj->trans.x = 0.0f;
    obj->trans.y = -120.0f;
    obj->trans.z = 500.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], -240.0f, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], 240.0f, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->func = chanceTime_StageMain;
}

/* lets the player leave when the wheels have stopped */
void chanceTime_StageMain(omObjData *obj) {
    if (chanceTime_IsStageSet == 0) {
        if (obj->trans.x > -180.0f && obj->trans.x < 180.0f && chanceTime_IsAllHit == 1) {
            MgObjBoxSet(obj, 10.0f, -2000.0f, -2000.0f, 2000.0f, 2000.0f);
            MgObjNoBounceSet(obj);
            chanceTime_IsStageSet = 1;
        }
    }
}

/* makes the ground around it */
void chanceTime_GroundInit(omObjData *obj) {
    MgObjWork *work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);

    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 1;
    work->slowdown = 0.5f;
    MgObjBoxSet(obj, 10.0f, -2000.0f, -2000.0f, 2000.0f, 2000.0f);
    MgObjNoBounceSet(obj);
    obj->func = NULL;
}
