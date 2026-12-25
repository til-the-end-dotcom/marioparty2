/*
 * Totem Pole Pound, everyone for themselves: the game itself.
 * Each player pounds a pole into the ground; a pound from a higher jump is stronger. The first pole that is down wins.
 * totemPolePound_Phase: phases of the game. A player has the states wake, rise, ready, jump, pound, push and result.
 * Objects: poles, players, dust and other effects, background, camera.
 */
#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"
#include "overlays/ovl_29.h"
#include "game/gamemes.h"
#include "game/mgobj.h"
#include "game/pause.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"

#define MODEL(id) HmfModelData[id]
#define PLAYER_WORK(obj) (&totemPolePound_Players[(obj)->work[1]])
#define POLE_WORK(obj) (&totemPolePound_Poles[(obj)->work[1]])
#define PLAYER_POLE(work) totemPolePound_Poles[(work)->obj->work[1]]
#define PAD_PRESS(player) HuPadBtnDown[gPlayers[player].port]
#define PAD_HOLD(player) HuPadBtn[gPlayers[player].port]
#define MODEL_ROT(obj, no, x, y, z) \
    HuMtxTransF(MODEL((obj)->model[no]).mtx, x, y, z)
#define ABS(x) (((x) < 0.0) ? -(x) : (x))

#define ABS_OVER(value, limit) (((value) < 0.0) ? (-(value) > (limit)) : ((value) > (limit)))

/* states of a pole */
enum { POLE_NONE, POLE_RISE, POLE_STOP, POLE_SINK, POLE_STATE_MAX };

/* states of a player */
enum {
    TOTEM_NONE,
    TOTEM_WAKE,
    TOTEM_RUMBLE,
    TOTEM_RISE, // comes up with the pole
    TOTEM_READY,
    TOTEM_STAND,
    TOTEM_JUMP,
    TOTEM_POUND,
    TOTEM_PUSH, // goes down with the pole
    TOTEM_MOTION, // waits for a motion, see the steps below
    TOTEM_RESULT,
    TOTEM_WAIT,
    TOTEM_STATE_MAX
};

/* steps of TOTEM_MOTION */
enum { TOTEM_STEP_NONE, TOTEM_STEP_READY, TOTEM_STEP_LAND, TOTEM_STEP_STAND_UP, TOTEM_STEP_POUND_END = 5 };

/* totemPolePound_Phase: phases of the game */
enum {
    TOTEM_GAME_START = 1,
    TOTEM_GAME_SHAKE,
    TOTEM_GAME_RISE,
    TOTEM_GAME_READY,
    TOTEM_GAME_MESSAGE,
    TOTEM_GAME_PLAY,
    TOTEM_GAME_FINISH,
    TOTEM_GAME_RESULT,
    TOTEM_GAME_EXIT,
    TOTEM_GAME_LEAVING
};

typedef struct PoleWork {
    /* 0x00 */ u32 state;
    /* 0x04 */ u32 level;
    /* 0x08 */ u32 hit;
    /* 0x0C */ f32 goalY;
    /* 0x10 */ f32 speedY;
    /* 0x14 */ f32 accelY;
    /* 0x18 */ u32 power;
    /* 0x1C */ u32 timer;
    /* 0x20 */ f32 angle;
    /* 0x24 */ f32 angleSpeed;
    /* 0x28 */ f32 angleAccel;
    /* 0x2C */ s16 anim;
    /* 0x30 */ omObjData *obj;
} PoleWork; // sizeof 0x34

typedef struct TotemPlayerWork {
    /* 0x00 */ u32 state;
    /* 0x04 */ s32 character;
    /* 0x08 */ u32 winner;
    /* 0x0C */ f32 height;
    /* 0x10 */ f32 maxHeight;
    /* 0x14 */ f32 speed;
    /* 0x18 */ f32 accel;
    /* 0x1C */ f32 fallAccel;
    /* 0x20 */ u32 released;
    /* 0x24 */ u32 power;
    /* 0x28 */ u32 step;
    /* 0x2C */ s32 unk2C; // only written
    /* 0x30 */ f32 motionTime;
    /* 0x34 */ f32 motionSpeed;
    /* 0x38 */ u32 isCom;
    /* 0x3C */ u32 comLevel;
    /* 0x40 */ u32 comHitRate[3];
    /* 0x4C */ u32 comHoldRate;
    /* 0x50 */ u32 comReleaseRate;
    /* 0x54 */ u32 comHold; // holds A until the top of the jump
    /* 0x58 */ u32 comTimer;
    /* 0x5C */ omObjData *obj;
} TotemPlayerWork; // sizeof 0x60

typedef struct TotemGame {
    /* 0x00 */ s32 fps;
    /* 0x04 */ s32 time;
    /* 0x08 */ u32 timer;
    /* 0x0C */ u32 done;
    /* 0x10 */ u32 winnerNum;
    /* 0x14 */ u32 winner[4];
} TotemGame; // sizeof 0x24

typedef struct TotemEffect {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 alpha;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ s16 id;
} TotemEffect; // sizeof 0x14

typedef struct TotemEffectWork {
    /* 0x000 */ TotemEffect effect[16];
    /* 0x140 */ u8 active[16];
} TotemEffectWork; // sizeof 0x150

typedef struct JumpParam {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 accel;
    /* 0x08 */ f32 fallAccel;
} JumpParam;

typedef struct SpeedParam {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 accel;
} SpeedParam;

typedef struct PlayerFace {
    /* 0x00 */ u8 no;
    /* 0x01 */ u8 unk01;
} PlayerFace;

extern omObjData *totemPolePound_EffectObj;
extern s32 totemPolePound_VoiceFiles[];
extern u16 totemPolePound_WinVoice[];
extern s32 totemPolePound_EffectFiles[];
extern Vec totemPolePound_PolePos[];
extern SpeedParam totemPolePound_PoleRiseSpeed[];
extern SpeedParam totemPolePound_PoleRiseTurn[];
extern f32 totemPolePound_PoleShakeWidth[];
extern u32 totemPolePound_PoleShakeTime[];
extern s32 totemPolePound_PlayerOrder[];
extern s32 totemPolePound_PlayerMotions[][8];
extern Vec totemPolePound_PlayerPos[];
extern JumpParam totemPolePound_Jumps[];
extern f32 totemPolePound_PowerHeights[][3]; // from which height a pound is stronger, in percent of the highest jump
extern f32 totemPolePound_PoleStep[];
extern SpeedParam totemPolePound_PoleSpeed0[];
extern SpeedParam totemPolePound_PoleSpeed1[];
extern SpeedParam totemPolePound_PoleSpeed2[];
extern f32 totemPolePound_PoundMotionSpeed[][3];
extern u32 totemPolePound_ComHitRate0[][3];
extern u32 totemPolePound_ComHitRate1[][3];
extern u32 totemPolePound_ComHitRate2[][3];
extern u32 totemPolePound_ComHoldRate[];
extern u32 totemPolePound_ComReleaseRate[];
extern f32 totemPolePound_ShakeWidthX;
extern f32 totemPolePound_ShakeWidthY;
extern u32 totemPolePound_ShakeTimeX;
extern u32 totemPolePound_ShakeTimeY;
extern s16 totemPolePound_IsIntroSoundOn;
extern u8 totemPolePound_HasWinner;
extern PlayerFace totemPolePound_EndMotion[];
extern TotemGame totemPolePound_Game; // time and winners of the game
extern TotemPlayerWork totemPolePound_Players[]; // the four players
extern u16 totemPolePound_Phase; // phase of the game
extern s16 totemPolePound_PlayerSound[][14];
extern PoleWork totemPolePound_Poles[]; // the four poles

