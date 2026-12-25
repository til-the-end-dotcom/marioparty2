/*
 * Shock, Drop, or Roll: the cylinder and its sparks.
 * Turns the cylinder as the lone player asks for it and shows the sparks below.
 */
#include "common.h"
#include "math.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "game/malloc.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/util.h"
#include "overlays/ovl_14.h"
#include "libfuncs.h"

#define SPARK_NUM 4
#define SPIN_MAX 8.492568f

extern f32 shockDropOrRoll_SpinAngle; // angle of the cylinder
extern s8 shockDropOrRoll_IsRollSoundOn;
extern f32 shockDropOrRoll_SparkAngle[SPARK_NUM];
extern s8 shockDropOrRoll_SparkFrame[SPARK_NUM];
extern s16 shockDropOrRoll_RollSound;
extern u8 shockDropOrRoll_SparkSmallAnim[3];
extern u8 shockDropOrRoll_SparkBigAnim[SPARK_NUM];
int abs(int);
void shockDropOrRoll_CylinderMain(omObjData *obj);
void shockDropOrRoll_SparkMain(omObjData *obj);

// Turns the cylinder and changes its sound.
void shockDropOrRoll_CylinderMain(omObjData *obj) {
    f32 pitch;
    f32 volume;
    f32 posY;

    if (shockDropOrRoll_IsRollSoundOn == 0) {
        shockDropOrRoll_RollSound = HuAudFXPlay(0x1CA);
        shockDropOrRoll_IsRollSoundOn = 1;
    }
    if (mgPlayStat == 1 || shockDropOrRoll_DemoOverCheck == 0) {
        shockDropOrRoll_SpinSpeed *= 0.98;
        shockDropOrRoll_SpinSpeed += shockDropOrRoll_WheelStick / 100.0f;
        if (shockDropOrRoll_SpinSpeed > SPIN_MAX) {
            shockDropOrRoll_SpinSpeed = SPIN_MAX;
        } else if (shockDropOrRoll_SpinSpeed < -SPIN_MAX) {
            shockDropOrRoll_SpinSpeed = -SPIN_MAX;
        }
        shockDropOrRoll_SpinAngle += shockDropOrRoll_SpinSpeed;
        if (shockDropOrRoll_SpinAngle >= 360.0f) {
            shockDropOrRoll_SpinAngle -= 360.0f;
        } else if (shockDropOrRoll_SpinAngle <= -360.0f) {
            shockDropOrRoll_SpinAngle += 360.0f;
        }
    }
    if (shockDropOrRoll_OverCheck == 0) {
        shockDropOrRoll_PushSpeed = shockDropOrRoll_SpinSpeed / 360.0f * 1413.0f;
    } else {
        shockDropOrRoll_PushSpeed = 0.0f;
    }
    pitch = abs(shockDropOrRoll_PushSpeed / 33.33333f * 600.0f);
    if (pitch > 600.0f) {
        pitch = 600.0f;
    }
    pitch -= 300.0f;
    volume = abs(shockDropOrRoll_PushSpeed / 33.33333f * 32.0f) * 4.0f;
    if (volume > 127.0f) {
        volume = 127.0f;
    }
    HuAudFXPitchSet(shockDropOrRoll_RollSound, (s16)pitch);
    HuAudFXVolSet(shockDropOrRoll_RollSound, volume);
    Hu3DModelRotSet(obj->model[1], shockDropOrRoll_SpinAngle, 0.0f, 0.0f);
    posY = cosdf(shockDropOrRoll_SpinAngle) * 130.0f;
    Hu3DModelPosSet(obj->model[2], 0.0f, posY, sindf(shockDropOrRoll_SpinAngle) * 130.0f);
    Hu3DModelRotSet(obj->model[2], sindf(shockDropOrRoll_SpinAngle) * 15.0f + 20.0f, 0.0f, 0.0f);
}

// Loads the cylinder.
void shockDropOrRoll_CylinderInit(omObjData *obj) {
    MgObjWork *work;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    obj->model[0] = ModelRead(0x240001, 0x20AB9);
    obj->model[1] = ModelRead3(0x240000, 0x20AB9);
    obj->model[2] = ModelRead3(0x240005, 0x20AB9);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.z, obj->trans.z, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    MgFloorTiltScaleSet(obj, 1.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    obj->func = shockDropOrRoll_CylinderMain;
}

// Loads the field around the cylinder.
void shockDropOrRoll_FieldInit(omObjData *obj) {
    MgObjWork *work;

    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 1;
    obj->model[0] = -1;
    obj->model[1] = ModelRead3(0x240002, 0x20AB9);
    obj->model[2] = ModelRead3(0x240003, 0x20699);
    obj->model[3] = ModelRead3(0x240004, 0x699);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.z, 200.0f, 600.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], 0.0f, 0.0f, 0.0f);
    MgObjBoxSet(obj, -300.0f, -420.0f, -400.0f, 420.0f, 400.0f);
    obj->func = NULL;
}

