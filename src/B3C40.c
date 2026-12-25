/* Hudson's matrix library: converts a float matrix to fixed point. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Converts the float matrix mf to the fixed point matrix m, like guMtxF2L.
void HuMtxF2L(f32 mf[4][4], Mtx *m) {
    s32 i, j;
    s32 e1, e2;
    s16 *ai = (s16 *)m;
    s16 *af = (s16 *)m + 16;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            e1 = mf[i][j * 2] * 65536.0f;
            e2 = mf[i][j * 2 + 1] * 65536.0f;
            ai[0] = e1 >> 16;
            ai[1] = e2 >> 16;
            ai += 2;
            af[0] = e1;
            af[1] = e2;
            af += 2;
        }
    }
}
