#ifndef OVERLAYS_OVL_3A_H
#define OVERLAYS_OVL_3A_H

#include "common.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/sprite.h"

#define SUB_NUM 2
#define ROCK_NUM 4
#define HISTORY_NUM 20

/* distance between the middle of a submarine and its torpedo */
#define TORPEDO_OFS_Y 122.5f

/* way the target moves */
#define TARGET_CIRCLE 0
#define TARGET_VERTICAL 1
#define TARGET_LINE 2
#define TARGET_ROCK 3

/* what a torpedo hits */
#define HIT_NONE 0
#define HIT_WALL 1
#define HIT_SUB 2
#define HIT_TARGET 3

/* work of a submarine */
typedef struct SubWork {
    /* 0x000 */ f32 rotY;
    /* 0x004 */ f32 rotX;
    /* 0x008 */ f32 speed;
    /* 0x00C */ f32 accel;
    /* 0x010 */ f32 pitch;
    /* 0x014 */ f32 roll;
    /* 0x018 */ char unk18[4];
    /* 0x01C */ f32 screwSpeed;
    /* 0x020 */ f32 hitSpeed;
    /* 0x024 */ f32 hitRotX;
    /* 0x028 */ f32 turn;
    /* 0x02C */ f32 zoom;
    /* 0x030 */ char unk30[4];
    /* 0x034 */ f32 rudderTime;
    /* 0x038 */ char unk38[0x10];
    /* 0x048 */ f32 torpedoRotX;
    /* 0x04C */ f32 torpedoRotY;
    /* 0x050 */ f32 torpedoAccel;
    /* 0x054 */ f32 torpedoSpeed;
    /* 0x058 */ f32 torpedoRotZ;
    /* 0x05C */ f32 torpedoTime;
    /* 0x060 */ f32 turnHistory[HISTORY_NUM];
    /* 0x0B0 */ s32 turnNo;
    /* 0x0B4 */ f32 pitchHistory[HISTORY_NUM];
    /* 0x104 */ s32 pitchNo;
    /* 0x108 */ char unk108[0x10];
    /* 0x118 */ u8 score;
    /* 0x119 */ s8 stickX;
    /* 0x11A */ s8 stickY;
    /* 0x11C */ u16 button;
    /* 0x11E */ s8 gunStickX;
    /* 0x11F */ s8 gunStickY;
    /* 0x120 */ u16 gunButton;
    /* 0x122 */ u8 isHit;
    /* 0x123 */ char unk123[2];
    /* 0x125 */ u8 unk125;
    /* 0x126 */ u8 unk126;
    /* 0x127 */ char unk127[1];
    /* 0x128 */ u8 driverNo;
    /* 0x129 */ u8 gunnerNo;
    /* 0x12A */ char unk12A[6];
    /* 0x130 */ omObjData *driver;
    /* 0x134 */ omObjData *gunner;
    /* 0x138 */ u8 no;
    /* 0x139 */ u8 rumbleTime;
    /* 0x13A */ char unk13A[2];
} SubWork; // sizeof 0x13C

