/* Hudson's matrix library: perspective matrix, in fixed point. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Perspective matrix in fixed point. See HuMtxPerspectiveF.
void HuMtxPerspective(Mtx *m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale) {
    f32 mf[4][4];

    HuMtxPerspectiveF(mf, perspNorm, fovy, aspect, near, far, scale);
    HuMtxF2L(mf, m);
}
