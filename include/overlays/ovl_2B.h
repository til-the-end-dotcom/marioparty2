#ifndef _OVERLAYS_OVL_2B_H
#define _OVERLAYS_OVL_2B_H

#include "common_structs.h"
#include "game/object.h"
#include "game/util.h"

#define WRAP_ANGLE(angle)                       \
    (angle) -= (s32)((angle) / 360.0f) * 360;   \
    if ((angle) < 0.0) {                        \
        (angle) += 360.0;                       \
    }
#define RANDOM(n) ((rand16() * (n)) >> 16)

enum BomberState {
    BOMBER_STATE_NORMAL = 0,
    BOMBER_STATE_BURNED = 3,
    BOMBER_STATE_FALL = 5,
    BOMBER_STATE_RESCUED = 6,
    BOMBER_STATE_WIN = 7,
    BOMBER_STATE_BLOWN = 9
};

/* one of the four players on the island */
typedef struct Bomber {
    /* 0x00 */ u16 flags; // 0x10: is in the water, 0x80: was moved for the first time
    /* 0x02 */ s16 state;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 isBusy;
    /* 0x06 */ u8 player;
    /* 0x08 */ f32 radius;
    /* 0x0C */ Vec move;
    /* 0x18 */ Vec step;
    /* 0x24 */ char unk24[0xC];
    /* 0x30 */ f32 gravity;
    /* 0x34 */ s16 motionSlot;
    /* 0x36 */ s16 motionId[2];
    /* 0x3A */ s16 timer;
    /* 0x3C */ s16 phase;
    /* 0x3E */ s16 counter;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 hasSplashed;
    /* 0x44 */ s16 unk44; // only written
    /* 0x46 */ s16 seNo;
    /* 0x48 */ omObjData *obj;
    /* 0x4C */ f32 cpuDirection;
    /* 0x50 */ f32 cpuSpeed;
    /* 0x54 */ s16 cpuJump;
    /* 0x58 */ Vec cpuTarget;
    /* 0x64 */ char unk64[4];
    /* 0x68 */ s16 cpuSpot;
    /* 0x6A */ s16 cpuUseSpot;
    /* 0x6C */ char unk6C[4];
} Bomber; // sizeof 0x70

typedef struct IslandLoad {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 weight;
    /* 0x08 */ f32 z;
} IslandLoad; // sizeof 0xC

typedef struct Plane {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 distance;
} Plane; // sizeof 0x10

/* the island floats on the water and tilts under the players */
typedef struct Island {
    /* 0x000 */ f32 floatAngle;
    /* 0x004 */ f32 swayDirection;
    /* 0x008 */ f32 swayAngle;
    /* 0x00C */ f32 loadDirection;
    /* 0x010 */ f32 loadPower;
    /* 0x014 */ f32 hitDirection;
    /* 0x018 */ f32 hitAngle;
    /* 0x01C */ f32 hitPower;
    /* 0x020 */ f32 hitSign;
    /* 0x024 */ f32 unk24;
    /* 0x028 */ f32 shake;
    /* 0x02C */ s16 hitTime;
    /* 0x030 */ f32 height;
    /* 0x034 */ f32 slide;
    /* 0x038 */ Vec pos;
    /* 0x044 */ Vec rot;
    /* 0x050 */ f32 mtx[4][4];
    /* 0x090 */ f32 inverse[4][4];
    /* 0x0D0 */ f32 oldInverse[4][4];
    /* 0x110 */ Plane plane;
    /* 0x120 */ f32 normalScale;
    /* 0x124 */ Vec unitNormal;
    /* 0x130 */ s32 loadCount;
    /* 0x134 */ IslandLoad loads[8];
} Island; // sizeof 0x194

typedef struct IslandPoint {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
} IslandPoint; // sizeof 0x18

typedef struct Blast {
    /* 0x00 */ s16 timer;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 radius;
    /* 0x14 */ s16 isDome;
} Blast; // sizeof 0x18

typedef struct SpinStar {
    /* 0x00 */ s16 unk00; // only written
    /* 0x02 */ s16 angle;
    /* 0x04 */ f32 unk04; // only written
    /* 0x08 */ Vec unk08; // only written
} SpinStar; // sizeof 0x14

/* a place where a shell is about to land */
typedef struct ShellTarget {
    /* 0x00 */ s16 age;
    /* 0x02 */ s16 time;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
} ShellTarget; // sizeof 0xC

typedef struct ShotPlan {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 length;
    /* 0x0C */ s32 times[20];
    /* 0x5C */ s32 count;
    /* 0x60 */ s32 index;
} ShotPlan; // sizeof 0x64

typedef struct BomberVoice {
    /* 0x00 */ s32 win;
    /* 0x04 */ char unk04[0xC];
} BomberVoice; // sizeof 0x10

/* GameState.state: phases of the game */
enum {
    BOMBS_GAME_INTRO,
    BOMBS_GAME_PLAY,
    BOMBS_GAME_RESULT,
    BOMBS_GAME_EXIT,
};

typedef struct GameState {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 unk02; // only written
    /* 0x04 */ s16 frame;
    /* 0x06 */ s16 time;
} GameState; // sizeof 0x8

extern GameState bombsAway_Game; // state and time of the game
extern s16 bombsAway_IsCoaster;
extern s16 bombsAway_IsHumanOut; // Mini-Game Coaster only: ends the game when the human player has fallen
extern Bomber bombsAway_Bombers[4]; // the four players
extern Island bombsAway_Island; // the island

f32 bombsAway_Atan2Deg(f32 x, f32 y);
void bombsAway_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out);
void bombsAway_DirToAngles(f32 *dir, f32 *out);
void bombsAway_MtxToRot(f32 m[4][4], f32 *rot);
void bombsAway_ModelMorph(s16 model, s16 modelA, s16 modelB, f32 rate);
void bombsAway_ViewMtxSet(s16 cameraNo);
void bombsAway_SoundPan(s16 seNo, Vec *pos);
void bombsAway_SeaInit(void);
void bombsAway_SeaExit(void);
void bombsAway_SplashAdd(f32 x, f32 y, f32 z, f32 scale);
s32 bombsAway_AirshipFire(f32 x, f32 z, f32 speed, u16 type);

extern s16 bombsAway_IsSoundOn; // the airship and the shells are silent after the game

void bombsAway_BlastAdd(s16 timer, f32 x, f32 y, f32 z, f32 radius, s16 isDome);
s32 bombsAway_IslandPointGet(Vec *pos, IslandPoint *point);
s32 bombsAway_ShellMoveHit(Vec *pos, Vec *move, Vec *out);
void bombsAway_IslandHit(f32 x, f32 z, f32 power);
void bombsAway_VecNormalize(f32 *vec);

#endif
