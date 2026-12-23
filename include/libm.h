#ifndef _LIBM_H_
#define _LIBM_H_

#include "math.h"

extern const s32 D_800CF780_D0380[12];  // signs of the Taylor series terms
extern const f64 D_800CF7B0_D03B0[100]; // reciprocals of the series terms
extern const f32 D_800CFAD0_D06D0[100]; // the same in single precision
extern const f32 D_800CFC60_D0860[91];  // sine of 0 to 90 degrees, single precision
extern const f64 D_800CFDD0_D09D0[91];  // sine of 0 to 90 degrees

extern f64 D_800F6050_F6C50; // tolerance of the double precision series
extern f64 D_800F6060_F6C60;
extern f32 D_800F6070_F6C70;

#endif
