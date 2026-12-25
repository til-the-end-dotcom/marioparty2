/* libultra: gu/mtxcatl.c and gu/mtxutil.c. Mario Party 3: src/2.0L/gu/mtxcatl.c. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

// Libultra guMtxCatL.
void guMtxCatL(Mtx *m, Mtx *n, Mtx *res) {
    f32 m1[4][4], m2[4][4], m3[4][4];

    guMtxL2F(m1, m);
    guMtxL2F(m2, n);
    guMtxCatF(m1, m2, m3);
    guMtxF2L(m3, res);
}

// Libultra: transforms a point by a fixed-point matrix.
void guMtxXFML(Mtx *m, f32 x, f32 y, f32 z, f32 *ox, f32 *oy, f32 *oz) {
    f32 mf[4][4];

    guMtxL2F(mf, m);
    guMtxXFMF(mf, x, y, z, ox, oy, oz);
}

// Libultra: turns a float matrix into a fixed-point matrix.
void guMtxF2L(f32 mf[4][4], Mtx *m) {
    s32 i;
    s32 j;
    s32 e1;
    s32 e2;
    s32 *ai;
    s32 *af;

    ai = (s32 *)&m->m[0][0];
    af = (s32 *)&m->m[2][0];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            e1 = FTOFIX32(mf[i][j * 2]);
            e2 = FTOFIX32(mf[i][j * 2 + 1]);
            *ai++ = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
            *af++ = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
        }
    }
}

// Libultra: turns a fixed-point matrix into a float matrix.
void guMtxL2F(f32 mf[4][4], Mtx *m) {
    s32 i;
    s32 j;
    u32 e1;
    u32 e2;
    u32 *ai;
    u32 *af;
    s32 q1;
    s32 q2;

    ai = (u32 *)&m->m[0][0];
    af = (u32 *)&m->m[2][0];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            e1 = (*ai & 0xFFFF0000) | ((*af >> 16) & 0xFFFF);
            e2 = ((*ai++ << 16) & 0xFFFF0000) | (*af++ & 0xFFFF);
            q1 = *(s32 *)&e1;
            q2 = *(s32 *)&e2;
            mf[i][j * 2] = FIX32TOF(q1);
            mf[i][j * 2 + 1] = FIX32TOF(q2);
        }
    }
}

// Libultra: sets a float matrix to identity.
void guMtxIdentF(f32 mf[4][4]) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == j) {
                mf[i][j] = 1.0;
            } else {
                mf[i][j] = 0.0;
            }
        }
    }
}

// Libultra: sets a fixed-point matrix to identity.
void guMtxIdent(Mtx *m) {
    f32 mf[4][4];

    guMtxIdentF(mf);
    guMtxF2L(mf, m);
}
