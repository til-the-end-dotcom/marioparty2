#ifndef _WIPE_H
#define _WIPE_H

#include "ultra64.h"

// src/8FBB0.c
void WipeInit(void);
void WipeExecAlways(Gfx **dl);
void InitFadeIn(s16 type, s16 duration);
void InitFadeOut(s16 type, s16 duration);
s32 WipeStatGet(void);
void WipeColorSet(u8 r, u8 g, u8 b);

extern u8 WipeState;

#endif //_WIPE_H
