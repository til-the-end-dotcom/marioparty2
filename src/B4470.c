/* Hudson's matrix library: matrix for a rotation about x, in float. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Float rotation matrix about the X axis (degrees).
void HuMtxRotXF(f32 m[4][4], f32 angle) {
    sincosdf(angle, &m[1][2], &m[1][1]);
    m[2][1] = -m[1][2];
    m[2][2] = m[1][1];
    m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][3] = m[2][0] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[0][0] = m[3][3] = 1.0f;
}
