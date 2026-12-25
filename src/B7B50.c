/* Math library (libm): atan2.c (Mario Party 3: src/libm). */
#include "libm.h"
#include "libfuncs.h"

// Angle of the point (x, y) in radians.
f64 atan2(f64 y, f64 x) {
    f64 ratio;
    f64 squared;
    f64 factor;
    f64 power;
    f64 term;
    f64 result;
    f64 tolerance;
    f64 angle;
    s32 i;

    if (y == 0.0) {
        return x > 0.0 ? 0.0 : M_PI;
    }
    if (x == 0.0) {
        return y > 0.0 ? M_PI_2 : -M_PI_2;
    }
    ratio = y / x;
    if (ratio == 1.0) {
        return y > 0.0 ? M_PI_4 : -3 * M_PI_4;
    }
    if (ratio == -1.0) {
        return x > 0.0 ? -M_PI_4 : 3 * M_PI_4;
    }
    if (ratio > 1.0 || ratio < -1.0) {
        angle = atan2(x, y);
        if (x > 0.0) {
            return M_PI_2 - angle;
        }
        return y > 0.0 ? M_PI_2 - angle : -3 * M_PI_2 - angle;
    }

    squared = ratio * ratio;
    factor = 1.0 / (1.0 + squared);
    power = squared * factor;
    result = 1.0;
    term = (power + power) / 3.0;
    i = 4;
    tolerance = HuTrigTolerance;
    for (; i < 100; i += 2) {
        result += term;
        if (term <= tolerance) {
            break;
        }
        term *= power * i * libmRecipTbl[i + 1];
    }
    result *= ratio * factor;
    return x > 0.0 ? result : (y > 0.0 ? M_PI + result : -M_PI + result);
}

// Angle of the point (x, y) in degrees.
f64 atan2d(f64 y, f64 x) {
    return atan2(y, x) * M_RTOD;
}
