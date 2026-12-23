#ifndef _MATH_H_
#define _MATH_H_

#include "ultra64.h"
#include "common_structs.h"

typedef f32 HuMtx4F[4][4];

#define M_E 2.71828182845904523536
#define M_1_E 0.36787944117144232160
#define M_PI 3.14159265358979323846
#define M_PI_2 1.57079632679489661923
#define M_PI_4 0.78539816339744830962
#define M_DTOR (3.14159265358979323846/180.0)
#define M_RTOD 57.2957795130823208768

/* Single-precision constants are rounded independently of the double versions. */
#define M_Ef 2.71828182845904523536f
#define M_1_Ef 0.36787944117144232160f
#define M_PIf 3.14159265358979323846f
#define M_PI_2f 1.57079632679489661923f
#define M_PI_4f 0.78539816339744830962f
#define M_DTORf 0.01745329251994329577f
#define M_RTODf 57.2957795130823208768f

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} HuVec3I;

/* Libultra trigonometry takes angles in radians. */
f32 sinf(f32 angle);
f32 cosf(f32 angle);
f32 sqrtf(f32 x);

/* KMC and libhmath square-root entry points remain distinct from libultra. */
f64 sqrt(f64 x);
f64 func_800B1820_B2420(f64 x);
f32 func_800B1830_B2430(f32 x);

/* Scalar libm uses d for degrees and a trailing f for single precision. */
f64 func_800B80D0_B8CD0(f64 angle);
f64 fabs(f64);
f32 func_800B83C0_B8FC0(f32 angle);
f64 func_800B75D0_B81D0(f64 angle);
f32 func_800B7890_B8490(f32 angle);
void func_800B8000_B8C00(f64 angle, f64 *sine, f64 *cosine);
void func_800B8070_B8C70(f32 angle, f32 *sine, f32 *cosine);

/* Inverse trigonometry returns degrees; asin/acos clamp inputs to [-1, 1]. */
f32 asindf(f32 x);
f32 acosdf(f32 x);
f64 func_800B727C_B7E7C(f64 y, f64 x);
f32 func_800B75A8_B81A8(f32 y, f32 x);

/* Radian atan2 and the exponential/logarithm functions use conventional names. */
f64 func_800B6F50_B7B50(f64 y, f64 x);
f32 func_800B72B0_B7EB0(f32 y, f32 x);
f64 func_800B7A40_B8640(f64 x);
f32 func_800B7BC0_B87C0(f32 x);
f64 func_800B7D20_B8920(f64 x);
f32 func_800B7EC0_B8AC0(f32 x);

void func_800B3160_B3D60(Vec * out, f32 x, f32 y, f32 z);
void func_800B3170_B3D70(Vec * out, Vec * a);
f32 func_800B3380_B3F80(Vec * vec);
f32 func_800B33B0_B3FB0(Vec *vec);
f32 func_800B3500_B4100(Vec *a, Vec *b);
f64 func_800B0828_B1428(f64 x); // acos

f32 func_800B3470_B4070(Vec *a, Vec *b);
f32 func_800B34B0_B40B0(Vec *a, Vec *b);

#endif
