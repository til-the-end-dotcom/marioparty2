#include "common.h"
#include "types.h"

s32 func_800B2EA0_B3AA0(f32 arg0) {
    if (arg0 < 0.0f) {
        return -1;
    }
    if (0.0f < arg0) {
        return 1;
    }
    return 0;
}

s32 func_800B2EE0_B3AE0(f32 arg0, f32 arg1) {
    if (arg0 < -arg1) {
        return -1;
    }
    if (arg1 < arg0) {
        return 1;
    }
    return 0;
}
