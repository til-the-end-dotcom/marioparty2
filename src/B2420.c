/* KMC math library: square root of a double. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Square root of a double.
f64 kmc_sqrt(f64 x) {
    return __builtin_fsqrt(x);
}
