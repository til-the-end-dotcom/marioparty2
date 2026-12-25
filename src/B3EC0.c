/* Hudson's vector library: veclinc.c (Mario Party 3: src/libhmath). */
#include "common.h"
#include "types.h"

// Adds two vectors, each times a factor.
void HuVecLinearComb(Vec *out, f32 scale, Vec *a, f32 scaleB, Vec *b) {
    float x = (scale * a->x) + (scaleB * b->x);
    float y = (scale * a->y) + (scaleB * b->y);
    float z = (scale * a->z) + (scaleB * b->z);

    out->x = x;
    out->y = y;
    out->z = z;
}

// Adds two vectors, each times a factor: the x of scale for a, its y for b.
void HuVecLinearComb2D(Vec *out, Vec *scale, Vec *a, Vec *b) {
    f32 scaleX;
    f32 scaleY;
    f32 x;
    f32 y;
    f32 z;

    scaleX = scale->x;
    scaleY = scale->y;

    x = (scaleX * a->x) + (scaleY * b->x);
    y = (scaleX * a->y) + (scaleY * b->y);
    z = (scaleX * a->z) + (scaleY * b->z);

    out->x = x;
    out->y = y;
    out->z = z;
}
