/*
 * Driver's Ed, for one player: the game itself.
 * The player drives a car through numbered gates in the right order within the time limit. The posts and the walls
 * push the car back. The best time of each course is saved.
 * driversEd_GamePhase: phases of the game. Objects: ground, gates, traffic light, time, car, smoke, and the camera
 * that flies over the course before the start.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "types.h"
#include "math.h"
#include "engine/input.h"
#include "engine/pad.h"
#include "game/careffect.h"
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/hmfman.h"
#include "game/mgactor.h"
#include "game/sprite.h"
#include "game/util.h"
#include "overlays/ovl_33.h"
#include "game/effect.h"
#include "game/mgobj.h"
#include "libfuncs.h"

#define PLAYER_PORT(obj) gPlayers[(obj)->work[0]].port
#define ACTOR_SIGN 5
#define ACTOR_COURSE 10
#define ACTOR_GATE 11
#define ACTOR_TIME 35
#define GATE_MAX 20
#define EFFECT_MAX 8
#define TIME_LIMIT 1800

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

/* driversEd_GamePhase: phases of the game */
enum { DRIVE_GAME_COURSE, DRIVE_GAME_START, DRIVE_GAME_DRIVE, DRIVE_GAME_FINISH, DRIVE_GAME_RESULT, DRIVE_GAME_EXIT };

/* driversEd_GoalState: has the car reached the goal? */
enum { GOAL_NO, GOAL_CROSSED, GOAL_PASSED };

/* driversEd_LightState: what the traffic light does */
enum { LIGHT_DOWN, LIGHT_SHOW, LIGHT_WAIT /* never used */, LIGHT_UP, LIGHT_HIDDEN };

/* driving data of the player */
typedef struct DriverCar {
    /* 0x00 */ f32 pushDir;
    /* 0x04 */ f32 oldPushDir;
    /* 0x08 */ f32 spin;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 pushSpeed;
    /* 0x14 */ f32 oldSpeed;
    /* 0x18 */ u16 hit[4]; // gate number, side of the gate, wall in x, wall in z
    /* 0x20 */ u16 count;
    /* 0x22 */ u16 unk22; // only written
    /* 0x24 */ s16 forwardSe;
    /* 0x26 */ s16 backSe;
    /* 0x28 */ s16 volume;
} DriverCar; // sizeof 0x2C

/* sprite effects of the car */
typedef struct DriverEffectWork {
    /* 0x000 */ CarEffect effect[EFFECT_MAX];
    /* 0x100 */ u8 mode[EFFECT_MAX];
} DriverEffectWork; // sizeof 0x108

typedef struct DriverPlace {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 dir;
} DriverPlace; // sizeof 0x10

/* a point of the camera's flight over the course */
typedef struct DriverCamera {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 time;
} DriverCamera; // sizeof 0x10

extern omObjData *driversEd_SmokeObj;
extern s16 driversEd_DriveTime;
extern s8 driversEd_GoalState;
extern const s16 driversEd_StageMess[];
extern u16 driversEd_CarFiles[];
extern u16 driversEd_OtherCarFiles[];
extern DriverPlace driversEd_GatePlaces[][GATE_MAX]; // by course
extern DriverPlace driversEd_CarStarts[]; // by course
extern DriverCamera driversEd_FlightCameras[][4]; // the flight over the course before the start, by course
extern u16 driversEd_GateFiles[];
extern u16 driversEd_SignalTexFiles[];
extern char *driversEd_SignalTexNames[];
extern s16 driversEd_TimeDigitXs[];
extern s16 driversEd_RecordDigits[];
extern u8 driversEd_IsForwardSoundOn;
extern s8 driversEd_GamePhaseAdd; // added to the phase at the end of the frame
extern u8 driversEd_GamePhase;
extern s16 driversEd_PhaseTime;
extern s16 driversEd_GoalCameraTime; // frames of the camera at the goal, and of the wait before the start
extern DriverCar driversEd_Car;
extern s8 driversEd_CourseNo;
extern s8 driversEd_IsFailed; // the car went through a wrong gate, from the wrong side, or past the last one
extern s8 driversEd_LastGatePassed;
extern s8 driversEd_NextGate;
extern s8 driversEd_IsGatePassed[];
extern u8 driversEd_GateTex;
extern u8 driversEd_TimeDigits[];
extern void *driversEd_SignalTexData[];
extern s16 driversEd_SignalTex[];
extern u16 driversEd_LightState;
extern s32 driversEd_Unused6F0; // only cleared
extern s32 driversEd_Unused6F4; // only cleared
extern s16 driversEd_IsOtherCar; // Z changes the model of the car while the traffic light comes down
extern f32 driversEd_CarStartX;
extern f32 driversEd_CarStartZ;
extern u8 driversEd_IsRecordSaved;
extern s16 driversEd_GoalTimeDigits[];
extern u16 driversEd_RecordTime; // one digit in each half byte

u32 GWMgRecordGet(s16 arg0); // game/save.h has the real u16; this file only matches with u32
void GWMgRecordSet(s16 arg0, u16 arg1);
void driversEd_StageInit(void);
f32 driversEd_Atan(f32 x);
void driversEd_PolarGet(Vec *from, Vec *to, Vec *out);
void driversEd_GroundInit(omObjData *obj);
void driversEd_SmokeInit(omObjData *obj);
void driversEd_TimeInit(omObjData *obj);
void driversEd_SignalInit(omObjData *obj);
void driversEd_CameraSet(void);
void driversEd_FadeOutWait(omObjData *obj);
void driversEd_GameClear(void);
void driversEd_GameMain(omObjData *obj);
void driversEd_CameraInit(omObjData *obj);
void driversEd_StartMain(omObjData *obj);
void driversEd_CarInit(omObjData *obj);
void driversEd_CameraGoalMove(void);
void driversEd_OvlEntry(void);
void driversEd_CameraMain(omObjData *);
void driversEd_GroundMain(omObjData *);
void driversEd_SmokeMain(omObjData *obj);
void driversEd_GateMain(omObjData *obj);
void driversEd_GateInit(omObjData *obj);
void driversEd_TimeMain(omObjData *obj);
void driversEd_SignalMain(omObjData *obj);
void driversEd_EndWait(omObjData *obj);
void driversEd_EndMain(omObjData *obj);
void driversEd_RunMain(omObjData *obj);
void driversEd_CarMain(omObjData *obj);
void driversEd_GameExit(omObjData *obj);
void driversEd_StopCheck(omObjData *obj);
void driversEd_GameInit(omObjData *obj);

// Starts the minigame.
void driversEd_OvlEntry(void) {
    driversEd_StageInit();
}

const char driversEd_SignalTexName2[] = "signl_3x_DEF";
const char driversEd_SignalTexName1[] = "signl_2x_DEF";
const char driversEd_SignalTexName0[] = "signl_1x_DEF";

/* the camera that shows the whole course */
void driversEd_CameraSet(void) {
    omObjData *obj = driversEd_Actors[0].obj;
    Vec from;
    Vec to;
    Vec polar;

    to.x = 1960.8251f;
    to.y = 0.0f;
    to.z = 2018.0901f;
    from.x = 52.649998f;
    from.y = 0.0f;
    from.z = -82.55f;
    driversEd_PolarGet(&from, &to, &polar);
    Hu3DCamSetPerspective(0, 21.176f, 80.0f, 8000.0f);
    CZoom = polar.x;
    CRot.x = 360.0 - polar.z;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = obj->trans.x;
    Center.y = 0.0f;
    Center.z = obj->trans.z;
}

