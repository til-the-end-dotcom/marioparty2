#include "common.h"
#include "types.h"

extern f32 D_800CB0A4_CBCA4;

s32 func_800B2F20_B3B20(f32 arg0) {
    f32 eps = D_800CB0A4_CBCA4;

    if (arg0 < -eps) {
        return -1;
    }
    if (eps < arg0) {
        return 1;
    }
    return 0;
}
