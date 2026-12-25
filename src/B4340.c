/* Hudson's matrix library: view matrix of a camera, in fixed point. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// The same as HuMtxLookAtCamF, in fixed point.
void HuMtxLookAtCam(Mtx *mtx, LookAtCam *cam) {
    f32 mf[4][4];
    Vec axes[3];

    HuMtxLookAtCamAxesF(mf, cam, axes);
    HuMtxF2L(mf, mtx);
}
