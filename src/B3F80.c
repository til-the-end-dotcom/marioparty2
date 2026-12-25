/* Hudson's vector library: vecmags3f.c (Mario Party 3: src/libhmath). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Squared length of a vector.
f32 HuVecGetLengthSqr3F(Vec *vec) {
    f32 x;
    f32 y;
    f32 z;

    x = vec->x;
    y = vec->y;
    z = vec->z;

    return (x * x) + (y * y) + (z * z);
}
