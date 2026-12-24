#ifndef _OVERLAYS_OVL_19_H
#define _OVERLAYS_OVL_19_H

#include "common_structs.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/object.h"
#include "game/util.h"

/* a sled with its two players */
typedef struct Sled {
    /* 0x00 */ f32 progress;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08[4]; // only the first one is written
    /* 0x18 */ f32 turn;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 fallTimer;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 sprite;
    /* 0x26 */ s16 partnerSprite;
    /* 0x28 */ s16 unk28[4];
    /* 0x30 */ s16 seNo;
    /* 0x32 */ s8 isBoosting;
    /* 0x33 */ u8 boostTimer;
    /* 0x34 */ s8 mode;
    /* 0x35 */ s8 player;
    /* 0x36 */ s8 partner;
    /* 0x37 */ s8 playerPort;
    /* 0x38 */ s8 partnerPort;
    /* 0x39 */ s8 playerModel;
    /* 0x3A */ s8 rideModel;
    /* 0x3B */ s8 partnerModel;
    /* 0x3C */ s8 partnerRideModel;
    /* 0x3D */ s8 sledModel;
    /* 0x3E */ s8 shadowModel;
    /* 0x3F */ s8 snowModel;
    /* 0x40 */ s8 isAhead;
    /* 0x41 */ s8 bumpTimer;
} Sled; // sizeof 0x44

/* the last turns of the camera of a sled, to smooth them */
typedef struct SledTurns {
    /* 0x00 */ s32 next;
    /* 0x04 */ f32 unk04[40];
    /* 0xA4 */ f32 turn[20];
} SledTurns; // sizeof 0xF4

/* what a sled does (state) */
enum { SLED_PUSH, SLED_RIDE, SLED_GOAL, SLED_FELL };

/* what the players of a sled do (mode) */
enum {
    RIDER_WAIT,
    RIDER_PUSH,
    RIDER_JUMP,       // jump onto the sled
    RIDER_SIT,
    RIDER_RIDE,
    RIDER_GONE,       // fell off the course
    RIDER_WIN_JUMP,
    RIDER_WIN,
    RIDER_LOSE_FALL,
    RIDER_LOSE
};

/* bobsledRun_fellTeam is the team that fell, or one of these */
enum { FELL_NONE = -1, FELL_BOTH = -2, TIME_OVER = -3 };


extern s8 bobsledRun_winnerTeam; // the team that has won, or -1
extern s8 bobsledRun_fellTeam; // the team that fell, -1 none, -2 both, -3 time over
extern Sled bobsledRun_sleds[2]; // the two sleds
extern s32 bobsledRun_SnowSound1;
extern s32 bobsledRun_SnowSound2;
extern Vec bobsledRun_SledBack[2]; // direction to the back of each sled
extern Vec bobsledRun_SignPos[3];
extern f32 bobsledRun_ViewFov[2];
extern SledTurns bobsledRun_Turns1;
extern s32 bobsledRun_WinVoice[4];
extern u16 bobsledRun_MarkSprite1;
extern SledTurns bobsledRun_Turns2;
extern u16 bobsledRun_DarkSprite;
extern u16 bobsledRun_MarkSprite2;

s32 bobsledRun_SledHit(omObjData *obj, f32 x, f32 y, f32 z);
void bobsledRun_SledLayerSet(omObjData *obj);
void bobsledRun_PartnerLayerSet(omObjData *obj);
void bobsledRun_SnowSet(omObjData *obj, s16 turn, f32 size, f32 rotY, f32 x, f32 y, f32 z);
void bobsledRun_SnowLoop(s32 team, u8 model);
void bobsledRun_SledEnd(omObjData *obj);
void bobsledRun_PartnerMain(omObjData *obj);
void bobsledRun_DriverMain(omObjData *obj);
void bobsledRun_CameraMain(omObjData *obj);
void bobsledRun_PlayerMotionUpdate(omObjData *obj, s16 player);

#endif
