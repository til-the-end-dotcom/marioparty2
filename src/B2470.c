/* Hudson's vector library: length of a vector. Mario Party 3: src/libhmath/vecmag.c. */
#include "common.h"
#include "game/board.h"
#include "types.h"
#include "libfuncs.h"


// Length of a vector given as three numbers. Mario Party 3: mulHuVecGetLength (a label that starts with mul makes this assembler add a nop).
f32 HuVecGetLengthXYZF(f32 x, f32 y, f32 z) {
    return kmc_sqrtf(HuVecGetLengthSqXYZF(x, y, z));
}
