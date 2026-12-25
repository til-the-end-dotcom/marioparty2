/* Math library (libm): sincosdf.c (Mario Party 3: src/libm). */
#include "libm.h"
#include "libfuncs.h"

// Sine and cosine of an angle in degrees, in float.
void sincosdf(f32 angle, f32 *sine, f32 *cosine) {
    *sine = sindf(angle);
    *cosine = kmc_sqrtf(1.0f - *sine * *sine) * HuCosSignF32;
}