void totemPolePound_CameraCreate(void);
void totemPolePound_GameExit(omObjData *);
void totemPolePound_FadeOutWait(omObjData *obj);
void totemPolePound_EffectObjInit(omObjData *obj);
void totemPolePound_MotionSet(omObjData *obj, u32 motion);
void totemPolePound_StageInit(omObjData *obj);
void totemPolePound_PoleInit(omObjData *obj);
void totemPolePound_GameInit(omObjData *obj);
void totemPolePound_EffectCreate(void);
void totemPolePound_CameraInit(void);
void totemPolePound_BackgroundMain(omObjData *obj);
u32 totemPolePound_GameFinish(TotemGame *game);

// Starts the minigame.
void totemPolePound_OvlEntry(void) {
    totemPolePound_CameraCreate();
}

// Clears the buttons and the stick of a player.
void totemPolePound_PadClear(s32 player) {
    HuPadBtn[gPlayers[player].port] = 0;
    HuPadBtnDown[gPlayers[player].port] = 0;
    HuPadStkX[gPlayers[player].port] = 0;
    HuPadStkY[gPlayers[player].port] = 0;
}

// Starts a motion of a player.
void totemPolePound_MotionSet(omObjData *obj, u32 motion) {
    if (motion < 8) {
        Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
    }
}

// Changes to another motion little by little.
void totemPolePound_MotionShift(omObjData *obj, u16 motion, s16 start, s16 time) {
    if (motion < 8) {
        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[motion]), start, time, 1);
    }
}

// Time of the motion of a player.
f32 totemPolePound_MotionTimeGet(omObjData *obj) {
    u8 model = obj->model[0];
    f32 time = Hu3DMotionShiftTimeGet(model);

    if (time == -1.0) {
        time = Hu3DMotionTimeGet(model);
    }
    return time;
}

// Starts the motion of an effect model at the place of a player.
void totemPolePound_EffectModelStart(omObjData *obj, u8 no) {
    HmfColorMotion *anim;
    u8 model = obj->model[no];

    if (model != 0 && no < obj->mdlcnt) {
        if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
            anim = MODEL(model).hmf->colorMotion;
            if (anim != NULL) {
                anim->time = 0.0f;
            }
            Hu3DMotionTimeSet(model, 0.0f);
        }
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(model, obj->rot.x, obj->rot.y, 0.0f);
    }
}

// Plays a sound of a player.
void totemPolePound_SoundPlay(s16 player, s16 no) {
    HuAudFXPlayPlayerChecked(totemPolePound_PlayerSound[player][no], player);
}

// Makes the controller rumble by the strength of a pound.
void totemPolePound_RumbleStart(s16 player, s32 power) {
    switch (power) {
        case 0:
            omVibrate(player, 2, 3, 10);
            break;
        case 1:
            omVibrate(player, 2, 2, 20);
            break;
        default:
            omVibrate(player, 30, 0, 30);
            break;
    }
}

