/* Hudson's math library: tests two numbers for being nearly equal, with a given tolerance. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// True if a and b differ by no more than range.
s32 HuIsNear(f32 a, f32 b, f32 range) {
    return HuIsWithin(a - b, range);
}