/* nothing is left to do for the camera */
void driversEd_CameraMain(omObjData *obj) {
}

/* places the camera at the start */
void driversEd_CameraInit(omObjData *obj) {
    Vec from;
    Vec to;
    Vec polar;

    to.x = 1960.8251f;
    to.y = 0.0f;
    to.z = 2018.0901f;
    from.x = 52.649998f;
    from.y = 0.0f;
    from.z = -82.55f;
    driversEd_PolarGet(&from, &to, &polar);
    Hu3DCamSetPerspective(0, 21.176f, 80.0f, 8000.0f);
    CZoom = polar.x;
    CRot.x = 360.0 - polar.z;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = from.x;
    Center.z = from.z;
    omAddObj(200, 0, 0, -1, driversEd_CameraMain);
}

// The ground does not change.
void driversEd_GroundMain(omObjData *obj) {
}

/* loads the ground */
void driversEd_GroundInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x430000, 0x299);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->func = driversEd_GroundMain;
}

/* makes the ground */
void driversEd_GroundCreate(void) {
    driversEd_Actors[ACTOR_COURSE].obj = omAddObj(10, 1, 0, -1, driversEd_GroundInit);
}

/* smoke of the car */
void driversEd_SmokeMain(omObjData *obj) {
    DriverEffectWork *work = obj->data;
    CarEffect *effect;
    u16 model;
    s16 i;

    for (i = 0; i < EFFECT_MAX; i++) {
        if (work->mode[i] != 0) {
            effect = &work->effect[i];
            model = HmfSprData[effect->sprite].model;
            switch (work->mode[i]) {
            case 1:
                break;
            case 2:
                effect->pos.y += effect->velY;
                effect->velY += 0.3f;
                Hu3DModelPosSet(model, effect->pos.x, effect->pos.y, effect->pos.z);
                break;
            }
            HmfSprAlphaSet(effect->sprite, effect->alpha);
            if (HmfModelData[(s16)model].attr & 4) {
                work->mode[i] = 0;
            }
        }
    }
}

/* makes the smoke */
void driversEd_SmokeInit(omObjData *obj) {
    DriverEffectWork *work = obj->data = HuMemAllocTag(sizeof(DriverEffectWork), OM_OBJ_TAG);
    void *data = DataRead(0x40001C);
    s16 texture = HuAnimDataRead(data);
    s16 sprite;
    s16 i;

    HuMemMemoryFreePerm(data);
    for (i = 0; i < EFFECT_MAX; i++) {
        work->effect[i].sprite = sprite = HmfSprModelCreate((void *)-1, 0x284, 8);
        HmfSprColorSet(sprite, 255, 255, 255);
        HmfSprData[sprite].texture = texture;
        HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
        work->mode[i] = 0;
    }
    obj->func = driversEd_SmokeMain;
}

// Adds the object of the smoke.
void driversEd_SmokeCreate(void) {
    driversEd_SmokeObj = omAddObj(600, 0, 0, -1, driversEd_SmokeInit);
}

/* shows a cloud of smoke; mode 2 rises */
void driversEd_SmokeAdd(u8 no, f32 x, f32 y, f32 z, u16 mode) {
    DriverEffectWork *work = driversEd_SmokeObj->data;
    CarEffect *effect;
    s16 model;
    s16 i;

    for (i = 0; i < EFFECT_MAX; i++) {
        if (work->mode[i] == 0) {
            break;
        }
    }
    if (i != EFFECT_MAX) {
        effect = &work->effect[i];
        model = HmfSprData[effect->sprite].model;
        effect->pos.x = x;
        effect->pos.y = y + 30.0f;
        effect->pos.z = z;
        effect->velY = 2.0f;
        effect->alpha = 255;
        work->mode[i] = mode;
        effect->unk02 = 1;
        HmfSprAlphaSet(effect->sprite, 0);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        HmfSprData[effect->sprite].frameNo = 0;
        Hu3DModelPosSet(model, x, y, z);
        Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
    }
}

/* a gate and the number above it */
void driversEd_GateMain(omObjData *obj) {
    f32 scale;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    if (obj->work[0] == driversEd_NextGate) {
        if (obj->work[3] == 0) {
            Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, 0);
            Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            if (driversEd_IsFailed == 0) {
                obj->work[3] = 1;
            }
        }
    } else {
        Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 190.0f, obj->trans.z);
    if (driversEd_IsGatePassed[obj->work[0] - ACTOR_GATE] == 1) {
        if (obj->work[2] >= 3) {
            if (driversEd_IsFailed == 0) {
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
        } else if (driversEd_IsFailed == 0) {
            obj->work[2]++;
            scale = obj->work[2] * 0.2f;
            Hu3DModelScaleSet(obj->model[1], scale + obj->scale.x, scale + obj->scale.y, scale + obj->scale.z);
        }
    }
}

/* sets up a gate */
void driversEd_GateInit(omObjData *obj) {
    void *data;

    obj->model[0] = ModelRead3(0x430001, 0x299);
    obj->model[1] = ModelRead3(0x430002, 0x2A9);
    data = DataRead(driversEd_GateFiles[obj->work[0] - ACTOR_GATE] | 0x430000);
    driversEd_GateTex = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "20_DEF");
    HmfAnimFlagSet(driversEd_GateTex, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    obj->trans.x = driversEd_GatePlaces[driversEd_CourseNo][obj->work[0] - ACTOR_GATE].x;
    obj->trans.y = driversEd_GatePlaces[driversEd_CourseNo][obj->work[0] - ACTOR_GATE].y;
    obj->trans.z = driversEd_GatePlaces[driversEd_CourseNo][obj->work[0] - ACTOR_GATE].z;
    obj->rot.y = driversEd_GatePlaces[driversEd_CourseNo][obj->work[0] - ACTOR_GATE].dir;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 190.0f, obj->trans.z);
    obj->func = driversEd_GateMain;
}

/* makes the gates */
void driversEd_GateCreate(void) {
    MgCarActor *actor;
    omObjData *obj;
    s16 i;

    for (i = ACTOR_GATE; i < ACTOR_GATE + GATE_MAX; i++) {
        actor = &driversEd_Actors[i];
        obj = omAddObj(400, 4, 1, -1, driversEd_GateInit);
        obj->work[0] = i;
        actor->obj = obj;
    }
}

/* the time display */
void driversEd_TimeMain(omObjData *obj) {
    MgCarActor *actor = &driversEd_Actors[ACTOR_TIME];
    s16 i;

    if (driversEd_GamePhase == DRIVE_GAME_DRIVE) {
        if (driversEd_DriveTime >= TIME_LIMIT) {
            driversEd_TimeDigits[0] = 1;
            driversEd_TimeDigits[1] = driversEd_TimeDigits[2] = driversEd_TimeDigits[3] = driversEd_TimeDigits[4] = 0;
        } else {
            driversEd_TimeDigits[0] = 0;
            driversEd_TimeDigits[1] = driversEd_DriveTime / 300;
            driversEd_TimeDigits[2] = (driversEd_DriveTime - driversEd_TimeDigits[1] * 300) / 30;
            driversEd_TimeDigits[5] = rand8() % 3 + (driversEd_DriveTime - (driversEd_TimeDigits[1] * 300 + driversEd_TimeDigits[2] * 30)) * 335 / 100;
            driversEd_TimeDigits[3] = driversEd_TimeDigits[5] / 10;
            driversEd_TimeDigits[4] = driversEd_TimeDigits[5] % 10;
        }
    }
    for (i = 0; i < 5; i++) {
        SprBankSet(actor->workS[0], i, driversEd_TimeDigits[i]);
        driversEd_GoalTimeDigits[i] = driversEd_TimeDigits[i];
    }
}

