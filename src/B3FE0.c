#include "common.h"
#include "types.h"

void func_800B33E0_B3FE0(Vec *vec) {
    f32 x;
    f32 y;
    f32 z;
    f32 invMag;
    const Vec *src = vec;

    x = src->x;
    y = src->y;
    z = src->z;
    invMag = 1.0f / func_800B1830_B2430((x * x) + (y * y) + (z * z));

    vec->x = invMag * x;
    vec->y = invMag * y;
    vec->z = invMag * z;
}
