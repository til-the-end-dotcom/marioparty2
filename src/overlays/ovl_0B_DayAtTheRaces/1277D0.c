/*
 * Day at the Races, a battle minigame for four players. This file: runners, cursors and the race.
 *
 * One after the other the players choose one of four runners: Bob-omb, Boo, Thwomp and Whomp. The runners race
 * without help: their speed is random and changes with random events (PaceEvent, PositionEvent,
 * DashEvent). The place of the runner decides the place of the player.
 *
 * The game runs in modes (MODE_...): start, choice, race, replay, result, exit. The race is saved with
 * its random seed (RaceSave) so that the replay shows the same race again, and it stands still for a
 * moment where a photo of the goal was taken.
 */
#include "common.h"
#include "types.h"
#include "game/mgsetup.h"
#include "game/object.h"
#include "game/hmfman.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "engine/input.h"
#include "engine/mallocblock.h"
#include "overlays/ovl_0B.h"
#include "game/board.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define MODEL(id) HmfModelData[id]

#define RUNNER_WORK(no) ((RunnerWork *)dayAtTheRaces_race.runner[no]->data)

#define CURSOR_WORK(no) ((CursorWork *)dayAtTheRaces_race.cursor[no]->data)

#define ADD_ANGLE(value, speed) \
    (value) += (speed); \
    if ((value) > 360.0f) { \
        (value) -= 360.0f; \
    }

#define UPDATE_SHADOW(obj, work, scale) \
    HuVecMulScalar(&scale, 0.85f - (obj)->trans.y / 50.0f * 0.15f, &dayAtTheRaces_runnerSetup[(work)->type].shadowScale); \
    Hu3DModelScaleSet((obj)->model[1], scale.x, scale.y, scale.z)

#define SET_CURSOR_POS(obj, runner, offsetX, offsetZ) \
    omSetTra(obj, (runner)->trans.x + (offsetX), (runner)->trans.y + ((RunnerWork *)(runner)->data)->cursorY, (runner)->trans.z - (offsetZ))

#define SET_MODE(obj, value) ((RunnerWork *)(obj)->data)->mode = (value)

#define GET_MODE(obj) (((RunnerWork *)(obj)->data)->mode)

/* the runners */
enum {
    RUNNER_BOB_OMB = 0,
    RUNNER_BOO = 1,
    RUNNER_THWOMP = 2,
    RUNNER_WHOMP = 3
};

/* what a runner does during the race */
enum {
    RUNNER_MODE_WAIT = 0, /* until the gate opens */
    RUNNER_MODE_RUN = 1,
    RUNNER_MODE_DASH = 2,
    RUNNER_MODE_FALL = 3 /* falls, lies for a moment and gets up; then it dashes */
};

/* motions of a runner. The first three show its form while the players choose. */
enum {
    RUNNER_MOTION_IDLE = 0,
    RUNNER_MOTION_IDLE_TIRED = 1,
    RUNNER_MOTION_IDLE_LIVELY = 2,
    RUNNER_MOTION_RUN = 3,
    RUNNER_MOTION_DASH = 4,
    RUNNER_MOTION_FALL = 5,
    RUNNER_MOTION_LIE = 6,
    RUNNER_MOTION_GET_UP = 7,
    RUNNER_MOTION_CHOSEN = 8,
    RUNNER_MOTION_NUM = 9
};

/* motionStep: the motion ends and cleans up */
#define MOTION_STEP_END 200

typedef struct RunnerWork {
    /* 0x00 */ s16 mode; /* RUNNER_MODE_... */
    /* 0x02 */ s16 type; /* RUNNER_... */
    /* 0x04 */ s8 player; /* player who chose it */
    /* 0x05 */ s8 pace; /* form: 0 tired, 1 normal, 2 lively; sets the speed */
    /* 0x06 */ s8 unk06;
    /* 0x07 */ s8 rank; /* place at the goal, -1 not yet there */
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 accel;
    /* 0x14 */ f32 maxSpeed;
    /* 0x18 */ f32 cursorY; /* height of the mark over it */
    /* 0x1C */ f32 noseX; /* distance of the nose from the center */
    /* 0x20 */ s16 alpha;
    /* 0x22 */ s16 motion; /* RUNNER_MOTION_..., -1 none */
    /* 0x24 */ s32 value; /* timer, step of the alpha, or sound of a motion */
    /* 0x28 */ s32 landTimer;
    /* 0x2C */ s32 unk2C[2];
    /* 0x34 */ f32 base;
    /* 0x38 */ f32 angle;
    /* 0x3C */ f32 baseRot;
    /* 0x40 */ f32 oldZ;
    /* 0x44 */ s8 stop; /* the motion moves the runner itself */
    /* 0x45 */ s8 lock; /* the motion can not be changed */
    /* 0x46 */ s16 motionStep;
    /* 0x48 */ s32 step;
    /* 0x4C */ s32 timer;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 startStep;
    /* 0x58 */ s32 unk58[4];
} RunnerWork; // sizeof 0x68

typedef struct CursorWork {
    /* 0x00 */ omObjData *runner;
    /* 0x04 */ s16 player;
    /* 0x06 */ s16 port;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 select;
    /* 0x0C */ s16 comLevel;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s32 step;
    /* 0x14 */ s32 alpha;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk1C[5];
} CursorWork; // sizeof 0x30

typedef void (*RunnerFunc)(omObjData *, RunnerWork *);

typedef void (*CursorFunc)(omObjData *, CursorWork *);

typedef struct RunnerSetup {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 scale;
    /* 0x10 */ Vec shadowScale;
    /* 0x1C */ f32 cursorY;
    /* 0x20 */ s32 file;
    /* 0x24 */ s32 shadowFile;
    /* 0x28 */ s32 attr;
} RunnerSetup; // sizeof 0x2C

typedef struct RunnerMotion {
    /* 0x00 */ s32 file;
    /* 0x04 */ RunnerFunc func;
    /* 0x08 */ s16 length;
    /* 0x0A */ s16 loop;
    /* 0x0C */ s16 useIdle; /* 1: there is no motion, RUNNER_MOTION_IDLE plays */
    /* 0x10 */ f32 speed;
} RunnerMotion; // sizeof 0x14

typedef struct RaceWork {
    /* 0x00 */ omObjData **runner;
    /* 0x04 */ omObjData **cursor;
    /* 0x08 */ omObjData *main;
    /* 0x0C */ s8 order[4]; /* players in the order in which they choose */
    /* 0x10 */ s8 pick[4]; /* turn in which each runner was chosen, -1 free */
    /* 0x14 */ s8 turn; /* how many players have chosen */
    /* 0x15 */ s8 goalNum; /* runners at the starting line, later at the goal */
    /* 0x16 */ s16 time;
    /* 0x18 */ s16 photo; /* 1 a photo was taken, so there is a replay */
    /* 0x1A */ s16 paused;
    /* 0x1C */ s8 zone[4]; /* section of the course of each runner */
    /* 0x20 */ s8 oldZone[4];
    /* 0x24 */ s32 step;
    /* 0x28 */ s32 timer;
    /* 0x2C */ f32 cameraX; /* how far the camera is ahead of the first runner */
} RaceWork;

typedef struct RaceSave {
    /* 0x000 */ u16 saved;
    /* 0x002 */ u16 frame;
    /* 0x004 */ u16 photoFrame[4];
    /* 0x00C */ u16 photoNum;
    /* 0x00E */ s16 seed;
    /* 0x010 */ s16 cursorUnk0E[4];
    /* 0x018 */ s8 zone[4];
    /* 0x01C */ RunnerWork work[4];
    /* 0x1BC */ f32 motionTime[4];
    /* 0x1CC */ f32 y[4];
    /* 0x1DC */ s32 unk1DC;
    /* 0x1E0 */ s16 zoneDone[9];
} RaceSave;

