#include "libm.h"

f32 func_800B83C0_B8FC0(f32 angle) {
    f32 period;
    f32 wholeAngle;
    f32 fraction;
    f32 square;
    f32 result;
    s32 index;
    s32 sign = 0;

    period = 360.0f;
    wholeAngle = angle * 0.002777777845f;
    index = (s32)wholeAngle;
    angle -= (f32)index * period;
    if (angle < 0.0f) {
        angle += 360.0f;
    }

    if (angle < 90.0f || 270.0f < angle) {
        D_800F6070_F6C70 = 1.0f;
    } else {
        D_800F6070_F6C70 = -1.0f;
    }

    if (180.0f < angle) {
        sign = 1;
        angle -= 180.0f;
    }
    if (90.0f < angle) {
        angle = 180.0f - angle;
    }

    fraction = angle + 0.5f;
    index = (s32)fraction;
    wholeAngle = (f32)index;
    index = (s32)wholeAngle;
    fraction = angle - wholeAngle;
    fraction *= M_DTORf;
    square = fraction * fraction;

    result = D_800CFC60_D0860[index] * (1.0f - (0.125f * square * (4.0f + square))) +
             D_800CFC60_D0860[90 - index] * fraction;
    if (sign != 0) {
        fraction = -result;
    } else {
        fraction = result;
    }
    return fraction;
}
