#ifndef _OVERLAYS_OVL_1C_H
#define _OVERLAYS_OVL_1C_H

#include "common_structs.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/object.h"
#include "game/util.h"

/* the planes fly along a circle with this radius */
#define COURSE_RADIUS 12732.405f

/* a plane with its two players */
typedef struct Plane {
    /* 0x000 */ f32 rotY;
    /* 0x004 */ f32 rotX;
    /* 0x008 */ f32 speed;
    /* 0x00C */ f32 boost;
    /* 0x010 */ f32 climbTilt;
    /* 0x014 */ f32 turnTilt;
    /* 0x018 */ f32 scale;
    /* 0x01C */ f32 spinRotZ;
    /* 0x020 */ f32 spinTotal;
    /* 0x024 */ f32 hitSpeed;
    /* 0x028 */ f32 hitRotX;
    /* 0x02C */ f32 progress;
    /* 0x030 */ f32 turnFrame;
    /* 0x034 */ f32 wingFrame;
    /* 0x038 */ char unk038[0xC];
    /* 0x044 */ f32 turnLog[20];
    /* 0x094 */ s32 turnLogNo;
    /* 0x098 */ f32 climbLog[20];
    /* 0x0E8 */ s32 climbLogNo;
    /* 0x0EC */ f32 wingLog[4];
    /* 0x0FC */ s8 stickX;
    /* 0x0FD */ s8 stickY;
    /* 0x0FE */ s8 partnerStickY;
    /* 0x0FF */ u8 isHit;
    /* 0x100 */ char unk100[1];
    /* 0x101 */ u8 spinMode;
    /* 0x102 */ u8 ring;
    /* 0x103 */ u8 spinTimer;
    /* 0x104 */ u8 longSpinTimer;
    /* 0x105 */ u8 player;
    /* 0x106 */ u8 partner;
    /* 0x107 */ char unk107[1];
    /* 0x108 */ u8 sprite;
    /* 0x109 */ u8 partnerSprite;
    /* 0x10A */ s8 smokeFrame;
    /* 0x10C */ omObjData *playerObj;
    /* 0x110 */ omObjData *partnerObj;
    /* 0x114 */ u8 no;
    /* 0x115 */ u8 bumpTimer;
} Plane; // sizeof 0x118

/* mgPlayStat: phases of the game */
enum { SKY_GAME_INTRO, SKY_GAME_RACE, SKY_GAME_RESULT, SKY_GAME_EXIT };

/* Plane.spinMode: rolls of a plane after a ring; three turns, or four after another ring during a roll */
enum { SPIN_NONE, SPIN_NORMAL, SPIN_LONG };

/* skyPilots_RaceResult: how the race ended */
enum { RACE_GOAL = -3, RACE_TIME_UP };

/* place of something on the course */
typedef struct CoursePos {
    /* 0x00 */ f32 angle;
    /* 0x04 */ f32 offset; // distance from the middle of the course
    /* 0x08 */ f32 param;  // size, side or height
} CoursePos; // sizeof 0xC

extern omObjData *skyPilots_PlaneObjs[2];
extern CoursePos skyPilots_CannonPlaces[4];
extern f32 skyPilots_PlaneAngle[2];

void skyPilots_PlaneMain(omObjData *obj);
void skyPilots_PlanesStart(void);
void skyPilots_PlaneWaitMain(omObjData *obj);
void skyPilots_PlaneWinMain(omObjData *obj);
void skyPilots_PilotCom(omObjData *obj);
void skyPilots_WingmanCom(omObjData *obj);

#endif