extern s32 dayAtTheRaces_cursorFiles[]; // cursor of each character
extern s16 dayAtTheRaces_comLevels[]; // a number for each level of the computer players, never used
extern u8 dayAtTheRaces_runnerPaces[][8]; // forms of each runner, one is picked at random
extern f32 dayAtTheRaces_zoneLimits[]; // x at which the sections of the course end
extern s16 dayAtTheRaces_isZoneDone[]; // the event of the section has begun
extern RunnerSetup dayAtTheRaces_runnerSetup[]; // model, scale and shadow of each runner
extern f32 dayAtTheRaces_runnerNoseX[][5]; // distance of the nose from the pos for each motion
extern RunnerMotion dayAtTheRaces_runnerMotions[][9]; // motions of each runner
extern RunnerFunc dayAtTheRaces_runnerModeFuncs[]; // function for each mode of a runner in the race
extern RunnerFunc dayAtTheRaces_runnerFuncs[]; // function of a runner for each mode of the game
extern CursorFunc dayAtTheRaces_cursorFuncs[]; // function of a cursor for each mode of the game
extern s32 dayAtTheRaces_dashRates[]; // chance in 10 of a dash near the goal for each runner
extern void (*dayAtTheRaces_zoneEvents[])(void); // event when the first runner enters each section
extern RaceCameraAnim dayAtTheRaces_startCameraAnim; // movement of the camera at the start
extern Vec dayAtTheRaces_raceCameraPos; // position of the camera before the race
extern Vec dayAtTheRaces_raceCameraRot; // rotation of the camera before the race
extern s32 dayAtTheRaces_selectTimer; // frames since the choice of the runners began
extern s16 dayAtTheRaces_crowdSound; // sound of the audience
extern s16 dayAtTheRaces_isGoalSeen[]; // GOAL has been shown
extern s16 dayAtTheRaces_isThirdSeen[]; // the end of the race has been handled
extern Vec dayAtTheRaces_replayCameraPos; // position of the camera in the replay
extern Vec dayAtTheRaces_replayCameraRot; // rotation of the camera in the replay
extern omObjFunc dayAtTheRaces_modeFuncs[]; // function for each mode of the game
extern RaceWork dayAtTheRaces_race; // runners, bets and timers of the race
extern RaceSave dayAtTheRaces_save; // state of the race that is saved for the replay
extern s32 dayAtTheRaces_paceOrder[]; // runners sorted by their speed
extern s32 dayAtTheRaces_positionOrder[]; // runners sorted by their place in the race

void dayAtTheRaces_RaceSave(void);
void dayAtTheRaces_RaceSaveEvent(void);

// Starts one of the clouds of dust at a runner (2 behind it, 3 below it).
void dayAtTheRaces_RunnerEffectStart(omObjData *obj, s32 no, f32 y, f32 rotY, f32 scale, f32 time) {
    s16 model = obj->model[no];
    HmfColorMotion *anim;

    if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
        anim = MODEL(model).hmf->colorMotion;
        if (anim != NULL) {
            anim->time = time;
        }
        Hu3DMotionTimeSet(model, time);
    }
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    Hu3DModelPosSet(model, obj->trans.x, y, obj->trans.z);
    Hu3DModelRotSet(model, 0.0f, rotY, 0.0f);
    Hu3DModelScaleSet(model, scale, scale, scale);
}

// Hides the clouds of dust that are over.
void dayAtTheRaces_RunnerEffectUpdate(omObjData *obj) {
    s16 model;
    s32 i;

    for (i = 2; i < 4; i++) {
        model = obj->model[i];
        if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Bob-omb dashes and weaves from side to side.
void dayAtTheRaces_RunnerMotionBobOmbDash(omObjData *obj, RunnerWork *work) {
    switch (work->motionStep) {
        case 0:
            work->base = obj->trans.z;
            work->angle = 0.0f;
            work->baseRot = obj->rot.y;
            work->value = (dayAtTheRaces_ModeGet() == MODE_RACE) ? HuAudFXPlay(0x168) : -1;
            work->motionStep++;
            break;
        case 1:
            ADD_ANGLE(work->angle, 15.0f);
            work->oldZ = obj->trans.z;
            obj->trans.z = sindf(work->angle) * 10.0f + work->base;
            obj->rot.y = atan2df(work->speed, obj->trans.z - work->oldZ);
            break;
        case MOTION_STEP_END:
            if (work->value != -1) {
                HuAudFXStop((s16)work->value);
            }
            obj->trans.z = work->base;
            obj->rot.y = work->baseRot;
            break;
    }
}

// Bob-omb falls: only the sound.
void dayAtTheRaces_RunnerMotionBobOmbFall(omObjData *obj, RunnerWork *work) {
    if (work->motionStep == 0 && dayAtTheRaces_ModeGet() == MODE_RACE) {
        HuAudFXPlay(0x167);
        work->motionStep++;
    }
}

// Boo becomes solid.
void dayAtTheRaces_RunnerMotionBooFadeIn(omObjData *obj, RunnerWork *work) {
    if (work->alpha < 255) {
        work->alpha += 16;
    }
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    Hu3DModelTPLvlSet(obj->model[0], work->alpha);
}

// Boo waits and turns half transparent and back.
void dayAtTheRaces_RunnerMotionBooBlink(omObjData *obj, RunnerWork *work) {
    if (work->alpha < 0x84) {
        work->value = 2;
    } else if (work->alpha >= 0xFB) {
        work->value = -2;
    }
    work->alpha += work->value;
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    Hu3DModelTPLvlSet(obj->model[0], work->alpha);
}

// Boo waits, lively.
void dayAtTheRaces_RunnerMotionBooBlinkFast(omObjData *obj, RunnerWork *work) {
    if (work->alpha < 0x84) {
        work->value = 16;
    } else if (work->alpha >= 0xFB) {
        work->value = -16;
    }
    work->alpha += work->value;
    if (work->alpha >= 256) {
        work->alpha = 255;
    }
    Hu3DModelTPLvlSet(obj->model[0], work->alpha);
}

// Boo floats up and down as it runs.
void dayAtTheRaces_RunnerMotionBooRun(omObjData *obj, RunnerWork *work) {
    dayAtTheRaces_RunnerMotionBooFadeIn(obj, work);
    switch (work->motionStep) {
        case 0:
            work->base = obj->trans.y;
            work->angle = 0.0f;
            work->motionStep++;
            break;
        case 1:
            ADD_ANGLE(work->angle, 10.0f);
            obj->trans.y = sindf(work->angle) * 15.0f + work->base;
            obj->rot.z = sindf(work->angle) * 10.0f - 5.0f;
            break;
        case MOTION_STEP_END:
            obj->trans.y = work->base;
            obj->rot.z = 0.0f;
            break;
    }
}

// Boo disappears and comes back further ahead.
void dayAtTheRaces_RunnerMotionBooDash(omObjData *obj, RunnerWork *work) {
    switch (work->motionStep) {
        case 0:
            work->value = 0;
            work->base = 0.0f;
            work->stop = 1;
            work->lock = 1;
            work->motionStep++;
            obj->rot.z = 0.0f;
            break;
        case 1:
            work->alpha -= 15;
            if (work->alpha < 0) {
                work->alpha = 0;
                work->motionStep++;
            }
            work->base += 8.0f;
            Hu3DModelTPLvlSet(obj->model[0], work->alpha);
            break;
        case 2:
            work->x += work->base;
            obj->trans.x = work->x;
            if (dayAtTheRaces_ModeGet() == MODE_RACE) {
                HuAudFXPlay(0x169);
            }
            work->motionStep++;
            break;
        case 3:
            work->alpha += 15;
            if (work->alpha >= 256) {
                work->alpha = 255;
                work->stop = 0;
                work->lock = 0;
                work->motionStep++;
            }
            Hu3DModelTPLvlSet(obj->model[0], work->alpha);
            break;
        case 4:
            if (work->value++ >= 16) {
                work->motionStep = 0;
            }
            break;
        case MOTION_STEP_END:
            work->alpha = 255;
            work->stop = 0;
            work->lock = 0;
            Hu3DModelTPLvlSet(obj->model[0], work->alpha);
            break;
    }
}

// Thwomp stands still.
void dayAtTheRaces_RunnerMotionThwompStill(omObjData *obj, RunnerWork *work) {
    work->stop = 1;
}

// Thwomp hops slowly while it waits.
void dayAtTheRaces_RunnerMotionThwompHop(omObjData *obj, RunnerWork *work) {
    Vec scale;

    switch (work->motionStep) {
        case 0:
            work->landTimer = 0;
            work->value = 0;
            work->base = 0.0f;
            work->angle = -90.0f;
            work->lock = 1;
            work->stop = 1;
            work->motionStep++;
            obj->rot.z = 0.0f;
            break;
        case 1:
            obj->trans.y += 1.8f;
            if (obj->trans.y > 50.0f) {
                work->motionStep++;
            }
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 2:
            if (work->value++ > 15) {
                work->motionStep++;
            }
            break;
        case 3:
            obj->trans.y -= work->base;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                work->lock = 0;
                dayAtTheRaces_RunnerEffectStart(obj, 3, 0.05f, 0.0f, 0.5f, 4.0f);
                if (dayAtTheRaces_ModeGet() == MODE_RACE) {
                    HuAudFXPlay(0x16A);
                }
                work->motionStep++;
            }
            work->base += 4.2f;
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 4:
            work->angle += 90.0f;
            if (work->angle > 270.0f) {
                work->motionStep++;
            }
            obj->trans.y = sindf(work->angle) * 2.5f + 2.5f;
            break;
        case 5:
            if (work->landTimer++ > 15) {
                work->motionStep = 0;
            }
            break;
        case MOTION_STEP_END:
            work->lock = 0;
            work->stop = 0;
            break;
    }
}

// Thwomp hops fast while it waits, lively.
void dayAtTheRaces_RunnerMotionThwompHopFast(omObjData *obj, RunnerWork *work) {
    Vec scale;

    switch (work->motionStep) {
        case 0:
            work->landTimer = 0;
            work->value = 0;
            work->base = 0.0f;
            work->angle = -90.0f;
            work->lock = 1;
            work->stop = 1;
            work->motionStep++;
            break;
        case 1:
            obj->trans.y += 12.0f;
            if (obj->trans.y > 50.0f) {
                work->motionStep++;
            }
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 2:
            if (work->value++ > 5) {
                work->motionStep++;
            }
            break;
        case 3:
            obj->trans.y -= work->base;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                work->lock = 0;
                dayAtTheRaces_RunnerEffectStart(obj, 3, 0.05f, 0.0f, 0.5f, 4.0f);
                if (dayAtTheRaces_ModeGet() == MODE_RACE) {
                    HuAudFXPlay(0x16A);
                }
                work->motionStep++;
            }
            work->base += 4.2f;
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 4:
            work->angle += 60.0f;
            if (work->angle > 270.0f) {
                work->motionStep++;
            }
            obj->trans.y = sindf(work->angle) * 5.0f + 5.0f;
            break;
        case 5:
            if (work->landTimer++ > 15) {
                work->motionStep = 0;
            }
            break;
        case MOTION_STEP_END:
            work->lock = 0;
            work->stop = 0;
            break;
    }
}

