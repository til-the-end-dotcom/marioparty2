#ifndef _OVERLAYS_OVL_30_H
#define _OVERLAYS_OVL_30_H

#include "common_structs.h"
#include "game/hmfman.h"
#include "game/mgitem.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/object.h"
#include "game/util.h"

#define CAR_NUM 4 // one car for each player
#define CAR_MAX_SPEED 9.1
#define CURVE_END 0x400 // last entry of a list of curves

#define CAR_ACTIVE 0x01  // the car takes part in the race
#define CAR_ON_ROAD 0x10 // the car is on the track
#define CAR_OUT 0x40     // the car fell off the track
#define CAR_LAP_END 0x80 // the car crossed the line once

#define RANDOM(n) ((rand16() * (n)) >> 16)

/* SlotCarGame.state and slotCarDerby_StageState: phases of the game */
enum {
    DERBY_GAME_INTRO, DERBY_GAME_COUNTDOWN, DERBY_GAME_RACE, DERBY_GAME_GOAL, DERBY_GAME_END,
    DERBY_GAME_RESET, DERBY_GAME_EXIT,
    DERBY_GAME_NOBODY, // Unused in the game: nothing sets this phase
    DERBY_GAME_TIME_UP
};

/* SlotCar.state */
enum { CAR_GONE, CAR_RACE, CAR_GOAL, CAR_FALL, CAR_WAIT };

/* a car of the race */
typedef struct SlotCar {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 playerNo;
    /* 0x02 */ u8 state;
    /* 0x03 */ u8 isHuman;
    /* 0x04 */ u8 rank;
    /* 0x05 */ u8 place; // number of cars in front of it
    /* 0x06 */ u8 overSpeed; // time that the car is too fast for the curve
    /* 0x07 */ u8 stall;
    /* 0x08 */ u8 blink;
    /* 0x0A */ s16 character;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ Vec rot;
    /* 0x30 */ Vec dir;
    /* 0x3C */ Vec headRot;
    /* 0x48 */ f32 start;
    /* 0x4C */ f32 dist;
    /* 0x50 */ f32 speed;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 rollAngle;
    /* 0x5C */ f32 spin;
    /* 0x60 */ s16 slide;
    /* 0x62 */ s16 spinTime;
    /* 0x64 */ s16 time;
    /* 0x66 */ s16 isStarted; // the first step of the state is done
    /* 0x68 */ s16 comTime;
    /* 0x6A */ s16 comError;
    /* 0x6C */ s16 comGoal;
    /* 0x6E */ s16 comStep;
    /* 0x70 */ s16 comSpeed;
    /* 0x72 */ s16 comReact;
    /* 0x74 */ s16 seNo;
    /* 0x76 */ s16 seWait;
    /* 0x78 */ s16 unk78; // only written
    /* 0x7C */ omObjData *obj;
} SlotCar; // sizeof 0x80

/* a part of the track with its own speed limit */
typedef struct SlotCarCurve {
    /* 0x00 */ u16 from;
    /* 0x02 */ u16 to;
    /* 0x04 */ u16 type;
} SlotCarCurve; // sizeof 0x06

s32 slotCarDerby_FlashAdd(f32 x, f32 y, f32 z);
void slotCarDerby_StageStateSet(s16 state);
s32 slotCarDerby_RecordStop(s32 playerNo, s16 isGoal);
void slotCarDerby_StageCreate(s16 course);
void slotCarDerby_EffectAdd(s32 type, Vec *pos, Vec *rot);
void slotCarDerby_SpeedCreate(s32 character, s32 playerNo);
void slotCarDerby_SpeedSet(s32 playerNo, f32 speed);

extern s16 slotCarDerby_TrackNo; // number of the course
extern s32 slotCarDerby_IsRecordDone;
extern s16 slotCarDerby_IsWinnerIn;
extern s16 slotCarDerby_GameKind; // 0: normal, 1: Mini-Game Coaster; nothing sets the 2 that the code also asks for
extern s16 slotCarDerby_IsComOn; // always 0: a second way of driving for the computer players is not used

#endif
