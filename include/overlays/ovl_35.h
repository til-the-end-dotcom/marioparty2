#ifndef OVERLAYS_OVL_35_H
#define OVERLAYS_OVL_35_H

#include "common.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/sprite.h"

#define PLAYER_NUM 4
#define PAIR_NUM 2
#define TREE_MODEL_NUM 7
#define DUST_NUM 8
#define CHIP_NUM 13

/* looneyLumberjacks_WinPair: one bit for each pair */
#define WIN_NONE 0
#define WIN_LEFT 1
#define WIN_RIGHT 2
#define WIN_BOTH 3

/* size and position of the picture on the screen */
typedef struct LumberView {
    /* 0x00 */ Vec scale;
    /* 0x0C */ Vec center;
} LumberView; // sizeof 0x18

/* a goal for the picture on the screen */
typedef struct LumberZoom {
    /* 0x00 */ Vec center;
    /* 0x0C */ f32 scale;
} LumberZoom; // sizeof 0x10

/* start place of a player */
typedef struct LumberPlace {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
} LumberPlace; // sizeof 0x18

/* part of a model with its position */
typedef struct LumberPart {
    /* 0x00 */ char unk00[0x88];
    /* 0x88 */ Vec pos;
} LumberPart;

/* color of a chip of wood */
typedef union LumberColor {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} LumberColor;

/* a tree that is cut by two players */
typedef struct LumberTree {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 no;
    /* 0x06 */ s16 used;
    /* 0x08 */ s16 step;
    /* 0x0A */ s16 time;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 speed;
    /* 0x14 */ f32 power;
    /* 0x18 */ f32 maxPower;
} LumberTree; // sizeof 0x1C

/* a pair of players with a saw */
typedef struct LumberPair {
    /* 0x00 */ omObjData *player[2];
    /* 0x08 */ s16 no;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 playerNo[2];
    /* 0x10 */ s16 character[2];
    /* 0x14 */ s16 port[2];
    /* 0x18 */ s16 group;
    /* 0x1A */ s16 time;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 dir;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 stroke;
    /* 0x24 */ s16 state;
    /* 0x28 */ f32 cut;
    /* 0x2C */ f32 frame;
    /* 0x30 */ f32 speed;
    /* 0x34 */ s16 lastDir;
    /* 0x38 */ f32 lastSpeed;
    /* 0x3C */ s16 comFlags;
    /* 0x3E */ s16 comDir;
    /* 0x40 */ s16 missCount[2];
    /* 0x44 */ s16 comLevel;
    /* 0x46 */ s16 comMissPlayer;
    /* 0x48 */ s16 comMissTime;
    /* 0x4A */ s16 comGoodTime;
    /* 0x4C */ s16 comWaitTime;
    /* 0x50 */ LumberTree *tree;
} LumberPair; // sizeof 0x54

typedef struct LumberPlayer {
    /* 0x00 */ s16 playerNo;
    /* 0x02 */ s16 no;
    /* 0x04 */ s16 pairNo;
    /* 0x06 */ s16 character;
    /* 0x08 */ s16 state;
    /* 0x0C */ HmfBakedMotion *pose; // poses of motionA and motionB and the mix of both
    /* 0x10 */ f32 frame;
    /* 0x14 */ s16 motionA;
    /* 0x16 */ s16 motionB;
    /* 0x18 */ f32 rate;
    /* 0x1C */ Vec headPos;
    /* 0x28 */ f32 headOfs;
    /* 0x2C */ LumberPart *head;
} LumberPlayer; // sizeof 0x30

/* a picture of dust, or of sweat (picture 3) */
typedef struct LumberDust {
    /* 0x00 */ s32 group;
    /* 0x04 */ s32 used;
    /* 0x08 */ s32 time;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec speed;
} LumberDust; // sizeof 0x24

/* motion files of a player for the end */
typedef struct LumberMotion {
    /* 0x00 */ s32 win;
    /* 0x04 */ s32 lose;
    /* 0x08 */ s32 unk08[2];
} LumberMotion; // sizeof 0x10

/* damage of a stroke up to a limit */
typedef struct LumberDamage {
    /* 0x00 */ f32 limit;
    /* 0x04 */ f32 damage;
} LumberDamage;

typedef struct LumberPos2D {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} LumberPos2D;

#endif
