/* Hudson's math library: tests two numbers for being nearly equal. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// True if the two values differ by no more than the global tolerance (see HuIsZeroEps).
s32 HuIsNearEps(f32 a, f32 b) {
    return HuIsZeroEps(a - b);
}
