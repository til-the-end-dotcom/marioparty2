#include "common.h"
#include "types.h"

extern f32 D_800CB0A4_CBCA4;

s32 func_800B2FB0_B3BB0(f32 arg0) {
    if (-D_800CB0A4_CBCA4 <= arg0 && arg0 <= D_800CB0A4_CBCA4) {
        return 1;
    }
    return 0;
}