// Thwomp runs in jumps.
void dayAtTheRaces_RunnerMotionThwompRun(omObjData *obj, RunnerWork *work) {
    Vec scale;

    switch (work->motionStep) {
        case 0:
            work->landTimer = 0;
            work->value = 0;
            work->base = 0.0f;
            work->angle = -90.0f;
            work->lock = 1;
            work->stop = 1;
            work->motionStep++;
            break;
        case 1:
            obj->trans.y += 8.0f;
            if (obj->trans.y > 50.0f) {
                work->motionStep++;
            }
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 2:
            if (work->value++ > 30) {
                work->motionStep++;
            }
            work->x += work->maxSpeed * 1.8f + 0.4f;
            obj->trans.x = work->x;
            break;
        case 3:
            obj->trans.y -= work->base;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                work->lock = 0;
                dayAtTheRaces_RunnerEffectStart(obj, 3, 0.05f, 0.0f, 0.5f, 4.0f);
                if (dayAtTheRaces_ModeGet() == MODE_RACE) {
                    HuAudFXPlay(0x16A);
                }
                work->motionStep++;
            }
            work->base += 4.2f;
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 4:
            work->angle += 90.0f;
            if (work->angle > 270.0f) {
                work->motionStep++;
            }
            obj->trans.y = sindf(work->angle) * 2.5f + 2.5f;
            break;
        case 5:
            if (work->landTimer++ > 15) {
                work->motionStep = 0;
            }
            break;
        case MOTION_STEP_END:
            work->lock = 0;
            work->stop = 0;
            break;
    }
}

// Thwomp dashes in long jumps.
void dayAtTheRaces_RunnerMotionThwompDash(omObjData *obj, RunnerWork *work) {
    Vec scale;

    switch (work->motionStep) {
        case 0:
            work->landTimer = 0;
            work->value = 0;
            work->base = 0.0f;
            work->angle = -90.0f;
            work->lock = 1;
            work->stop = 1;
            work->motionStep++;
            break;
        case 1:
            obj->trans.y += 12.0f;
            if (obj->trans.y > 50.0f) {
                work->motionStep++;
            }
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 2:
            if (work->value++ > 30) {
                work->base = 0.0f;
                work->motionStep++;
            }
            work->base += 6.0f;
            obj->rot.z = sindf(work->base) * -20.0f;
            work->x += 6.8f;
            obj->trans.x = work->x;
            break;
        case 3:
            obj->trans.y -= work->base;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                work->lock = 0;
                dayAtTheRaces_RunnerEffectStart(obj, 3, 0.05f, 0.0f, 0.5f, 4.0f);
                if (dayAtTheRaces_ModeGet() == MODE_RACE) {
                    HuAudFXPlay(0x16A);
                }
                work->motionStep++;
            }
            work->base += 4.2f;
            UPDATE_SHADOW(obj, work, scale);
            break;
        case 4:
            work->angle += 60.0f;
            if (work->angle > 270.0f) {
                work->motionStep++;
            }
            obj->trans.y = sindf(work->angle) * 5.0f + 5.0f;
            break;
        case 5:
            if (work->landTimer++ > 15) {
                work->motionStep = 0;
            }
            break;
        case MOTION_STEP_END:
            work->lock = 0;
            work->stop = 0;
            break;
    }
}

// Whomp falls on its face: only the sound.
void dayAtTheRaces_RunnerMotionWhompFall(omObjData *obj, RunnerWork *work) {
    if (++work->motionStep == 6 && dayAtTheRaces_ModeGet() == MODE_RACE) {
        HuAudFXPlay(0x16B);
    }
}

// Changes the motion of a runner.
s32 dayAtTheRaces_RunnerMotionSet(omObjData *obj, s32 motion) {
    RunnerWork *work = obj->data;

    if (work->motion == motion) {
        return FALSE;
    }
    if (work->lock) {
        return FALSE;
    }
    work->motionStep = MOTION_STEP_END;
    if (work->motion >= 0 && dayAtTheRaces_runnerMotions[work->type][work->motion].func != NULL) {
        dayAtTheRaces_runnerMotions[work->type][work->motion].func(obj, work);
    }
    work->motion = motion;
    work->motionStep = 0;
    motion = (dayAtTheRaces_runnerMotions[work->type][motion].useIdle != 1) ? motion : 0;
    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
    if (dayAtTheRaces_runnerMotions[work->type][motion].loop < 0) {
        Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, 5, 0);
    } else {
        Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, 5, 2);
        Hu3DMotionShiftStartSet(obj->model[0], dayAtTheRaces_runnerMotions[work->type][motion].loop);
    }
    Hu3DMotionSpeedSet(obj->model[0], dayAtTheRaces_runnerMotions[work->type][motion].speed);
    return TRUE;
}

// Puts the stored motion of a runner back.
void dayAtTheRaces_RunnerMotionRestore(omObjData *obj, s32 motion, f32 time) {
    RunnerWork *work = obj->data;

    if (motion >= 0 && dayAtTheRaces_runnerMotions[work->type][motion].useIdle != 1) {
        work->motionStep = 0;
        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
        if (dayAtTheRaces_runnerMotions[work->type][motion].loop < 0) {
            Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, 1, 0);
        } else {
            Hu3DMotionShiftSet(obj->model[0], obj->motion[motion], 0, 5, 2);
            Hu3DMotionShiftStartSet(obj->model[0], dayAtTheRaces_runnerMotions[work->type][motion].loop);
        }
        Hu3DMotionSpeedSet(obj->model[0], dayAtTheRaces_runnerMotions[work->type][motion].speed);
        Hu3DMotionTimeSet(obj->model[0], time);
    }
}

