#ifndef _GAME_MGPLAYER_H
#define _GAME_MGPLAYER_H

#include "ultra64.h"
#include "common_structs.h"

/* the files of a playable character */
typedef struct CharacterFile {
    /* 0x00 */ u16 unk00;
    /* 0x04 */ s32 motionDir;
    /* 0x08 */ s32 model[3]; // from detailed to simple
    /* 0x14 */ f32 scale;
} CharacterFile; // sizeof 0x18

typedef struct {
    /* 0x00 */ s16 attr;
    /* 0x02 */ s16 loopStart; // a looping motion goes on from this frame
    /* 0x04 */ s16 texAnimNo;
    /* 0x08 */ s32 dataNum;
} MgPlayerMotion;

typedef struct MgMotionTimer {
    /* 0x00 */ s16 attr;
    /* 0x02 */ u16 motionNo;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 texAnimNo;
    /* 0x08 */ s32 time;
    /* 0x0C */ f32 loopStart;
} MgMotionTimer;

struct MgObjWork;

/* functions of a game that run instead of the common ones; where a result is checked, 1 skips the common code */
typedef union {
    void *table[21];
    struct {
        /* 0x00 */ void (*preMain)(omObjData *);
        /* 0x04 */ void (*postMain)(omObjData *);
        /* 0x08 */ s32 (*jump)(omObjData *);
        /* 0x0C */ s32 (*stickAction)(omObjData *, struct MgObjWork *);
        /* 0x10 */ s32 (*fallStart)(omObjData *, f32 *);
        /* 0x14 */ s32 (*hipDrop)(omObjData *);
        /* 0x18 */ s32 (*stomped)(omObjData *, struct MgObjWork *);
        /* 0x1C */ s32 (*land)(omObjData *, struct MgObjWork *);
        /* 0x20 */ s32 (*punch)(omObjData *);
        /* 0x24 */ s32 (*actionUpdate)(omObjData *, s32);
        /* 0x28 */ s32 (*buttonA)(omObjData *);
        /* 0x2C */ s32 (*buttonB)(omObjData *);
        /* 0x30 */ s32 (*swingDown)(omObjData *, f32 *, f32 *, f32 *);
        /* 0x34 */ s32 (*swingRound)(omObjData *, f32 *, f32 *, f32 *);
        /* 0x38 */ s32 (*airAttack)(omObjData *);
        /* 0x3C */ s32 (*punchHit)(omObjData *, f32, f32, f32);
        /* 0x40 */ s32 (*canHitCheck)(omObjData *, omObjData *);
        /* 0x44 */ s32 (*hit)(omObjData *, omObjData *, f32, f32);
        /* 0x48 */ s32 (*shadowUpdate)(omObjData *, f32 *, f32 *, f32 *, f32 *, Vec *);
        /* 0x4C */ s32 (*release)(omObjData *, omObjData *);
        /* 0x50 */ void (*posCheck)(omObjData *, f32 *, f32 *, f32 *);
    } f;
} MgPlayerCallbacks;