/* makes the display of the time and of the record */
void driversEd_TimeInit(omObjData *obj) {
    MgCarActor *actor = &driversEd_Actors[ACTOR_TIME];
    u32 record;
    s16 i;

    actor->workS[0] = SprCreate(7, 5);
    actor->work[0] = espFileLoad(0x43);
    SprPosSet(actor->workS[0], 0, 131, 44);
    SprAnimSet(actor->workS[0], 0, actor->work[0], 0);
    HuSprAnmModeSet(actor->workS[0], 0, HUSPR_ANM_STOP);
    SprAttrSet(actor->workS[0], 0, HUSPR_ATTR_XLU);
    SprAttrSet(actor->workS[0], 0, 0);
    for (i = 1; i < 7; i++) {
        HuSprParentSet(actor->workS[0], i, 0);
        SprAnimSet(actor->workS[0], i, actor->work[0], 0);
        HuSprAnmModeSet(actor->workS[0], i, HUSPR_ANM_STOP);
        SprPosSet(actor->workS[0], i, driversEd_TimeDigitXs[i], 0);
        SprAttrSet(actor->workS[0], i, HUSPR_ATTR_XLU);
        SprAttrSet(actor->workS[0], i, 0);
    }
    SprBankSet(actor->workS[0], 5, driversEd_RecordDigits[5]);
    SprBankSet(actor->workS[0], 6, driversEd_RecordDigits[6]);
    driversEd_RecordTime = record = GWMgRecordGet(driversEd_CourseNo + 8);
    if (driversEd_RecordTime != 0) {
        driversEd_RecordDigits[0] = 0;
        driversEd_RecordDigits[1] = driversEd_RecordTime >> 12;
        driversEd_RecordDigits[2] = (record >> 8) & 0xF;
        driversEd_RecordDigits[3] = (record >> 4) & 0xF;
        driversEd_RecordDigits[4] = record & 0xF;
    }
    actor->workS[1] = SprCreate(7, 5);
    actor->work[1] = espFileLoad(0x45);
    SprPosSet(actor->workS[1], 0, 131, 28);
    SprAnimSet(actor->workS[1], 0, actor->work[1], 0);
    HuSprAnmModeSet(actor->workS[1], 0, HUSPR_ANM_STOP);
    SprBankSet(actor->workS[1], 0, driversEd_RecordDigits[0]);
    SprAttrSet(actor->workS[1], 0, HUSPR_ATTR_XLU);
    SprAttrSet(actor->workS[1], 0, 0);
    for (i = 1; i < 7; i++) {
        HuSprParentSet(actor->workS[1], i, 0);
        SprAnimSet(actor->workS[1], i, actor->work[1], 0);
        SprPosSet(actor->workS[1], i, driversEd_TimeDigitXs[i], 0);
        SprBankSet(actor->workS[1], i, driversEd_RecordDigits[i]);
        HuSprAnmModeSet(actor->workS[1], i, HUSPR_ANM_STOP);
        SprAttrSet(actor->workS[1], i, HUSPR_ATTR_XLU);
        SprAttrSet(actor->workS[1], i, 0);
    }
    obj->func = driversEd_TimeMain;
}

// Adds the display of the time.
void driversEd_TimeCreate(void) {
    driversEd_Actors[ACTOR_TIME].obj = omAddObj(800, 0, 0, -1, driversEd_TimeInit);
}

/* the traffic light at the start */
void driversEd_SignalMain(omObjData *obj) {
    MgCarActor *sign = &driversEd_Actors[ACTOR_SIGN];
    s16 i;

    switch (driversEd_LightState) {
    case LIGHT_DOWN:
        obj->trans.y -= 15.0f;
        sign->workF[0] += 0.015;
        if (obj->trans.y <= 360.0f) {
            obj->trans.y = 360.0f;
            driversEd_LightState = LIGHT_SHOW;
        }
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], sign->workF[0], 0.0f, sign->workF[0]);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 8.0f, obj->trans.z);
        break;
    case LIGHT_SHOW:
        obj->trans.y = sign->workS[0] * 0.1f + obj->trans.y;
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 8.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], 1.5f, 0.0f, 1.5f);
        HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 20.0f, 0.0f);
        if (sign->work[1] == 0) {
            if (++sign->workS[0] > 10) {
                sign->work[1] ^= 1;
            }
        } else {
            if (--sign->workS[0] < -10) {
                sign->work[1] ^= 1;
            }
        }
        if (sign->work[0] == 0) {
            for (i = 0; i < 3; i++) {
                HmfAnimFlagSet(driversEd_SignalTex[i], HMFANIM_ATTR_STOP, 0);
            }
        } else if (sign->work[0] == 30) {
            HuAudFXPlay(0x2D9);
        } else if (sign->work[0] == 60) {
            driversEd_GamePhaseAdd = 1;
            HuAudFXPlay(0x2D9);
            PlayMusic(28);
        } else if (sign->work[0] == 90) {
            HuAudFXPlay(0x2DA);
        }
        if (driversEd_GamePhase == DRIVE_GAME_DRIVE) {
            driversEd_LightState = LIGHT_UP;
            sign->work[0] = 0;
        }
        sign->work[0]++;
        break;
    case LIGHT_WAIT:
        sign->work[0]++;
        if (sign->work[0] >= 10) {
            driversEd_LightState = LIGHT_UP;
        }
        break;
    case LIGHT_UP:
        obj->trans.y += 30.0f;
        sign->workF[0] -= 0.05f;
        if (sign->workF[0] <= 0.0f) {
            sign->workF[0] = 0.0f;
            obj->trans.y = 2100.0f;
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 8.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], sign->workF[0], 0.0f, sign->workF[0]);
        break;
    case LIGHT_HIDDEN:
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 8.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], 0.7f, 0.0f, 0.7f);
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        PlayMusic(57);
        break;
    }
}

/* sets up the traffic light */
void driversEd_SignalInit(omObjData *obj) {
    MgCarActor *sign = &driversEd_Actors[ACTOR_SIGN];
    omObjData *car;
    s16 i;

    obj->model[0] = ModelRead3(0x190006, 0x2A9);
    for (i = 0; i < 3; i++) {
        driversEd_SignalTexData[i] = DataRead(driversEd_SignalTexFiles[i] | 0x190000);
        driversEd_SignalTex[i] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, driversEd_SignalTexData[i], 0, driversEd_SignalTexNames[i]);
        HmfAnimFlagSet(driversEd_SignalTex[i], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        HuMemMemoryFreePerm(driversEd_SignalTexData[i]);
    }
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelDynamicFree(obj->model[0]);
    obj->model[1] = ModelRead(1, 0x89);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 10.0f, 0.0f);
    car = driversEd_Actors[0].obj;
    obj->trans.x = car->trans.x + 300.0f;
    obj->trans.y = 1200.0f;
    obj->trans.z = car->trans.z;
    obj->rot.y = 345.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.3f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 8.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.7f, 0.0f, 0.7f);
    sign->workF[0] = 0.7f;
    driversEd_LightState = LIGHT_HIDDEN;
    obj->func = driversEd_SignalMain;
}