const s32 shockDropOrRoll_SparkFrames[24] = { 0, 1, 0, 1, 1, 1, 1, 2, 1, 2, 2, 2, 2, 2, 2, 2, 1, 2, 1, 1, 1, 0, 1, 0 };

// Animates the sparks.
void shockDropOrRoll_SparkMain(omObjData *obj) {
    s8 i;
    u8 no;
    s8 isOn = TRUE;

    if (shockDropOrRoll_OverCheck == 1) {
        isOn = (shockDropOrRoll_Winner != 0) ? TRUE : FALSE;
    }
    if (isOn == TRUE) {
        for (i = 0; i < SPARK_NUM; i++) {
            no = shockDropOrRoll_SparkFrames[shockDropOrRoll_SparkFrame[i]++];
            if (shockDropOrRoll_SparkFrame[i] >= 24) {
                shockDropOrRoll_SparkFrame[i] = 0;
            }
            HmfAnimBankSet(shockDropOrRoll_SparkBigAnim[i], no);
            Hu3DModelRotSet(obj->model[i + 13], shockDropOrRoll_SparkAngle[i], 0.0f, 0.0f);
            shockDropOrRoll_SparkAngle[i] += 43.0f;
        }
    } else {
        for (i = 0; i < SPARK_NUM; i++) {
            Hu3DModelAttrChange(obj->model[i + 13], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

const Vec shockDropOrRoll_SparkPosBig[4] = {
    { 5.0f, -30.0f, -85.0f },
    { 5.0f, -30.0f, -45.0f },
    { 5.0f, -30.0f, 45.0f },
    { 5.0f, -30.0f, 85.0f }
};
const Vec shockDropOrRoll_SparkPosSmall[8] = {
    { 126.0f, -60.0f, 85.0f },
    { 126.0f, -60.0f, 45.0f },
    { 126.0f, -60.0f, -45.0f },
    { 126.0f, -60.0f, -85.0f },
    { -115.0f, -60.0f, 85.0f },
    { -115.0f, -60.0f, 45.0f },
    { -115.0f, -60.0f, -45.0f },
    { -115.0f, -60.0f, -85.0f }
};

// Loads the lamps and the sparks.
void shockDropOrRoll_SparkInit(omObjData *obj) {
    s16 i;
    void *data;

    obj->model[0] = -1;
    obj->model[1] = ModelRead3(0x240008, 0x6A9);
    obj->model[2] = Hu3DModelLink(obj->model[1]);
    obj->model[3] = Hu3DModelLink(obj->model[1]);
    obj->model[4] = Hu3DModelLink(obj->model[1]);
    obj->model[5] = ModelRead3(0x240007, 0x6A9);
    obj->model[6] = Hu3DModelLink(obj->model[5]);
    obj->model[7] = Hu3DModelLink(obj->model[5]);
    obj->model[8] = Hu3DModelLink(obj->model[5]);
    obj->model[9] = Hu3DModelLink(obj->model[5]);
    obj->model[10] = Hu3DModelLink(obj->model[5]);
    obj->model[11] = Hu3DModelLink(obj->model[5]);
    obj->model[12] = Hu3DModelLink(obj->model[5]);
    obj->model[13] = ModelRead3(0x240009, 0x6A9);
    obj->model[14] = Hu3DModelLink(obj->model[13]);
    obj->model[15] = Hu3DModelLink(obj->model[13]);
    obj->model[16] = Hu3DModelLink(obj->model[13]);
    obj->model[17] = ModelRead3(0x24000A, 0x6A9);
    obj->model[18] = Hu3DModelLink(obj->model[17]);
    obj->model[19] = Hu3DModelLink(obj->model[17]);
    Hu3DModelAttrChange(obj->model[17], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[18], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[19], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    data = DataRead(0x24000B);
    shockDropOrRoll_SparkBigAnim[0] = HmfAnimCreate(HmfModelData[obj->model[13]].hmf, data, 0, "122_denryu1_DEF");
    HuMemMemoryFreePerm(data);
    data = DataRead(0x24000B);
    shockDropOrRoll_SparkBigAnim[1] = HmfAnimCreate(HmfModelData[obj->model[14]].hmf, data, 0, "122_denryu1_DEF");
    HuMemMemoryFreePerm(data);
    data = DataRead(0x24000B);
    shockDropOrRoll_SparkBigAnim[2] = HmfAnimCreate(HmfModelData[obj->model[15]].hmf, data, 0, "122_denryu1_DEF");
    HuMemMemoryFreePerm(data);
    data = DataRead(0x24000B);
    shockDropOrRoll_SparkBigAnim[3] = HmfAnimCreate(HmfModelData[obj->model[16]].hmf, data, 0, "122_denryu1_DEF");
    HuMemMemoryFreePerm(data);
    HmfAnimFlagSet(shockDropOrRoll_SparkBigAnim[0], HMFANIM_ATTR_STOP, 0);
    HmfAnimFlagSet(shockDropOrRoll_SparkBigAnim[1], HMFANIM_ATTR_STOP, 0);
    HmfAnimFlagSet(shockDropOrRoll_SparkBigAnim[2], HMFANIM_ATTR_STOP, 0);
    HmfAnimFlagSet(shockDropOrRoll_SparkBigAnim[3], HMFANIM_ATTR_STOP, 0);
    HmfAnimFrameSet(shockDropOrRoll_SparkBigAnim[0], 0);
    HmfAnimFrameSet(shockDropOrRoll_SparkBigAnim[1], 1);
    HmfAnimFrameSet(shockDropOrRoll_SparkBigAnim[2], 2);
    HmfAnimFrameSet(shockDropOrRoll_SparkBigAnim[3], 3);
    Hu3DModelRemakeStatic(obj->model[13]);
    Hu3DModelDynamicFree(obj->model[13]);
    data = DataRead(0x24000C);
    shockDropOrRoll_SparkSmallAnim[0] = HmfAnimCreate(HmfModelData[obj->model[17]].hmf, data, 0, "122_denryu2_DEF");
    HuMemMemoryFreePerm(data);
    data = DataRead(0x24000C);
    shockDropOrRoll_SparkSmallAnim[1] = HmfAnimCreate(HmfModelData[obj->model[18]].hmf, data, 0, "122_denryu2_DEF");
    HuMemMemoryFreePerm(data);
    data = DataRead(0x24000C);
    shockDropOrRoll_SparkSmallAnim[2] = HmfAnimCreate(HmfModelData[obj->model[19]].hmf, data, 0, "122_denryu2_DEF");
    HuMemMemoryFreePerm(data);
    HmfAnimFlagSet(shockDropOrRoll_SparkSmallAnim[0], HMFANIM_ATTR_STOP, 0);
    HmfAnimFlagSet(shockDropOrRoll_SparkSmallAnim[1], HMFANIM_ATTR_STOP, 0);
    HmfAnimFlagSet(shockDropOrRoll_SparkSmallAnim[2], HMFANIM_ATTR_STOP, 0);
    Hu3DModelRemakeStatic(obj->model[17]);
    Hu3DModelDynamicFree(obj->model[17]);
    for (i = 0; i < 4; i++) {
        Hu3DModelPosSet(obj->model[i + 1], shockDropOrRoll_SparkPosBig[i].x * 5.0f, shockDropOrRoll_SparkPosBig[i].y * 5.0f, shockDropOrRoll_SparkPosBig[i].z * 5.0f);
    }
    for (i = 0; i < 8; i++) {
        Hu3DModelPosSet(obj->model[i + 5], shockDropOrRoll_SparkPosSmall[i].x * 5.0f, shockDropOrRoll_SparkPosSmall[i].y * 5.0f, shockDropOrRoll_SparkPosSmall[i].z * 5.0f);
    }
    for (i = 0; i < SPARK_NUM; i++) {
        Hu3DModelPosSet(obj->model[i + 13], shockDropOrRoll_SparkPosBig[i].x * 5.0f, shockDropOrRoll_SparkPosBig[i].y * 5.0f, shockDropOrRoll_SparkPosBig[i].z * 5.0f);
        Hu3DModelLightCreate(obj->model[i + 13], 1);
        Hu3DModelLightColorSet(obj->model[i + 13], 0x60, 0x40, 0x40);
        Hu3DModelLightDirSet(obj->model[i + 13], -25.0f, 116.0f, -14.0f);
    }
    obj->func = shockDropOrRoll_SparkMain;
}

