/* Math library (libm): sincosd.c (Mario Party 3: src/libm). */
#include "libm.h"
#include "libfuncs.h"

// Sine and cosine of an angle in degrees.
void sincosd(f64 angle, f64 *sine, f64 *cosine) {
    *sine = sind(angle);
    *cosine = kmc_sqrt(1.0 - *sine * *sine) * HuCosSignF64;
}