// Adds the traffic light.
void driversEd_SignalCreate(void) {
    driversEd_Actors[ACTOR_SIGN].obj = omAddObj(400, 2, 1, -1, driversEd_SignalInit);
}

/* the last pause before the end */
void driversEd_EndWait(omObjData *obj) {
    if (driversEd_PhaseTime > 0) {
        driversEd_PhaseTime--;
        if (driversEd_PhaseTime == 0) {
            driversEd_PhaseTime = 0;
            driversEd_GamePhaseAdd = 1;
        } else if (driversEd_DriveTime == 10) {
            HuAudFXFadeOutAll(40);
        }
    }
}

/* the end of the game; saves a new record */
void driversEd_EndMain(omObjData *obj) {
    s16 best = 0;
    s16 time = 0;
    s16 i;

    if (driversEd_PhaseTime > 0) {
        if (driversEd_GoalState == GOAL_PASSED && driversEd_PhaseTime == 130) {
            for (i = 0; i < 5; i++) {
                best = best * 10 + driversEd_RecordDigits[i];
                time = time * 10 + driversEd_GoalTimeDigits[i];
            }
            if (best > time) {
                GMesCreate(GMES_MES_RECORD);
                driversEd_RecordTime = 0;
                for (i = 1; i < 5; i++) {
                    driversEd_RecordTime <<= 4;
                    driversEd_RecordTime += driversEd_GoalTimeDigits[i];
                }
                GWMgRecordSet(driversEd_CourseNo + 8, driversEd_RecordTime);
                driversEd_IsRecordSaved = 1;
            } else {
                driversEd_PhaseTime = 120;
            }
        }
        driversEd_PhaseTime--;
        if (driversEd_GoalState == GOAL_PASSED && driversEd_IsRecordSaved == 1) {
            if (driversEd_PhaseTime == 90) {
                driversEd_GamePhaseAdd = 1;
                PlayMusic(85);
                driversEd_PhaseTime = 162;
                obj->func = driversEd_EndWait;
            }
        } else if (GMesStatGet() == 0) {
            if (driversEd_GoalState == GOAL_PASSED) {
                if (driversEd_PhaseTime < 130) {
                    driversEd_GamePhaseAdd = 1;
                    PlayMusic(81);
                    driversEd_PhaseTime = 120;
                    obj->func = driversEd_EndWait;
                }
            } else {
                driversEd_GamePhaseAdd = 1;
                GMesCreate(GMES_MES_GAME_OVER);
                PlayMusic(86);
                driversEd_PhaseTime = 132;
                obj->func = driversEd_EndWait;
            }
        }
    }
}

/* counts the time and looks for the end of the run */
void driversEd_RunMain(omObjData *obj) {
    if (driversEd_GamePhase == DRIVE_GAME_DRIVE) {
        driversEd_DriveTime++;
        if (driversEd_DriveTime <= TIME_LIMIT) {
            if (driversEd_IsFailed == 1) {
                GMesCreate(GMES_MES_FINISH_A);
                driversEd_GamePhaseAdd = 1;
                driversEd_PhaseTime = 120;
                HuAudSeqFadeOut(40);
                obj->func = driversEd_EndMain;
            } else if (driversEd_GoalState == GOAL_CROSSED) {
                driversEd_GoalState = GOAL_PASSED;
                driversEd_GamePhaseAdd = 1;
                driversEd_PhaseTime = 180;
                GMesCreate(GMES_MES_GOAL);
                HuAudSeqFadeOut(40);
                obj->func = driversEd_EndMain;
            }
        } else {
            GMesCreate(GMES_MES_TIME_UP);
            driversEd_GamePhaseAdd = 1;
            driversEd_PhaseTime = 150;
            HuAudSeqFadeOut(40);
            obj->func = driversEd_EndMain;
        }
    }
}

/* shows "start" */
void driversEd_StartMain(omObjData *obj) {
    if (driversEd_GamePhase == DRIVE_GAME_START) {
        driversEd_GoalCameraTime++;
        if (driversEd_GoalCameraTime == 1) {
            GMesCreate(GMES_MES_READY_GO);
        } else if (driversEd_GoalCameraTime == 31) {
            driversEd_GamePhaseAdd = 1;
            obj->func = driversEd_RunMain;
            driversEd_GoalCameraTime = 0;
        }
    }
}

/* moves the car */
void driversEd_CarMove(omObjData *obj) {
    MgCarActor *actor = &driversEd_Actors[0];
    DriverCar *car = &driversEd_Car;
    f32 x;
    f32 z;
    s16 rise;

    if (actor->work[0] == 0) {
        car->spin = 0.0f;
        if (driversEd_GamePhase >= DRIVE_GAME_RESULT) {
            if (driversEd_GoalState == GOAL_PASSED && driversEd_DriveTime <= TIME_LIMIT) {
                obj->rot.y = ST_WRAP360(obj->rot.y - 15.0f);
                if (actor->work[5] == 0) {
                    x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 75.0f;
                    z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 75.0f;
                    driversEd_SmokeAdd(obj->work[0], x, obj->trans.y, z, 2);
                    actor->work[5]++;
                } else if (actor->work[5] == 2) {
                    actor->work[5] = 0;
                } else {
                    actor->work[5]++;
                }
                car->count++;
                if (driversEd_GamePhase != DRIVE_GAME_EXIT) {
                    if (driversEd_IsForwardSoundOn == 0) {
                        car->forwardSe = HuAudFXPlayPlayerChecked(0x2D7, obj->work[0]);
                        driversEd_IsForwardSoundOn = 1;
                    }
                } else if (car->forwardSe != -1) {
                    HuAudFXStop(car->forwardSe);
                    car->forwardSe = -1;
                }
            }
        } else if (driversEd_GamePhase == DRIVE_GAME_DRIVE) {
            obj->trans.x = sindf(obj->rot.y) * car->speed + obj->trans.x;
            obj->trans.z = cosdf(obj->rot.y) * car->speed + obj->trans.z;
        } else if (driversEd_GamePhase == DRIVE_GAME_FINISH) {
            obj->trans.x = sindf(obj->rot.y) * car->speed + obj->trans.x;
            obj->trans.z = cosdf(obj->rot.y) * car->speed + obj->trans.z;
        }
    } else {
        obj->rot.y = ST_WRAP360(obj->rot.y + actor->work[0] * car->spin);
        if (car->speed != 0.0f) {
            car->speed = car->pushSpeed + (f32)actor->work[0] * 0.1 * ((f32)actor->work[0] * 0.1) * 4.0 - 18.0;
            if (car->speed <= 0.0f) {
                car->speed = 0.0f;
                actor->work[0] = 0;
            }
            obj->trans.x -= sindf(car->pushDir) * car->speed;
            obj->trans.z -= cosdf(car->pushDir) * car->speed;
            rise = actor->work[0] - 17;
            if (car->pushSpeed > 14.0f || car->pushSpeed < -14.0f) {
                if (rise < 0) {
                    obj->trans.y -= (rise * 0.6f) * car->pushSpeed * (rise * 0.6f);
                } else {
                    obj->trans.y += (rise * 0.45f) * car->pushSpeed * (rise * 0.45f);
                }
                if (obj->trans.y < 0.0f) {
                    obj->trans.y = 0.0f;
                }
            } else {
                obj->trans.y = 0.0f;
            }
        }
    }
}

