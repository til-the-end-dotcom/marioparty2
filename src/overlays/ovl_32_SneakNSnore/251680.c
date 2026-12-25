/*
 * Sneak 'n' Snore: the field.
 * Objects: walls, four switches and the doors that open after them.
 */
#include "common.h"
#include "game/mgobj.h"
#include "game/hmfman.h"
#include "game/mgplayer.h"
#include "overlays/ovl_32.h"
#include "libfuncs.h"

extern f32 sneakNSnore_SwitchRate;
extern f32 sneakNSnore_DoorYs[4];
extern f32 sneakNSnore_DoorLightRates[4];
extern f32 sneakNSnore_DoorShineRates[4];
extern u32 sneakNSnore_DoorTime;
extern u32 sneakNSnore_DoorCloseTime;
extern s8 sneakNSnore_IsDoorSoundOn[4];
void sneakNSnore_FieldInit(omObjData *obj);
void sneakNSnore_SwitchMain(omObjData *obj);
void sneakNSnore_DoorInit(omObjData *obj);
void sneakNSnore_DoorMain(omObjData *obj);
void sneakNSnore_WallInit(omObjData *obj);

/* adds the objects of the minigame */
void sneakNSnore_StageCreate(void) {
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 10, 0, -1, sneakNSnore_FieldInit);
    omSetStatBit(MgFloorObjs[0], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(3, 1, 0, -1, sneakNSnore_WallInit);
    omAddObj(1, 8, 0, -1, sneakNSnore_DoorInit);
}

