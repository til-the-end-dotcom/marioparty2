/* Hudson's matrix library: products of two matrices, with shorter forms for special cases. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

void HuMtxCatKeepWF(f32 a[4][4], f32 b[4][4], f32 res[4][4]);
void HuMtxCat33F(f32 a[4][4], f32 b[4][4], f32 res[4][4]);
void HuMtxCatTransMtxF(f32 a[4][4], f32 b[4][4], f32 res[4][4]);

// res = a * b for float 4x4 matrices. res may be a or b.
void HuMtxCatF(f32 a[4][4], f32 b[4][4], f32 res[4][4]) {
    s32 i, j;
    f32 temp[4][4];
    f32 x, y, z, w;
    f32 *t;

    for (i = 0; i < 4; i++) {
        j = 0;
        t = temp[i];
        x = a[i][0];
        y = a[i][1];
        z = a[i][2];
        w = a[i][3];
        for (; j < 4; j++) {
            t[j] = x * b[0][j] + y * b[1][j] + z * b[2][j] + w * b[3][j];
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            res[i][j] = temp[i][j];
        }
    }
}

// res = m * n for fixed-point matrices, multiplied in float.
void HuMtxCat(Mtx *m, Mtx *n, Mtx *res) {
    f32 m1[4][4];
    f32 m2[4][4];

    HuMtxL2F(m1, m);
    HuMtxL2F(m2, n);
    HuMtxCatF(m1, m2, m1);
    HuMtxF2L(m1, res);
}

// res = a * b, but only columns 0 to 2 are computed and column 3 is copied from a.
void HuMtxCatKeepWF(f32 a[4][4], f32 b[4][4], f32 res[4][4]) {
    s32 i, j;
    f32 temp[4][4];
    f32 x, y, z, w;
    f32 *t;

    for (i = 0; i < 4; i++) {
        j = 0;
        t = temp[i];
        x = a[i][0];
        y = a[i][1];
        z = a[i][2];
        w = a[i][3];
        for (; j < 3; j++) {
            t[j] = x * b[0][j] + y * b[1][j] + z * b[2][j] + w * b[3][j];
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            res[i][j] = temp[i][j];
        }
        res[i][3] = a[i][3];
    }
}

// Fixed-point form of HuMtxCatKeepWF: n is unpacked by hand, skipping its last column.
void HuMtxCatKeepW(Mtx *m, Mtx *n, Mtx *res) {
    f32 m1[4][4];
    f32 m2[4][4];
    u16(*src)[4];
    s32 i, j;

    HuMtxL2F(m1, m);
    src = (u16(*)[4])n;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            m2[i][j] = (s32)((src[i][j] << 16) | src[i + 4][j]) * (1.0f / 65536.0f);
        }
    }
    HuMtxCatKeepWF(m1, m2, m1);
    HuMtxF2L(m1, res);
}

// Multiply each row of a by the upper 3x3 of b (b's translation is ignored), keeping column 3 of a.
void HuMtxCat33F(f32 a[4][4], f32 b[4][4], f32 res[4][4]) {
    s32 i, j;
    f32 temp[4][4];
    f32 x, y, z;
    f32 *t;

    for (i = 0; i < 4; i++) {
        j = 0;
        t = temp[i];
        x = a[i][0];
        y = a[i][1];
        z = a[i][2];
        for (; j < 3; j++) {
            t[j] = x * b[0][j] + y * b[1][j] + z * b[2][j];
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            res[i][j] = temp[i][j];
        }
        res[i][3] = a[i][3];
    }
}

// Fixed-point form of HuMtxCat33F.
void HuMtxCat33(Mtx *m, Mtx *n, Mtx *res) {
    f32 m1[4][4];
    f32 m2[4][4];
    u16(*src)[4];
    s32 i, j;

    HuMtxL2F(m1, m);
    src = (u16(*)[4])n;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m2[i][j] = (s32)((src[i][j] << 16) | src[i + 4][j]) * (1.0f / 65536.0f);
        }
    }
    HuMtxCat33F(m1, m2, m1);
    HuMtxF2L(m1, res);
}

// res = a * b where b is a pure translation: only b's last row is used.
void HuMtxCatTransMtxF(f32 a[4][4], f32 b[4][4], f32 res[4][4]) {
    s32 i, j;
    f32 temp[4][4];
    f32 w;
    f32 *t;
    f32 *row;

    for (i = 0; i < 4; i++) {
        j = 0;
        t = temp[i];
        row = a[i];
        w = row[3];
        for (; j < 3; j++) {
            t[j] = row[j] + w * b[3][j];
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            res[i][j] = temp[i][j];
        }
        res[i][3] = a[i][3];
    }
}

// Fixed-point form of HuMtxCatTransMtxF: only the translation of n is unpacked.
void HuMtxCatTransMtx(Mtx *m, Mtx *n, Mtx *res) {
    f32 m1[4][4];
    f32 m2[4][4];
    u16(*src)[4];

    HuMtxL2F(m1, m);
    src = (u16(*)[4])n;
    m2[3][0] = (s32)((src[3][0] << 16) | src[7][0]) * (1.0f / 65536.0f);
    m2[3][1] = (s32)((src[3][1] << 16) | src[7][1]) * (1.0f / 65536.0f);
    m2[3][2] = (s32)((src[3][2] << 16) | src[7][2]) * (1.0f / 65536.0f);
    HuMtxCatTransMtxF(m1, m2, m1);
    HuMtxF2L(m1, res);
}