// Checks if the motion of a runner is over.
s32 dayAtTheRaces_RunnerMotionEndCheck(omObjData *obj) {
    RunnerWork *work = obj->data;
    s32 time;

    if (dayAtTheRaces_runnerMotions[work->type][work->motion].loop < 0) {
        time = Hu3DMotionShiftTimeGet(obj->model[0]);
        if (time == -1) {
            time = Hu3DMotionTimeGet(obj->model[0]);
        }
        if (time >= dayAtTheRaces_runnerMotions[work->type][work->motion].length) {
            work->motion = -1;
            return TRUE;
        }
    }
    return FALSE;
}

// Sets the speed of the motion of a runner.
void dayAtTheRaces_RunnerMotionSpeedSet(omObjData *obj, f32 speed) {
    Hu3DMotionSpeedSet(obj->model[0], speed);
}

// Stores the race for the replay.
void dayAtTheRaces_RaceSave(void) {
    s32 i;

    if (dayAtTheRaces_save.saved != 1) {
        dayAtTheRaces_save.frame = dayAtTheRaces_FrameGet();
        dayAtTheRaces_save.seed = dayAtTheRaces_RandSeedGet();
        for (i = 0; i < 4; i++) {
            dayAtTheRaces_save.zone[i] = dayAtTheRaces_race.zone[i];
            dayAtTheRaces_save.work[i] = *RUNNER_WORK(i);
            dayAtTheRaces_save.y[i] = dayAtTheRaces_race.runner[i]->trans.y;
            dayAtTheRaces_save.motionTime[i] = Hu3DMotionTimeGet(dayAtTheRaces_race.runner[i]->model[0]);
        }
        for (i = 0; i < 4; i++) {
            dayAtTheRaces_save.cursorUnk0E[i] = CURSOR_WORK(i)->unk0E;
        }
        dayAtTheRaces_save.saved = 1;
        for (i = 0; i < 9; i++) {
            dayAtTheRaces_save.zoneDone[i] = dayAtTheRaces_isZoneDone[i];
        }
    }
}

// Puts the stored race back for the replay.
void dayAtTheRaces_RaceRestore(void) {
    omObjData *obj;
    s32 motion;
    s32 i;

    dayAtTheRaces_RandSeedSet(dayAtTheRaces_save.seed);
    for (i = 0; i < 4; i++) {
        obj = dayAtTheRaces_race.runner[i];
        dayAtTheRaces_race.zone[i] = dayAtTheRaces_save.zone[i];
        dayAtTheRaces_race.oldZone[i] = dayAtTheRaces_save.zone[i];
        motion = ((RunnerWork *)obj->data)->motion;
        *(RunnerWork *)obj->data = dayAtTheRaces_save.work[i];
        obj->trans.x = ((RunnerWork *)obj->data)->x;
        obj->trans.y = dayAtTheRaces_save.y[i];
        if (((RunnerWork *)obj->data)->motion != motion) {
            dayAtTheRaces_RunnerMotionRestore(obj, ((RunnerWork *)obj->data)->motion, dayAtTheRaces_save.motionTime[i]);
        }
        if (((RunnerWork *)obj->data)->type == RUNNER_BOO) {
            Hu3DModelTPLvlSet(obj->model[0], ((RunnerWork *)obj->data)->alpha);
        }
    }
    for (i = 0; i < 4; i++) {
        CURSOR_WORK(i)->unk0E = dayAtTheRaces_save.cursorUnk0E[i];
    }
    for (i = 0; i < 9; i++) {
        dayAtTheRaces_isZoneDone[i] = dayAtTheRaces_save.zoneDone[i];
    }
}

// Sorts the runners by their form, the best first.
void dayAtTheRaces_PaceSort(void) {
    RunnerWork *workA;
    RunnerWork *workB;
    s32 temp;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        dayAtTheRaces_paceOrder[i] = i;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            workA = RUNNER_WORK(dayAtTheRaces_paceOrder[j]);
            workB = RUNNER_WORK(dayAtTheRaces_paceOrder[j + 1]);
            if (workA->pace < workB->pace || (workA->pace == workB->pace && (rand8() & 1))) {
                temp = dayAtTheRaces_paceOrder[j];
                dayAtTheRaces_paceOrder[j] = dayAtTheRaces_paceOrder[j + 1];
                dayAtTheRaces_paceOrder[j + 1] = temp;
            }
        }
    }
}

// Runner with a place in the order of form.
omObjData *dayAtTheRaces_RunnerGetByPace(s32 no) {
    return dayAtTheRaces_race.runner[dayAtTheRaces_paceOrder[no]];
}

// Sorts the runners by position.
void dayAtTheRaces_PositionSort(void) {
    s32 temp;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        dayAtTheRaces_positionOrder[i] = i;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (dayAtTheRaces_race.runner[dayAtTheRaces_positionOrder[j]]->trans.x < dayAtTheRaces_race.runner[dayAtTheRaces_positionOrder[j + 1]]->trans.x) {
                temp = dayAtTheRaces_positionOrder[j];
                dayAtTheRaces_positionOrder[j] = dayAtTheRaces_positionOrder[j + 1];
                dayAtTheRaces_positionOrder[j + 1] = temp;
            }
        }
    }
}

// Runner at a place of the race.
omObjData *dayAtTheRaces_RunnerGetByPosition(s32 no) {
    return dayAtTheRaces_race.runner[dayAtTheRaces_positionOrder[no]];
}

// Part of the track at a position.
s32 dayAtTheRaces_ZoneGet(f32 x) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (x < dayAtTheRaces_zoneLimits[i]) {
            return i - 1;
        }
    }
    return 0;
}

// Distance to the nearest runner.
f32 dayAtTheRaces_NearestDistGet(RunnerWork *work) {
    RunnerWork *other;
    f32 min;
    f32 dist;
    s32 i;

    for (i = 0, min = 10000.0f; i < 4; i++) {
        other = RUNNER_WORK(i);
        if (work != other) {
            dist = other->x - work->x;
            if (dist < 0.0f) {
                dist = -dist;
            }
            if (dist < min) {
                min = dist;
            }
        }
    }
    return min;
}

// Race: waits until the gate is open.
void dayAtTheRaces_RunnerStartWait(omObjData *obj, RunnerWork *work) {
    switch (work->startStep) {
        case 0:
            work->step = 0;
            work->startStep++;
            break;
        case 1:
            if (work->step++ > 85) {
                work->startStep++;
            }
            break;
        case 2:
            work->mode = RUNNER_MODE_RUN;
            work->startStep = 0;
            work->unk50 = 0;
            work->timer = 0;
            work->step = 0;
            break;
    }
}

// Race: runs.
void dayAtTheRaces_RunnerSprint(omObjData *obj, RunnerWork *work) {
    dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_RUN);
    if (work->speed < work->maxSpeed) {
        work->accel = 0.8f;
    }
}

// Race: dashes, with dust.
void dayAtTheRaces_RunnerDash(omObjData *obj, RunnerWork *work) {
    dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_DASH);
    if (work->speed < 3.2f) {
        work->accel = 0.8f;
        if (work->type == RUNNER_BOB_OMB) {
            dayAtTheRaces_RunnerEffectStart(obj, 2, 0.05f, obj->rot.y - 90.0f, 0.36f, 0.0f);
        } else if (work->type == RUNNER_WHOMP) {
            dayAtTheRaces_RunnerEffectStart(obj, 2, 0.05f, obj->rot.y - 90.0f, 0.22f, 0.0f);
        }
    }
}

