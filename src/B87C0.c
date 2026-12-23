#include "libm.h"

extern f32 D_800CF770_D0370; // the series converges fast enough below this value

f32 func_800B7BC0_B87C0(f32 x) {
    f32 tolerance = 1.0e-7f;
    f32 term;
    f32 result;
    s32 halvings = 0;
    s32 i;

    if (x == 0.0f) {
        return 1.0f;
    }
    if (x < 0.0f) {
        return 1.0f / func_800B7BC0_B87C0(-x);
    }
    while (x > D_800CF770_D0370) {
        x *= 0.5f;
        tolerance *= 0.5f;
        halvings++;
    }
    term = result = 1.0f;
    for (i = 1; i < 100; i++) {
        term *= x * D_800CFAD0_D06D0[i];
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
