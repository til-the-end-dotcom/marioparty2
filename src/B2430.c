#include "common.h"
#include "types.h"

f32 func_800B1830_B2430(f32 x) {
    return __builtin_sqrtf(x);
}

INCLUDE_ASM("asm/nonmatchings/B2430", func_800B1844_B2444);
