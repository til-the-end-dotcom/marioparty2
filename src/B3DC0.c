#include "common.h"

void func_800B31C0_B3DC0(Vec *out, Vec *a, Vec *b) {
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}