// Adds to an angle and keeps it from 0 to 360.
f32 totemPolePound_AngleAdd(f32 angle, f32 speed) {
    angle += speed;
    if (angle < 0.0) {
        angle += 360.0;
    }
    if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

// Empty in the game.
void totemPolePound_Unused1(void) {
}

// Empty in the game.
void totemPolePound_Unused2(void) {
}

// Empty in the game.
void totemPolePound_Unused3(void) {
}

// Draws the dust.
void totemPolePound_EffectMain(omObjData *obj) {
    TotemEffectWork *work = obj->data;
    TotemEffect *effect;
    s16 model;
    u32 i;

    for (i = 0; i < 16; i++) {
        if (work->active[i] != 0) {
            effect = &work->effect[i];
            model = HmfSprData[effect->id].model;
            HmfSprAlphaSet(effect->id, effect->alpha);
            if (MODEL(model).attr & 4) {
                work->active[i] = 0;
            }
        }
    }
}

// Loads the pictures of the dust.
void totemPolePound_EffectObjInit(omObjData *obj) {
    TotemEffectWork *work = obj->data = HuMemAllocTag(sizeof(TotemEffectWork), OM_OBJ_TAG);
    void *data;
    s16 model;
    s16 id;
    u32 i;
    u32 j;
    u32 no;
    s32 dir = 0x390000;

    for (i = 0; i < 4; i++) {
        data = DataRead(dir | totemPolePound_EffectFiles[i]);
        model = HuAnimDataRead(data);
        HuMemMemoryFreePerm(data);
        for (j = 0; j < 4; j++) {
            no = i * 4 + j;
            id = HmfSprModelCreate((void *)-1, 0x284, 8);
            work->effect[no].id = id;
            HmfSprColorSet(id, 0xF0, 0xC8, 0x64);
            HmfSprData[id].texture = model;
            HmfSprAttrChange(id, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
            work->active[no] = 0;
        }
    }
    obj->func = totemPolePound_EffectMain;
}

// Makes the object of the dust.
void totemPolePound_EffectCreate(void) {
    totemPolePound_EffectObj = omAddObj(300, 0, 0, -1, totemPolePound_EffectObjInit);
}

// Starts dust below a pole.
void totemPolePound_EffectStart(omObjData *obj, s16 type, s16 pos) {
    TotemEffectWork *work = totemPolePound_EffectObj->data;
    TotemEffect *effect;
    u32 no = type * 4 + obj->work[1];
    s16 model;
    f32 x;
    f32 y;
    f32 z;

    if (no < 16) {
        x = obj->trans.x;
        y = 30.0f;
        if (pos == 0) {
            z = obj->trans.z + 130.0;
        } else {
            z = obj->trans.z + 100.0;
        }
        effect = &work->effect[no];
        model = HmfSprData[effect->id].model;
        effect->x = x;
        effect->y = y;
        effect->z = z;
        effect->alpha = 255;
        work->active[no] = 2;
        HmfSprAlphaSet(effect->id, 0);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        HmfSprData[effect->id].frameNo = 0;
        Hu3DModelPosSet(model, x, y, z);
        Hu3DModelScaleSet(model, 6.0f, 6.0f, 4.5f);
        Hu3DModelCameraSet(model, 2);
    }
}

// Shakes a pole from side to side.
void totemPolePound_PoleShake(PoleWork *pole) {
    omObjData *obj = pole->obj;

    if (totemPolePound_PoleShakeTime[pole->power] < ++pole->timer) {
        pole->timer = 0;
        if (obj->trans.x < totemPolePound_PolePos[obj->work[1]].x) {
            obj->trans.x = totemPolePound_PolePos[obj->work[1]].x + totemPolePound_PoleShakeWidth[pole->power];
        } else {
            obj->trans.x = totemPolePound_PolePos[obj->work[1]].x - totemPolePound_PoleShakeWidth[pole->power];
        }
    }
}

// A pole comes out of the ground and turns.
u32 totemPolePound_PoleRise(omObjData *obj) {
    PoleWork *pole;
    u32 result = 0;
    u32 no = obj->work[1];

    pole = &totemPolePound_Poles[no];
    if (obj->trans.y == totemPolePound_PolePos[no].y) {
        pole->speedY = totemPolePound_PoleRiseSpeed[no].speed;
        pole->accelY = totemPolePound_PoleRiseSpeed[no].accel;
        pole->power = 2;
        pole->angle = 0.0f;
        pole->angleSpeed = totemPolePound_PoleRiseTurn[no].speed;
        pole->angleAccel = totemPolePound_PoleRiseTurn[no].accel;
        totemPolePound_EffectStart(obj, 0, 0);
    }
    obj->trans.y += pole->speedY;
    pole->speedY += pole->accelY;
    if (obj->trans.y >= 0.0) {
        obj->trans.y = 0.0f;
    }
    obj->rot.y = totemPolePound_AngleAdd(obj->rot.y, pole->angleSpeed);
    pole->angle += pole->angleSpeed;
    pole->angleSpeed += pole->angleAccel;
    if (pole->angle >= 1080.0) {
        obj->rot.y = 0.0f;
    }
    totemPolePound_PoleShake(pole);
    if (obj->trans.y >= 0.0 && pole->angle >= 1080.0) {
        obj->trans.x = totemPolePound_PolePos[no].x;
        result = POLE_STOP;
    }
    return result;
}

// A pole sinks after a pound.
u32 totemPolePound_PoleSink(omObjData *obj) {
    PoleWork *pole = POLE_WORK(obj);
    u32 result = 0;
    f32 top;

    obj->trans.y += pole->speedY;
    pole->speedY += pole->accelY;
    if (obj->trans.y <= pole->goalY) {
        HmfAnimFrameSet(pole->anim, 0);
        obj->trans.y = pole->goalY;
        obj->trans.x = totemPolePound_PolePos[obj->work[1]].x;
        obj->rot.y = 0.0f;
        pole->level = pole->level + pole->hit;
        result = POLE_STOP;
    } else if (obj->trans.y <= -600.0) {
        HmfAnimFrameSet(pole->anim, 0);
        obj->trans.y = -600.0f;
        obj->trans.x = totemPolePound_PolePos[obj->work[1]].x;
        obj->rot.y = 0.0f;
        pole->level = 15;
        result = POLE_STOP;
    } else {
        totemPolePound_PoleShake(pole);
        top = pole->hit;
        if ((f32)(top * 20.0) + pole->goalY < obj->trans.y) {
            totemPolePound_RumbleStart(obj->work[1], pole->power);
        }
    }
    return result;
}

// Moves a pole.
void totemPolePound_PoleMain(omObjData *obj) {
    PoleWork *pole = POLE_WORK(obj);
    u32 state;

    switch (pole->state) {
        case POLE_RISE:
            state = totemPolePound_PoleRise(obj);
            break;
        case POLE_SINK:
            state = totemPolePound_PoleSink(obj);
            break;
        default:
            state = 0;
            break;
    }
    if (state != 0) {
        pole->state = state;
    }
}

// Makes a pole.
void totemPolePound_PoleInit(omObjData *obj) {
    PoleWork *pole = POLE_WORK(obj);
    void *data;

    obj->model[0] = ModelRead3(0x390007, 0x6A9);
    data = DataRead(0x390002);
    pole->anim = HmfAnimCreate(MODEL(obj->model[0]).hmf, data, 0, "c171t000_DEF");
    Hu3DModelRemakeStatic(obj->model[0]);
    HmfAnimFlagSet(pole->anim, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
    HmfAnimFrameSet(pole->anim, 0);
    Hu3DModelDynamicFree(obj->model[0]);
    HuMemMemoryFreePerm(data);
    pole->state = POLE_NONE;
    pole->level = 0;
    pole->speedY = 0.0f;
    pole->accelY = 0.0f;
    pole->power = 0;
    pole->timer = 0;
    pole->angle = 0.0f;
    pole->angleSpeed = 0.0f;
    pole->angleAccel = 0.0f;
    pole->obj = obj;
    obj->trans.x = totemPolePound_PolePos[obj->work[1]].x;
    obj->trans.y = totemPolePound_PolePos[obj->work[1]].y;
    obj->trans.z = totemPolePound_PolePos[obj->work[1]].z;
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = totemPolePound_PoleMain;
}

// Makes the four poles.
void totemPolePound_PoleCreate(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        MgActor *actor = &totemPolePound_Actors[(u16)(i + 5)];
        omObjData *obj = omAddObj(100, 1, 0, -1, totemPolePound_PoleInit);

        obj->work[0] = i + 5;
        obj->work[1] = i;
        actor->no = i + 5;
        actor->obj = obj;
    }
}

// Adds a player to the list of the winners.
void totemPolePound_WinnerAdd(TotemPlayerWork *work) {
    TotemGame *game = &totemPolePound_Game;

    if (game->winnerNum < 4 && game->done == 0) {
        game->winner[game->winnerNum] = work->obj->work[1];
        game->winnerNum++;
    }
}

// Sets how well a computer player plays.
void totemPolePound_ComInit(TotemPlayerWork *work) {
    s32 type = rand8() * 3 >> 8;

    switch (work->comLevel) {
        case 0:
            work->comHitRate[0] = totemPolePound_ComHitRate0[type][0];
            work->comHitRate[1] = totemPolePound_ComHitRate0[type][1];
            work->comHitRate[2] = totemPolePound_ComHitRate0[type][2];
            break;
        case 1:
            work->comHitRate[0] = totemPolePound_ComHitRate1[type][0];
            work->comHitRate[1] = totemPolePound_ComHitRate1[type][1];
            work->comHitRate[2] = totemPolePound_ComHitRate1[type][2];
            break;
        default:
            work->comLevel = 2;
            work->comHitRate[0] = totemPolePound_ComHitRate2[type][0];
            work->comHitRate[1] = totemPolePound_ComHitRate2[type][1];
            work->comHitRate[2] = totemPolePound_ComHitRate2[type][2];
            break;
    }
    work->comHoldRate = totemPolePound_ComHoldRate[work->comLevel];
    work->comReleaseRate = totemPolePound_ComReleaseRate[work->comLevel];
}

// Sets the speed of a jump.
void totemPolePound_JumpInit(TotemPlayerWork *work) {
    work->height = 0.0f;
    work->speed = totemPolePound_Jumps[work->character].speed;
    work->accel = totemPolePound_Jumps[work->character].accel;
    work->fallAccel = totemPolePound_Jumps[work->character].fallAccel;
    work->released = 0;
    work->comTimer = 0;
    work->comHold = 0;
}

// How far a player moves in this frame.
f32 totemPolePound_JumpStepGet(TotemPlayerWork *work) {
    f32 speed = work->speed;
    f32 rate;

    if (speed > 1.7f) {
        speed = MgFallTimeMax;
    }
    rate = (speed >= 0.0) ? -35.0f : 35.0f;
    return speed * speed * rate;
}

// Moves a player up or down.
void totemPolePound_JumpMove(TotemPlayerWork *work, f32 accel) {
    omObjData *obj = work->obj;
    f32 move = totemPolePound_JumpStepGet(work);

    obj->trans.y = move + obj->trans.y;
    work->height = move + work->height;
    work->speed = accel + work->speed;
}

// Height of a full jump.
f32 totemPolePound_MaxHeightGet(TotemPlayerWork *work) {
    f32 height;
    u32 i;

    totemPolePound_JumpInit(work);
    height = 0.0f;
    i = 0;
    while (TRUE) {
        height += totemPolePound_JumpStepGet(work);
        work->speed += work->accel;
        if (work->speed > 0.0) {
            break;
        }
        if (i >= 101) {
            height = 1.0f;
            break;
        } else {
            i++;
        }
    }
    return height;
}

// Height of the top of a pole.
f32 totemPolePound_PoleTopGet(TotemPlayerWork *work) {
    f32 y = PLAYER_POLE(work).obj->trans.y + 600.0;

    if (y < 0.0) {
        y = 0.0f;
    }
    return y;
}

// Angle of a pole.
f32 totemPolePound_PoleRotGet(TotemPlayerWork *work) {
    return PLAYER_POLE(work).obj->rot.y;
}

// Whether a player is on the pole.
s32 totemPolePound_LandCheck(TotemPlayerWork *work) {
    f32 y = work->obj->trans.y;

    if (y <= totemPolePound_PoleTopGet(work)) {
        return TRUE;
    }
    return FALSE;
}

// Whether the button was released on the way up.
s32 totemPolePound_ReleaseCheck(TotemPlayerWork *work) {
    s32 result = FALSE;

    if (work->released == 0 && !(PAD_HOLD(work->obj->work[1]) & A_BUTTON) && work->speed < 0.0) {
        work->released = 1;
        result = TRUE;
    }
    return result;
}

// Strength of a pound at this height.
s32 totemPolePound_PowerGet(TotemPlayerWork *work) {
    f32 rate = work->height * 100.0 / work->maxHeight;

    s32 result;

    if (totemPolePound_PowerHeights[work->character][2] < rate) {
        result = 2;
    } else if (totemPolePound_PowerHeights[work->character][1] < rate) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// Places the shadow of a player.
void totemPolePound_ShadowMain(TotemPlayerWork *work) {
    omObjData *obj = work->obj;
    f32 x;
    f32 y;
    f32 z;
    f32 rate;
    f32 scale;

    x = obj->trans.x;
    y = totemPolePound_PoleTopGet(work);
    z = obj->trans.z;
    if (obj->trans.y - y > 0.0) {
        rate = (obj->trans.y - y) / (work->maxHeight * 2.0);
        if (rate > 0.5) {
            rate = 0.5f;
        }
        scale = 1.0 - rate;
    } else {
        y -= 9.0;
        scale = 1.0f;
    }
    Hu3DModelPosSet(obj->model[1], x, y, z);
    Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
}

// Keeps the effect models on top of the pole.
void totemPolePound_EffectModelMain(TotemPlayerWork *work) {
    omObjData *obj = work->obj;
    f32 y = totemPolePound_PoleTopGet(work);
    u8 model;

    model = obj->model[7];
    if (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
        Hu3DModelPosSet(model, obj->trans.x, y, obj->trans.z);
    }
    model = obj->model[8];
    if (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
        Hu3DModelPosSet(model, obj->trans.x, y, obj->trans.z);
    }
}

// A pound drives the pole into the ground.
void totemPolePound_PoleHit(TotemPlayerWork *work) {
    PoleWork *pole = &PLAYER_POLE(work);
    s32 se;
    s32 frame;
    s32 effect;

    pole->hit = work->power + 1;
    pole->goalY = pole->obj->trans.y - totemPolePound_PoleStep[work->power];
    switch (work->power) {
        case 0:
            pole->speedY = totemPolePound_PoleSpeed0[work->character].speed;
            pole->accelY = totemPolePound_PoleSpeed0[work->character].accel;
            se = 0x284;
            frame = 16;
            effect = 1;
            break;
        case 1:
            pole->speedY = totemPolePound_PoleSpeed1[work->character].speed;
            pole->accelY = totemPolePound_PoleSpeed1[work->character].accel;
            se = 0x284;
            frame = 32;
            effect = 2;
            break;
        default:
            pole->speedY = totemPolePound_PoleSpeed2[work->character].speed;
            pole->accelY = totemPolePound_PoleSpeed2[work->character].accel;
            se = 0x284;
            frame = 48;
            effect = 3;
            break;
    }
    pole->power = work->power;
    pole->timer = 0;
    pole->state = POLE_SINK;
    HuAudFXPlay(se);
    HmfAnimFrameSet(pole->anim, frame);
    totemPolePound_EffectStart(pole->obj, effect, 2);
}

// Sets how fast a player stands up after a pound.
void totemPolePound_PoundMotionStart(TotemPlayerWork *work) {
    work->motionTime = 0.0f;
    work->motionSpeed = totemPolePound_PoundMotionSpeed[work->character][work->power];
}

// Whether the pole has stopped.
s32 totemPolePound_PoleStopCheck(TotemPlayerWork *work) {
    return PLAYER_POLE(work).state == 2;
}

// Whether the pole is all the way down.
s32 totemPolePound_PoleDownCheck(TotemPlayerWork *work) {
    return PLAYER_POLE(work).level >= 15;
}

// Whether a computer player pounds at this height.
s32 totemPolePound_ComHitCheck(TotemPlayerWork *work) {
    s32 power = totemPolePound_PowerGet(work);

    return rand8() < work->comHitRate[power];
}

// When a computer player jumps.
u16 totemPolePound_ComJump(TotemPlayerWork *work) {
    u16 key = 0;

    if (totemPolePound_Game.fps * 2 < ++work->comTimer || rand8() % 5 == 0) {
        work->comTimer = 0;
        key = A_BUTTON;
    }
    return key;
}

// When a computer player pounds.
u16 totemPolePound_ComPound(TotemPlayerWork *work) {
    u16 key = A_BUTTON;

    if (work->comHold != 0) {
        if (work->speed >= 0.0) {
            work->comHold = 0;
        }
    } else if (totemPolePound_ComHitCheck(work)) {
        key = Z_TRIG;
    } else {
        if (rand8() < work->comHoldRate && work->speed < 0.0) {
            work->comHold = 1;
        }
        if (rand8() < work->comReleaseRate) {
            if (work->comHold == 0) {
                key = 0;
            }
        }
    }
    return key;
}

// Buttons of a computer player.
void totemPolePound_ComMain(omObjData *obj) {
    TotemPlayerWork *work;
    u16 key;

    totemPolePound_PadClear(obj->work[1]);
    work = PLAYER_WORK(obj);
    key = 0;
    switch (work->state) {
        case TOTEM_MOTION:
            if (work->step != TOTEM_STEP_STAND_UP) {
                break;
            }
        case TOTEM_STAND:
            key = totemPolePound_ComJump(work);
            break;
        case TOTEM_JUMP:
            key = totemPolePound_ComPound(work);
            break;
    }
    if (key != 0) {
        PAD_HOLD(obj->work[1]) = key;
        PAD_PRESS(obj->work[1]) = key;
    }
}

// Jump and pound of a player.
void totemPolePound_PadMain(omObjData *obj) {
    u32 state = 0;
    TotemPlayerWork *work = PLAYER_WORK(obj);

    switch (work->state) {
        case TOTEM_MOTION:
            if (work->step != TOTEM_STEP_STAND_UP) {
                break;
            }
        case TOTEM_STAND:
            if (PAD_PRESS(obj->work[1]) & A_BUTTON) {
                totemPolePound_JumpInit(work);
                totemPolePound_SoundPlay(obj->work[1], 3);
                totemPolePound_MotionSet(obj, 1);
                state = TOTEM_JUMP;
            }
            break;
        case TOTEM_JUMP:
            if (PAD_PRESS(obj->work[1]) & Z_TRIG) {
                work->power = totemPolePound_PowerGet(work);
                work->speed = totemPolePound_Jumps[work->character].speed * 0.1f;
                totemPolePound_SoundPlay(obj->work[1], 10);
                totemPolePound_MotionSet(obj, 2);
                state = TOTEM_POUND;
            } else if (totemPolePound_ReleaseCheck(work)) {
                work->speed = totemPolePound_Jumps[work->character].speed * 0.2f;
            }
            break;
    }
    if (state != 0) {
        work->state = state;
    }
}

// A player starts to move.
u32 totemPolePound_PlayerWake(omObjData *obj) {
    totemPolePound_MotionSet(obj, 7);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    return TOTEM_RUMBLE;
}

// Makes the controller rumble once.
u32 totemPolePound_PlayerRumble(omObjData *obj) {
    totemPolePound_RumbleStart(obj->work[1], 2);
    return 0;
}

// A player comes up with the pole.
u32 totemPolePound_PlayerRise(omObjData *obj) {
    TotemPlayerWork *work = PLAYER_WORK(obj);

    obj->trans.y = totemPolePound_PoleTopGet(work);
    obj->rot.y = totemPolePound_PoleRotGet(work);
    return 0;
}

// A player gets ready.
u32 totemPolePound_PlayerReady(omObjData *obj) {
    TotemPlayerWork *work = PLAYER_WORK(obj);

    totemPolePound_MotionShift(obj, 0, 0, 30);
    work->step = TOTEM_STEP_READY;
    return TOTEM_MOTION;
}

// A player jumps.
u32 totemPolePound_PlayerJump(omObjData *obj) {
    u32 state = 0;
    TotemPlayerWork *work = PLAYER_WORK(obj);

    totemPolePound_JumpMove(work, work->accel);
    if (totemPolePound_LandCheck(work)) {
        obj->trans.y = totemPolePound_PoleTopGet(work);
        totemPolePound_SoundPlay(obj->work[1], 4);
        totemPolePound_MotionSet(obj, 4);
        work->step = TOTEM_STEP_LAND;
        state = TOTEM_MOTION;
    }
    return state;
}

// A player pounds.
u32 totemPolePound_PlayerPound(omObjData *obj) {

    u32 state = 0;
    TotemPlayerWork *work = PLAYER_WORK(obj);

    if (totemPolePound_MotionTimeGet(obj) > 26.0) {
        totemPolePound_JumpMove(work, work->fallAccel);
        if (totemPolePound_LandCheck(work)) {
            obj->trans.y = totemPolePound_PoleTopGet(work);
            totemPolePound_PoleHit(work);
            totemPolePound_EffectModelStart(obj, 7);
            totemPolePound_EffectModelStart(obj, 8);
            totemPolePound_SoundPlay(obj->work[1], 11);
            work->speed = totemPolePound_Jumps[work->character].speed * 0.6f;
            state = TOTEM_PUSH;
        }
    }
    return state;
}

// A player goes down with the pole.
u32 totemPolePound_PlayerPush(omObjData *obj) {

    u32 state = 0;
    TotemPlayerWork *work = PLAYER_WORK(obj);

    totemPolePound_EffectModelMain(work);
    totemPolePound_JumpMove(work, work->fallAccel);
    if (totemPolePound_LandCheck(work)) {
        obj->trans.y = totemPolePound_PoleTopGet(work);
        if (totemPolePound_PoleStopCheck(work)) {
            if (totemPolePound_PoleDownCheck(work)) {
                totemPolePound_WinnerAdd(work);
                HuAudFXPlay(0x285);
            }
            totemPolePound_PoundMotionStart(work);
            totemPolePound_MotionSet(obj, 3);
            work->step = TOTEM_STEP_POUND_END;
            state = TOTEM_MOTION;
        }
    }
    return state;
}

// Waits until a motion is over.
u32 totemPolePound_PlayerMotion(omObjData *obj) {
    u32 state = 0;
    TotemPlayerWork *work = PLAYER_WORK(obj);
    f32 time;
    f32 end;

    switch (work->step) {
        case TOTEM_STEP_READY:
            if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0) {
                totemPolePound_MotionSet(obj, 0);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                work->step = TOTEM_STEP_NONE;
                state = TOTEM_WAIT;
            }
            break;
        case TOTEM_STEP_LAND:
            if (totemPolePound_MotionTimeGet(obj) >= Hu3DModelMotionMaxTimeGet(obj->model[0])) {
                totemPolePound_MotionShift(obj, 0, 0, 20);
                work->step = TOTEM_STEP_STAND_UP;
            }
            break;
        case TOTEM_STEP_STAND_UP:
            if (Hu3DMotionShiftTimeGet(obj->model[0]) == -1.0) {
                totemPolePound_MotionSet(obj, 0);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                work->step = TOTEM_STEP_NONE;
                state = TOTEM_STAND;
            }
            break;
        case TOTEM_STEP_POUND_END:
            time = totemPolePound_MotionTimeGet(obj);
            end = Hu3DModelMotionMaxTimeGet(obj->model[0]);
            if (time >= end) {
                work->motionTime = 0.0f;
                work->motionSpeed = 0.0f;
                totemPolePound_MotionSet(obj, 0);
                Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                work->step = TOTEM_STEP_NONE;
                state = TOTEM_STAND;
            } else {
                work->motionTime += work->motionSpeed;
                if (work->motionTime > end) {
                    work->motionTime = end;
                }
                Hu3DMotionTimeSet(obj->model[0], work->motionTime);
            }
            break;
        default:
            state = TOTEM_STAND;
            break;
    }
    return state;
}

// A player has won or lost.
u32 totemPolePound_PlayerResult(omObjData *obj) {
    u32 motion;

    if (PLAYER_WORK(obj)->winner != 0) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[9], HU3D_ATTR_DISPOFF, 0);
        obj->model[0] = obj->model[9];
        CharVoicePlay(totemPolePound_VoiceFiles[gPlayers[obj->work[1]].character] | totemPolePound_WinVoice[totemPolePound_EndMotion[obj->work[1]].no]);
        motion = 5;
    } else {
        motion = 6;
    }
    totemPolePound_MotionSet(obj, motion);
    return TOTEM_WAIT;
}