// Race: falls, lies for a moment, gets up and dashes.
void dayAtTheRaces_RunnerStumble(omObjData *obj, RunnerWork *work) {
    work->speed *= 0.92f;
    switch (work->step) {
        case 0:
            if (dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_FALL) == TRUE) {
                if (work->type == RUNNER_WHOMP) {
                    dayAtTheRaces_RunnerEffectStart(obj, 3, 0.05f, 0.0f, 1.5f, 0.0f);
                    Hu3DModelPosSet(obj->model[3], obj->trans.x + 30.0f, 0.05f, obj->trans.z);
                }
                omVibrate(work->player, 10, 0, 10);
                work->step++;
            }
            break;
        case 1:
            if (dayAtTheRaces_RunnerMotionEndCheck(obj)) {
                work->timer = 45;
                work->step++;
            }
            break;
        case 2:
            dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_LIE);
            if (work->timer-- < 0) {
                work->step++;
            }
            break;
        case 3:
            dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_GET_UP);
            work->step++;
            break;
        case 4:
            if (dayAtTheRaces_RunnerMotionEndCheck(obj)) {
                work->step++;
            }
            break;
        case 5:
            work->mode = RUNNER_MODE_DASH;
            work->timer = 0;
            work->step = 0;
            break;
    }
}

// Before the choice: picks the form of a runner, which its motion shows and which sets its speed.
void dayAtTheRaces_RunnerPaceSet(omObjData *obj, RunnerWork *work) {
    if (work->pace < 0) {
        work->pace = dayAtTheRaces_runnerPaces[work->type][rand8() & 7];
        switch (work->pace) {
            case 0:
                dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_IDLE_TIRED);
                work->maxSpeed = 2.4f - 0.2f;
                break;
            case 1:
                dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_IDLE);
                work->maxSpeed = 2.4f;
                break;
            case 2:
                dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_IDLE_LIVELY);
                work->maxSpeed = 2.4f + 0.2f;
                break;
            default:
                HANG_IF(TRUE);
                break;
        }
        work->maxSpeed += rand8() % 300 * 0.001f - 0.1f;
        if (work->type == RUNNER_BOB_OMB) {
            work->maxSpeed += 0.2f;
        }
    }
}

// A runner that was chosen turns around and goes to the starting line.
void dayAtTheRaces_RunnerLineUp(omObjData *obj, RunnerWork *work) {
    switch (work->step) {
        case 0:
            break;
        case 1:
            if (dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_CHOSEN) == TRUE) {
                work->step++;
            }
            break;
        case 2:
            if (dayAtTheRaces_RunnerMotionEndCheck(obj)) {
                work->step++;
            }
            break;
        case 3:
            if (ABS(obj->rot.y - 90.0f) < 5.0f) {
                obj->rot.y = 90.0f;
                work->step++;
            } else {
                obj->rot.y += 15.0f;
            }
            break;
        case 4:
            if (obj->trans.x > dayAtTheRaces_zoneLimits[0]) {
                if (work->type == RUNNER_THWOMP && work->motionStep == 2) {
                    work->motionStep = 3;
                }
                work->speed = 0.0f;
                work->x = dayAtTheRaces_zoneLimits[0];
                work->step++;
            } else {
                work->accel = 0.8f;
                if (work->speed > 2.4f) {
                    work->speed = 2.4f;
                }
                dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_RUN);
            }
            break;
        case 5:
            switch (work->pace) {
                case 0:
                    if (dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_IDLE_TIRED) == TRUE) {
                        work->step++;
                    }
                    break;
                case 1:
                    if (dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_IDLE) == TRUE) {
                        work->step++;
                    }
                    break;
                case 2:
                    if (dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_IDLE_LIVELY) == TRUE) {
                        work->step++;
                    }
                    break;
            }
            break;
        case 6:
            dayAtTheRaces_race.goalNum++;
            work->step++;
            break;
        case 7:
            break;
    }
}

// Race and replay: runs the mode of a runner.
void dayAtTheRaces_RunnerModeMain(omObjData *obj, RunnerWork *work) {
    if (dayAtTheRaces_runnerModeFuncs[work->mode] != NULL) {
        dayAtTheRaces_runnerModeFuncs[work->mode](obj, work);
    }
}

// After the race: runs on.
void dayAtTheRaces_RunnerResultMain(omObjData *obj, RunnerWork *work) {
    dayAtTheRaces_RunnerMotionSet(obj, RUNNER_MOTION_RUN);
    if (work->speed < 2.4f) {
        work->accel = 0.8f;
    }
}

// Runs a runner each frame.
void dayAtTheRaces_RunnerMain(omObjData *obj) {
    RunnerWork *work = obj->data;

    if (dayAtTheRaces_runnerFuncs[dayAtTheRaces_ModeGet()] != NULL) {
        dayAtTheRaces_runnerFuncs[dayAtTheRaces_ModeGet()](obj, work);
    }
    if (dayAtTheRaces_race.paused == 1) {
        dayAtTheRaces_RunnerMotionSpeedSet(obj, 0.0f);
        Hu3DMotionSpeedSet(obj->model[2], 0.0f);
        Hu3DMotionSpeedSet(obj->model[3], 0.0f);
        dayAtTheRaces_ScenePause(TRUE);
        return;
    }
    dayAtTheRaces_RunnerMotionSpeedSet(obj, 1.0f);
    Hu3DMotionSpeedSet(obj->model[2], 1.0f);
    Hu3DMotionSpeedSet(obj->model[3], 1.0f);
    dayAtTheRaces_ScenePause(FALSE);
    if (work->motion >= 0 && dayAtTheRaces_runnerMotions[work->type][work->motion].func != NULL) {
        dayAtTheRaces_runnerMotions[work->type][work->motion].func(obj, work);
    }
    dayAtTheRaces_RunnerEffectUpdate(obj);
    if (work->motion >= RUNNER_MOTION_RUN && work->motion <= RUNNER_MOTION_GET_UP) {
        work->noseX = dayAtTheRaces_runnerNoseX[work->type][work->motion - RUNNER_MOTION_RUN] * dayAtTheRaces_runnerSetup[work->type].scale;
    } else {
        work->noseX = 0.0f;
    }
    if (!work->stop) {
        work->speed *= 0.98f;
        work->speed += work->accel;
        work->accel = 0.0f;
        work->x += work->speed;
        obj->trans.x = work->x;
    }
    if (obj->model[1] >= 0) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.05f, obj->trans.z);
    }
}

// Sets the start values of a runner.
void dayAtTheRaces_RunnerInit(omObjData *obj, s32 type) {
    RunnerWork *work;
    s32 i;

    obj->model[0] = ModelRead3(dayAtTheRaces_runnerSetup[type].file, dayAtTheRaces_runnerSetup[type].attr);
    if (dayAtTheRaces_runnerSetup[type].shadowFile != 0) {
        if (dayAtTheRaces_runnerSetup[type].attr == 0xAC9) {
            obj->model[1] = ModelRead3(dayAtTheRaces_runnerSetup[type].shadowFile, 0x649);
        } else {
            obj->model[1] = ModelRead3(dayAtTheRaces_runnerSetup[type].shadowFile, 0x659);
        }
    } else {
        obj->model[1] = -1;
    }
    if (type < RUNNER_THWOMP) {
        obj->model[2] = ModelRead3(0x1B0018, 0xA8D);
    } else {
        obj->model[2] = ModelRead3(0x1B0019, 0xA8D);
    }
    obj->model[3] = ModelRead3(0x1B001A, 0xA8D);
    if (dayAtTheRaces_runnerSetup[type].attr == 0xAC9) {
        Hu3DModelColorChangeInit(obj->model[0]);
        Hu3DModelColorChangeInit(obj->model[1]);
        Hu3DModelTPLvlSet(obj->model[0], 255);
        Hu3DModelTPLvlSet(obj->model[1], 255);
    }
    work = HuMemAllocTag(sizeof(RunnerWork), OM_OBJ_TAG);
    HANG_IF(work == NULL);
    memset(work, 0, sizeof(RunnerWork));
    obj->data = work;
    for (i = 0; i < RUNNER_MOTION_NUM; i++) {
        if (dayAtTheRaces_runnerMotions[type][i].useIdle != 1) {
            obj->motion[i] = Hu3DMotionCreate(DataRead(dayAtTheRaces_runnerMotions[type][i].file), 0x18);
            HANG_IF(obj->motion[i] < 0);
            dayAtTheRaces_runnerMotions[type][i].length = Hu3DMotionMaxTimeGet(obj->motion[i]);
        }
    }
    Hu3DMotionSpeedSet(obj->model[0], 0.0f);
    work->type = type;
    omSetTra(obj, dayAtTheRaces_runnerSetup[type].pos.x, dayAtTheRaces_runnerSetup[type].pos.y, dayAtTheRaces_runnerSetup[type].pos.z);
    omSetSca(obj, dayAtTheRaces_runnerSetup[type].scale, dayAtTheRaces_runnerSetup[type].scale, dayAtTheRaces_runnerSetup[type].scale);
    omSetRot(obj, 0.0f, -90.0f, 0.0f);
    if (obj->model[1] >= 0) {
        Hu3DModelPosSet(obj->model[1], dayAtTheRaces_runnerSetup[type].pos.x, 0.05f, dayAtTheRaces_runnerSetup[type].pos.z);
        Hu3DModelScaleSet(obj->model[1], dayAtTheRaces_runnerSetup[type].shadowScale.x, dayAtTheRaces_runnerSetup[type].shadowScale.y, dayAtTheRaces_runnerSetup[type].shadowScale.z);
    }
    work->x = dayAtTheRaces_runnerSetup[type].pos.x;
    work->alpha = 255;
    work->cursorY = dayAtTheRaces_runnerSetup[type].cursorY;
    work->motion = -1;
    work->pace = work->rank = -1;
}

