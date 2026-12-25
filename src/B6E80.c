/* Hudson's matrix library: scales a float matrix. Mario Party 3: src/8D730.c. */
#include "common.h"
#include "types.h"

// Scales the columns of a float matrix: dst = src * Scale.
void HuMtxCatScaleF(const f32 src[4][4], const Vec *scale, f32 dst[4][4]) {
    s32 i;

    for (i = 0; i < 4; i++) {
        dst[i][0] = src[i][0] * scale->x;
        dst[i][1] = src[i][1] * scale->y;
        dst[i][2] = src[i][2] * scale->z;
        dst[i][3] = src[i][3];
    }
}
