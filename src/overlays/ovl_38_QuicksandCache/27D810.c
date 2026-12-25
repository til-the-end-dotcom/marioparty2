/*
 * The coins and the coin bag of Quicksand Cache: they wait, are thrown on the sand and slide into the hole.
 */
#include "common.h"
#include "math.h"
#include "engine/graphics.h"
#include "game/mgplayer.h"
#include "game/hmfman.h"
#include "game/quicksand_cache.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "libfuncs.h"
#include "game/careffect.h"

#define COIN_MODEL 0xE

extern u8 quicksandCache_CoinBagCount; // bags that were dropped, at most 4
extern u32 quicksandCache_CoinBagTimer; // frames since the last bag
extern s32 quicksandCache_ItemCount; // number for the next item
extern s32 quicksandCache_ItemModel[]; // model of each kind of item, to be copied
extern s32 quicksandCache_ItemShadowModel; // model of the shadow, to be copied
extern f32 quicksandCache_CoinAngle; // angle at which the next coin starts
extern f32 quicksandCache_CoinBagAngle; // angle at which the next bag starts
void quicksandCache_ItemMain(omObjData *obj);
void quicksandCache_ItemNop(omObjData *obj);
void quicksandCache_CoinInit(omObjData *obj);
void quicksandCache_CoinBagInit(omObjData *obj);
void quicksandCache_CoinDrop(void);
void quicksandCache_DemoCoinDrop(void);
void quicksandCache_CoinBagDrop(void);
void quicksandCache_ItemsHide(void);

// Loads a coin or a coin bag.
void quicksandCache_ItemCreate(omObjData *obj, s32 file, f32 rotY) {
    MgItemWork *work;
    s32 kind;
    s16 i;

    obj->data = HuMemAllocTag(sizeof(MgItemWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgItemWork));
    work = obj->data;
    switch (file) {
    case COIN_MODEL:
        kind = 0;
        break;
    case 0x25:
        kind = 1;
        break;
    default:
        kind = 1;
        break;
    }
    if (quicksandCache_ItemModel[kind] == -1) {
        MgObjSpriteModelSet(obj, file, 0xABD, 8);
        quicksandCache_ItemModel[kind] = work->sprModel;
    } else {
        work->sprModel = HmfSprModelLink(quicksandCache_ItemModel[kind], 8);
        obj->model[0] = HmfSprData[work->sprModel].model;
        HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
    }
    MgObjSpriteModelAdd(obj, 3, 0x14, 0xABD, 8);
    HmfSprAlphaSet(work->sprites[3], 240);
    HmfSprColorSet(work->sprites[3], 255, 255, 190);
    if (quicksandCache_ItemShadowModel == -1) {
        quicksandCache_ItemShadowModel = obj->model[1] = ModelRead2(0xD, 0x63D);
    } else {
        obj->model[1] = Hu3DModelLink(quicksandCache_ItemShadowModel);
    }
    work->unk44 = 0.0f;
    work->radius = 20.0f;
    work->height = 50.0f;
    work->rotY = rotY;
    work->timer = 0;
    work->type = 3;
    work->lifeTime = 2000;
    work->flags = 0;
    work->speed = 2.5f;
    work->slip = 1.2f;
    work->no = quicksandCache_ItemCount++;
    work->active = 0;
    if (file == COIN_MODEL) {
        MgObjScaleSet(obj, 2.0f, 2.0f, 2.0f);
    } else {
        MgObjScaleSet(obj, 3.0f, 3.0f, 3.0f);
    }
    Hu3DModelScaleSet(obj->model[1], 0.2f, 0.2f, 0.2f);
    for (i = 0; i < 9; i++) {
        work->callbacks[i] = NULL;
    }
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
}

// Moves an item toward the hole, slower the nearer it is.
void quicksandCache_ItemMain(omObjData *obj) {
    MgItemWork *work = obj->data;
    f32 x = obj->trans.x;
    f32 z = obj->trans.z;

    work->rotY = -atan2df(x, -z);
    work->speed = kmc_sqrtf(x * x + z * z) / 750.0f * 6.0f;
    MgItemMain(obj);
}