typedef struct {
    /* 0x000 */ u8 hitFlags[6];
    /* 0x006 */ u16 flags;
    /* 0x008 */ s32 slowdown;
    /* 0x00C */ s32 grip;
    /* 0x010 */ s32 tiltScale;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ char unk18[9];
    /* 0x021 */ u8 spriteNos[0x13];
    /* 0x034 */ f32 height;
    /* 0x038 */ f32 velY;
    /* 0x03C */ f32 angle;
    /* 0x040 */ f32 speed;
    /* 0x044 */ f32 unk44;
    /* 0x048 */ f32 radius;
    /* 0x04C */ f32 airSpeedScale;
    /* 0x050 */ u16 stateFlags;
    /* 0x052 */ u8 motionLockF;
    /* 0x053 */ s8 floorNo;
    /* 0x054 */ s8 hitObjNo;
    /* 0x055 */ s8 wallNo;
    /* 0x056 */ s8 headNo;
    /* 0x057 */ s8 padNo;
    /* 0x058 */ u8 stickHistoryNo;
    /* 0x059 */ s8 playerNo;
    /* 0x05A */ u8 texAnimModelNo;
    /* 0x05B */ u8 texAnimMotionNo;
    /* 0x05C */ s32 actionFlags;
    /* 0x060 */ f32 cameraYaw;
    /* 0x064 */ f32 punchReach;
    /* 0x068 */ f32 hitReach;
    /* 0x06C */ f32 swingReach;
    /* 0x070 */ f32 swingRadius;
    /* 0x074 */ s32 stickHistory[6];
    /* 0x08C */ f32 ceilingY;
    /* 0x090 */ f32 slopeX;
    /* 0x094 */ f32 slopeY;
    /* 0x098 */ f32 slopeZ;
    /* 0x09C */ f32 tiltX;
    /* 0x0A0 */ f32 tiltY;
    /* 0x0A4 */ f32 tiltZ;
    /* 0x0A8 */ u16 squashTime;
    /* 0x0AA */ char unkAA[2];
    /* 0x0AC */ f32 squashScale;
    /* 0x0B0 */ f32 duckScale;
    /* 0x0B4 */ f32 speedScale;
    /* 0x0B8 */ f32 frameMax;
    /* 0x0BC */ u16 runTime;
    /* 0x0BE */ u16 blinkTime;
    /* 0x0C0 */ u16 spinTime;
    /* 0x0C2 */ u8 blinkFrame;
    /* 0x0C3 */ s8 hitPlayerNo;
    /* 0x0C4 */ s8 soundState;
    /* 0x0C5 */ s8 soundNo;
    /* 0x0C6 */ s16 actionTime;
    /* 0x0C8 */ omObjData *holdObj;
    /* 0x0CC */ f32 throwScale;
    /* 0x0D0 */ u16 loopCount;
    /* 0x0D2 */ u16 loopNum;
    /* 0x0D4 */ char unkD4[2];
    /* 0x0D6 */ u16 motionChangeF;
    /* 0x0D8 */ MgMotionTimer timer;
    /* 0x0E8 */ MgPlayerMotion *motions;
    /* 0x0EC */ s32 (*hitFunc)(omObjData *, omObjData *);
    /* 0x0F0 */ u16 punchF;
    /* 0x0F2 */ u8 faceAnims[0x12];
    /* 0x104 */ MgPlayerCallbacks cb;
    /* 0x158 */ s32 gameWork;
} MgPlayerData;

/* change of the height in one frame at the falling speed vel */
#define FALL_STEP(player, vel) ((vel) * (vel) * ((player)->velY >= 0.0f ? -35.0f : 35.0f))

/* bring the speed of a player closer to the speed at rest */
#define SPEED_TO_REST(player, step)                       \
    if ((player)->speed < MgSpeedStop) {             \
        (player)->speed += step;                          \
        if ((player)->speed >= MgSpeedStop) {        \
            (player)->speed = MgSpeedStop;           \
        }                                                 \
    } else if ((player)->speed >= MgSpeedStop) {     \
        (player)->speed += -step;                         \
        if ((player)->speed <= MgSpeedStop) {        \
            (player)->speed = MgSpeedStop;           \
        }                                                 \
    }

// Numbers of the functions in MgPlayerCallbacks (MgPlayerMotionParamSet).
enum {
    MG_CB_PRE_MAIN,
    MG_CB_POST_MAIN,
    MG_CB_JUMP,
    MG_CB_STICK_ACTION,
    MG_CB_FALL_START,
    MG_CB_HIPDROP,
    MG_CB_STOMPED,
    MG_CB_LAND,
    MG_CB_PUNCH,
    MG_CB_ACTION_UPDATE,
    MG_CB_BUTTON_A,
    MG_CB_BUTTON_B,
    MG_CB_SWING_DOWN,
    MG_CB_SWING_ROUND,
    MG_CB_AIR_ATTACK,
    MG_CB_PUNCH_HIT,
    MG_CB_CAN_HIT_CHECK,
    MG_CB_HIT,
    MG_CB_SHADOW_UPDATE,
    MG_CB_RELEASE,
    MG_CB_POS_CHECK
};

extern u16 MgFloorObjNum;
extern omObjData *MgFloorObjs[];

extern CharacterFile CharFileNoTbl[]; // files of the characters

extern u16 MgPlayerNum;
extern omObjData *MgPlayerObjs[];

extern omObjData *MgObjs[]; // objects of the minigame
extern u16 MgObjNum; // number of entries of MgObjs

// src/ECC0.c
void MgPlayerMotionParamSet(MgPlayerData *work, s32 index, void *func);

#endif