// Next runner that is still free.
s16 dayAtTheRaces_CursorNext(CursorWork *work, s32 dir) {
    s16 no = work->select + dir;

    if (dir == 0) {
        dir = 1;
    }
    while (dayAtTheRaces_race.pick[no] != -1) {
        no += dir;
        if (no < 0) {
            no = 3;
        }
        no = (no < 4) ? no : 0;
    }
    return no;
}

// Choice: moves the mark of a player. The last player gets the runner that is left. A computer player presses
// buttons at random.
void dayAtTheRaces_CursorSelect(omObjData *obj, CursorWork *work) {
    RunnerWork *runnerWork;
    u16 press = 0;

    switch (work->step) {
        case 0:
            if (dayAtTheRaces_race.order[dayAtTheRaces_race.turn] == work->player) {
                work->select = dayAtTheRaces_CursorNext(work, 0);
                SET_CURSOR_POS(obj, dayAtTheRaces_race.runner[work->select], 60.0f, 15.0f);
                if (dayAtTheRaces_race.turn == 3) {
                    dayAtTheRaces_race.pick[work->select] = dayAtTheRaces_race.turn;
                    work->runner = dayAtTheRaces_race.runner[work->select];
                    runnerWork = work->runner->data;
                    CharFXPlayPlayer(0x103, work->player);
                    runnerWork->step++;
                    work->step = 4;
                } else {
                    work->step++;
                }
            }
            break;
        case 1:
            dayAtTheRaces_race.time = 300;
            GMesCreate(GMES_MES_TIMER, 10, 160, 32);
            work->step++;
            break;
        case 2:
            if (work->alpha < 255) {
                work->alpha += 16;
                if (work->alpha >= 256) {
                    work->alpha = 255;
                }
            } else {
                work->alpha = 255;
                work->timer = 0;
                work->step++;
            }
            Hu3DModelTPLvlSet(obj->model[0], work->alpha);
            break;
        case 3:
            if (gPlayers[work->player].flags & PLAYER_IS_CPU) {
                switch (rand8() & 0x1F) {
                    case 0:
                        press |= A_BUTTON;
                        break;
                    case 1:
                        press |= R_JPAD;
                        break;
                    case 2:
                        press |= L_JPAD;
                        break;
                    default:
                        press = 0;
                        break;
                }
            } else {
                press = HuPadBtnDown[work->port] | dayAtTheRaces_PadDirPressGet(work->port);
            }
            dayAtTheRaces_race.time--;
            if (dayAtTheRaces_race.time < 0) {
                GMesTimerValueSet(0);
                press |= A_BUTTON;
            } else {
                GMesTimerValueSet(dayAtTheRaces_race.time / 30 + 1);
            }
            if (press & R_JPAD) {
                work->select = dayAtTheRaces_CursorNext(work, -1);
            } else if (press & L_JPAD) {
                work->select = dayAtTheRaces_CursorNext(work, 1);
            }
            HANG_IF(work->select < 0);
            HANG_IF(work->select >= 4);
            SET_CURSOR_POS(obj, dayAtTheRaces_race.runner[work->select], 60.0f, 15.0f);
            if (press & A_BUTTON) {
                dayAtTheRaces_race.pick[work->select] = dayAtTheRaces_race.turn;
                work->runner = dayAtTheRaces_race.runner[work->select];
                runnerWork = work->runner->data;
                CharFXPlayPlayer(0x103, work->player);
                runnerWork->step++;
                work->step++;
            }
            break;
        case 4:
            GMesTimerEnd();
            ((RunnerWork *)work->runner->data)->player = work->player;
            work->step++;
            break;
        case 5:
            if (work->timer++ > 30) {
                work->timer = 0;
                work->alpha = 0;
                work->step++;
            } else {
                RunnerWork *runner = work->runner->data;

                work->alpha -= 5;
                Hu3DModelTPLvlSet(obj->model[0], work->alpha);
                omSetTra(obj, work->runner->trans.x + 60.0f, work->runner->trans.y + runner->cursorY, work->runner->trans.z - 15.0f);
            }
            break;
        case 6:
            if (((RunnerWork *)work->runner->data)->step >= 3) {
                dayAtTheRaces_race.turn++;
                if (dayAtTheRaces_race.turn >= 4) {
                    HuAudSeqFadeOut(60);
                }
                work->step++;
            }
            break;
        case 7:
            if (dayAtTheRaces_race.turn >= 4) {
                Hu3DModelTPLvlSet(obj->model[0], ((RunnerWork *)work->runner->data)->alpha);
                omSetTra(obj, work->runner->trans.x - 60.0f, work->runner->trans.y + ((RunnerWork *)work->runner->data)->cursorY, work->runner->trans.z - 5.0f);
            } else {
                SET_CURSOR_POS(obj, work->runner, 60.0f, 15.0f);
            }
            break;
    }
}

// Race: the marks follow the runners.
void dayAtTheRaces_CursorRace(omObjData *obj, CursorWork *work) {
    RunnerWork *runnerWork = work->runner->data;

    runnerWork->unk06 = 0;
    Hu3DModelTPLvlSet(obj->model[0], runnerWork->alpha);
    omSetTra(obj, work->runner->trans.x - 60.0f, work->runner->trans.y + runnerWork->cursorY, work->runner->trans.z - 5.0f);
}

// Result: stores the places of the players.
void dayAtTheRaces_CursorResult(omObjData *obj, CursorWork *work) {
    RunnerWork *runnerWork = work->runner->data;

    dayAtTheRaces_ResultSet(work->player, runnerWork->rank);
    Hu3DModelTPLvlSet(obj->model[0], runnerWork->alpha);
    omSetTra(obj, work->runner->trans.x - 50.0f, work->runner->trans.y + runnerWork->cursorY, work->runner->trans.z - 5.0f);
}

// Runs a mark each frame.
void dayAtTheRaces_CursorMain(omObjData *obj) {
    CursorWork *work = obj->data;

    if (dayAtTheRaces_cursorFuncs[dayAtTheRaces_ModeGet()] != NULL) {
        dayAtTheRaces_cursorFuncs[dayAtTheRaces_ModeGet()](obj, work);
    }
}

