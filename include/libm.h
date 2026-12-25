#ifndef _LIBM_H_
#define _LIBM_H_

#include "math.h"

extern const s32 HuCosdSignTbl[12];  // signs of the Taylor series terms
extern const f64 libmRecipTbl[100]; // reciprocals of the series terms
extern const f32 libmReciprocalTbl[100]; // the same in single precision
extern const f32 HuSinTblF32[91];  // sine of 0 to 90 degrees, single precision
extern const f64 HuSinTblF64[91];  // sine of 0 to 90 degrees

extern f64 HuTrigTolerance; // tolerance of the double precision series
extern f64 HuCosSignF64;
extern f32 HuCosSignF32;

#endif
