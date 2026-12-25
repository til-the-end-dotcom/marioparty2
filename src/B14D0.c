/* KMC math library: arctangent of doubles, worked out in integers with the CORDIC method. */
#include "common.h"
#include "math.h"
#include "libm_except.h"
#include "libfuncs.h"

// Angles and coordinates are fixed point numbers with 60 fraction bits
#define FIXED_ONE 1152921504606846976.0
#define CORDIC_STEPS 52

extern s64 atanCordicTbl[]; // atan(2^-i)

void _atanCordic(s64 startX, s64 y, f64 *angle);
f64 kmc_atan(f64 x);

// Turns the vector (startX, y) onto the x axis and gives the angle that was needed
void _atanCordic(s64 startX, s64 y, f64 *angle) {
    s64 nextX;
    s64 x = startX;
    s64 sum = 0;
    s32 i;

    for (i = 0; i < CORDIC_STEPS; i++) {
        if (y >= 0) {
            nextX = x + (y >> i);
            y -= x >> i;
            sum += atanCordicTbl[i];
        } else {
            nextX = x - (y >> i);
            y += x >> i;
            sum -= atanCordicTbl[i];
        }
        x = nextX;
    }
    *angle = sum / FIXED_ONE;
}

// Arctangent, in radians.
f64 kmc_atan(f64 x) {
    s64 fixedX;
    s64 fixedY;
    f64 angle;
    s32 sign;

    if (x < 0.0) {
        x = -x;
        sign = -1;
    } else {
        sign = 1;
    }
    if (x > 1e-7) {
        if (x >= 1.0) {
            fixedY = 0x1000000000000000LL;
            fixedX = 1.0 / x * FIXED_ONE;
        } else {
            fixedX = 0x1000000000000000LL;
            fixedY = x * FIXED_ONE;
        }
        _atanCordic(fixedX, fixedY, &angle);
    } else {
        angle = x;
    }
    return sign < 0 ? -angle : angle;
}

// Angle of the point (x, y), in radians.
f64 kmc_atan2(f64 y, f64 x) {
    f64 angle;

    if (x == 0.0 && y == 0.0) {
        return _mathErrorSet(DOMAIN, "atan2", x, y, 0.0);
    }
    if (x == 0.0) {
        return y > 0.0 ? M_PI_2 : -M_PI_2;
    }
    angle = kmc_atan(y / x);
    if (x > 0.0) {
        return angle;
    }
    if (y == 0.0) {
        return M_PI;
    }
    if (y > 0.0) {
        return angle + M_PI;
    }
    return angle - M_PI;
}
