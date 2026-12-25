/* libultra: gu/normalize.c. */
#include "common.h"

// Libultra: makes a vector one unit long.
void guNormalize(f32 *x, f32 *y, f32 *z) {
    f32 invMag = 1.0f / sqrtf((*x * *x) + (*y * *y) + (*z * *z));

    *x *= invMag;
    *y *= invMag;
    *z *= invMag;
}
