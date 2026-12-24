#ifndef _OVERLAYS_OVL_0F_H
#define _OVERLAYS_OVL_0F_H

#include "common_structs.h"
#include "game/object.h"

/* motions of the runner. While the runner is on the rainbow, the BALANCE motions are swapped with the usual ones. */
#define MOTION_WIN 13
#define MOTION_LOSE 14
#define MOTION_WOBBLE 38 /* on the edge */
#define MOTION_BALANCE_IDLE 39
#define MOTION_BALANCE_WALK 40
#define MOTION_BALANCE_RUN 41

/* rainbowRun_windDir and rainbowRun_leafDir: no wind */
#define WIND_NONE 6

/* how the run ended */
enum {
    RESULT_FELL = 1, /* the runner fell off the rainbow */
    RESULT_TIME_UP = 2,
    RESULT_GOAL = 3
};

/* one of the three players that fly around the runner */
typedef struct CloudPlayer {
    /* 0x00 */ char unk00[0x20];
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 direction;
    /* 0x2C */ f32 spin; // added to the direction, always 0
    /* 0x30 */ Vec offset; // moves with the camera
    /* 0x3C */ Vec pos;
    /* 0x48 */ f32 cpuDirection;
    /* 0x4C */ char unk4C[0xC];
    /* 0x58 */ f32 pathPoint; // last point of the path (0 to 3)
    /* 0x5C */ f32 pathTime; // way to the next point, up to 240
    /* 0x60 */ f32 cpuError; // angle by which a computer player misses
    /* 0x64 */ s32 shotTimer;
    /* 0x68 */ s32 aimDelay; // frames until a computer player aims again
    /* 0x6C */ u16 shotDelay; // frames until a computer player throws
    /* 0x70 */ s32 unk70;
    /* 0x74 */ u16 buttons;
    /* 0x76 */ u16 oldButtons;
    /* 0x78 */ u16 no;
    /* 0x7A */ s16 hitTime; // frames in which it blinks after a hit by another cloud player
    /* 0x7C */ s16 waitTime; // frames at a point of the path
    /* 0x7E */ s16 aimTimer;
    /* 0x80 */ s8 unk80[8];
    /* 0x88 */ s8 unk88[8];
    /* 0x90 */ s8 port;
    /* 0x91 */ s8 player;
    /* 0x92 */ s8 unk92;
    /* 0x93 */ s8 unk93;
    /* 0x94 */ s8 bob; // moves the cloud up and down
    /* 0x95 */ s8 isBobbingUp;
    /* 0x96 */ s8 isLocked; // can not turn or throw
    /* 0x97 */ s8 unk97;
    /* 0x98 */ s8 path; // never read
    /* 0x99 */ s8 unk99;
    /* 0x9A */ s8 isDone; // the motion for the result has started
} CloudPlayer; // sizeof 0x9C

/* a cannonball that a cloud player throws */
typedef struct CloudBall {
    /* 0x00 */ s8 active;
    /* 0x01 */ s8 isFlying;
    /* 0x02 */ u16 no;
    /* 0x04 */ s16 player;
    /* 0x06 */ s16 effects[3]; // smoke of the throw, one that is never shown, explosion
    /* 0x0C */ f32 angle;
    /* 0x10 */ Vec dir;
    /* 0x1C */ Vec pos;
    /* 0x28 */ f32 velY;
    /* 0x2C */ s32 timer;
    /* 0x30 */ f32 speed;
} CloudBall; // sizeof 0x34

typedef struct ScrollPos {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
} ScrollPos;

extern s8 rainbowRun_isResultShown; // the result is shown
extern s8 rainbowRun_isRunnerReady; // the runner stands on the rainbow
extern s8 rainbowRun_isHitOff; // a hit only makes the runner blink, without a push
extern s8 rainbowRun_result; // how the run ended (RESULT_...)
extern s8 rainbowRun_isRunnerFalling; // the runner falls
extern s8 rainbowRun_isGoalReached; // the runner has reached the ring at the goal
extern s8 rainbowRun_isCloudPushed; // the clouds move on after the camera
extern s8 rainbowRun_isShaking; // the screen shakes
extern s16 rainbowRun_shakeTimer; // frames the screen has been shaking
extern s8 rainbowRun_isWindSound; // the sound of the wind plays
extern s16 rainbowRun_windSound; // sound of the wind
extern s8 rainbowRun_isWindOff; // there is no more wind
extern f32 rainbowRun_windAngles[7]; // angle of each wind direction
extern s8 rainbowRun_leafDir; // wind direction for the leaves, or WIND_NONE
extern f32 rainbowRun_railX; // x of the rainbow a little in front of the runner
extern f32 rainbowRun_railY; // y of the rainbow under the runner
/* camera: zoom, rotation and center */
extern f32 rainbowRun_cameraZoom; // distance of the camera
extern f32 rainbowRun_cameraRotX; // x rotation of the camera
extern f32 rainbowRun_cameraRotY; // y rotation of the camera
extern f32 rainbowRun_cameraRotZ; // z rotation of the camera
extern f32 rainbowRun_cameraX; // x of the place the camera looks at
extern f32 rainbowRun_cameraY; // y of the place the camera looks at
extern f32 rainbowRun_cameraZ; // z of the place the camera looks at
/* wind */
extern Vec2f rainbowRun_windForce; // force of the wind in x and z
extern f32 rainbowRun_railSwayX; // swayX, for the cannonballs
extern omObjData *rainbowRun_cloudObjs[3]; // objects of the clouds
extern CloudBall rainbowRun_balls[3]; // the cannonballs
extern s8 rainbowRun_playerNos[4]; // numbers of the players, first the runner

void rainbowRun_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void rainbowRun_CameraUpdate(void);
void rainbowRun_ExitCheck(omObjData *obj);
void rainbowRun_PadClear(void *data);
void rainbowRun_BoxMove(omObjData *obj, f32 step);
u32 rainbowRun_RandNext(void);
void rainbowRun_StageInit(omObjData *obj);
void rainbowRun_RainbowInit(omObjData *obj);
void rainbowRun_LeafInit(omObjData *obj);
void rainbowRun_BallWorkInit(void);
void rainbowRun_Ball1Init(omObjData *obj);
void rainbowRun_Ball2Init(omObjData *obj);
void rainbowRun_Ball3Init(omObjData *obj);
void rainbowRun_Cloud1Init(omObjData *obj);
void rainbowRun_Cloud2Init(omObjData *obj);
void rainbowRun_Cloud3Init(omObjData *obj);

#endif
