/* Hudson's vector library: vecdists.c (Mario Party 3: src/libhmath). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Squared distance of two points.
f32 HuVecDistanceSqr(Vec *a, Vec *b) {
    f32 x;
    f32 y;
    f32 z;

    x = a->x - b->x;
    y = a->y - b->y;
    z = a->z - b->z;

    return (x * x) + (y * y) + (z * z);
}
