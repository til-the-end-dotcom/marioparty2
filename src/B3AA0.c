/* Hudson's math library: sign of a number. */
#include "common.h"
#include "types.h"

// Sign of x: -1, 0 or 1.
s32 HuSign(f32 x) {
    if (x < 0.0f) {
        return -1;
    }
    if (0.0f < x) {
        return 1;
    }
    return 0;
}

// Sign of x, counting values within range of 0 as 0.
s32 HuSignRange(f32 x, f32 range) {
    if (x < -range) {
        return -1;
    }
    if (range < x) {
        return 1;
    }
    return 0;
}