/* steering */
void driversEd_CarSteer(omObjData *obj) {
    Vec from;
    Vec to;
    Vec polar;

    if (driversEd_Car.speed == 0.0f) {
        if (HuPadStkX[PLAYER_PORT(obj)] > 0.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y - 6.0f);
        } else if (HuPadStkX[PLAYER_PORT(obj)] < 0.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y + 6.0f);
        }
    } else {
        from.x = 0.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        to.x = HuPadStkX[PLAYER_PORT(obj)];
        to.y = 0.0f;
        to.z = HuPadStkY[PLAYER_PORT(obj)];
        driversEd_PolarGet(&from, &to, &polar);
        if (polar.z > 30.0f && polar.z < 84.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y - 6.0f);
        } else if (polar.z > 276.0f && polar.z < 330.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y + 6.0f);
        } else if (polar.z > 96.0f && polar.z < 150.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y + 6.0f);
        } else if (polar.z > 210.0f && polar.z < 264.0f) {
            obj->rot.y = ST_WRAP360(obj->rot.y - 6.0f);
        }
    }
}

/* driving forwards and backwards */
void driversEd_CarDrive(omObjData *obj) {
    MgCarActor *actor = &driversEd_Actors[0];
    DriverCar *car = &driversEd_Car;
    f32 x;
    f32 z;

    if (HuPadStkY[PLAYER_PORT(obj)] > 20.0f) {
        car->speed = 24.0f;
        if (actor->work[2] == 0) {
            x = obj->trans.x + sindf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            z = obj->trans.z + cosdf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            driversEd_SmokeAdd(obj->work[0], x, obj->trans.y, z, 2);
            actor->work[2]++;
        } else if (actor->work[2] == 2) {
            actor->work[2] = 0;
        } else {
            actor->work[2]++;
        }
        if (car->forwardSe == -1) {
            if (car->backSe != -1) {
                HuAudFXStop(car->backSe);
                car->backSe = -1;
            }
            car->forwardSe = HuAudFXPlayPlayerChecked(0x2D5, obj->work[0]);
            car->volume = 200;
        }
    } else if (HuPadStkY[PLAYER_PORT(obj)] < -20.0f) {
        car->speed = -24.0f;
        if (actor->work[2] == 0) {
            x = obj->trans.x - sindf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            z = obj->trans.z - cosdf(obj->rot.y + 180.0f) * 75.0f * 0.5f;
            driversEd_SmokeAdd(obj->work[0], x, obj->trans.y, z, 2);
            actor->work[2]++;
        } else if (actor->work[2] == 2) {
            actor->work[2] = 0;
        } else {
            actor->work[2]++;
        }
        if (car->backSe == -1) {
            if (car->forwardSe != -1) {
                HuAudFXStop(car->forwardSe);
                car->forwardSe = -1;
            }
            car->backSe = HuAudFXPlayPlayerChecked(0x2D6, obj->work[0]);
            car->volume = 800;
        }
    } else {
        car->speed = 0.0f;
        actor->work[2] = 0;
        if (car->forwardSe != -1) {
            HuAudFXStop(car->forwardSe);
            car->forwardSe = -1;
        }
        if (car->backSe != -1) {
            HuAudFXStop(car->backSe);
            car->backSe = -1;
        }
    }
    obj->trans.y = 0.0f;
}

/* one step of the car */
void driversEd_CarMain(omObjData *obj) {
    MgCarActor *actor = &driversEd_Actors[0];
    DriverCar *car = &driversEd_Car;

    switch (driversEd_GamePhase) {
    case DRIVE_GAME_DRIVE:
        if (actor->work[0] == 0) {
            driversEd_CarDrive(obj);
            driversEd_CarSteer(obj);
        }
        break;
    case DRIVE_GAME_FINISH:
        if (car->speed > 0.0f) {
            car->speed -= 1.0f;
            car->volume -= 100;
            if (car->forwardSe != -1) {
                HuAudFXPitchSet(car->forwardSe, car->volume);
            }
        } else if (car->speed < 0.0f) {
            car->speed += 1.0f;
            car->volume -= 100;
            if (car->backSe != -1) {
                HuAudFXPitchSet(car->backSe, car->volume);
            }
        } else {
            car->speed = 0.0f;
            if (car->forwardSe != -1) {
                HuAudFXStop(car->forwardSe);
                car->forwardSe = -1;
            }
            if (car->backSe != -1) {
                HuAudFXStop(car->backSe);
                car->backSe = -1;
            }
        }
        break;
    }
    driversEd_CarMove(obj);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.5f, obj->scale.y, 1.5f);
    if (actor->work[0] != 0) {
        actor->work[0]--;
    } else {
        actor->work[0] = 0;
    }
    if (driversEd_LightState == LIGHT_DOWN && (HuPadBtnDown[PLAYER_PORT(obj)] & Z_TRIG)) {
        driversEd_IsOtherCar ^= 1;
    }
    if (driversEd_IsOtherCar == 1) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
    } else {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
}

/* sets up the car and picks the course */
void driversEd_CarInit(omObjData *obj) {
    u8 character = gPlayers[obj->work[0]].character;

    obj->model[0] = ModelRead3(driversEd_CarFiles[character] | 0x430000, 0x299);
    obj->model[1] = ModelRead(1, 0x89);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 10.0f, 0.0f);
    obj->model[2] = ModelRead3(driversEd_OtherCarFiles[character] | 0x190000, 0x299);
    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    switch (mgVariantNo) {
    case 0:
        driversEd_CourseNo = 0;
        break;
    case 1:
        driversEd_CourseNo = 1;
        break;
    case 2:
        driversEd_CourseNo = 2;
        break;
    case 3:
        driversEd_CourseNo = 3;
        break;
    default:
        driversEd_CourseNo = 4;
        break;
    }
    obj->trans.x = driversEd_CarStarts[driversEd_CourseNo].x;
    obj->trans.y = driversEd_CarStarts[driversEd_CourseNo].y;
    obj->trans.z = driversEd_CarStarts[driversEd_CourseNo].z;
    obj->rot.y = driversEd_CarStarts[driversEd_CourseNo].dir;
    driversEd_CarStartX = obj->trans.x;
    driversEd_CarStartZ = obj->trans.z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.5f, obj->scale.y, 1.5f);
    obj->func = driversEd_CarMain;
}

/* makes the car of the player that takes part */
void driversEd_CarCreate(void) {
    omObjData *obj;
    u16 type;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            type = 1;
            break;
        case 2:
            type = 2;
            break;
        case 3:
            type = 3;
            break;
        case 0:
        default:
            type = 0;
            break;
    }
    obj = omAddObj(100, 2, 0, -1, driversEd_CarInit);
    obj->work[0] = type;
    driversEd_Actors[0].obj = obj;
}

/* leaves the game */
void driversEd_GameExit(omObjData *obj) {
    if (driversEd_GoalState == GOAL_PASSED && driversEd_DriveTime <= TIME_LIMIT) {
        driversEd_CameraGoalMove();
    } else {
        driversEd_CameraSet();
    }
    osViBlack(0);
    omOvlReturnEx(1);
}

/* leaves after the picture is dark */
void driversEd_FadeOutWait(omObjData *obj) {
    if (driversEd_GoalState == GOAL_PASSED && driversEd_DriveTime <= TIME_LIMIT) {
        driversEd_CameraGoalMove();
    } else {
        driversEd_CameraSet();
    }
    if (WipeStatGet() == 0) {
        obj->func = driversEd_GameExit;
    }
}