// Sets the start values of a mark.
void dayAtTheRaces_CursorInit(omObjData *obj, s32 player) {
    CursorWork *work;

    obj->model[0] = ModelRead2(dayAtTheRaces_cursorFiles[gPlayers[player].character], 0xA09);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelTPLvlSet(obj->model[0], 0);
    work = HuMemAllocTag(sizeof(CursorWork), OM_OBJ_TAG);
    HANG_IF(work == NULL);
    memset(work, 0, sizeof(CursorWork));
    obj->data = work;
    omSetSca(obj, 0.5f, 0.5f, 0.5f);
    work->player = player;
    work->port = gPlayers[player].port;
    switch (gPlayers[player].cpu_difficulty) {
        case 0:
            work->comLevel = dayAtTheRaces_comLevels[0];
            break;
        case 1:
            work->comLevel = dayAtTheRaces_comLevels[1];
            break;
        case 2:
            work->comLevel = dayAtTheRaces_comLevels[2];
            break;
        case 3:
            work->comLevel = dayAtTheRaces_comLevels[3];
            break;
        default:
            HANG_IF(TRUE);
            break;
    }
}

// Event of the first section: the runner in the best form dashes, or those in bad form fall.
void dayAtTheRaces_PaceEvent(void) {
    switch (dayAtTheRaces_Rand(10)) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (GET_MODE(dayAtTheRaces_RunnerGetByPace(0)) != RUNNER_MODE_FALL) {
                SET_MODE(dayAtTheRaces_RunnerGetByPace(0), RUNNER_MODE_DASH);
            }
            break;
        case 4:
            SET_MODE(dayAtTheRaces_RunnerGetByPace(1), RUNNER_MODE_FALL);
            SET_MODE(dayAtTheRaces_RunnerGetByPace(2), RUNNER_MODE_FALL);
            SET_MODE(dayAtTheRaces_RunnerGetByPace(3), RUNNER_MODE_FALL);
            break;
        case 5:
        case 6:
            SET_MODE(dayAtTheRaces_RunnerGetByPace(2), RUNNER_MODE_FALL);
            SET_MODE(dayAtTheRaces_RunnerGetByPace(3), RUNNER_MODE_FALL);
            break;
        case 7:
        case 8:
        case 9:
            SET_MODE(dayAtTheRaces_RunnerGetByPace(3), RUNNER_MODE_FALL);
            break;
    }
}

// Event of the next sections: runners in front fall, or runners behind dash. The dash looks at the order of form
// where it should look at the order of the race (a mistake in the game).
void dayAtTheRaces_PositionEvent(void) {
    switch (dayAtTheRaces_Rand(20)) {
        case 0:
        case 1:
        case 2:
        case 3:
            SET_MODE(dayAtTheRaces_RunnerGetByPosition(0), RUNNER_MODE_FALL);
            break;
        case 4:
        case 5:
            SET_MODE(dayAtTheRaces_RunnerGetByPosition(1), RUNNER_MODE_FALL);
            break;
        case 6:
            SET_MODE(dayAtTheRaces_RunnerGetByPosition(2), RUNNER_MODE_FALL);
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            SET_MODE(dayAtTheRaces_RunnerGetByPosition(0), RUNNER_MODE_FALL);
            SET_MODE(dayAtTheRaces_RunnerGetByPosition(1), RUNNER_MODE_FALL);
            break;
        case 16:
        case 17:
        case 18:
        case 19:
            if (GET_MODE(dayAtTheRaces_RunnerGetByPace(2)) != RUNNER_MODE_FALL) {
                SET_MODE(dayAtTheRaces_RunnerGetByPosition(2), RUNNER_MODE_DASH);
            }
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (GET_MODE(dayAtTheRaces_RunnerGetByPace(3)) != RUNNER_MODE_FALL) {
                SET_MODE(dayAtTheRaces_RunnerGetByPosition(3), RUNNER_MODE_DASH);
            }
            break;
    }
}

// Event near the goal: stores the race for the replay.
void dayAtTheRaces_RaceSaveEvent(void) {
    dayAtTheRaces_RaceSave();
}

// Event before the goal: each runner may dash.
void dayAtTheRaces_DashEvent(void) {
    RunnerWork *work;
    s32 rate;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = RUNNER_WORK(i);
        rate = dayAtTheRaces_dashRates[i];
        switch (work->pace) {
            case 0:
                rate--;
                break;
            case 2:
                rate++;
                break;
        }
        if (dayAtTheRaces_Rand(10) < rate && work->mode != RUNNER_MODE_FALL) {
            work->mode = RUNNER_MODE_DASH;
        }
    }
}

// Step: camera move before the start.
void dayAtTheRaces_StartMain(omObjData *obj) {
    switch (dayAtTheRaces_race.step) {
        case 0:
            if (dayAtTheRaces_race.timer++ > 21) {
                dayAtTheRaces_CameraAnimSet(0, &dayAtTheRaces_startCameraAnim);
                dayAtTheRaces_race.step++;
            }
            break;
        case 1:
            if (dayAtTheRaces_CameraAnimEndCheck(0) == TRUE) {
                dayAtTheRaces_race.step++;
            }
            break;
        case 2:
            dayAtTheRaces_race.timer = dayAtTheRaces_race.step = 0;
            dayAtTheRaces_ModeSet(MODE_SELECT);
            break;
    }
}

// Step: the players choose their runners, then the race begins.
void dayAtTheRaces_SelectMain(omObjData *obj) {
    if (++dayAtTheRaces_selectTimer == 16) {
        PlayMusic(0x39);
    }
    if (dayAtTheRaces_race.turn == 4) {
        dayAtTheRaces_CameraSet(0, &dayAtTheRaces_raceCameraPos, &dayAtTheRaces_raceCameraRot, 0.0f, 0.0f);
        if (dayAtTheRaces_crowdSound == -1) {
            dayAtTheRaces_crowdSound = HuAudFXPlay(0x4A9);
        }
    }
    if (dayAtTheRaces_race.goalNum >= 4) {
        dayAtTheRaces_race.goalNum = 0;
        dayAtTheRaces_race.step = 0;
        dayAtTheRaces_race.timer = 0;
        dayAtTheRaces_race.cameraX = 110.0f;
        dayAtTheRaces_save.saved = 0;
        dayAtTheRaces_PaceSort();
        dayAtTheRaces_ModeSet(MODE_RACE);
    }
}

// A runner reaches the goal. If another one is close, a photo is taken.
void dayAtTheRaces_RunnerGoal(s32 no) {
    RunnerWork *work = RUNNER_WORK(no);
    s32 i;

    work->rank = dayAtTheRaces_race.goalNum++;
    if (dayAtTheRaces_NearestDistGet(work) < 64.0f) {
        dayAtTheRaces_save.photoFrame[dayAtTheRaces_save.photoNum++] = dayAtTheRaces_FrameGet();
        dayAtTheRaces_race.photo = 1;
    }
    if (dayAtTheRaces_race.goalNum == 1) {
        HuAudFXPlay(0xF);
        HuAudFXPlay(0x4A9);
        dayAtTheRaces_ConfettiStart();
    }
    if (dayAtTheRaces_race.goalNum == 3) {
        for (i = 0; i < 4; i++) {
            if (RUNNER_WORK(i)->rank == -1) {
                break;
            }
        }
        work = RUNNER_WORK(i);
        work->rank = dayAtTheRaces_race.goalNum;
    }
}

// Starts the race.
void dayAtTheRaces_RaceStart(omObjData *obj) {
    switch (++dayAtTheRaces_race.timer) {
        case 10:
            dayAtTheRaces_PodiumStart();
            break;
        case 70:
            dayAtTheRaces_GoombaStart();
            break;
        case 85:
            PlayMusic(0x22);
            HuAudFXFadeOut(dayAtTheRaces_crowdSound, 42);
            dayAtTheRaces_GateStart();
            dayAtTheRaces_race.step++;
            break;
    }
}

