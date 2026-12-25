/*
 * Mallet-Go-Round, helpers: leaving the game early, taking and throwing the hammer, the shadow, the
 * stick, random numbers and the sprites.
 */
#include "common.h"
#include "enums.h"
#include "game/mgplayer_defs.h"
#include "game/mgplayer.h"
#include "types.h"
#include "game/careffect.h"
#include "game/gamemes.h"
#include "game/mgitem.h"
#include "overlays/ovl_06.h"
#include "game/effect.h"
#include "libfuncs.h"

extern s8 malletGoRound_isExitStarted; // the overlay is left early

extern s8 malletGoRound_stickXs[8]; // last eight x values of the stick
extern s8 malletGoRound_stickYs[8]; // last eight y values of the stick
extern s8 malletGoRound_stickNo; // next entry in stickXs and stickYs

extern s32 malletGoRound_randSeed; // seed of the random numbers

s32 malletGoRound_HammerRelease(omObjData *obj, omObjData *other);
void malletGoRound_ExitCheck(omObjData *obj);
s32 malletGoRound_HammerGrab(omObjData *obj, omObjData *other);

s32 malletGoRound_RandStep(u32 seed);

// Waits for the end and starts the fade.
void malletGoRound_ExitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        if (malletGoRound_isExitStarted == 0) {
            InitFadeOut(0, 20);
            malletGoRound_isExitStarted = 1;
        } else if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(40);
            GMesGlyphKill();
            omOvlReturnEx(1);
        }
    }
}

// A player takes the hammer.
s32 malletGoRound_HammerGrab(omObjData *obj, omObjData *other) {
    MgPlayerData *work = obj->data;
    MgItemWork *otherWork = other->data;

    if (!(otherWork->flags & MG_ITEM_CARRY)) {
        return FALSE;
    }
    if (otherWork->flags & MG_ITEM_HELD) {
        return FALSE;
    }
    if (work->stateFlags & MG_PLAYER_HOLD) {
        return FALSE;
    }
    work->stateFlags |= MG_PLAYER_HOLD;
    otherWork->flags |= MG_ITEM_HELD;
    work->holdObj = other;
    Hu3DModelHookSet(other->model[0], obj->model[0], "item_hook");
    Hu3DModelAttrChange(other->model[0], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    work->speedScale = otherWork->holdSpeedScale;
    return TRUE;
}

// A player lets the hammer go.
s32 malletGoRound_HammerRelease(omObjData *obj, omObjData *other) {
    MgPlayerData *data = obj->data;
    MgItemWork *otherData = other->data;

    if (!(otherData->flags & MG_ITEM_CARRY)) {
        return FALSE;
    }
    data->stateFlags &= ~MG_PLAYER_HOLD;
    otherData->flags &= ~MG_ITEM_HELD;
    data->holdObj = NULL;
    Hu3DModelAttrChange(other->model[0], HU3D_ATTR_HOOK, 0);
    return TRUE;
}

// Keeps the shadow under a player.
void malletGoRound_ShadowUpdate(omObjData *obj) {
    f32 size = 0.4f - obj->trans.y * 0.0015f;

    Hu3DModelScaleSet(obj->model[1], size, 0.0f, size);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.4f, obj->trans.z);
}

/* direction of the control stick averaged over eight frames, or -1 when it is near the centre */
f32 malletGoRound_StickDirGet(void) {
    s8 port = ((MgPlayerData *)MgPlayerObjs[0]->data)->padNo;
    s8 y = HuPadStkY[port];
    s8 x = HuPadStkX[port];
    f32 sumX;
    f32 sumY;
    f32 direction;
    s16 i;

    if (x > 60) {
        x = 60;
    }
    if (y > 60) {
        y = 60;
    }
    if (x < -60) {
        x = -60;
    }
    if (y < -60) {
        y = -60;
    }
    malletGoRound_stickXs[malletGoRound_stickNo] = (f32)x;
    malletGoRound_stickYs[malletGoRound_stickNo] = (f32)y;
    malletGoRound_stickNo = (malletGoRound_stickNo + 1) & 7;
    sumX = 0.0f;
    sumY = 0.0f;
    for (i = 0; i < 8; i++) {
        sumX += malletGoRound_stickXs[i];
        sumY += malletGoRound_stickYs[i];
    }
    sumX /= 8.0f;
    sumY /= 8.0f;
    if (sumX * sumX + sumY * sumY > 100.0f) {
        direction = atan2df(sumX, -sumY) + 180.0f;
    } else {
        direction = -1.0f;
    }
    return direction;
}

// One step of the random numbers.
s32 malletGoRound_RandStep(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= guRandom();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

// Next random number.
void malletGoRound_RandNext(void) {
    malletGoRound_randSeed = malletGoRound_RandStep(malletGoRound_randSeed);
}

// Loads a picture and makes a sprite model of it.
u16 malletGoRound_SpriteLoad(s32 file, s32 attr, u8 flags) {
    u16 model;
    void *data;

    data = DataRead(file);
    model = HmfSprModelCreate(data, attr, flags);
    HuMemMemoryFreePerm(data);
    return model;
}
