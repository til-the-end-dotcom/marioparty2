/* Hudson's vector library: vecnorm3f.c (Mario Party 3: src/libhmath). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Scale a vector to length 1.
void HuVecNormalize3F(Vec *vec) {
    f32 x;
    f32 y;
    f32 z;
    f32 invMag;
    const Vec *src = vec;

    x = src->x;
    y = src->y;
    z = src->z;
    invMag = 1.0f / kmc_sqrtf((x * x) + (y * y) + (z * z));

    vec->x = invMag * x;
    vec->y = invMag * y;
    vec->z = invMag * z;
}
