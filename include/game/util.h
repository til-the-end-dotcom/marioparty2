#ifndef _UTIL_H
#define _UTIL_H

#include "ultra64.h"
#include "game/object.h"

#define rand16() ((rand8() << 8) | rand8())

// src/util.c
u16 ModelRead(s32 dataNum, s32 attr);
u16 ModelRead2(s32 dataNum, s32 attr);
u16 ModelRead3(s32 dataNum, s32 attr);
s16 MotionModelRead(s32 dataNum);
u8 rand8(void);
void OvlLoad(s32 overlayIndex);
void ScissorSet(u8 camIndex, f32 x1, f32 y1, f32 x2, f32 y2);
void ViewportSet(u8 camIndex, f32 scaleX, f32 scaleY, f32 scaleZ, f32 transX, f32 transY, f32 transZ);
void MotionRead(omObjData *obj, u16 index, s32 dataNum);
u16 SprModelRead(s32 dataNum, s32 attr, s32 spriteNo);
s16 HmfAnimRead(HmfData *hmf, s32 dataNum, const char *name);

extern Vec HuViewportScaleTbl[];
extern Vec HuViewportTransTbl[];

#endif //_UTIL_H