/* leaves when the game is stopped */
void driversEd_StopCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        if (driversEd_GoalState == GOAL_PASSED && driversEd_DriveTime <= TIME_LIMIT) {
            driversEd_CameraGoalMove();
        } else {
            driversEd_CameraSet();
        }
        InitFadeOut(0, 20);
        obj->func = driversEd_FadeOutWait;
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
    }
}

/* goes to the next phase */
void driversEd_PhaseUpdate(void) {
    driversEd_GamePhase += driversEd_GamePhaseAdd;
    driversEd_GamePhaseAdd = 0;
}

/* checks the walls and the goal */
void driversEd_WallCheck(void) {
    MgCarActor *actor = &driversEd_Actors[0];
    DriverCar *car;
    omObjData *obj;
    Vec from;
    Vec to;
    Vec polar;
    f32 angle;
    f32 dir;

    if (actor->obj == NULL) {
        return;
    }
    obj = actor->obj;
    car = &driversEd_Car;
    car->hit[2] = 0;
    car->hit[3] = 0;
    if (obj->trans.x > 2440.0f || obj->trans.x < -2440.0f) {
        actor->workS[3] = 3;
        car->hit[2] = 1;
    }
    if (obj->trans.z < -2020.0f) {
        actor->workS[3] = 3;
        car->hit[3] = 1;
    } else if (obj->trans.z > 2020.0f && obj->trans.z < 2160.0f) {
        if (obj->trans.x > 380.0f || obj->trans.x < -380.0f) {
            actor->workS[3] = 3;
            car->hit[3] = 1;
        } else {
            from.x = obj->trans.x;
            from.y = 0.0f;
            from.z = obj->trans.z;
            if (obj->trans.x < 0.0f) {
                to.x = -380.0f;
                to.y = 0.0f;
                to.z = 2160.0f;
            } else {
                to.x = 380.0f;
                to.y = 0.0f;
                to.z = 2160.0f;
            }
            driversEd_PolarGet(&from, &to, &polar);
            angle = polar.z;
            if (polar.x < 140.0f) {
                dir = angle + 180.0f;
                obj->trans.x = sindf(dir) * 140.0f + to.x;
                obj->trans.z = cosdf(dir) * 140.0f + to.z;
            }
        }
    } else if (obj->trans.z > 2160.0f) {
        if (driversEd_IsGatePassed[GATE_MAX - 1] == 0) {
            if (driversEd_IsFailed == 0) {
                HuAudFXPlay(13);
            }
            driversEd_IsFailed = 1;
        } else if (driversEd_GoalState == GOAL_NO) {
            driversEd_GoalState = GOAL_CROSSED;
        }
        if (obj->trans.x > 240.0f) {
            obj->trans.x = 240.0f;
            actor->workS[3] = 3;
        } else if (obj->trans.x < -240.0f) {
            obj->trans.x = -240.0f;
            actor->workS[3] = 3;
        }
        if (obj->trans.z > 2740.0f) {
            obj->trans.z = 2740.0f;
            actor->workS[3] = 3;
        }
    }
}

/* checks the posts of the gates, and which gate the car drives through */
void driversEd_GateCheck(void) {
    MgCarActor *actor = &driversEd_Actors[0];
    DriverCar *car;
    omObjData *obj;
    omObjData *gate;
    Vec from;
    Vec to;
    Vec polar;
    f32 range;
    s16 i;
    s16 j;

    if (actor->obj == NULL) {
        return;
    }
    obj = actor->obj;
    car = &driversEd_Car;
    car->hit[0] = 0;
    car->hit[1] = 0;
    for (i = ACTOR_GATE; i < ACTOR_GATE + GATE_MAX; i++) {
        if (driversEd_Actors[i].obj == NULL) {
            continue;
        }
        gate = driversEd_Actors[i].obj;
        from.x = obj->trans.x;
        from.y = 0.0f;
        from.z = obj->trans.z;
        to.x = sindf(ST_WRAP360(gate->rot.y + 90.0f)) * 190.0f + gate->trans.x;
        to.y = 0.0f;
        to.z = cosdf(ST_WRAP360(gate->rot.y + 90.0f)) * 190.0f + gate->trans.z;
        driversEd_PolarGet(&from, &to, &polar);
        range = 112.5f;
        if (polar.x < range) {
            actor->workS[3] = 3;
            car->hit[0] = i;
            car->hit[1] = 0;
        }
        from.x = obj->trans.x;
        from.y = 0.0f;
        from.z = obj->trans.z;
        to.x = sindf(ST_WRAP360(gate->rot.y + 270.0f)) * 190.0f + gate->trans.x;
        to.y = 0.0f;
        to.z = cosdf(ST_WRAP360(gate->rot.y + 270.0f)) * 190.0f + gate->trans.z;
        driversEd_PolarGet(&from, &to, &polar);
        if (polar.x < 112.5f) {
            actor->workS[3] = 3;
            car->hit[0] = i;
            car->hit[1] = 1;
        }
        for (j = 0; j < 8; j++) {
            if (driversEd_IsGatePassed[i - ACTOR_GATE] != 0) {
                continue;
            }
            from.x = obj->trans.x;
            from.y = 0.0f;
            from.z = obj->trans.z;
            to.x = sindf(ST_WRAP360(gate->rot.y + 90.0f)) * (j * 15.0f) + gate->trans.x;
            to.y = 0.0f;
            to.z = cosdf(ST_WRAP360(gate->rot.y + 90.0f)) * (j * 15.0f) + gate->trans.z;
            driversEd_PolarGet(&from, &to, &polar);
            range = 30.0f;
            if (polar.x < range) {
                if (i > driversEd_NextGate) {
                    if (driversEd_IsFailed == 0) {
                        HuAudFXPlay(13);
                    }
                    driversEd_IsFailed = 1;
                    return;
                }
                if (i == driversEd_NextGate && i != driversEd_LastGatePassed) {
                    if (ST_WRAP360(polar.z - gate->rot.y) < 90.0f || ST_WRAP360(polar.z - gate->rot.y) > 270.0f) {
                        if (driversEd_IsFailed == 0 && driversEd_DriveTime <= TIME_LIMIT) {
                            driversEd_LastGatePassed = i;
                            driversEd_NextGate++;
                            driversEd_IsGatePassed[i - ACTOR_GATE] = 1;
                            HuAudFXPlay(0x4BC);
                            omVibrate(obj->work[0], 2, 3, 10);
                        }
                    } else {
                        if (driversEd_IsFailed == 0) {
                            HuAudFXPlay(13);
                        }
                        driversEd_IsFailed = 1;
                    }
                    return;
                }
            }
        }
        for (j = 0; j < 8; j++) {
            if (driversEd_IsGatePassed[i - ACTOR_GATE] != 0) {
                continue;
            }
            from.x = obj->trans.x;
            from.y = 0.0f;
            from.z = obj->trans.z;
            to.x = sindf(ST_WRAP360(gate->rot.y + 270.0f)) * (j * 15.0f) + gate->trans.x;
            to.y = 0.0f;
            to.z = cosdf(ST_WRAP360(gate->rot.y + 270.0f)) * (j * 15.0f) + gate->trans.z;
            driversEd_PolarGet(&from, &to, &polar);
            if (polar.x < 30.0f) {
                if (i > driversEd_NextGate) {
                    if (driversEd_IsFailed == 0) {
                        HuAudFXPlay(13);
                    }
                    driversEd_IsFailed = 1;
                    return;
                }
                if (i == driversEd_NextGate && i != driversEd_LastGatePassed) {
                    if (ST_WRAP360(polar.z - gate->rot.y) < 90.0f || ST_WRAP360(polar.z - gate->rot.y) > 270.0f) {
                        if (driversEd_IsFailed == 0 && driversEd_DriveTime <= TIME_LIMIT) {
                            driversEd_LastGatePassed = i;
                            driversEd_NextGate++;
                            driversEd_IsGatePassed[i - ACTOR_GATE] = 1;
                            HuAudFXPlay(0x4BC);
                            omVibrate(obj->work[0], 2, 3, 10);
                        }
                    } else {
                        if (driversEd_IsFailed == 0) {
                            HuAudFXPlay(13);
                        }
                        driversEd_IsFailed = 1;
                    }
                    return;
                }
            }
        }
    }
}

