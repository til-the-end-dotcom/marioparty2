#include "common.h"
#include "types.h"

f32 func_800A1CE0_A28E0(s32 cents) {
    f32 x;
    f32 ratio = 1.0f;

    if (cents >= 0) {
        x = 1.0005777895f;
    } else {
        x = 0.9994225441f;
        cents = -cents;
    }

    while (cents) {
        if (cents & 1) {
            ratio *= x;
        }
        x *= x;
        cents >>= 1;
    }

    return ratio;
}
