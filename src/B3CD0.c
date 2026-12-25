/*
 * Hudson's matrix library: converts a fixed point matrix to float, and copies vectors. Mario Party 3:
 * src/libhmath/veccopy.c has the second part.
 */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Converts a fixed-point matrix to float.
void HuMtxL2F(f32 mf[4][4], Mtx *m) {
    s32 i, j;
    u16 *ai = (u16 *)m;
    u16 *af = (u16 *)m + 16;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            mf[i][j * 2] = (s32)((ai[0] << 16) | af[0]) * (1.0f / 65536.0f);
            mf[i][j * 2 + 1] = (s32)((ai[1] << 16) | af[1]) * (1.0f / 65536.0f);
            ai += 2;
            af += 2;
        }
    }
}

// Sets the three parts of a vector.
void HuVecCopyXYZ(Vec *out, f32 x, f32 y, f32 z) {
    out->x = x;
    out->y = y;
    out->z = z;
}

// Copies a vector.
void HuVecCopy3F(Vec *out, Vec *a) {
    *out = *a;
}
