/* Hudson's vector library: tests two vectors for being equal, and makes the view matrix of a camera. */
#include "common.h"
#include "types.h"

extern f32 HuMathEps;

#include "libfuncs.h"

// True if every component of a and b differs by at most eps.
s32 HuVecEqualEps(Vec *a, Vec *b, f32 eps) {
    f32 d;

    d = a->x - b->x;
    if (-eps <= d) {
        if (d <= eps) {
            d = a->y - b->y;
            if (-eps <= d) {
                if (d <= eps) {
                    d = a->z - b->z;
                    if (-eps <= d) {
                        if (d <= eps) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// TRUE if two vectors are almost the same.
s32 HuVecEqual(Vec *a, Vec *b) {
    f32 d;

    d = a->x - b->x;
    if (-HuMathEps <= d && d <= HuMathEps) {
        d = a->y - b->y;
        if (-HuMathEps <= d && d <= HuMathEps) {
            d = a->z - b->z;
            if (-HuMathEps <= d && d <= HuMathEps) {
                return 1;
            }
        }
    }
    return 0;
}

// Build a look-at matrix (HuMtxLookAtCamAxesF) when the caller does not need the camera axes back.
void HuMtxLookAtCamF(f32 mtx[4][4], LookAtCam *cam) {
    Vec axes[3];

    HuMtxLookAtCamAxesF(mtx, cam, axes);
}