// Empty function of a waiting item.
void quicksandCache_ItemNop(omObjData *obj) {
}

// Creates a coin.
void quicksandCache_CoinInit(omObjData *obj) {
    quicksandCache_ItemCreate(obj, COIN_MODEL, quicksandCache_CoinAngle);
    quicksandCache_CoinAngle += 35.0f;
    obj->func = quicksandCache_ItemNop;
}

// Creates the coin bag.
void quicksandCache_CoinBagInit(omObjData *obj) {
    quicksandCache_ItemCreate(obj, 0x25, quicksandCache_CoinBagAngle);
    quicksandCache_CoinBagAngle += 35.0f;
    obj->func = quicksandCache_ItemNop;
}

// Drops the next coin that waits.
void quicksandCache_CoinDrop(void) {
    s8 allActive = 1;
    omObjData *obj;
    MgItemWork *work;
    s8 i;

    for (i = 0; i < 4; i++) {
        obj = MgObjs[i];
        work = obj->data;
        if (work->active != 1) {
            allActive = 0;
            break;
        }
    }
    if (allActive != 1) {
        MgPlayerHitFlagSet(obj, 0, 2);
        MgPlayerHitFlagSet(obj, 1, 1);
        {
        f32 angle = guRandom() % 3600 / 10.0f;
        f32 x = -sindf(angle) * 750.0f;
        f32 z = cosdf(angle) * 750.0f;
        obj->trans.x = x;
        obj->trans.y = 1200.0f;
        obj->trans.z = z;
        work->active = 1;
        work->rotY = angle - 180.0f;
        work->type = 3;
        work->speed = 2.5f;
        work->lifeTime = 2000;
        }
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        obj->func = quicksandCache_ItemMain;
    }
}

// Starts the coin of the opening.
void quicksandCache_DemoCoinDrop(void) {
    omObjData *obj = MgObjs[0];
    MgItemWork *work = obj->data;
    f32 angle;
    f32 x;
    f32 z;

    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 1);
    angle = 210.0f;
    x = -sindf(angle) * 350.0f;
    z = cosdf(angle) * 350.0f;
    obj->trans.x = x;
    obj->trans.y = 800.0f;
    obj->trans.z = z;
    work->active = 1;
    work->rotY = angle - 180.0f;
    work->type = 3;
    work->speed = 4.0f;
    work->lifeTime = 2000;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    obj->func = quicksandCache_ItemMain;
}

// Starts the coin bag up to four times.
void quicksandCache_CoinBagDrop(void) {
    omObjData *obj = MgObjs[4];
    MgItemWork *work = obj->data;
    f32 angle;
    f32 x;
    f32 z;

    if (quicksandCache_CoinBagTimer > 112 && work->active == 0 && quicksandCache_CoinBagCount < 4) {
        quicksandCache_CoinBagCount++;
        quicksandCache_CoinBagTimer = 0;
        MgPlayerHitFlagSet(obj, 0, 2);
        MgPlayerHitFlagSet(obj, 1, 1);
        angle = guRandom() % 3600 / 10.0f;
        x = -sindf(angle) * 750.0f;
        z = cosdf(angle) * 750.0f;
        obj->trans.x = x;
        obj->trans.y = 1200.0f;
        obj->trans.z = z;
        work->active = 1;
        work->rotY = angle - 180.0f;
        work->type = 6;
        work->speed = 2.5f;
        work->lifeTime = 2000;
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        obj->func = quicksandCache_ItemMain;
    }
    quicksandCache_CoinBagTimer++;
}

// Hides all items at the end.
void quicksandCache_ItemsHide(void) {
    omObjData *obj;
    MgItemWork *work;
    u8 model;
    u8 sprite;
    s8 i;

    for (i = 0; i < 5; i++) {
        obj = MgObjs[i];
        work = obj->data;
        if (work->active == 1) {
            work->active = 0;
            work->timer = 0;
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            sprite = work->sprites[3];
            model = obj->model[3];
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
            HmfSprFrameSet(sprite, 0);
            HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
            Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
            Hu3DModelScaleSet(model, 5.0f, 5.0f, 5.0f);
        }
    }
}
