#ifndef _OVERLAYS_OVL_2D_H
#define _OVERLAYS_OVL_2D_H

#include "game/object.h"

#define HONEY_ROW_MAX 33

/* what the players take from the tree: 0 to 4 are the kinds of fruit */
enum {
    HONEY_FRUIT_COIN = 5,
    HONEY_FRUIT_HIVE = 6,
    HONEY_FRUIT_FALLING = 7
};

/* states of a player */
enum {
    HONEY_PLAYER_MOVE_UP = 0,
    HONEY_PLAYER_TURN = 1,
    HONEY_PLAYER_IN_LINE = 2,
    HONEY_PLAYER_WAIT_START = 3,
    HONEY_PLAYER_CHOOSE = 4,
    HONEY_PLAYER_HIT_BLOCK = 5,
    HONEY_PLAYER_AFTER_HIT = 6,
    HONEY_PLAYER_CATCH = 7,
    HONEY_PLAYER_WAIT_FRUIT = 8,
    HONEY_PLAYER_LEAVE = 9,
    HONEY_PLAYER_WAIT_LINE = 10,
    HONEY_PLAYER_WATCH_BEES = 11,
    HONEY_PLAYER_TURN_AWAY = 12,
    HONEY_PLAYER_RUN = 13,
    HONEY_PLAYER_WON = 14,
    HONEY_PLAYER_LOST = 15,
    HONEY_PLAYER_ALL_TURN_AWAY = 16,
    HONEY_PLAYER_ALL_RUN = 17
};

typedef struct HoneyPlayer {
    /* 0x00 */ u16 state;
    /* 0x02 */ s16 place; // place in the line; 0 is next to the block
    /* 0x04 */ u16 player;
    /* 0x06 */ u16 hitBlock;
    /* 0x08 */ u16 time;
    /* 0x0A */ s16 choice; // number of fruits that a computer player wants, or -1
    /* 0x0C */ f32 frame;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ u16 walking;
    /* 0x16 */ u16 turnTime;
    /* 0x18 */ f32 turnSpeed;
    /* 0x1C */ s32 timeLeft;
    /* 0x20 */ s8 timerOn;
    /* 0x21 */ s8 isOut;
} HoneyPlayer; // sizeof 0x24

typedef struct HoneyFruit {
    /* 0x00 */ u16 type;
    /* 0x02 */ u16 place;
    /* 0x04 */ u16 time;
    /* 0x08 */ f32 speedX;
    /* 0x0C */ f32 speedY;
    /* 0x10 */ f32 targetX;
    /* 0x14 */ f32 targetY;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 speed;
    /* 0x20 */ f32 startX;
    /* 0x24 */ f32 startY;
    /* 0x28 */ u16 sparkTime;
    /* 0x2A */ s16 sparkModel;
} HoneyFruit; // sizeof 0x2C

typedef struct HoneySparks {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ s16 model[6];
    /* 0x18 */ u16 active[6];
    /* 0x24 */ Vec pos[6];
} HoneySparks; // sizeof 0x6C

/* shake of the camera and the tree */
typedef struct HoneyShake {
    /* 0x00 */ u16 time;
    /* 0x02 */ s16 height;
} HoneyShake;

/* honeycombHavoc_TurnStep: phases of the game */
enum {
    HONEY_GAME_INTRO,
    HONEY_GAME_PLAY,
    HONEY_GAME_END,
};

/* work[0] of the bees */
enum {
    HONEY_BEES_HIDDEN,
    HONEY_BEES_APPEAR,
    HONEY_BEES_CIRCLE,
    HONEY_BEES_SHAKE, // Unused in the game: nothing sets this step
    HONEY_BEES_ATTACK,
    HONEY_BEES_CHASE,
    HONEY_BEES_GONE,
};

typedef struct HoneyBees {
    /* 0x00 */ f32 scale;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 turnSpeed;
    /* 0x14 */ u16 time;
    /* 0x16 */ u16 isChasing;
} HoneyBees; // sizeof 0x18

typedef struct HoneyLeaf {
    /* 0x00 */ f32 speedX;
    /* 0x04 */ f32 width;
    /* 0x08 */ f32 speedY;
    /* 0x0C */ f32 fallSpeed;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 turnSpeed;
    /* 0x18 */ u16 time;
    /* 0x1A */ u16 length;
} HoneyLeaf; // sizeof 0x1C

typedef struct HoneyPoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} HoneyPoint;

extern s16 honeycombHavoc_BeesSound; // sound of the bees
extern s16 honeycombHavoc_RunSound; // sound of the player who runs away
extern s8 honeycombHavoc_PlayersLeft; // players left
extern f32 honeycombHavoc_CatchHeight[6]; // height where a character catches a fruit
extern f32 honeycombHavoc_CatchReach[6]; // reach of a character
extern f32 honeycombHavoc_PlayerXs[4]; // x of the four places in the line
extern f32 honeycombHavoc_CatchXs[4];
extern u16 honeycombHavoc_IsPlaceTaken[4];
extern u16 honeycombHavoc_RowFiles[8];
extern HoneyPoint honeycombHavoc_RowPoints[HONEY_ROW_MAX]; // places of the row
extern u32 honeycombHavoc_BeesSoundTime;
extern u32 honeycombHavoc_IntroMusicTime;
extern u16 honeycombHavoc_IntroDelay;
extern u16 honeycombHavoc_IsStopped;

extern u16 honeycombHavoc_EndDelay;
extern f32 honeycombHavoc_HeldItemScale; // what the players still hold at the end gets smaller
extern u16 honeycombHavoc_TurnStep;
extern u16 honeycombHavoc_IntroStep;
extern u16 honeycombHavoc_EndStep;
extern s16 honeycombHavoc_Winner; // the winner, 5 when all people are out, or -1
extern s16 honeycombHavoc_NextFruit; // index of the next fruit
extern s16 honeycombHavoc_LeafModel;
extern s32 honeycombHavoc_EndMotions[4];
extern f32 honeycombHavoc_CatchY;
extern f32 honeycombHavoc_CatchReachNow; // reach of the player who catches
extern f32 honeycombHavoc_BlockSpeed; // speed of the block
extern s16 honeycombHavoc_BackSprite;
extern omObjData **honeycombHavoc_PlayerObjs; // players
extern omObjData **honeycombHavoc_RowObjs; // fruits
extern omObjData *honeycombHavoc_FallObj; // the falling fruit
extern omObjData *honeycombHavoc_BlockObj; // the block
extern omObjData *honeycombHavoc_ShakeObj; // the shake
extern omObjData *honeycombHavoc_BeesObj; // the bees
extern omObjData *honeycombHavoc_TreeObj; // the tree
extern omObjData *honeycombHavoc_SparkObj; // the sparks
extern omObjData *honeycombHavoc_EndCameraObj; // the camera at the end
extern omObjData *honeycombHavoc_IntroObj;
extern omObjData *honeycombHavoc_EndObj;
extern omObjData *honeycombHavoc_ShineObj; // shine of a coin
extern s16 honeycombHavoc_ShineSprite;
extern u16 honeycombHavoc_RowTypes[36]; // kinds of the things in the row
extern u16 honeycombHavoc_RowModels[8]; // models of the things in the row
extern s8 honeycombHavoc_RowCount; // number of things in the row

#endif