// Calls the function of the state.
void totemPolePound_PlayerStateMain(omObjData *obj) {
    TotemPlayerWork *work = PLAYER_WORK(obj);
    u32 state;

    switch (work->state) {
        case TOTEM_WAKE:
            state = totemPolePound_PlayerWake(obj);
            break;
        case TOTEM_RUMBLE:
            state = totemPolePound_PlayerRumble(obj);
            break;
        case TOTEM_RISE:
            state = totemPolePound_PlayerRise(obj);
            break;
        case TOTEM_READY:
            state = totemPolePound_PlayerReady(obj);
            break;
        case TOTEM_JUMP:
            state = totemPolePound_PlayerJump(obj);
            break;
        case TOTEM_POUND:
            state = totemPolePound_PlayerPound(obj);
            break;
        case TOTEM_PUSH:
            state = totemPolePound_PlayerPush(obj);
            break;
        case TOTEM_MOTION:
            state = totemPolePound_PlayerMotion(obj);
            break;
        case TOTEM_RESULT:
            state = totemPolePound_PlayerResult(obj);
            break;
        default:
            state = 0;
            break;
    }
    if (state != 0) {
        work->state = state;
    }
    totemPolePound_ShadowMain(work);
}

// Moves a player.
void totemPolePound_PlayerMain(omObjData *obj) {
    if (totemPolePound_Game.done != 0) {
        totemPolePound_PadClear(obj->work[1]);
    } else if (PLAYER_WORK(obj)->isCom != 0) {
        totemPolePound_ComMain(obj);
    }
    totemPolePound_PadMain(obj);
    totemPolePound_PlayerStateMain(obj);
}

