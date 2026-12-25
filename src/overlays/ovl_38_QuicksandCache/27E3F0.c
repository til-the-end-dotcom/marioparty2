/*
 * The arena of Quicksand Cache: the three rings, the floor and the round wall, and the coin counters at the edge of the
 * screen.
 */
#include "common.h"
#include "game/mgobj.h"
#include "game/mgactor.h"
#include "game/hmfman.h"
#include "game/mgplayer.h"
#include "game/esprite.h"
#include "game/sprite.h"
#include "math.h"
#include "game/quicksand_cache.h"
#include "libfuncs.h"

typedef struct SprPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} SprPos;

/* coin counter of a player at the edge of the screen */
typedef struct CoinCounter {
    /* 0x00 */ u16 coins;
    /* 0x02 */ u16 shown;
    /* 0x04 */ u16 state;
    /* 0x08 */ f32 angle;
} CoinCounter; // sizeof 0xC

extern MgActor quicksandCache_Actors[]; // list of actors
extern s16 quicksandCache_Anims[]; // pictures of the sprites
extern s8 quicksandCache_phase;
extern s8 quicksandCache_DemoSinkF; // is the figure of the start under the sand
extern s8 quicksandCache_RingStartF; // did the sand start to turn
extern s16 quicksandCache_RingSe; // sound of the turning rings
extern CoinCounter quicksandCache_CoinCounters[]; // counters of the players
extern omObjData *quicksandCache_centerPlayer;

const f32 quicksandCache_RingScrollSpeed[3] = { 0.5f, 0.7f, 0.8f };
const f32 quicksandCache_RingSpeedMax[3] = { 2.0f, 4.0f, 7.0f };

void quicksandCache_CoinCounterInit(omObjData *obj);
void quicksandCache_RingMain(omObjData *obj);
void quicksandCache_RingInit(omObjData *obj);
void quicksandCache_FloorInit(omObjData *obj);
void quicksandCache_WallInit(omObjData *obj);
void quicksandCache_CoinCounterMain(omObjData *obj);
void quicksandCache_CoinCounterCreate(void);

// Turns the three rings and scrolls their sand.
void quicksandCache_RingMain(omObjData *obj) {
    SandRingWork *work = obj->data;
    f32 speed;
    s8 i;

    Hu3DModelObjTexScrollSet(obj->model[2], 0.0f, -work->scroll[0], 64, 64, "178-m175_01_2", 0);
    Hu3DModelObjTexScrollSet(obj->model[3], 0.0f, -work->scroll[1], 64, 64, "178-m175_02_1_1", 0);
    Hu3DModelObjTexScrollSet(obj->model[4], 0.0f, -work->scroll[2], 64, 64, "178-m175_03_1_1", 0);
    if (quicksandCache_RingStartF == 0 && quicksandCache_DemoSinkF == 1) {
        quicksandCache_RingSe = HuAudFXPlayPlayerChecked(0x2FB, ((MgPlayerData *)quicksandCache_centerPlayer->data)->playerNo);
        quicksandCache_RingStartF = 1;
    }
    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    for (i = 0; i < 3; i++) {
        work->scroll[i] += quicksandCache_RingScrollSpeed[i];
        if (work->scroll[i] > 32.0f) {
            work->scroll[i] -= 32.0f;
        }
    }
    for (i = 0; i < 3; i++) {
        if (quicksandCache_phase >= PHASE_PLAY) {
            work->speed[i] -= quicksandCache_RingSpeedMax[i] * work->input / 15.0f;
        }
        work->speed[i] *= 0.98f;
        if (work->speed[i] < -quicksandCache_RingSpeedMax[i]) {
            work->speed[i] = -quicksandCache_RingSpeedMax[i];
        } else if (work->speed[i] > quicksandCache_RingSpeedMax[i]) {
            work->speed[i] = quicksandCache_RingSpeedMax[i];
        }
        work->angle[i] += work->speed[i];
        if (work->angle[i] >= 360.0f) {
            work->angle[i] -= 360.0f;
        } else if (work->angle[i] < 0.0f) {
            work->angle[i] += 360.0f;
        }
    }
    if (quicksandCache_DemoSinkF == 1) {
        speed = (work->speed[2] / quicksandCache_RingSpeedMax[2] > 0.0f) ? work->speed[2] / quicksandCache_RingSpeedMax[2] : -work->speed[2] / quicksandCache_RingSpeedMax[2];
        HuAudFXPitchSet(quicksandCache_RingSe, (s16)(speed * 600.0f));
        HuAudFXVolSet(quicksandCache_RingSe, speed * 127.0f);
    }
    Hu3DModelRotSet(obj->model[2], 0.0f, work->angle[0], 0.0f);
    Hu3DModelRotSet(obj->model[3], 0.0f, work->angle[1], 0.0f);
    Hu3DModelRotSet(obj->model[4], 0.0f, work->angle[2], 0.0f);
}