extern s8 torpedoTargets_EndResult; // -2 when the game ends in a draw, else -1
extern omObjData *torpedoTargets_subObjs[SUB_NUM];
extern Vec torpedoTargets_TorpedoPos[SUB_NUM]; // position of the torpedoes
extern Vec torpedoTargets_rockPos[ROCK_NUM];
extern s8 torpedoTargets_TargetWait; // step of the target: below 0 it waits
extern s8 torpedoTargets_torpedoState[SUB_NUM];
extern u8 torpedoTargets_Score[SUB_NUM]; // hits of the two submarines
extern u8 torpedoTargets_TorpedoTime[SUB_NUM]; // frames that a torpedo has been on its way
extern f32 torpedoTargets_SubLean[SUB_NUM]; // how much a submarine leans over in a turn
extern f32 torpedoTargets_ScoreScaleAngle[SUB_NUM]; // angle for the target picture of the score, which grows for a moment after a hit
extern Vec torpedoTargets_CameraPos[SUB_NUM]; // position of the cameras
extern u32 torpedoTargets_StartTimer; // frames before the game starts
extern u32 torpedoTargets_TimeLeft; // time left, 60 for each second
extern s32 torpedoTargets_EndTimer; // frames at the end
extern s32 torpedoTargets_WaterAlpha; // grows by 2 at the end, never read
extern f32 torpedoTargets_WaveScroll; // how far the waves have moved
extern f32 torpedoTargets_FishAngle; // angle of something that swims around
extern s16 torpedoTargets_SubSe; // sound of the submarines or -1
extern s32 torpedoTargets_DriverFile[]; // model of each character as pilot
extern s32 torpedoTargets_DriverFarFile[]; // simple model for cameras that are far away
extern s32 torpedoTargets_GunnerFile[]; // model of each character as gunner
extern s32 torpedoTargets_GunnerFarFile[]; // simple model for cameras that are far away
extern s32 torpedoTargets_HitPicTime[SUB_NUM]; // frames that "HIT!" has been shown, 0: not shown
extern s32 torpedoTargets_IntroTimer; // frames of the flight at the start
extern f32 torpedoTargets_IntroAngle; // angle of that flight
extern s32 torpedoTargets_SubIntroTimer; // frames in which the submarines come
extern f32 torpedoTargets_WinAngle; // angle of the submarine that won
extern s8 torpedoTargets_ComAimSubF[SUB_NUM]; // does the computer gunner aim at the other submarine
extern s32 torpedoTargets_TargetAlpha; // alpha of the new target
extern f32 torpedoTargets_TargetTurnSpeed; // how fast the target circles
extern Vec torpedoTargets_TargetPos; // place of the target
extern s32 torpedoTargets_TargetLevel; // grows with each target, makes it faster
extern s8 torpedoTargets_StageModel; // model of the sea floor
extern f32 torpedoTargets_PushX; // how far a submarine is pushed out of the floor
extern f32 torpedoTargets_PushY; // how far a submarine is pushed out of the floor
extern f32 torpedoTargets_PushZ; // how far a submarine is pushed out of the floor
extern s32 torpedoTargets_WinnerDriver; // pilot of the winners
extern s32 torpedoTargets_WinnerGunner; // gunner of the winners
extern u16 torpedoTargets_WaveTexSize[2]; // size of the texture of the waves
extern s16 torpedoTargets_ScoreIconSprite[SUB_NUM]; // target picture before the score
extern s16 torpedoTargets_ScoreIconAnim; // picture of a target
extern s16 torpedoTargets_ScoreTimesAnim; // picture of the "x"
extern s16 torpedoTargets_ScoreTimesSprite[SUB_NUM]; // "x" between the target and the number
extern s16 torpedoTargets_HitPicAnim; // picture "HIT!"
extern s16 torpedoTargets_HitPicSprite[SUB_NUM]; // sprites with "HIT!"
extern s16 torpedoTargets_ScoreDigitGroup[SUB_NUM]; // the two digits of the score
extern s16 torpedoTargets_ScoreDigitAnim[SUB_NUM]; // pictures of the digits
extern f32 torpedoTargets_IntroCamRot; // direction of the camera at the start
extern f32 torpedoTargets_IntroCamDist; // distance of the camera at the start
extern f32 torpedoTargets_ComTargetDist[SUB_NUM]; // how far away its goal was when the computer gunner fired
extern f32 torpedoTargets_TargetSpeed; // speed of the target
extern f32 torpedoTargets_TargetRadius; // radius of its circle
extern f32 torpedoTargets_TargetAngle; // angle on its circle
extern f32 torpedoTargets_TargetHeight; // height of the target
extern Vec torpedoTargets_TargetDir; // direction of its line
extern f32 torpedoTargets_TargetSpeedY; // speed up and down
extern s8 torpedoTargets_TargetType; // how the target moves
extern s8 torpedoTargets_TargetModel; // model of the target

void torpedoTargets_SubMain(omObjData *obj);
void torpedoTargets_HitPicFlash(s16 no, s32 isStart);
void torpedoTargets_SubStart(void);
void torpedoTargets_SubIntro(omObjData *obj);
void torpedoTargets_SubWin(omObjData *obj);
void torpedoTargets_SubLose(omObjData *obj);
void torpedoTargets_ComDriver(omObjData *obj);
void torpedoTargets_ComGunner(omObjData *obj);
void torpedoTargets_TargetMain(void);
void torpedoTargets_TargetCircle(s32 frames, Vec *pos);
void torpedoTargets_TargetVertical(s32 frames, Vec *pos);
void torpedoTargets_TargetLine(s32 frames, f32 *pos);
void torpedoTargets_TargetRock(s32 frames, Vec *pos);
void torpedoTargets_TargetFade(void);

#endif
