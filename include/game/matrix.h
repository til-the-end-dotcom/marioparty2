#ifndef _GAME_MATRIX_H
#define _GAME_MATRIX_H

#include "ultra64.h"
#include "common_structs.h"

// src/1BD70.c
void HuMtxInverseAffineF(f32 m[4][4], f32 out[4][4]);
s32 ColTriangleNearest(Vec *tri, Vec *pos, f32 radius, Vec *out);
s32 ColQuadNearest(Vec *quad, Vec *pos, f32 radius, Vec *out);

// src/26370.c
void Hu3DMtxTransApply(f32 m[4][4], f32 x, f32 y, f32 z);
void Hu3DMtxScaleApply(f32 mf[4][4], f32 x, f32 y, f32 z);
void Hu3DMtxRotApply(f32 m[4][4], f32 x, f32 y, f32 z);
void Hu3DMtxCat(const f32 a[4][4], const f32 b[4][4], f32 dst[4][4]);
s16 Hu3DMtxInverse33(f32 src[4][4], f32 dst[4][4]);
s32 Hu3DMtxRotCancel(f32 src[4][4], f32 dst[4][4]);
void Hu3DMtxRotYApply(f32 m[4][4], f32 angle);
void Hu3DMtxRotApplyZXY(f32 mtx[4][4], f32 x, f32 y, f32 z);
void Hu3DMtxRotMake(f32 mtx[4][4], f32 x, f32 y, f32 z);
f32 HuCurveInterp(const f32 *v, const f32 *t, f32 x);

#endif
