/* KMC math library: hook for math errors (matherr). It does nothing. */
#include "common.h"
#include "libm_except.h"

// matherr: returning 0 lets the caller set errno
s32 _mathErrorHook(MathException *exception) {
    return 0;
}
