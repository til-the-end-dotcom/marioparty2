/* Hudson's vector library: vecsub.c (Mario Party 3: src/libhmath). */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Subtracts a vector from another.
void HuVecSubtract(Vec *out, Vec *a, Vec *b) {
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}
