/* Math library (libm): exp.c (Mario Party 3: src/libm). */
#include "libm.h"
#include "libfuncs.h"

extern f64 expdSeriesMax; // the series converges fast enough below this value

// E to the power of x.
f64 exp(f64 x) {
    f64 tolerance = HuTrigTolerance;
    f64 term;
    f64 result;
    s32 halvings = 0;
    s32 i;

    if (x == 0) {
        return 1;
    }
    if (x < 0) {
        return 1 / exp(-x);
    }
    while (x > expdSeriesMax) {
        x *= 0.5;
        tolerance *= 0.5;
        halvings++;
    }
    term = result = 1.0;
    for (i = 1; i < 100; i++) {
        term *= x * libmRecipTbl[i];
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
