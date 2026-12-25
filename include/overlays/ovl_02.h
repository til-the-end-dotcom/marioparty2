#ifndef _OVERLAYS_OVL_02_H
#define _OVERLAYS_OVL_02_H

#include "common_structs.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/util.h"

#define BARREL_NUM 6
#define COLLIDER_NUM 16
#define PATH_MAX 16 // points of a path
#define TRAIL_NUM 5 // afterimages of the item that comes out
#define TRAIL_LEN 10
#define SMOKE_NUM 48
#define MOTION_QUEUE_NUM 4
#define KOOPA_KID -1 // content of the barrel that ends the game; the other contents are item numbers (enum ITEMS)

#define CAMERA_KEEP 65535.0f // CameraMoveTo: this value stays as it is
#define STICK_POWER 80.0f
#define BARREL_FLOOR 120.0 // height of a barrel that stands on the floor

/* random number that is smaller than n */
#define RAND8(n) ((u8)(rand8() % (n)))
#define RAND16(n) (((rand8() << 8) | rand8()) % (n))
#define TEX_WIDTH(anim) ((u16)(anim)->width)
#define TEX_HEIGHT(anim) ((u16)(anim)->height)
#define TEX_MASK(n) ((n) <= 2 ? 1 : (n) <= 4 ? 2 : (n) <= 8 ? 3 : (n) <= 16 ? 4 : (n) <= 32 ? 5 : (n) <= 64 ? 6 : (n) <= 128 ? 7 : (n) <= 256 ? 8 : 9)

/* state of the game */
enum {
    GAME_START = 0, // the barrels fall
    GAME_SHUFFLE = 1, // the barrels change places
    GAME_MESSAGE = 2, // "START"
    GAME_CHOOSE = 3,
    GAME_BURST = 4, // the chosen barrel bursts
    GAME_OPEN = 5, // the other barrels fly away
    GAME_WALK = 6, // the player walks to the front
    GAME_GREET = 7, // the item flies to the player
    GAME_RESULT = 8,
    GAME_WAIT = 9, // the message of the result is shown
    GAME_END = 10 // the screen fades out
};

/* Barrel.flags */
#define BARREL_STANDS 1
#define BARREL_LIES 2 // on its side, so it can roll

/* result of a collision */
enum {
    HIT_NONE = 0,
    HIT_SIDE = 1,
    HIT_STOMP = 2,
    HIT_PUNCH = 3,
    HIT_ATTACK = 5
};

/* a pointer that is kept in the four work bytes of an omObjData */
typedef union WorkPtr {
    struct {
        u32 b0 : 8;
        u32 b1 : 8;
        u32 b2 : 8;
        u32 b3 : 8;
    } b;
    void *ptr;
} WorkPtr;

/* the player's own data; the omObjData holds a pointer to it in work */
typedef struct BarrelPlayer {
    /* 0x00 */ s16 target; // item that the computer looks for
    /* 0x02 */ s16 isMistaken; // the computer goes to Koopa Kid
    /* 0x04 */ s16 isBehind;
    /* 0x06 */ s16 style; // how the computer opens a barrel: 0 to 2 punch, 3 and 4 ground pound
    /* 0x08 */ s16 pathNo;
    /* 0x0A */ s16 pathNum;
    /* 0x0C */ Vec *path;
    /* 0x10 */ s16 state;
    /* 0x12 */ s16 time;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s16 isPushed;
    /* 0x1C */ f32 pushSpeed;
    /* 0x20 */ f32 pushAngle;
    /* 0x24 */ f32 pushGoal;
    /* 0x28 */ f32 pushDist;
    /* 0x2C */ s16 pushTime;
    /* 0x2E */ s16 motionState;
    /* 0x30 */ s16 motions[MOTION_QUEUE_NUM];
} BarrelPlayer; // sizeof 0x38

struct BarrelCollider;
typedef void (*BarrelHitFunc)(struct BarrelCollider *hit, omObjData *obj, Vec *prev);

/* a cylinder that the player can't walk through */
typedef struct BarrelCollider {
    /* 0x00 */ s16 isUsed;
    /* 0x02 */ s16 result;
    /* 0x04 */ s16 canPunch;
    /* 0x08 */ f32 radius;
    /* 0x0C */ f32 height;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec ofs;
    /* 0x28 */ omObjData *obj;
    /* 0x2C */ BarrelHitFunc func;
} BarrelCollider; // sizeof 0x30

/* what hides in a barrel: a picture of an item or Koopa Kid */
typedef struct BarrelChara {
    /* 0x00 */ s16 isUsed;
    /* 0x02 */ s16 item; // or KOOPA_KID
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 time;
    /* 0x0C */ s32 trailNo;
    /* 0x10 */ s16 model[12];
    /* 0x28 */ s16 shadow;
    /* 0x2A */ s16 barrelNo;
    /* 0x2C */ s16 pathNo;
    /* 0x2E */ s16 pathNum;
    /* 0x30 */ Vec *path;
    /* 0x34 */ void (*func)(struct BarrelChara *chara);
} BarrelChara; // sizeof 0x38

typedef struct Barrel {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ BarrelCollider *hit;
    /* 0x08 */ s16 no;
    /* 0x0A */ s16 item; // or KOOPA_KID
    /* 0x0C */ s16 charaNo;
    /* 0x0E */ s16 flags;
    /* 0x10 */ s32 state;
    /* 0x14 */ s32 time;
    /* 0x18 */ f32 speed;
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec rot;
    /* 0x34 */ Vec scale;
    /* 0x40 */ u32 wait;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ f32 angle;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ f32 unk5C;
} Barrel; // sizeof 0x60

typedef struct BarrelSmoke {
    /* 0x00 */ s32 sprite;
    /* 0x04 */ s32 isUsed;
    /* 0x08 */ s32 time;
    /* 0x0C */ Vec pos;
} BarrelSmoke; // sizeof 0x18

/* place of a barrel at the start of a step */
typedef struct BarrelStart {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 unk0C;
} BarrelStart; // sizeof 0x10

/* place of a vertex in the grid of the water */
typedef struct BarrelGrid {
    /* 0x00 */ s16 isInner;
    /* 0x02 */ s16 column;
    /* 0x04 */ s16 row;
} BarrelGrid; // sizeof 6

typedef struct BarrelTexCoord {
    /* 0x00 */ f32 u;
    /* 0x04 */ f32 v;
} BarrelTexCoord;

/* the integer and fraction parts of a fixed point matrix */
typedef union BarrelMtx {
    Mtx m;
    struct {
        u16 i[4][4];
        u16 f[4][4];
    } part;
} BarrelMtx;

#endif
