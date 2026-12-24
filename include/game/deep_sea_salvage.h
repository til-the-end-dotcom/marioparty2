#ifndef _GAME_DEEP_SEA_SALVAGE_H
#define _GAME_DEEP_SEA_SALVAGE_H

#include "ultra64.h"
#include "game/object.h"

#define TREASURE_NUM 20
#define EFFECT_NUM 64

#define TREASURE_COIN 0
#define TREASURE_BAG 1
#define TREASURE_MINE 2

/* the work bytes of an object hold a pointer to its own work data */
#define GET_WORK(obj, type) (*(type **)(obj)->work)

typedef struct DiverWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec vel;
    /* 0x18 */ f32 motionSpeed;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 idleTimer;
    /* 0x20 */ s16 timer;
    /* 0x22 */ s16 bubbleTimer;
    /* 0x24 */ s16 playerNo;
    /* 0x26 */ s16 target;
    /* 0x28 */ s16 hitTimer;
    /* 0x2A */ s16 flashTimer;
} DiverWork; // sizeof 0x2C

/* a coin, a bag or a mine that sinks to the ground */
typedef struct TreasureWork {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 taken;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 type;
    /* 0x08 */ s16 lane; // quarter of the picture that it falls into
    /* 0x0A */ s16 sprite;
    /* 0x0C */ f32 targetX;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
    /* 0x28 */ Vec scale;
    /* 0x34 */ s16 timer;
    /* 0x38 */ f32 floorY;
} TreasureWork; // sizeof 0x3C

/* a bubble or a splash */
typedef struct SalvageEffect {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 type;
    /* 0x04 */ s16 group;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ Vec pos;
    /* 0x14 */ f32 scaleX;
    /* 0x18 */ f32 scaleY;
    /* 0x1C */ s16 work[4];
    /* 0x24 */ s16 unk24[4];
} SalvageEffect; // sizeof 0x2C

void deepSeaSalvage_CameraInit(void);
void deepSeaSalvage_WorkInit(void);
void deepSeaSalvage_WorkFree(void);
u32 deepSeaSalvage_Rand(void);
u16 deepSeaSalvage_RandMax(u16 range);
void deepSeaSalvage_LimitPos(f32 *x, f32 *y, f32 *z);
s16 deepSeaSalvage_HitRocks(f32 *x, f32 *y, s16 radius, s16 isFloor, f32 *pushX, f32 *pushY);
f32 deepSeaSalvage_FloorHeight(f32 x, f32 y);
s16 deepSeaSalvage_TreasureFind(f32 x, f32 y);
void deepSeaSalvage_DiverPush(omObjData *obj, f32 velX, f32 velY);
void deepSeaSalvage_EffectInit(void);
s16 deepSeaSalvage_EffectAdd(s16 type, f32 x, f32 y, f32 z, u16 arg4);
void deepSeaSalvage_EffectEnd(s16 no);
void deepSeaSalvage_EffectMain(void);
void deepSeaSalvage_WaterInit(omObjData *obj);
void deepSeaSalvage_WaterMain(omObjData *obj);
void deepSeaSalvage_EffectBubble(s16 no);
void deepSeaSalvage_EffectSplash(s16 no);
void deepSeaSalvage_FishCreate(omObjData *obj);
void deepSeaSalvage_FishMain(omObjData *obj);

#endif