// Makes a player.
void totemPolePound_PlayerInit(omObjData *obj) {
    u32 no = obj->work[1];
    TotemPlayerWork *work = &totemPolePound_Players[no];
    u32 character = gPlayers[no].character;
    s32 dir = CharFileNoTbl[character].motionDir;
    s32 file = CharFileNoTbl[character].model[0];

    obj->model[0] = ModelRead3(dir | file, 0x6A9);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    MotionRead(obj, 0, dir | totemPolePound_PlayerMotions[character][0]);
    MotionRead(obj, 1, dir | totemPolePound_PlayerMotions[character][1]);
    MotionRead(obj, 2, dir | totemPolePound_PlayerMotions[character][2]);
    MotionRead(obj, 3, dir | totemPolePound_PlayerMotions[character][3]);
    MotionRead(obj, 4, dir | totemPolePound_PlayerMotions[character][4]);
    MotionRead(obj, 5, dir | totemPolePound_PlayerMotions[character][5]);
    MotionRead(obj, 6, dir | totemPolePound_PlayerMotions[character][6]);
    MotionRead(obj, 7, dir | totemPolePound_PlayerMotions[character][7]);
    totemPolePound_EndMotion[obj->work[1]].no = 1;
    dir = CharFileNoTbl[character].motionDir;
    file = CharFileNoTbl[character].model[1];
    obj->model[9] = ModelRead3(dir | file, 0x6A9);
    Hu3DModelRemakeStatic(obj->model[9]);
    Hu3DModelDynamicFree(obj->model[9]);
    Hu3DModelAttrChange(obj->model[9], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->model[1] = ModelRead(1, 0x4A9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    MODEL_ROT(obj, 1, 0.0f, 15.0f, 0.0f);
    obj->model[7] = ModelRead3(12, 0x8AD);
    HmfModelObjAttrSet(obj->model[7], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[7]);
    Hu3DModelDynamicFree(obj->model[7]);
    MODEL_ROT(obj, 7, 0.0f, 15.0f, 0.0f);
    obj->model[8] = ModelRead3(11, 0x8AD);
    HmfModelObjAttrSet(obj->model[8], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[8]);
    Hu3DModelDynamicFree(obj->model[8]);
    MODEL_ROT(obj, 8, 0.0f, 15.0f, 0.0f);
    work->state = TOTEM_NONE;
    work->character = character;
    work->winner = 0;
    work->maxHeight = totemPolePound_MaxHeightGet(work);
    work->step = TOTEM_STEP_NONE;
    work->unk2C = 0;
    work->motionTime = 0.0f;
    work->motionSpeed = 0.0f;
    work->obj = obj;
    if (gPlayers[no].flags & PLAYER_IS_CPU) {
        work->isCom = 1;
        work->comLevel = gPlayers[no].cpu_difficulty;
        totemPolePound_ComInit(work);
        work->comHold = 0;
        work->comTimer = 0;
    } else {
        work->isCom = 0;
    }
    obj->trans.x = totemPolePound_PlayerPos[no].x;
    obj->trans.y = totemPolePound_PlayerPos[no].y;
    obj->trans.z = totemPolePound_PlayerPos[no].z;
    totemPolePound_MotionSet(obj, 0);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    totemPolePound_PlayerSound[no][3] = character + 0x42;
    totemPolePound_PlayerSound[no][4] = character + 0x50;
    totemPolePound_PlayerSound[no][10] = character + 0x65;
    totemPolePound_PlayerSound[no][11] = character + 0x6C;
    totemPolePound_PadClear(no);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[7], 1);
    Hu3DModelCameraSet(obj->model[8], 1);
    obj->func = totemPolePound_PlayerMain;
}

// Makes the four players.
void totemPolePound_PlayerCreate(void) {
    MgActor *actor;
    omObjData *obj;
    u16 no;
    u32 i;

    for (i = 0; i < 4; i++) {
        no = totemPolePound_PlayerOrder[i];
        actor = &totemPolePound_Actors[no];
        obj = omAddObj(200, 10, 60, -1, totemPolePound_PlayerInit);
        obj->work[0] = no;
        obj->work[1] = i;
        actor->no = no;
        actor->obj = obj;
    }
}

// Sets the cameras.
void totemPolePound_CameraInit(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        CZoomM[i] = 2100.0f;
        CRotM[i].x = 350.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 280.0f;
        CenterM[i].z = 0.0f;
    }
}

