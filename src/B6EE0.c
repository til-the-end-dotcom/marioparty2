/* Hudson's matrix library: scales a fixed point matrix. */
#include "common.h"
#include "libfuncs.h"

// Apply the scale vector to a fixed-point matrix, working in float.
void HuMtxCatScale(Mtx *src, Vec *scale, Mtx *dst) {
    f32 mf[4][4];

    HuMtxL2F(mf, src);
    HuMtxCatScaleF(mf, scale, mf);
    HuMtxF2L(mf, dst);
}
