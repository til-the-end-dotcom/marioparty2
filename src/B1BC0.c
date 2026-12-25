/* KMC C library: sqrt.c (Mario Party 3: src/libkmc). */
#include "common.h"
#include "types.h"

f32 _sqrtfLocal(f32 x);

f64 sqrt(f64 x) {
    return __builtin_fsqrt(x);
}

// Square root of a float.
f32 _sqrtfLocal(f32 x) {
    return __builtin_sqrtf(x);
}
