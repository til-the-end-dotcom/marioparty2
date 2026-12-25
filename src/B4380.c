/* Hudson's matrix library: perspective matrix from a block of values, in fixed point. */
#include "common.h"
#include "libfuncs.h"

// Builds a perspective matrix from a parameter block and converts it to fixed point.
void HuMtxPerspectiveParams(Mtx *mtx, u16 *perspNorm, const PerspParams *p) {
    f32 mf[4][4];

    HuMtxPerspectiveParamsF(mf, perspNorm, p);
    HuMtxF2L(mf, mtx);
}
