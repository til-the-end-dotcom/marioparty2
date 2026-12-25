/*
 * Deep Sea Salvage: the schools of fish in the background and the moving water.
 */
#include "common.h"
#include "types.h"
#include "math.h"
#include "engine/graphics.h"
#include "game/hmfman.h"
#include "game/util.h"
#include "game/deep_sea_salvage.h"
#include "libfuncs.h"

#define SCHOOL_NUM 2
#define TRAIL_NUM 10
#define RANDOM(range) ((deepSeaSalvage_Rand() * (range)) >> 16)

/* position of a school of fish, or where it was before */
typedef struct FishWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ char unk18[0x18];
    /* 0x30 */ f32 speed;
    /* 0x34 */ char unk34[0xC];
} FishWork; // sizeof 0x40
extern s32 deepSeaSalvage_FishAngle[SCHOOL_NUM]; // angle at which a school swims up and down
extern s32 deepSeaSalvage_FishSpread[SCHOOL_NUM]; // how far the two followers of a school keep apart; follows the speed
extern FishWork deepSeaSalvage_FishSchools[SCHOOL_NUM]; // the two schools of fish
extern FishWork deepSeaSalvage_FishTrail[SCHOOL_NUM][TRAIL_NUM]; // where each school was before
extern s16 deepSeaSalvage_FishTrailNo; // newest entry of that list
extern f32 deepSeaSalvage_FishScale[SCHOOL_NUM]; // size of the fish
extern f32 deepSeaSalvage_WaterAngle; // angle of the moving water
extern u16 deepSeaSalvage_WaterTexSize[2]; // size of the texture of the water
extern f32 deepSeaSalvage_WaterScrollX; // how far the texture has moved
extern f32 deepSeaSalvage_WaterScrollY; // how far the texture has moved
void deepSeaSalvage_FishCreate(omObjData *obj);
void deepSeaSalvage_FishReset(s16 no, s16 isLeft);
void deepSeaSalvage_FishResetTrail(omObjData *obj, s16 no);
void deepSeaSalvage_FishMain(omObjData *obj);
void deepSeaSalvage_WaterInit(omObjData *obj);
void deepSeaSalvage_WaterMain(omObjData *obj);

// Creates the schools of fish.
void deepSeaSalvage_FishCreate(omObjData *obj) {
    s16 i;

    for (i = 0; i < 5; i++) {
        obj->model[i + 1] = Hu3DModelLink(obj->model[0]);
    }
    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    for (i = 0; i < SCHOOL_NUM; i++) {
        deepSeaSalvage_FishResetTrail(obj, i);
    }
    deepSeaSalvage_FishTrailNo = 0;
}

// Sends a school from one side of the picture.
void deepSeaSalvage_FishReset(s16 no, s16 isLeft) {
    if (isLeft) {
        deepSeaSalvage_FishSchools[no].pos.x = 1002.0f;
        deepSeaSalvage_FishSchools[no].speed = -(RANDOM(5) + 8 + deepSeaSalvage_FishScale[no] * 10.0f);
        deepSeaSalvage_FishSchools[no].rot.y = 0.0f;
    } else {
        deepSeaSalvage_FishSchools[no].pos.x = -1002.0f;
        deepSeaSalvage_FishSchools[no].speed = RANDOM(5) + 8 + deepSeaSalvage_FishScale[no] * 10.0f;
        deepSeaSalvage_FishSchools[no].rot.y = 180.0f;
    }
    deepSeaSalvage_FishSchools[no].pos.y = 380.0f - RANDOM(652) - 100.0;
    deepSeaSalvage_FishScale[no] = (RANDOM(3) + 5) / 10.0f * 1.5;
    deepSeaSalvage_FishSchools[no].pos.z = deepSeaSalvage_FishScale[no] * 50.0 + -300.0;
}

