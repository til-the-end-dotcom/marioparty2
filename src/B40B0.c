/* Hudson's vector library: vecdist.c, vecdot3f.c, veccross.c and veceq.c. Mario Party 3: src/libhmath. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Distance between two points.
f32 HuVecDistance(Vec *posA, Vec *posB) {
    const Vec *a = posA;
    const Vec *b = posB;
    f32 x;
    f32 y;
    f32 z;

    x = a->x - b->x;
    y = a->y - b->y;
    z = a->z - b->z;
    return kmc_sqrtf((x * x) + (y * y) + (z * z));
}

// Dot product.
f32 HuVecDot3F(Vec *a, Vec *b) {
    return (a->x * b->x) + (a->y * b->y) + (a->z * b->z);
}

// Cross product of two vectors.
void HuVecCross(Vec *out, Vec *a, Vec *b) {
    f32 vector1Y = a->y;
    f32 vector2Z = b->z;
    f32 vector1Z = a->z;
    f32 vector2Y = b->y;
    f32 vector2X = b->x;
    f32 vector1X = a->x;

    out->x = (vector1Y * vector2Z) - (vector1Z * vector2Y);
    out->y = (vector1Z * vector2X) - (vector1X * vector2Z);
    out->z = (vector1X * vector2Y) - (vector1Y * vector2X);
}

// TRUE if two vectors are the same.
s32 HuVecIsEqual(Vec *a, Vec *b) {
    if ((a->x == b->x) && (a->y == b->y) && (a->z == b->z)) {
        return TRUE;
    }
    return FALSE;
}
