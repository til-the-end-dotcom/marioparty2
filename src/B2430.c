/* KMC C library: sqrt.c (Mario Party 3: src/libkmc). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Square root of a float.
f32 kmc_sqrtf(f32 x) {
    return __builtin_sqrtf(x);
}