// Starts a school with all its fish at one place.
void deepSeaSalvage_FishResetTrail(omObjData *obj, s16 no) {
    s16 i;

    deepSeaSalvage_FishReset(no, no);
    deepSeaSalvage_FishSchools[no].rot.x = deepSeaSalvage_FishSchools[no].rot.z = 0.0f;
    for (i = 0; i < TRAIL_NUM; i++) {
        deepSeaSalvage_FishTrail[no][i].pos.x = deepSeaSalvage_FishSchools[no].pos.x;
        deepSeaSalvage_FishTrail[no][i].pos.y = deepSeaSalvage_FishSchools[no].pos.y;
        deepSeaSalvage_FishTrail[no][i].pos.z = deepSeaSalvage_FishSchools[no].pos.z;
        deepSeaSalvage_FishTrail[no][i].rot.x = deepSeaSalvage_FishSchools[no].rot.x;
        deepSeaSalvage_FishTrail[no][i].rot.y = deepSeaSalvage_FishSchools[no].rot.y;
        deepSeaSalvage_FishTrail[no][i].rot.z = deepSeaSalvage_FishSchools[no].rot.z;
    }
    if (RANDOM(2) != 0) {
        Hu3DModelAttrChange(obj->model[no * 3 + 2], HU3D_ATTR_DISPOFF, 0);
    } else {
        Hu3DModelAttrChange(obj->model[no * 3 + 2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

// Moves the schools of fish.
void deepSeaSalvage_FishMain(omObjData *obj) {
    s16 i;
    s16 j;
    s16 no;
    s16 trail;
    s32 first;

    for (i = 0; i < SCHOOL_NUM; i++) {
        if (deepSeaSalvage_FishSpread[i] < deepSeaSalvage_FishSchools[i].speed) {
            deepSeaSalvage_FishSpread[i]++;
        }
        if (deepSeaSalvage_FishSpread[i] > deepSeaSalvage_FishSchools[i].speed) {
            deepSeaSalvage_FishSpread[i]--;
        }
        deepSeaSalvage_FishTrail[i][deepSeaSalvage_FishTrailNo].pos.x = deepSeaSalvage_FishSchools[i].pos.x;
        deepSeaSalvage_FishTrail[i][deepSeaSalvage_FishTrailNo].pos.y = deepSeaSalvage_FishSchools[i].pos.y;
        deepSeaSalvage_FishTrail[i][deepSeaSalvage_FishTrailNo].pos.z = deepSeaSalvage_FishSchools[i].pos.z;
        deepSeaSalvage_FishTrail[i][deepSeaSalvage_FishTrailNo].rot.y = deepSeaSalvage_FishSchools[i].rot.y;
        deepSeaSalvage_FishTrail[i][deepSeaSalvage_FishTrailNo].rot.z = deepSeaSalvage_FishSchools[i].rot.z;
        deepSeaSalvage_FishAngle[i] += RANDOM(3) + 2;
        if (deepSeaSalvage_FishAngle[i] > 360) {
            deepSeaSalvage_FishAngle[i] = 0;
        }
        deepSeaSalvage_FishSchools[i].pos.x += (sindf(deepSeaSalvage_FishAngle[i]) + 1.0f) * deepSeaSalvage_FishSchools[i].speed;
        if (deepSeaSalvage_FishAngle[i] < 180) {
            deepSeaSalvage_FishSchools[i].pos.y += 3.0f;
        } else {
            deepSeaSalvage_FishSchools[i].pos.y -= 3.0f;
        }
        if (deepSeaSalvage_FishAngle[i] == 180 || deepSeaSalvage_FishAngle[i] == 0) {
            deepSeaSalvage_Rand();
        }
        if (deepSeaSalvage_FishSchools[i].pos.y > 380.0f) {
            deepSeaSalvage_FishSchools[i].pos.y = 370.0f;
        } else if (deepSeaSalvage_FishSchools[i].pos.y < -372.0f) {
            deepSeaSalvage_FishSchools[i].pos.y = -362.0f;
        }
        if (deepSeaSalvage_FishSchools[i].pos.x > 1012.0f || deepSeaSalvage_FishSchools[i].pos.x < -1012.0f) {
            deepSeaSalvage_FishReset(i, RANDOM(2));
            if (RANDOM(2) == 0) {
                Hu3DModelAttrChange(obj->model[i * 3 + 2], HU3D_ATTR_DISPOFF, 0);
            } else {
                Hu3DModelAttrChange(obj->model[i * 3 + 2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
        }
        if (i == 0) {
            obj->scale.x = deepSeaSalvage_FishScale[i];
            obj->scale.y = deepSeaSalvage_FishScale[i];
            obj->scale.z = deepSeaSalvage_FishScale[i];
            obj->rot.x = deepSeaSalvage_FishSchools[i].rot.x;
            obj->rot.y = deepSeaSalvage_FishSchools[i].rot.y;
            obj->rot.z = deepSeaSalvage_FishSchools[i].rot.z;
            obj->trans.x = deepSeaSalvage_FishSchools[i].pos.x;
            obj->trans.y = deepSeaSalvage_FishSchools[i].pos.y;
            obj->trans.z = deepSeaSalvage_FishSchools[i].pos.z;
        } else {
            Hu3DModelScaleSet(obj->model[i * 3], deepSeaSalvage_FishScale[i], deepSeaSalvage_FishScale[i], deepSeaSalvage_FishScale[i]);
            Hu3DModelRotSet(obj->model[i * 3], deepSeaSalvage_FishSchools[i].rot.x, deepSeaSalvage_FishSchools[i].rot.y, deepSeaSalvage_FishSchools[i].rot.z);
            Hu3DModelPosSet(obj->model[i * 3], deepSeaSalvage_FishSchools[i].pos.x, deepSeaSalvage_FishSchools[i].pos.y, deepSeaSalvage_FishSchools[i].pos.z);
        }
    }
    if (++deepSeaSalvage_FishTrailNo >= TRAIL_NUM) {
        deepSeaSalvage_FishTrailNo = 0;
    }
    for (j = 0; j < SCHOOL_NUM; j++) {
        for (i = 0; i < 2; i++) {
            first = j * 3 + 1;
            no = i + first;
            if (i == 0) {
                trail = deepSeaSalvage_FishTrailNo - 5;
            } else {
                trail = deepSeaSalvage_FishTrailNo - 7;
            }
            if (trail < 0) {
                trail += TRAIL_NUM;
            }
            Hu3DModelScaleSet(obj->model[no], deepSeaSalvage_FishScale[j], deepSeaSalvage_FishScale[j], deepSeaSalvage_FishScale[j]);
            Hu3DModelRotSet(obj->model[no], deepSeaSalvage_FishTrail[j][trail].rot.x, deepSeaSalvage_FishTrail[j][trail].rot.y, deepSeaSalvage_FishTrail[j][trail].rot.z);
            if (i == 0) {
                Hu3DModelPosSet(obj->model[no], deepSeaSalvage_FishTrail[j][trail].pos.x + deepSeaSalvage_FishSpread[j] * 3, deepSeaSalvage_FishTrail[j][trail].pos.y + deepSeaSalvage_FishSpread[j] * 3, deepSeaSalvage_FishTrail[j][trail].pos.z);
            } else {
                Hu3DModelPosSet(obj->model[no], deepSeaSalvage_FishTrail[j][trail].pos.x - deepSeaSalvage_FishSpread[j] * 3, deepSeaSalvage_FishTrail[j][trail].pos.y - deepSeaSalvage_FishSpread[j] * 3, deepSeaSalvage_FishTrail[j][trail].pos.z);
            }
        }
    }
}

// Finds the texture of the water.
void deepSeaSalvage_WaterInit(omObjData *obj) {
    Hu3DModelVtxBufferCopy(obj->model[0]);
    deepSeaSalvage_WaterAngle = 0.0f;
    HuTexSizeGet("dmy_I8", deepSeaSalvage_WaterTexSize);
    deepSeaSalvage_WaterScrollX = deepSeaSalvage_WaterScrollY = 0.0f;
}

// Moves the texture and the vertices of the water.
void deepSeaSalvage_WaterMain(omObjData *obj) {
    s16 isRight = 0;
    s16 isOdd = 0;
    HmfData *hmf = HmfModelData[obj->model[0]].hmf;
    Vtx *vtx;
    s16 (*src)[8];
    s16 i;

    deepSeaSalvage_WaterScrollX -= 0.1f;
    Hu3DModelObjTexScrollSet(obj->model[0], deepSeaSalvage_WaterScrollX, deepSeaSalvage_WaterScrollY, deepSeaSalvage_WaterTexSize[0], deepSeaSalvage_WaterTexSize[1], "yura", 1);
    src = hmf->vtx;
    vtx = hmf->vtxBuf[Hu3DBufNo];
    for (i = 0; i < hmf->vtxNum; i++, vtx++) {
        if (!(i & 3)) {
            if (i & 4) {
                isRight = isOdd ^ 1;
            } else {
                isRight = isOdd;
            }
        }
        if (isRight == 0) {
            vtx->v.ob[0] = (*src)[0] + sindf(deepSeaSalvage_WaterAngle) * 40.0;
        } else {
            vtx->v.ob[0] = (*src)[0] - sindf(deepSeaSalvage_WaterAngle) * 40.0;
        }
        isRight ^= 1;
        if ((i + 1) % 40 == 0) {
            isOdd ^= 1;
        }
        src++;
    }
    deepSeaSalvage_WaterAngle = fmod(deepSeaSalvage_WaterAngle + 4.0, 360.0);
}
