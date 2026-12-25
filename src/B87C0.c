/* Math library (libm): expf.c (Mario Party 3: src/libm). */
#include "libm.h"
#include "libfuncs.h"

extern f32 expfSeriesMax; // the series converges fast enough below this value

// E to the x: halve x until small, sum the series, then square back up.
f32 expf(f32 x) {
    f32 tolerance = 1.0e-7f;
    f32 term;
    f32 result;
    s32 halvings = 0;
    s32 i;

    if (x == 0.0f) {
        return 1.0f;
    }
    if (x < 0.0f) {
        return 1.0f / expf(-x);
    }
    while (x > expfSeriesMax) {
        x *= 0.5f;
        tolerance *= 0.5f;
        halvings++;
    }
    term = result = 1.0f;
    for (i = 1; i < 100; i++) {
        term *= x * libmReciprocalTbl[i];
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
