#include "common.h"
#include "types.h"

f32 func_800B0FC8_B1BC8(f32 x);

f64 sqrt(f64 x) {
    return __builtin_fsqrt(x);
}

f32 func_800B0FC8_B1BC8(f32 x) {
    return __builtin_sqrtf(x);
}
