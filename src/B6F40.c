/* Hudson's matrix library: translates a float matrix. Mario Party 3: src/8D7F0.c. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// dst = src followed by a translation of v.
void HuMtxCatTransF(const f32 src[4][4], const Vec *v, f32 dst[4][4]) {
    s32 i;

    for (i = 0; i < 4; i++) {
        dst[i][0] = src[i][0] + src[i][3] * v->x;
        dst[i][1] = src[i][1] + src[i][3] * v->y;
        dst[i][2] = src[i][2] + src[i][3] * v->z;
        dst[i][3] = src[i][3];
    }
}