// Loads the rings.
void quicksandCache_RingInit(omObjData *obj) {
    SandRingWork *work;
    s8 i;

    work = obj->data = HuMemAllocTag(sizeof(SandRingWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(SandRingWork));
    for (i = 0; i < 3; i++) {
        work->angle[i] = 0.0f;
        work->scroll[i] = 0.0f;
        work->speed[i] = 0.0f;
    }
    work->input = 0.0f;
    obj->model[0] = -1;
    obj->model[1] = ModelRead3(0x480001, 0x2B9);
    obj->model[2] = ModelRead3(0x480002, 0x202B9);
    obj->model[3] = ModelRead3(0x480003, 0x202B9);
    obj->model[4] = ModelRead3(0x480004, 0x202B9);
    obj->model[5] = ModelRead3(0x480005, 0x2B9);
    Hu3DModelVtxBufferCopy(obj->model[2]);
    Hu3DModelVtxBufferCopy(obj->model[3]);
    Hu3DModelVtxBufferCopy(obj->model[4]);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], 0.0f, 0.0f, 0.0f);
    obj->func = quicksandCache_RingMain;
}

// Loads the arena.
void quicksandCache_FloorInit(omObjData *obj) {
    MgObjWork *work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);

    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 0;
    obj->model[0] = ModelRead(0x480000, 0x202B9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    MgFloorTiltScaleSet(obj, 1.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->func = NULL;
}

// Creates the round wall that keeps the players in the arena.
void quicksandCache_WallInit(omObjData *obj) {
    MgObjWork *work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);

    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    work->no = 1;
    obj->model[0] = -1;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    MgFloorTiltScaleSet(obj, 1.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    MgObjCircleInSet(obj, 0.0f, 700.0f);
    obj->func = NULL;
}

// Clears the actor list.
void quicksandCache_ActorInit(void) {
    MgActor *actor = quicksandCache_Actors;
    u32 i;

    for (i = 0; i < 20; i++, actor++) {
        actor->obj = NULL;
        actor->sprite = 0;
        actor->x = 0.0f;
        actor->y = 0.0f;
        actor->z = 0.0f;
        actor->unk14 = 0.0f;
        actor->unk18 = 0.0f;
        actor->unk1C = 0.0f;
        actor->unk20 = 0;
        actor->unk22 = 0;
        actor->unk24 = 0;
        actor->unk26 = 0;
        actor->unk28 = 0;
        actor->unk2A = 0;
        actor->comF = 0;
        actor->no = 0;
        actor->workS[0] = 0;
        actor->workS[1] = 0;
        actor->workS[2] = 0;
        actor->workS[3] = 0;
        actor->workF[0] = 0.0f;
        actor->workF[1] = 0.0f;
        actor->workF[2] = 0.0f;
        actor->workF[3] = 0.0f;
    }
}

// Clears the list of pictures.
void quicksandCache_AnimInit(void) {
    s16 *anim = quicksandCache_Anims;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}

// Adds a picture to a sprite group.
void quicksandCache_SpriteAdd(MgActor *actor, s16 no, u16 anim, u16 x, u16 y) {
    quicksandCache_Anims[(u16)(no + 10)] = anim;
    SprAnimSet(actor->sprite, no, anim, 0);
    SprAttrSet(actor->sprite, no, HUSPR_ATTR_XLU);
    SprPosSet(actor->sprite, no, x, y);
    SprPrioSet(actor->sprite, no, 0xFFF4);
}

/* counts the shown coins of each player up or down, one a frame */
void quicksandCache_CoinCounterMain(omObjData *obj) {
    MgActor *actor = quicksandCache_Actors;
    CoinCounter *counter;
    f32 scale;
    u16 coins;
    u16 digit;
    s16 no;
    s16 hasHundred;
    s16 i;

    for (i = 0; i < 4; i++) {
        counter = &quicksandCache_CoinCounters[i];
        counter->coins = gPlayers[i].coins_mg;
        switch (counter->state) {
        case 0:
            if (counter->shown != counter->coins) {
                if (counter->shown < counter->coins) {
                    coins = counter->shown + 1;
                } else {
                    coins = counter->shown - 1;
                }
                hasHundred = 0;
                no = i * 3 + 12;
                digit = coins / 100;
                if (digit != 0) {
                    SprBankSet(actor->sprite, no++, (s16)digit);
                    hasHundred = 1;
                } else {
                    SprAttrSet(actor->sprite, no + 2, HUSPR_ATTR_DISPOFF);
                }
                if ((digit = coins % 100 / 10) != 0 || hasHundred != 0) {
                    SprBankSet(actor->sprite, no++, (s16)digit);
                } else {
                    SprAttrSet(actor->sprite, no + 1, HUSPR_ATTR_DISPOFF);
                }
                digit = coins % 10;
                SprBankSet(actor->sprite, no, (s16)digit);
                SprAttrReset(actor->sprite, no, HUSPR_ATTR_DISPOFF);
                counter->shown = coins;
                counter->state = 1;
            }
            break;
        case 1:
            no = i + 4;
            counter->angle += 40.0f;
            if (counter->angle > 180.0f) {
                counter->angle = 0.0f;
                counter->state = 0;
            }
            scale = sind(counter->angle) + 1.0;
            SprScaleSet(actor->sprite, no, scale, scale);
            break;
        }
    }
}

const s32 quicksandCache_FaceFile[6] = { 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D };
const SprPos quicksandCache_FacePos[4] = { { 60, 24 }, { 260, 24 }, { 60, 204 }, { 260, 204 } };
const SprPos quicksandCache_CounterXPos[4] = { { 40, 36 }, { 240, 36 }, { 40, 216 }, { 240, 216 } };
const SprPos quicksandCache_CounterCoinPos[4] = { { 52, 36 }, { 252, 36 }, { 52, 216 }, { 252, 216 } };
const SprPos quicksandCache_CounterNumPos[4] = { { 64, 36 }, { 264, 36 }, { 64, 216 }, { 264, 216 } };
const s8 quicksandCache_CounterOrder[4] = { 0, 1, 2, 3 };

// Creates the coin display.
void quicksandCache_CoinCounterInit(omObjData *obj) {
    MgActor *actor = quicksandCache_Actors;
    s16 anim;
    s16 no;
    s16 i;

    quicksandCache_ActorInit();
    no = 0;
    quicksandCache_AnimInit();
    memset(quicksandCache_CoinCounters, 0, sizeof(CoinCounter) * 4);
    actor->sprite = SprCreate(24, 0);
    for (i = 0; i < 4; i++, no++) {
        anim = espFileLoad(quicksandCache_FaceFile[gPlayers[i].character]);
        quicksandCache_SpriteAdd(actor, no, anim, quicksandCache_FacePos[quicksandCache_CounterOrder[i]].x, quicksandCache_FacePos[quicksandCache_CounterOrder[i]].y);
    }
    anim = espFileLoad(0x480006);
    for (i = 0; i < 4; i++, no++) {
        quicksandCache_SpriteAdd(actor, no, anim, quicksandCache_CounterXPos[quicksandCache_CounterOrder[i]].x, quicksandCache_CounterXPos[quicksandCache_CounterOrder[i]].y);
    }
    anim = espFileLoad(0x170010);
    for (i = 0; i < 4; i++, no++) {
        quicksandCache_SpriteAdd(actor, no, anim, quicksandCache_CounterCoinPos[quicksandCache_CounterOrder[i]].x, quicksandCache_CounterCoinPos[quicksandCache_CounterOrder[i]].y);
    }
    anim = espFileLoad(0x43);
    for (i = 0; i < 4; i++) {
        quicksandCache_SpriteAdd(actor, no++, anim, quicksandCache_CounterNumPos[quicksandCache_CounterOrder[i]].x, quicksandCache_CounterNumPos[quicksandCache_CounterOrder[i]].y);
        quicksandCache_SpriteAdd(actor, no, anim, quicksandCache_CounterNumPos[quicksandCache_CounterOrder[i]].x + 12, quicksandCache_CounterNumPos[quicksandCache_CounterOrder[i]].y);
        SprAttrSet(actor->sprite, no++, HUSPR_ATTR_DISPOFF);
        quicksandCache_SpriteAdd(actor, no, anim, quicksandCache_CounterNumPos[quicksandCache_CounterOrder[i]].x + 24, quicksandCache_CounterNumPos[quicksandCache_CounterOrder[i]].y);
        SprAttrSet(actor->sprite, no++, HUSPR_ATTR_DISPOFF);
    }
    obj->func = quicksandCache_CoinCounterMain;
}

// Creates the object of the coin display.
void quicksandCache_CoinCounterCreate(void) {
    omAddObj(25, 0, 0, -1, quicksandCache_CoinCounterInit);
}
