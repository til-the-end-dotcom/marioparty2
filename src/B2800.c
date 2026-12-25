/* Hudson's matrix library: view matrix, in fixed point. */
#include "common.h"
#include "libfuncs.h"

// GuLookAt: view matrix in fixed point.
void HuMtxLookAt(Mtx *m, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    f32 mf[4][4];

    HuMtxLookAtF(mf, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp);
    HuMtxF2L(mf, m);
}
