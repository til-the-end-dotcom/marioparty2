/* Hudson's vector library: squared length of a vector. Mario Party 3: src/libhmath. */
#include <PR/ultratypes.h>
#include "math.h"

// Squared length of a vector.
f32 HuVecGetLengthSqXYZF(f32 x, f32 y, f32 z) {
    return x * x + y * y + z * z;
}
