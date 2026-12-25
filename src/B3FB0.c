/* Hudson's vector library: vecmag3f.c (Mario Party 3: src/libhmath). */
#include "common.h"
#include "libfuncs.h"

// Length of a vector.
f32 HuVecGetLength3F(Vec *vec) {
    return kmc_sqrtf(HuVecGetLengthSqr3F(vec));
}
