#include "common.h"
#include "types.h"

f32 func_800B3380_B3F80(Vec *vec) {
    f32 x;
    f32 y;
    f32 z;

    x = vec->x;
    y = vec->y;
    z = vec->z;

    return (x * x) + (y * y) + (z * z);
}
