/* KMC math library: arcsine and arccosine of doubles. */
#include "common.h"
#include "math.h"
#include "libm_except.h"
#include "libfuncs.h"


// Arcsine, in radians.
f64 kmc_asin(f64 x) {
    if (x > 1.0 || x < -1.0) {
        return _mathErrorSet(DOMAIN, "asin", x, 0.0, 0.0);
    }
    return kmc_atan2(x, sqrt(1.0 - x * x));
}

// Arccosine, in radians.
f64 kmc_acos(f64 x) {
    if (x > 1.0 || x < -1.0) {
        return _mathErrorSet(DOMAIN, "acos", x, 0.0, 0.0);
    }
    return M_PI_2 - kmc_asin(x);
}
