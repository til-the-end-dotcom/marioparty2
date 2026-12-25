/* Hudson's math library: tests whether a number lies within limits. */
#include "common.h"
#include "types.h"

// True if value lies in [-limit, limit].
s32 HuIsWithin(f32 value, f32 limit) {
    return (-limit <= value) & (value <= limit);
}
