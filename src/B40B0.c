#include "common.h"
#include "types.h"

f32 func_800B34B0_B40B0(Vec *arg0, Vec *arg1) {
    const Vec *a = arg0;
    const Vec *b = arg1;
    f32 x;
    f32 y;
    f32 z;

    x = a->x - b->x;
    y = a->y - b->y;
    z = a->z - b->z;
    return func_800B1830_B2430((x * x) + (y * y) + (z * z));
}

f32 func_800B3500_B4100(Vec *a, Vec *b) {
    return (a->x * b->x) + (a->y * b->y) + (a->z * b->z);
}

void func_800B3530_B4130(Vec *out, Vec *a, Vec *b) {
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

s32 func_800B3580_B4180(Vec *a, Vec *b) {
    if ((a->x == b->x) && (a->y == b->y) && (a->z == b->z)) {
        return TRUE;
    }
    return FALSE;
}
