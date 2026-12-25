/* Hudson's math library: tests a number for zero, with a tolerance. */
#include "common.h"
#include "types.h"

extern f32 HuMathEps;

// TRUE if x is almost 0.
s32 HuIsZeroEps(f32 x) {
    if (-HuMathEps <= x && x <= HuMathEps) {
        return 1;
    }
    return 0;
}
