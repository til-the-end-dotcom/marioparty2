/* Hudson's math library: sign of a number, with a tolerance. */
#include "common.h"
#include "types.h"

extern f32 HuMathEps;

// Returns -1, 0 or 1, treating values near zero as 0.
s32 HuSignEps(f32 x) {
    f32 eps = HuMathEps;

    if (x < -eps) {
        return -1;
    }
    if (eps < x) {
        return 1;
    }
    return 0;
}
