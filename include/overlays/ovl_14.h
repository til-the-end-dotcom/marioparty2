#ifndef _OVERLAYS_OVL_14_H
#define _OVERLAYS_OVL_14_H

#include "types.h"
#include "game/object.h"
#include "game/mgplayer.h"

extern s8 shockDropOrRoll_OverCheck; // 1 when the game is decided
extern s8 shockDropOrRoll_DemoOverCheck; // 1 when the turning before the start is over
extern s8 shockDropOrRoll_Winner; // 0 the runners win, 1 the lone player wins
extern f32 shockDropOrRoll_SpinSpeed; // speed of the cylinder in degrees per frame
extern s8 shockDropOrRoll_WheelStick; // how far the lone player turns the wheel, -45 to 45
extern f32 shockDropOrRoll_PushSpeed; // how far the cylinder moves a runner in a frame

void shockDropOrRoll_CylinderInit(omObjData *obj);
void shockDropOrRoll_FieldInit(omObjData *obj);
void shockDropOrRoll_SparkInit(omObjData *obj);

#endif
