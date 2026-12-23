#include "libm.h"

extern f64 D_800CF760_D0360; // the series converges fast enough below this value

f64 func_800B7A40_B8640(f64 x) {
    f64 tolerance = D_800F6050_F6C50;
    f64 term;
    f64 result;
    s32 halvings = 0;
    s32 i;

    if (x == 0) {
        return 1;
    }
    if (x < 0) {
        return 1 / func_800B7A40_B8640(-x);
    }
    while (x > D_800CF760_D0360) {
        x *= 0.5;
        tolerance *= 0.5;
        halvings++;
    }
    term = result = 1.0;
    for (i = 1; i < 100; i++) {
        term *= x * D_800CF7B0_D03B0[i];
        result += term;
        if (term <= tolerance) {
            break;
        }
    }
    for (i = 0; i < halvings; i++) {
        result *= result;
    }
    return result;
}