// Moves the background with the camera.
void totemPolePound_BackgroundMain(omObjData *obj) {
    MgActor *back = &totemPolePound_Actors[4];
    f32 x = 0.0f;
    f32 y;
    f32 scale = 0.0f;
    f32 diffZ = CZoomM[0] - 3300.0f;
    f32 angle;

    scale += diffZ * -0.0004;
    y = x + ABS(diffZ) * -0.02;
    angle = CRotM[0].y;
    if (angle >= 180.0) {
        angle -= 360.0;
    }
    x += angle * (320.0 / 90.0);
    angle = CRotM[0].x - 350.0;
    if (angle < 0.0) {
        angle += 360.0;
    }
    if (angle >= 180.0) {
        angle -= 360.0;
    }
    y += angle * (240.0 / 90.0);
    SprScaleSet(back->sprite, 0, scale + 1.0, scale + 1.0);
    SprPosSet(back->sprite, 0, (s32)x + 160, (s32)y + 120);
}

// Makes the stage and the background.
void totemPolePound_StageInit(omObjData *obj) {
    MgActor *back = &totemPolePound_Actors[4];
    MgObjWork *work;

    totemPolePound_Anims[0] = espFileLoad(0x390000);
    back->sprite = SprCreate(1, 0);
    SprAttrReset(back->sprite, 0, -1);
    SprScaleSet(back->sprite, 0, 1.0f, 1.0f);
    SprAnimSet(back->sprite, 0, totemPolePound_Anims[0], 0);
    SprBankSet(back->sprite, 0, 0);
    SprAttrSet(back->sprite, 0, 0x500C);
    SprPosSet(back->sprite, 0, 160, 120);
    HuSprAnmModeSet(back->sprite, 0, HUSPR_ANM_STOP);
    SprPrioSet(back->sprite, 0, 0xFFF0);
    MgFloorObjs[MgFloorObjNum++] = obj;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgObjBoxSet(MgFloorObjs[0], 0.0f, -550.0f, -500.0f, 550.0f, 500.0f);
    obj->model[1] = ModelRead3(0x390001, 0x6A9);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    MODEL_ROT(obj, 1, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = totemPolePound_BackgroundMain;
}

// Makes the object of the stage.
void totemPolePound_StageCreate(void) {
    MgStageObjSet(MgFloorObjNum);
    totemPolePound_Actors[4].obj = omAddObj(10, 4, 0, -1, totemPolePound_StageInit);
}

// Shakes the camera.
void totemPolePound_CameraShake(TotemGame *game) {
    if (game->timer % totemPolePound_ShakeTimeX == 0) {
        if (CenterM[0].x < 0.0f) {
            CenterM[0].x = totemPolePound_ShakeWidthX + 0.0f;
        } else {
            CenterM[0].x = 0.0f - totemPolePound_ShakeWidthX;
        }
    }
    if (game->timer % totemPolePound_ShakeTimeY == 0) {
        if (CenterM[0].y < 280.0f) {
            CenterM[0].y = totemPolePound_ShakeWidthY + 280.0f;
        } else {
            CenterM[0].y = 280.0f - totemPolePound_ShakeWidthY;
        }
    }
}

// Moves the camera up with the poles.
void totemPolePound_CameraRise(void) {
    f32 diffY = CenterM[0].y - 500.0f;
    f32 diffZ = CZoomM[0] - 3300.0f;

    if (ABS_OVER(diffY, 1.0f)) {
        CenterM[0].y -= diffY * 0.15;
    } else {
        CenterM[0].y = 500.0f;
    }
    if (ABS_OVER(diffZ, 1.0f)) {
        CZoomM[0] -= diffZ * 0.15;
    } else {
        CZoomM[0] = 3300.0f;
    }
}

// Camera of the game, follows the highest pole.
void totemPolePound_CameraPlay(TotemGame *game) {
    f32 top = 0.0f;
    PoleWork *pole = totemPolePound_Poles;
    f32 diffY;
    f32 diffZ;
    u32 i;

    for (i = 0; i < 4; i++, pole++) {
        if (top < pole->obj->trans.y - 0.0 + 600.0) {
            top = pole->obj->trans.y - 0.0 + 600.0;
        }
    }
    top = 600.0 - top;
    diffY = CenterM[0].y - (500.0 - top * 200.0 / 600.0);
    diffZ = CZoomM[0] - (3300.0 - top * 1200.0 / 600.0);
    if (ABS_OVER(diffY, 20.0f)) {
        CenterM[0].y -= diffY * 0.07;
    }
    if (ABS_OVER(diffZ, 20.0f)) {
        CZoomM[0] -= diffZ * 0.07;
    }
}

// Moves the camera to the winner.
void totemPolePound_CameraWinner(TotemGame *game) {
    TotemPlayerWork *work;
    f32 diffX;
    f32 diffY;
    f32 diffZ;

    if (game->winnerNum != 0) {
        work = &totemPolePound_Players[game->winner[0]];
        diffX = CenterM[0].x - work->obj->trans.x;
        diffY = CenterM[0].y - work->obj->trans.y - 30.0;
        diffZ = CZoomM[0] - 700.0f;
        if (ABS_OVER(diffX, 20.0f)) {
            CenterM[0].x -= diffX * 0.07;
        }
        if (ABS_OVER(diffY, 50.0f)) {
            CenterM[0].y -= diffY * 0.07;
        }
        if (ABS_OVER(diffZ, 100.0f)) {
            CZoomM[0] -= diffZ * 0.07;
        }
    }
}

// Gives the second camera the view of the first.
void totemPolePound_CameraCopy(void) {
    CZoomM[1] = CZoomM[0];
    CenterM[1].x = CenterM[0].x;
    CenterM[1].y = CenterM[0].y;
    CenterM[1].z = CenterM[0].z;
    CRotM[1].x = CRotM[0].x;
    CRotM[1].y = CRotM[0].y;
    CRotM[1].z = CRotM[0].z;
}

// Sets the state of all poles.
void totemPolePound_PoleStateSet(u32 state) {
    PoleWork *pole;
    u32 i;

    if (state < POLE_STATE_MAX) {
        pole = totemPolePound_Poles;
        for (i = 0; i < 4; i++, pole++) {
            pole->state = state;
        }
    }
}

// Sets the state of all players.
void totemPolePound_PlayerStateSet(u32 state) {
    TotemPlayerWork *work;
    u32 i;

    if (state < TOTEM_STATE_MAX) {
        work = totemPolePound_Players;
        for (i = 0; i < 4; i++, work++) {
            work->state = state;
        }
    }
}

// Whether all poles have stopped.
s32 totemPolePound_PolesStopCheck(void) {
    s32 result = TRUE;
    PoleWork *pole = totemPolePound_Poles;
    u32 i;

    for (i = 0; i < 4; i++, pole++) {
        if (pole->state != POLE_STOP) {
            result = FALSE;
            break;
        }
    }
    return result;
}

// Whether all players are in a state.
s32 totemPolePound_PlayersStateCheck(u32 state) {
    s32 result = TRUE;
    TotemPlayerWork *work = totemPolePound_Players;
    u32 i;

    for (i = 0; i < 4; i++, work++) {
        if (work->state != state) {
            result = FALSE;
            break;
        }
    }
    return result;
}

// Chooses one of several winners by chance.
void totemPolePound_WinnerShuffle(TotemGame *game) {
    u32 a;
    u32 b;
    u32 temp;
    u32 i;

    for (i = 0; i < 30; i++) {
        a = rand8() * game->winnerNum >> 8;
        b = rand8() * game->winnerNum >> 8;
        temp = game->winner[a];
        game->winner[a] = game->winner[b];
        game->winner[b] = temp;
    }
}

// Music and rumble of the ground.
u32 totemPolePound_GameStart(TotemGame *game) {
    u32 state;

    if (totemPolePound_IsIntroSoundOn == 0) {
        HuAudFXPlay(0x4B0);
        PlayMusic(0x1D);
        totemPolePound_IsIntroSoundOn = 1;
    }
    if (game->fps * 1.5 < ++game->timer) {
        game->timer = 0;
        HuAudFXPlay(0x283);
        state = TOTEM_GAME_SHAKE;
    } else {
        state = 0;
    }
    return state;
}

// The ground shakes.
u32 totemPolePound_GameShake(TotemGame *game) {
    if (game->fps * 2.5 < ++game->timer) {
        game->timer = 0;
        totemPolePound_PoleStateSet(POLE_RISE);
        totemPolePound_PlayerStateSet(TOTEM_RISE);
        totemPolePound_CameraInit();
        HuAudFXPlay(0x286);
        return TOTEM_GAME_RISE;
    }
    if (game->timer == game->fps * 0.5) {
        totemPolePound_PlayerStateSet(TOTEM_WAKE);
    }
    totemPolePound_CameraShake(game);
    return 0;
}

// The poles come out of the ground.
u32 totemPolePound_GameRise(TotemGame *game) {
    u32 state;

    totemPolePound_CameraRise();
    state = 0;
    if (CZoomM[0] == 3300.0f && CenterM[0].y == 500.0f && totemPolePound_PolesStopCheck()) {
        HuAudFXStopAll();
        state = TOTEM_GAME_READY;
        HuAudFXPlay(0x287);
    }
    return state;
}

// The players get ready.
u32 totemPolePound_GameReady(TotemGame *game) {
    u32 state = 0;

    if (game->fps * 0.5 < ++game->timer) {
        if (totemPolePound_PlayersStateCheck(TOTEM_WAIT)) {
            game->timer = 0;
            GMesCreate(GMES_MES_START_A);
            state = TOTEM_GAME_MESSAGE;
        }
    } else if (game->timer == game->fps * 0.2) {
        totemPolePound_PlayerStateSet(TOTEM_READY);
    }
    return state;
}

// Waits for the start message.
u32 totemPolePound_GameMessage(TotemGame *game) {
    if (GMesStatGet() == 0) {
        GMesCreate(GMES_MES_TIMER, game->time, 160, 28);
        totemPolePound_PlayerStateSet(TOTEM_STAND);
        return TOTEM_GAME_PLAY;
    }
    return 0;
}

// Timer and end of the game.
u32 totemPolePound_GamePlay(TotemGame *game) {
    u32 state = 0;

    if (game->winnerNum != 0) {
        game->timer = 0;
        if (game->winnerNum != 1) {
            totemPolePound_WinnerShuffle(game);
        }
        totemPolePound_Players[game->winner[0]].winner = 1;
        GMesTimerEnd();
        GMesCreate(GMES_MES_FINISH_A);
        HuAudSeqFadeOut(40);
        game->done = 1;
        state = TOTEM_GAME_FINISH;
    } else if (++game->timer > game->fps) {
        game->timer = 0;
        game->time--;
        GMesTimerValueSet(game->time);
        if (game->time == 0) {
            game->done = 1;
            GMesTimerEnd();
            _CheckFlag(FLAG_COASTER);
            GMesCreate(GMES_MES_FINISH_A);
            HuAudSeqFadeOut(40);
            state = TOTEM_GAME_FINISH;
        }
    }
    totemPolePound_CameraPlay(game);
    return state;
}

// Names the winner and gives the coins.
u32 totemPolePound_GameFinish(TotemGame *game) {
    TotemPlayerWork *work;
    u32 state = 0;

    if (GMesStatGet() == 0 && totemPolePound_PlayersStateCheck(TOTEM_STAND)) {
        if (_CheckFlag(FLAG_COASTER)) {
            if (game->winnerNum != 0) {
                work = &totemPolePound_Players[game->winner[0]];
                gPlayers[work->obj->work[1]].coins_mg_bonus = 10;
            }
            state = TOTEM_GAME_EXIT;
        } else {
            if (game->winnerNum != 0) {
                work = &totemPolePound_Players[game->winner[0]];
                GMesCreate(GMES_MES_WINNER, work->character);
                PlayMusic(0x51);
                totemPolePound_HasWinner = 1;
                gPlayers[work->obj->work[1]].coins_mg_bonus = 10;
            } else {
                GMesCreate(GMES_MES_DRAW);
                PlayMusic(0x57);
                totemPolePound_HasWinner = 0;
            }
            totemPolePound_PlayerStateSet(TOTEM_RESULT);
            state = TOTEM_GAME_RESULT;
        }
    }
    return state;
}

// Shows the winner for a while.
u32 totemPolePound_GameResult(TotemGame *game) {
    u32 state;

    if (_CheckFlag(FLAG_COASTER)) {
        if (++game->timer > game->fps) {
            state = TOTEM_GAME_EXIT;
            game->timer = 0;
        } else {
            state = 0;
        }
    } else {
        // Unused in the game: both branches are the same. The ROM has the test and the code twice.
        if (totemPolePound_HasWinner == 0) {
            if (game->fps * 4 < ++game->timer) {
                game->timer = 0;
                state = TOTEM_GAME_EXIT;
            } else {
                state = 0;
            }
        } else {
            if (game->fps * 4 < ++game->timer) {
                game->timer = 0;
                state = TOTEM_GAME_EXIT;
            } else {
                state = 0;
            }
        }
        totemPolePound_CameraWinner(game);
    }
    return state;
}

// Leaves the minigame.
void totemPolePound_GameExit(omObjData *obj) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Waits until the picture is dark.
void totemPolePound_FadeOutWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = totemPolePound_GameExit;
    }
}

