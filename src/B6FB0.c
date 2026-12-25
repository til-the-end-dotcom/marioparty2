/* Hudson's matrix library: translates a fixed point matrix. */
#include "common.h"
#include "libfuncs.h"

// Translates a fixed point matrix: dst = src * Translate.
void HuMtxCatTrans(Mtx *src, Vec *v, Mtx *dst) {
    f32 mf[4][4];

    HuMtxL2F(mf, src);
    HuMtxCatTransF(mf, v, mf);
    HuMtxF2L(mf, dst);
}
