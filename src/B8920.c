/* Math library (libm): log.c (Mario Party 3: src/libm). */
#include "libm.h"
#include "libfuncs.h"

// Natural logarithm.
f64 log(f64 x) {
    f64 power;
    f64 result;
    f64 exponent;
    f64 ratio;
    f64 squared;
    f64 term;
    s32 i;

    if (x == 1.) {
        return 0;
    }
    if (x < 0.5) {
        return -log(1 / x);
    }
    i = 3;
    power = result = 1.;
    exponent = 0.0;
    while (x > M_E) {
        x *= M_1_E;
        exponent += 1.0;
    }
    ratio = (x - 1) / (x + 1);
    squared = ratio * ratio;
    for (; i < 100; i += 2) {
        power *= squared;
        term = libmRecipTbl[i] * power;
        result += term;
        if (term <= HuTrigTolerance) {
            break;
        }
    }
    ratio = (x - 1) / (x + 1);
    return (ratio + ratio) * result + exponent;
}