/* keeps the car out of the posts and walls */
void driversEd_CarPushBack(void) {
    MgCarActor *actor = &driversEd_Actors[0];
    DriverCar *car;
    omObjData *obj;
    omObjData *gate;
    Vec from;
    Vec to;
    Vec polar;

    if (actor->obj == NULL) {
        return;
    }
    obj = actor->obj;
    car = &driversEd_Car;
    if (car->hit[0] != 0) {
        from.x = obj->trans.x;
        from.y = 0.0f;
        from.z = obj->trans.z;
        gate = actor[car->hit[0]].obj;
        if (car->hit[1] == 0) {
            to.x = sindf(ST_WRAP360(gate->rot.y + 90.0f)) * 190.0f + gate->trans.x;
            to.y = 0.0f;
            to.z = cosdf(ST_WRAP360(gate->rot.y + 90.0f)) * 190.0f + gate->trans.z;
        } else {
            to.x = sindf(ST_WRAP360(gate->rot.y + 270.0f)) * 190.0f + gate->trans.x;
            to.y = 0.0f;
            to.z = cosdf(ST_WRAP360(gate->rot.y + 270.0f)) * 190.0f + gate->trans.z;
        }
        driversEd_PolarGet(&from, &to, &polar);
        car->pushDir = polar.z;
        obj->trans.x = sindf(car->pushDir + 180.0f) * 113.25f + to.x;
        obj->trans.z = cosdf(car->pushDir + 180.0f) * 113.25f + to.z;
    }
    if (car->hit[2] == 1) {
        if (obj->trans.x > 0.0f) {
            obj->trans.x = 2440.0f;
        } else {
            obj->trans.x = -2440.0f;
        }
    }
    if (car->hit[3] == 1) {
        if (obj->trans.z > 0.0f) {
            obj->trans.z = 2020.0f;
        } else {
            obj->trans.z = -2020.0f;
        }
    }
}

/* puts the models of the car in their place */
void driversEd_CarModelSet(void) {
    MgCarActor *actor = &driversEd_Actors[0];
    omObjData *obj;

    if (actor->obj != NULL) {
        obj = actor->obj;
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.0f, obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], 1.7f, obj->scale.y, 1.7f);
        actor->x = obj->trans.x;
        actor->y = obj->trans.y;
        actor->z = obj->trans.z;
    }
}

/* camera between two points of the flight */
void driversEd_FlightCameraMove(s16 course, s16 point) {
    f32 time;
    f32 x;
    f32 z;

    Hu3DCamSetPerspective(0, 21.176f, 80.0f, 32000.0f);
    CZoom = driversEd_FlightCameras[course][point].zoom;
    CRot.x = 325.06723f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    if (point == 0) {
        time = driversEd_FlightCameras[course][0].time - 30.0f;
    } else {
        time = driversEd_FlightCameras[course][point].time - driversEd_FlightCameras[course][point - 1].time;
    }
    x = (driversEd_FlightCameras[course][point + 1].x - driversEd_FlightCameras[course][point].x) / time;
    z = (driversEd_FlightCameras[course][point + 1].z - driversEd_FlightCameras[course][point].z) / time;
    if (point == 0) {
        Center.x = x * (driversEd_PhaseTime - 30) + driversEd_FlightCameras[course][0].x;
        Center.y = 0.0f;
        Center.z = z * (driversEd_PhaseTime - 30) + driversEd_FlightCameras[course][0].z;
    } else {
        Center.x = driversEd_FlightCameras[course][point].x + x * (driversEd_PhaseTime - driversEd_FlightCameras[course][point - 1].time);
        Center.y = 0.0f;
        Center.z = driversEd_FlightCameras[course][point].z + z * (driversEd_PhaseTime - driversEd_FlightCameras[course][point - 1].time);
    }
}

/* camera from the last point of the flight to the car */
void driversEd_FlightCameraToCar(s16 course) {
    omObjData *obj = driversEd_Actors[0].obj;
    Vec from;
    Vec to;
    Vec polar;
    f32 time;
    f32 zoom;
    f32 dir;
    f32 x;
    f32 z;

    to.x = 1960.8251f;
    to.y = 0.0f;
    to.z = 2018.0901f;
    from.x = 52.649998f;
    from.y = 0.0f;
    from.z = -82.55f;
    driversEd_PolarGet(&from, &to, &polar);
    Hu3DCamSetPerspective(0, 21.176f, 80.0f, 8000.0f);
    time = driversEd_FlightCameras[course][3].time - driversEd_FlightCameras[course][2].time;
    zoom = (polar.x - driversEd_FlightCameras[course][3].zoom) / time;
    dir = (360.0f - polar.z - 325.0672187805176) / time;
    CZoom = zoom * (driversEd_PhaseTime - driversEd_FlightCameras[course][2].time) + driversEd_FlightCameras[course][3].zoom;
    CRot.x = dir * (driversEd_PhaseTime - driversEd_FlightCameras[course][2].time) + 325.0672187805176;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    x = (obj->trans.x - driversEd_FlightCameras[course][3].x) / time;
    z = (obj->trans.z - driversEd_FlightCameras[course][3].z) / time;
    Center.x = x * (driversEd_PhaseTime - driversEd_FlightCameras[course][2].time) + driversEd_FlightCameras[course][3].x;
    Center.y = 0.0f;
    Center.z = z * (driversEd_PhaseTime - driversEd_FlightCameras[course][2].time) + driversEd_FlightCameras[course][3].z;
}

/* camera at a point of the flight */
void driversEd_FlightCameraSet(s16 course, s16 point) {
    Hu3DCamSetPerspective(0, 21.176f, 80.0f, 32000.0f);
    CZoom = driversEd_FlightCameras[course][point].zoom;
    CRot.x = 325.06723f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = driversEd_FlightCameras[course][point].x;
    Center.y = 0.0f;
    Center.z = driversEd_FlightCameras[course][point].z;
}

