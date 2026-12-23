#include "libm.h"

f64 func_800B75D0_B81D0(f64 angle) {
    f64 term = 1;
    f64 wholeAngle;
    s32 index;
    s32 sign;
    f64 fraction;
    f64 sinTbl;
    f64 cosTbl;
    f64 result;
    s32 toggle;
    s32 termIndex;
    s32 termsRemaining;

    toggle = 1;
    sign = 0;
    wholeAngle = angle * 0.00277777777777777788;
    index = (s32)wholeAngle;
    angle -= (f64)(index * 360);
    if (angle < 0.0) {
        angle += 360.0;
    }

    if (90.0 < angle && angle < 270.0) {
        sign = 1;
    }
    if (180.0 < angle) {
        angle -= 180.0;
    }
    if (90.0 < angle) {
        angle = 180.0 - angle;
    }

    fraction = angle + 0.5;
    index = (s32)fraction;
    wholeAngle = (f64)index;
    index = (s32)wholeAngle;
    fraction = angle - wholeAngle;
    fraction *= M_DTOR;
    sinTbl = D_800CFDD0_D09D0[index];
    cosTbl = D_800CFDD0_D09D0[90 - index];
    result = cosTbl;

    termsRemaining = 8;
    termIndex = 1;
    do {
        term = D_800CF7B0_D03B0[9 - termsRemaining] * (term * fraction);
        if (-D_800F6050_F6C50 <= term && term <= D_800F6050_F6C50) {
            break;
        }
        if (toggle) {
            wholeAngle = D_800CF780_D0380[termIndex] ? term * sinTbl : -term * sinTbl;
            result += wholeAngle;
            toggle = 0;
        } else {
            wholeAngle = D_800CF780_D0380[termIndex] ? term * cosTbl : -term * cosTbl;
            result += wholeAngle;
            toggle = 1;
        }
        termIndex++;
    } while (--termsRemaining > 0);

    if (sign) {
        wholeAngle = -result;
    } else {
        wholeAngle = result;
    }
    return wholeAngle;
}