// Leaves the game when it is stopped from the pause menu.
void totemPolePound_ExitRequestCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        InitFadeOut(0, 20);
        obj->func = totemPolePound_FadeOutWait;
        HuAudSeqFadeOut(40);
        HuAudFXFadeOutAll(40);
    }
}

// Calls the function of the phase.
void totemPolePound_GameMain(omObjData *obj) {
    TotemGame *game = &totemPolePound_Game;
    u32 state;

    switch (totemPolePound_Phase) {
        case TOTEM_GAME_START:
            state = totemPolePound_GameStart(game);
            break;
        case TOTEM_GAME_SHAKE:
            state = totemPolePound_GameShake(game);
            break;
        case TOTEM_GAME_RISE:
            state = totemPolePound_GameRise(game);
            break;
        case TOTEM_GAME_READY:
            state = totemPolePound_GameReady(game);
            break;
        case TOTEM_GAME_MESSAGE:
            state = totemPolePound_GameMessage(game);
            break;
        case TOTEM_GAME_PLAY:
            state = totemPolePound_GamePlay(game);
            break;
        case TOTEM_GAME_FINISH:
            state = totemPolePound_GameFinish(game);
            break;
        case TOTEM_GAME_RESULT:
            state = totemPolePound_GameResult(game);
            break;
        case TOTEM_GAME_EXIT:
            InitFadeOut(0, 20);
            obj->func = totemPolePound_FadeOutWait;
            state = TOTEM_GAME_LEAVING;
            break;
        default:
            state = 0;
            break;
    }
    if (state != 0) {
        totemPolePound_Phase = state;
    }
    totemPolePound_CameraCopy();
}

