/* Hudson's vector library: vecneg.c (Mario Party 3: src/libhmath). */
#include "common.h"

// Turns a vector around.
void HuVecNeg(Vec *out, Vec *a) {

    float x = -a->x;
    float y = -a->y;
    float z = -a->z;

    out->x = x;
    out->y = y;
    out->z = z;
}