/* loads the field and the switches on the floor */
void sneakNSnore_FieldInit(omObjData *obj) {
    MgObjWork *work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);

    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->slowdown = 0.5f;
    work->no = 0;
    work->grip = 10.0f;
    MgObjFlagSet(obj, 2, 0.0f);
    obj->func = sneakNSnore_SwitchMain;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    obj->model[0] = ModelRead(0x42000C, 0x219);
    obj->model[9] = ModelRead(0x42000D, 0x699);
    Hu3DModelPosSet(obj->model[9], 0.0f, 0.0f, 0.0f);
    obj->model[1] = ModelRead(0x420011, 0x899);
    obj->model[2] = ModelRead(0x420011, 0x899);
    obj->model[3] = ModelRead(0x420011, 0x899);
    obj->model[4] = ModelRead(0x420011, 0x899);
    obj->model[5] = ModelRead(0x420012, 0x899);
    obj->model[6] = ModelRead(0x420012, 0x899);
    obj->model[7] = ModelRead(0x420012, 0x899);
    obj->model[8] = ModelRead(0x420012, 0x899);
    Hu3DModelPosSet(obj->model[1], -225.0f, 0.0f, 260.0f);
    Hu3DModelPosSet(obj->model[2], -75.0f, 0.0f, 260.0f);
    Hu3DModelPosSet(obj->model[3], 75.0f, 0.0f, 260.0f);
    Hu3DModelPosSet(obj->model[4], 225.0f, 0.0f, 260.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 0.3f, 1.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 0.3f, 1.0f);
    Hu3DModelScaleSet(obj->model[3], 1.0f, 0.3f, 1.0f);
    Hu3DModelScaleSet(obj->model[4], 1.0f, 0.3f, 1.0f);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(obj->model[2], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(obj->model[3], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(obj->model[4], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DModelPosSet(obj->model[5], -225.0f, 0.0f, 260.0f);
    Hu3DModelPosSet(obj->model[6], -75.0f, 0.0f, 260.0f);
    Hu3DModelPosSet(obj->model[7], 75.0f, 0.0f, 260.0f);
    Hu3DModelPosSet(obj->model[8], 225.0f, 0.0f, 260.0f);
}

/* lets a switch rise when it is ready, and shows it pressed otherwise */
void sneakNSnore_SwitchMain(omObjData *obj) {
    s32 i;
    s32 button;

    for (i = 0, button = 1; i < 4; i++, button++) {
        if (sneakNSnore_SwitchState[i] == 1) {
            sneakNSnore_SwitchRate += 0.05f;
            if (sneakNSnore_SwitchRate > 1.0f) {
                sneakNSnore_SwitchRate = 1.0f;
                Hu3DMotionAttrChange(obj->model[button], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_LOOP);
            }
            Hu3DModelScaleSet(obj->model[button], 1.0f, sneakNSnore_SwitchRate, 1.0f);
        } else {
            Hu3DModelScaleSet(obj->model[button], 1.0f, 0.3f, 1.0f);
            Hu3DMotionAttrChange(obj->model[button], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(obj->model[button], 0.0f);
        }
    }
}

// Sets up an object without a model that keeps the players on the field.
void sneakNSnore_WallInit(omObjData *obj) {
    MgObjWork *work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);

    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 1;
    work->slowdown = 0.5f;
    work->grip = 10.0f;
    obj->model[0] = -1;
    obj->func = NULL;
    MgObjBoxSet(obj, 0.0f, -350.0f, -500.0f, 350.0f, 350.0f);
    MgObjNoBounceSet(obj);
}

/* loads the doors and their shadows */
void sneakNSnore_DoorInit(omObjData *obj) {
    obj->func = sneakNSnore_DoorMain;
    obj->model[0] = ModelRead(0x42000E, 0xA99);
    obj->model[1] = ModelRead(0x42000E, 0xA99);
    obj->model[2] = ModelRead(0x42000E, 0xA99);
    obj->model[3] = ModelRead(0x42000E, 0xA99);
    obj->trans.x = -220.0f;
    obj->trans.y = 200.0f;
    obj->trans.z = -510.0f;
    Hu3DModelPosSet(obj->model[1], -70.0f, 200.0f, -510.0f);
    Hu3DModelPosSet(obj->model[2], 70.0f, 200.0f, -510.0f);
    Hu3DModelPosSet(obj->model[3], 220.0f, 200.0f, -510.0f);
    obj->model[4] = ModelRead(0x42000F, 0xAD9);
    obj->model[5] = ModelRead(0x42000F, 0xAD9);
    obj->model[6] = ModelRead(0x42000F, 0xAD9);
    obj->model[7] = ModelRead(0x42000F, 0xAD9);
    Hu3DModelPosSet(obj->model[4], -230.0f, 0.0f, -490.0f);
    Hu3DModelPosSet(obj->model[5], -75.0f, 0.0f, -490.0f);
    Hu3DModelPosSet(obj->model[6], 75.0f, 0.0f, -490.0f);
    Hu3DModelPosSet(obj->model[7], 230.0f, 0.0f, -490.0f);
    Hu3DModelScaleSet(obj->model[4], 1.0f, 1.0f, 1.0f);
    Hu3DModelScaleSet(obj->model[5], 1.0f, 1.0f, 1.0f);
    Hu3DModelScaleSet(obj->model[6], 1.0f, 1.0f, 1.0f);
    Hu3DModelScaleSet(obj->model[7], 1.0f, 1.0f, 1.0f);
}

/* opens and closes the doors */
void sneakNSnore_DoorMain(omObjData *obj) {
    s32 i;

    if (mgPlayStat == 0) {
        sneakNSnore_DoorTime++;
        if (sneakNSnore_DoorTime > 20) {
            for (i = 0; i < 4; i++) {
                sneakNSnore_DoorYs[i] -= 10.0f;
                if (sneakNSnore_DoorYs[i] < 0.0f) {
                    sneakNSnore_DoorYs[i] = 0.0f;
                }
            }
            obj->trans.y = sneakNSnore_DoorYs[0];
            Hu3DModelPosSet(obj->model[1], -70.0f, sneakNSnore_DoorYs[1], -510.0f);
            Hu3DModelPosSet(obj->model[2], 70.0f, sneakNSnore_DoorYs[2], -510.0f);
            Hu3DModelPosSet(obj->model[3], 220.0f, sneakNSnore_DoorYs[3], -510.0f);
            if (obj->trans.y == 0.0f && sneakNSnore_IsDoorSoundOn[0] == 0) {
                HuAudFXPlay(0x2BC);
                sneakNSnore_IsDoorSoundOn[0] = sneakNSnore_IsDoorSoundOn[1] = sneakNSnore_IsDoorSoundOn[2] = sneakNSnore_IsDoorSoundOn[3] = 1;
                PlayMusic(38);
            }
            if (sneakNSnore_DoorTime > 25) {
                for (i = 0; i < 4; i++) {
                    sneakNSnore_DoorLightRates[i] -= 0.06f;
                    if (sneakNSnore_DoorLightRates[i] < 0.0f) {
                        sneakNSnore_DoorLightRates[i] = 0.0f;
                    }
                    sneakNSnore_DoorShineRates[i] -= 0.06f;
                    if (sneakNSnore_DoorShineRates[i] < 0.0f) {
                        sneakNSnore_DoorShineRates[i] = 0.0f;
                    }
                }
                Hu3DModelScaleSet(obj->model[4], 1.0f, sneakNSnore_DoorLightRates[0], sneakNSnore_DoorShineRates[0]);
                Hu3DModelScaleSet(obj->model[5], 1.0f, sneakNSnore_DoorLightRates[1], sneakNSnore_DoorShineRates[1]);
                Hu3DModelScaleSet(obj->model[6], 1.0f, sneakNSnore_DoorLightRates[2], sneakNSnore_DoorShineRates[2]);
                Hu3DModelScaleSet(obj->model[7], 1.0f, sneakNSnore_DoorLightRates[3], sneakNSnore_DoorShineRates[3]);
            }
            for (i = 0; i < 4; i++) {
                if (sneakNSnore_DoorLightRates[i] == 0.0f && sneakNSnore_DoorShineRates[i] == 0.0f) {
                    sneakNSnore_SwitchState[i] = 1;
                }
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (sneakNSnore_SwitchState[i] == 2) {
                sneakNSnore_DoorYs[i] += 10.0f;
                if (sneakNSnore_DoorYs[i] > 200.0f) {
                    sneakNSnore_DoorYs[i] = 200.0f;
                    if (sneakNSnore_IsDoorSoundOn[i] == 1) {
                        HuAudFXPlay(0x2BC);
                        sneakNSnore_IsDoorSoundOn[i] = 2;
                    }
                }
                sneakNSnore_DoorLightRates[i] += 0.07f;
                if (sneakNSnore_DoorLightRates[i] > 1.0f) {
                    sneakNSnore_DoorLightRates[i] = 1.0f;
                }
                if (mgPlayStat == 1) {
                    sneakNSnore_DoorShineRates[i] += 0.07f;
                    if (sneakNSnore_DoorShineRates[i] > 1.0f) {
                        sneakNSnore_DoorShineRates[i] = 1.0f;
                    }
                } else {
                    if ((MgPlayerObjs[0]->work[0] & PLAYER_AWAY || MgPlayerObjs[1]->work[0] & PLAYER_AWAY || MgPlayerObjs[2]->work[0] & PLAYER_AWAY ||
                         MgPlayerObjs[3]->work[0] & PLAYER_AWAY) && sneakNSnore_DoorCloseTime > 60) {
                        f32 min;

                        sneakNSnore_DoorShineRates[i] -= 0.1f;
                        min = 0.0f;
                        if (sneakNSnore_DoorShineRates[i] < min) {
                            sneakNSnore_DoorShineRates[i] = min;
                        }
                    }
                    sneakNSnore_DoorCloseTime++;
                }
                Hu3DModelScaleSet(obj->model[i + 4], 1.0f, sneakNSnore_DoorLightRates[i], sneakNSnore_DoorShineRates[i]);
            }
        }
        obj->trans.y = sneakNSnore_DoorYs[0];
        Hu3DModelPosSet(obj->model[1], -70.0f, sneakNSnore_DoorYs[1], -510.0f);
        Hu3DModelPosSet(obj->model[2], 70.0f, sneakNSnore_DoorYs[2], -510.0f);
        Hu3DModelPosSet(obj->model[3], 220.0f, sneakNSnore_DoorYs[3], -510.0f);
    }
}

