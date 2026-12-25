/* Hudson's matrix library: identity matrix, in float. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Set a float 4x4 matrix to identity.
void HuMtxIdentF(f32 mtx[4][4]) {
    f32 one = 1.0f;

    mtx[0][1] = mtx[0][2] = mtx[0][3] =
        mtx[1][0] = mtx[1][2] = mtx[1][3] =
            mtx[2][0] = mtx[2][1] = mtx[2][3] =
                mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
    mtx[0][0] = mtx[1][1] = mtx[2][2] = mtx[3][3] = one;
}