// Makes the objects and clears the state.
void totemPolePound_GameInit(omObjData *obj) {
    TotemGame *game;

    totemPolePound_ActorClear();
    totemPolePound_AnimClear();
    memset(&totemPolePound_Game, 0, sizeof(TotemGame));
    // These clear 16 poles and 16 players, but there are only four of each. What lies behind them is cleared too.
    memset(totemPolePound_Poles, 0, sizeof(PoleWork) * 16);
    memset(totemPolePound_Players, 0, sizeof(TotemPlayerWork) * 16);
    memset(totemPolePound_PlayerSound, 0, sizeof(s16) * 14 * 4);
    totemPolePound_StageCreate();
    totemPolePound_EffectCreate();
    totemPolePound_PoleCreate();
    totemPolePound_PlayerCreate();
    game = &totemPolePound_Game;
    game->fps = 30;
    game->time = 30;
    game->timer = 0;
    game->done = 0;
    game->winnerNum = 0;
    totemPolePound_Phase = TOTEM_GAME_START;
    InitFadeIn(0, 16);
    obj->func = totemPolePound_GameMain;
    totemPolePound_CameraInit();
}

const s16 totemPolePound_StartText[] = { 0x8260, 0x8261, 0x8262, 0 };

// Makes the cameras and the main objects.
void totemPolePound_CameraCreate(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    HmfSprInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, -20.0f, 64.0f, 99.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 22.386f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(1, 22.386f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(1000, 0, 0, -1, totemPolePound_GameInit);
    omAddObj(1000, 0, 0, -1, totemPolePound_ExitRequestCheck);
    GMesPreload(totemPolePound_StartText, 0);
    GMesPreload(totemPolePound_StartText, 1);
}