/* the camera's flight over the course before the start */
void driversEd_FlightCameraMain(void) {
    if (driversEd_LightState == LIGHT_HIDDEN) {
        if (driversEd_PhaseTime >= 30 && (HuPadBtn[gPlayers[0].port] & A_BUTTON)) {
            HuAudSeqFadeOut(120);
            driversEd_PhaseTime = 351;
        }
        if (driversEd_PhaseTime <= 30) {
            driversEd_FlightCameraSet(driversEd_CourseNo, 0);
        } else if (driversEd_PhaseTime < driversEd_FlightCameras[driversEd_CourseNo][0].time) {
            driversEd_FlightCameraMove(driversEd_CourseNo, 0);
        } else if (driversEd_PhaseTime == driversEd_FlightCameras[driversEd_CourseNo][0].time) {
            driversEd_FlightCameraSet(driversEd_CourseNo, 1);
        } else if (driversEd_PhaseTime < driversEd_FlightCameras[driversEd_CourseNo][1].time) {
            driversEd_FlightCameraMove(driversEd_CourseNo, 1);
        } else if (driversEd_PhaseTime == driversEd_FlightCameras[driversEd_CourseNo][1].time) {
            driversEd_FlightCameraSet(driversEd_CourseNo, 2);
        } else if (driversEd_PhaseTime < driversEd_FlightCameras[driversEd_CourseNo][2].time) {
            driversEd_FlightCameraMove(driversEd_CourseNo, 2);
        } else if (driversEd_PhaseTime == driversEd_FlightCameras[driversEd_CourseNo][2].time) {
            driversEd_FlightCameraSet(driversEd_CourseNo, 3);
        } else if (driversEd_PhaseTime < driversEd_FlightCameras[driversEd_CourseNo][3].time) {
            driversEd_FlightCameraToCar(driversEd_CourseNo);
        } else if (driversEd_PhaseTime >= driversEd_FlightCameras[driversEd_CourseNo][3].time) {
            driversEd_CameraSet();
            driversEd_LightState = LIGHT_DOWN;
            HuAudSeqFadeOut(120);
        }
        driversEd_PhaseTime++;
    } else {
        driversEd_CameraSet();
    }
}

/* the camera moves towards the car after a good run */
void driversEd_CameraGoalMove(void) {
    omObjData *obj = driversEd_Actors[0].obj;
    Vec from;
    Vec to;
    Vec polar;

    if (driversEd_GoalCameraTime < 60) {
        to.x = 1960.8251f;
        to.y = 0.0f;
        to.z = 2018.0901f;
        from.x = 52.649998f;
        from.y = 0.0f;
        from.z = -82.55f;
        driversEd_PolarGet(&from, &to, &polar);
        Hu3DCamSetPerspective(0, 21.176f, 80.0f, 8000.0f);
        CZoom = (1000.0f - polar.x) / 60.0f * driversEd_GoalCameraTime + polar.x;
        CRot.x = 360.0 - polar.z;
        CRot.y = 0.0f;
        CRot.z = 0.0f;
        Center.x = obj->trans.x;
        Center.y = 0.0f;
        Center.z = driversEd_GoalCameraTime * -1.5f + obj->trans.z;
    } else {
        driversEd_CameraSet();
        CZoom = 1000.0f;
        Center.z = obj->trans.z - 90.0f;
    }
    driversEd_GoalCameraTime++;
}

/* one step of the game */
void driversEd_GameMain(omObjData *obj) {
    driversEd_PhaseUpdate();
    if (driversEd_GamePhase == DRIVE_GAME_EXIT) {
        if (driversEd_GoalState == GOAL_PASSED && driversEd_DriveTime <= TIME_LIMIT) {
            driversEd_CameraGoalMove();
        } else {
            driversEd_CameraSet();
        }
        InitFadeOut(0, 20);
        obj->func = driversEd_FadeOutWait;
        return;
    }
    driversEd_WallCheck();
    driversEd_GateCheck();
    driversEd_CarPushBack();
    driversEd_CarModelSet();
    switch (driversEd_GamePhase) {
    case DRIVE_GAME_COURSE:
        driversEd_FlightCameraMain();
        break;
    case DRIVE_GAME_FINISH:
    case DRIVE_GAME_RESULT:
    case DRIVE_GAME_EXIT:
        if (driversEd_IsFailed != 1 && driversEd_GoalState == GOAL_PASSED && driversEd_DriveTime <= TIME_LIMIT) {
            driversEd_CameraGoalMove();
        } else {
            driversEd_CameraSet();
        }
        break;
    default:
        driversEd_CameraSet();
        break;
    }
}

/* clears the data of the game */
void driversEd_GameClear(void) {
    s16 i;

    driversEd_Unused6F0 = 0;
    driversEd_Unused6F4 = 0;
    driversEd_IsRecordSaved = 0;
    driversEd_IsFailed = 0;
    driversEd_LastGatePassed = 0;
    driversEd_NextGate = ACTOR_GATE;
    driversEd_GoalState = GOAL_NO;
    driversEd_IsOtherCar = 0;
    for (i = 0; i < GATE_MAX; i++) {
        driversEd_IsGatePassed[i] = 0;
    }
    driversEd_DriveTime = 0;
    driversEd_PhaseTime = 0;
    driversEd_GoalCameraTime = 0;
    driversEd_GamePhaseAdd = 0;
    for (i = 0; i < 6; i++) {
        driversEd_TimeDigits[i] = 0;
    }
    driversEd_Car.pushDir = 0.0f;
    driversEd_Car.oldPushDir = 0.0f;
    driversEd_Car.spin = 0.0f;
    driversEd_Car.speed = 0.0f;
    driversEd_Car.pushSpeed = 0.0f;
    driversEd_Car.oldSpeed = 0.0f;
    driversEd_Car.count = 0;
    driversEd_Car.unk22 = 0;
    driversEd_Car.forwardSe = -1;
    driversEd_Car.backSe = -1;
    driversEd_Car.volume = -1;
    for (i = 0; i < 4; i++) {
        driversEd_Car.hit[i] = 0;
    }
}

/* makes the objects of the game */
void driversEd_GameInit(omObjData *obj) {
    driversEd_ActorClear();
    driversEd_AnimClear();
    driversEd_GameClear();
    driversEd_GroundCreate();
    driversEd_SmokeCreate();
    driversEd_CarCreate();
    driversEd_TimeCreate();
    driversEd_GateCreate();
    InitFadeIn(0, 16);
    obj->func = driversEd_GameMain;
    omAddObj(200, 0, 0, -1, driversEd_CameraInit);
    driversEd_GamePhase = DRIVE_GAME_COURSE;
    driversEd_SignalCreate();
    omAddObj(600, 0, 0, -1, driversEd_StartMain);
}

const s16 driversEd_StageMess[] = {0x8260, 0x8261, 0x8262, 0};

/* sets up the game */
void driversEd_StageInit(void) {
    s16 camIndex;

    Hu3DAnimInit(10);
    HmfSprInit(0x50);
    omInitObjMan(160, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(camIndex, 21.176f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(1000, 0, 0, -1, driversEd_GameInit);
    omAddObj(1000, 0, 0, -1, driversEd_StopCheck);
    GMesPreload(driversEd_StageMess, 0);
    GMesPreload(driversEd_StageMess, 1);
}

/* arc tangent, in radians */
f32 driversEd_Atan(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

/* out->x: distance from one point to the other, out->z: direction in degrees */
void driversEd_PolarGet(Vec *from, Vec *to, Vec *out) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    len = kmc_sqrtf(d.x * d.x + d.z * d.z);
    if (ST_IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = driversEd_Atan(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = driversEd_Atan(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = ST_WRAP360(yaw);
        pitch = ST_WRAP360(pitch + 90.0f);
    }
    if (ST_IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = kmc_sqrtf(d.y * d.y + len * len);
    out->z = yaw;
    out->x = len;
}