// Moves the camera with the first runner, and checks the sections of the course and the goal.
void dayAtTheRaces_RaceUpdate(omObjData *obj) {
    Vec pos;
    omObjData *lead;
    f32 dist;
    f32 max;
    s32 i;

    dayAtTheRaces_PositionSort();
    lead = dayAtTheRaces_RunnerGetByPosition(0);
    dayAtTheRaces_CameraPosGet(0, &pos);
    dist = lead->trans.x - pos.x + dayAtTheRaces_race.cameraX;
    if (dist < 4.8f) {
        pos.x = dist + pos.x;
    } else {
        pos.x = pos.x + 4.8f;
    }
    max = dayAtTheRaces_zoneLimits[7] + dayAtTheRaces_race.cameraX;
    if (pos.x > max) {
        pos.x = max;
    }
    dayAtTheRaces_CameraSet(0, &pos, NULL, 0.0f, 0.0f);
    if (lead->trans.x >= dayAtTheRaces_zoneLimits[5]) {
        dayAtTheRaces_RaceSaveEvent();
    }
    for (i = 0; i < 4; i++) {
        RunnerWork *work = RUNNER_WORK(i);

        dayAtTheRaces_race.oldZone[i] = dayAtTheRaces_race.zone[i];
        dayAtTheRaces_race.zone[i] = dayAtTheRaces_ZoneGet(dayAtTheRaces_race.runner[i]->trans.x + work->noseX);
        if (dayAtTheRaces_race.zone[i] < dayAtTheRaces_race.oldZone[i]) {
            dayAtTheRaces_race.zone[i] = dayAtTheRaces_race.oldZone[i];
        }
        if (dayAtTheRaces_race.zone[i] != dayAtTheRaces_race.oldZone[i]) {
            if (dayAtTheRaces_race.zone[i] == 7) {
                dayAtTheRaces_RunnerGoal(i);
            }
            if (dayAtTheRaces_race.runner[i] == lead && dayAtTheRaces_zoneEvents[dayAtTheRaces_race.zone[i]] != NULL && dayAtTheRaces_isZoneDone[dayAtTheRaces_race.zone[i]] == 0) {
                dayAtTheRaces_zoneEvents[dayAtTheRaces_race.zone[i]]();
                dayAtTheRaces_isZoneDone[dayAtTheRaces_race.zone[i]] = 1;
            }
        }
    }
    if (dayAtTheRaces_race.goalNum != 0 && dayAtTheRaces_isGoalSeen[0] == 0) {
        GMesCreate(GMES_MES_GOAL);
        dayAtTheRaces_isGoalSeen[0] = 1;
    }
    if (dayAtTheRaces_race.goalNum >= 3 && dayAtTheRaces_isThirdSeen[0] == 0) {
        dayAtTheRaces_isThirdSeen[0] = 1;
        if (dayAtTheRaces_race.photo == 1) {
            dayAtTheRaces_race.timer = 0;
            dayAtTheRaces_race.step = 0;
            dayAtTheRaces_ModeSet(MODE_REPLAY);
        } else {
            dayAtTheRaces_ModeSet(MODE_RESULT);
        }
    }
}

// Runs the race each frame.
void dayAtTheRaces_RaceMain(omObjData *obj) {
    if (dayAtTheRaces_race.step == 0) {
        dayAtTheRaces_RaceStart(obj);
    } else {
        dayAtTheRaces_RaceUpdate(obj);
    }
}

// Runs the replay each frame.
void dayAtTheRaces_ReplayMain(omObjData *obj) {
    s32 i;
    s32 j;
    s32 photo;

    if (dayAtTheRaces_race.step >= 4) {
        dayAtTheRaces_race.timer++;
        dayAtTheRaces_race.paused = 0;
        for (i = 0; i < dayAtTheRaces_save.photoNum; i++) {
            photo = dayAtTheRaces_save.photoFrame[i];
            if (photo - 30 < dayAtTheRaces_save.frame) {
                photo += 15;
                if (dayAtTheRaces_save.frame < photo && dayAtTheRaces_race.timer % 5 != 0) {
                    dayAtTheRaces_race.paused = 1;
                }
            }
        }
        if (dayAtTheRaces_race.paused == 0) {
            dayAtTheRaces_save.frame++;
        }
    }
    dayAtTheRaces_RaceUpdate(obj);
    switch (dayAtTheRaces_race.step) {
        case 0:
            if (dayAtTheRaces_race.timer++ > 60) {
                dayAtTheRaces_race.step++;
            }
            break;
        case 1:
            HuAudFXFadeOutAll(20);
            HuAudSeqFadeOut(40);
            InitFadeOut(11, 20);
            dayAtTheRaces_race.step++;
            break;
        case 3:
            dayAtTheRaces_CameraSet(0, &dayAtTheRaces_replayCameraPos, &dayAtTheRaces_replayCameraRot, 0.0f, 0.0f);
            dayAtTheRaces_race.goalNum = 0;
            for (j = 0; j < 4; j++) {
                RUNNER_WORK(j)->rank = -1;
            }
            dayAtTheRaces_race.timer = 0;
            dayAtTheRaces_ConfettiHide();
            dayAtTheRaces_RaceRestore();
            dayAtTheRaces_race.cameraX = 0.0f;
            PlayMusic(0x48);
            HuAudSeqVolSet(0x60);
            dayAtTheRaces_race.step++;
            break;
        case 4:
            InitFadeIn(11, 16);
            dayAtTheRaces_race.step++;
            break;
        case 2:
        case 5:
            if (WipeStatGet() == 0) {
                dayAtTheRaces_race.step++;
            }
            break;
        case 6:
            if (GMesStatGet() == 0) {
                GMesCreate(GMES_MES_TEXT_ZOOM, "\x82\x71\x82\x64\x82\x6F\x82\x6B\x82\x60\x82\x78" /* "REPLAY" in Shift JIS */, 72, 26, 1.0f, 1.0f, 0);
            }
            if (dayAtTheRaces_race.goalNum >= 3 && dayAtTheRaces_save.frame > dayAtTheRaces_save.photoFrame[0] + 60) {
                dayAtTheRaces_race.paused = 0;
                dayAtTheRaces_ModeSet(MODE_RESULT);
            }
            break;
    }
}

// Runs the current mode of the race.
void dayAtTheRaces_Main(omObjData *obj) {
    if (dayAtTheRaces_modeFuncs[dayAtTheRaces_ModeGet()] != NULL) {
        dayAtTheRaces_modeFuncs[dayAtTheRaces_ModeGet()](obj);
    }
}

// Loads the runners.
void dayAtTheRaces_RunnerCreate(void) {
    s32 i;

    omMakeGroup(0, 4);
    dayAtTheRaces_race.runner = omGetGroupMemberList(0);
    for (i = 0; i < 4; i++) {
        dayAtTheRaces_race.runner[i] = omAddObj(3, 4, 9, 0, dayAtTheRaces_RunnerMain);
        dayAtTheRaces_RunnerInit(dayAtTheRaces_race.runner[i], i);
    }
}

// Removes the runners.
void dayAtTheRaces_RunnerKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omDelObj(omGetGroupMember(0, i));
    }
}

// Creates the marks. The player in the last place chooses first.
void dayAtTheRaces_CursorCreate(void) {
    s32 rank[4];
    s32 no;
    s32 i;
    s32 j;

    omMakeGroup(2, 4);
    dayAtTheRaces_race.cursor = omGetGroupMemberList(2);
    for (i = 0; i < 4; i++) {
        dayAtTheRaces_race.cursor[i] = omAddObj(4, 1, 0, 2, dayAtTheRaces_CursorMain);
        dayAtTheRaces_CursorInit(dayAtTheRaces_race.cursor[i], i);
        dayAtTheRaces_race.pick[i] = -1;
    }
    if (_CheckFlag(FLAG_MG_FREE)) {
        for (i = 0; i < 4; i++) {
            rank[i] = rand8() & 3;
        }
    } else {
        for (i = 0; i < 4; i++) {
            rank[i] = MBPlayerRankGet(i);
        }
    }
    for (i = 0, no = 3; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (rank[j] == i) {
                dayAtTheRaces_race.order[no--] = j;
            }
        }
    }
    dayAtTheRaces_race.turn = 0;
    HANG_IF(no < -1);
    dayAtTheRaces_race.main = omAddObj(5, 0, 0, -1, dayAtTheRaces_Main);
}

// Removes the marks of the players.
void dayAtTheRaces_CursorKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omDelObj(omGetGroupMember(2, i));
    }
    omDelObj(dayAtTheRaces_race.main);
}
