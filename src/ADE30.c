/* libultra: gu/sqrtf.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "types.h"

f32 sqrtf(f32 x) {
    return __builtin_sqrtf(x);
}
