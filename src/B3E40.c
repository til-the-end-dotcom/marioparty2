#include "common.h"
#include "types.h"

void func_800B3240_B3E40(Vec *out, f32 scalar, Vec *a) {
    float x = scalar * a->x;
    float y = scalar * a->y;
    float z = scalar * a->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

void func_800B3270_B3E70(Vec *out, Vec *a, f32 scalar, Vec *b) {
    float x = a->x + (scalar * b->x);
    float y = a->y + (scalar * b->y);
    float z = a->z + (scalar * b->z);

    out->x = x;
    out->y = y;
    out->z = z;
}
