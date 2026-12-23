#ifndef _UTIL_H
#define _UTIL_H

#include "ultra64.h"
#include "game/object.h"

#define rand16() ((rand8() << 8) | rand8())

u16 func_80018A98_19698(s32 arg0, s32 arg1);
u16 func_80018A30_19630(s32 arg0, s32 arg1);
u8 rand8(void);
void ScissorSet(u8 camIndex, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void ViewportSet(u8 camIndex, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);

#endif //_UTIL_H
