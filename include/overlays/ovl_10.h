#ifndef _OVL_10_H
#define _OVL_10_H

#include "ultra64.h"
#include "common_structs.h"
#include "game/object.h"

/* work data that the crane and the things in the pile have in common */
typedef struct CraneObjWork {
    /* 0x00 */ s16 isInit;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 unk04[2];
    /* 0x08 */ s16 state;
    /* 0x0A */ s16 workNo;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec unk18; // only written
    /* 0x24 */ Vec unk24; // only written
    /* 0x30 */ char unk30[0xC];
    /* 0x3C */ s16 unk3C[4]; // only written
    /* 0x44 */ s16 unk44[4]; // only written
    /* 0x4C */ s16 unk4C[4]; // only written
    /* 0x54 */ s16 unk54[4]; // only written
} CraneObjWork; // sizeof 0x5C

/* the same for the crane; flags: 1 at the side of the field, 2 at the hole, 4 cannot take anything */
typedef struct CraneWork {
    /* 0x00 */ s16 isInit;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 radius[2];
    /* 0x08 */ s16 state;
    /* 0x0A */ s16 workNo;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec goal; // only y: how far the crane goes down
    /* 0x24 */ Vec unk24;
    /* 0x30 */ char unk30[0xC];
    /* 0x3C */ s16 timer;
    /* 0x3E */ s16 moveTime;
    /* 0x40 */ s16 grip; // 0 is the best, 3 lets the prize fall
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 moveSe;
    /* 0x46 */ s16 moveSeVol;
    /* 0x48 */ s16 ropeSe;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ s16 pressNum;
    /* 0x4E */ s16 pressTime;
    /* 0x50 */ s16 pressRate;
    /* 0x52 */ s16 unk52[2];
    /* 0x56 */ s16 sparkTimer;
    /* 0x58 */ s16 comGoal; // the prize that a computer player wants
    /* 0x5A */ s16 prize; // the prize in the crane, or -1
} CraneWork; // sizeof 0x5C

/* the same for a player or an item in the pile; flags: 1 over the hole, 2 in the air, 4 can be taken */
typedef struct PrizeWork {
    /* 0x00 */ s16 isInit;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 unk04[2];
    /* 0x08 */ s16 state;
    /* 0x0A */ s16 workNo;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec speed;
    /* 0x24 */ Vec unk24;
    /* 0x30 */ char unk30[0xC];
    /* 0x3C */ s16 timer;
    /* 0x3E */ s16 letGo;
    /* 0x40 */ s16 no; // 0 to 2 are the players, 3 to 5 the items that give more time
    /* 0x42 */ s16 shakeTime;
    /* 0x44 */ s16 unk44[4];
    /* 0x4C */ s16 pressNum;
    /* 0x4E */ s16 pressTime;
    /* 0x50 */ s16 pressRate;
    /* 0x52 */ s16 unk52[2];
    /* 0x56 */ s16 rumbleTimer;
    /* 0x58 */ s16 shrinkTime;
    /* 0x5A */ s16 unk5A;
} PrizeWork; // sizeof 0x5C

void craneGame_ShadowInit(void);
void craneGame_ShadowKill(void);
void craneGame_ShadowAdd(s16 modelNo);
void craneGame_ShadowFloorSet(f32 y);
void craneGame_ShadowPosSet(f32 x, f32 y, f32 z);
void craneGame_HitInit(void);
void craneGame_HitKill(void);
void craneGame_HitAdd(s16 modelNo);
s32 craneGame_HitMove(f32 *pos, f32 x, f32 y, f32 z, s16 except);
f32 craneGame_HighestGet(f32 minX, f32 minZ, f32 maxX, f32 maxZ);

#endif
