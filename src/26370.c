/*
 * Matrix helpers of the model system and an interpolation through four values.
 *
 * Mario Party 3: in src/14EA0.c.
 */
#include "common.h"
#include "types.h"
#include "game/matrix.h"
#include "libfuncs.h"

// Translate a matrix in its local space.
void Hu3DMtxTransApply(f32 m[4][4], f32 x, f32 y, f32 z) {
    m[3][0] = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    m[3][1] = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    m[3][2] = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
    m[3][3] = x * m[0][3] + y * m[1][3] + z * m[2][3] + m[3][3];
}

// Scale a matrix in its local space.
void Hu3DMtxScaleApply(f32 mf[4][4], f32 x, f32 y, f32 z) {
    s32 i;

    for (i = 0; i < 3; i++) {
        mf[0][i] = x * mf[0][i];
        mf[1][i] = y * mf[1][i];
        mf[2][i] = z * mf[2][i];
    }
}

// Rotate a matrix by x, y and z angles.
void Hu3DMtxRotApply(f32 m[4][4], f32 x, f32 y, f32 z) {
    f32 rot[3][3];
    f32 sx, cx;
    f32 sy, cy;
    f32 sz, cz;
    f32 n00, n01, n02, n10, n11, n12;

    sincosdf(x, &sx, &cx);
    if (x == y) {
        sy = sx;
        cy = cx;
    } else {
        sincosdf(y, &sy, &cy);
    }
    if (x == z) {
        sz = sx;
        cz = cx;
    } else if (y == z) {
        sz = sy;
        cz = cy;
    } else {
        sincosdf(z, &sz, &cz);
    }
    rot[0][0] = cy * cz;
    rot[0][1] = cy * sz;
    rot[0][2] = -sy;
    rot[1][0] = sx * sy * cz - cx * sz;
    rot[1][1] = sx * sy * sz + cx * cz;
    rot[1][2] = sx * cy;
    rot[2][0] = cx * sy * cz + sx * sz;
    rot[2][1] = cx * sy * sz - sx * cz;
    rot[2][2] = cx * cy;
    n00 = rot[0][0] * m[0][0] + rot[0][1] * m[1][0] + rot[0][2] * m[2][0];
    n01 = rot[0][0] * m[0][1] + rot[0][1] * m[1][1] + rot[0][2] * m[2][1];
    n02 = rot[0][0] * m[0][2] + rot[0][1] * m[1][2] + rot[0][2] * m[2][2];
    n10 = rot[1][0] * m[0][0] + rot[1][1] * m[1][0] + rot[1][2] * m[2][0];
    n11 = rot[1][0] * m[0][1] + rot[1][1] * m[1][1] + rot[1][2] * m[2][1];
    n12 = rot[1][0] * m[0][2] + rot[1][1] * m[1][2] + rot[1][2] * m[2][2];
    m[2][0] = rot[2][0] * m[0][0] + rot[2][1] * m[1][0] + rot[2][2] * m[2][0];
    m[2][1] = rot[2][0] * m[0][1] + rot[2][1] * m[1][1] + rot[2][2] * m[2][1];
    m[2][2] = rot[2][0] * m[0][2] + rot[2][1] * m[1][2] + rot[2][2] * m[2][2];
    m[0][0] = n00;
    m[0][1] = n01;
    m[0][2] = n02;
    m[1][0] = n10;
    m[1][1] = n11;
    m[1][2] = n12;
}

// dst = a * b, with a shortcut when a is affine.
void Hu3DMtxCat(const f32 a[4][4], const f32 b[4][4], f32 dst[4][4]) {
    s32 i;

    if (a[0][3] != 0.0f || a[1][3] != 0.0f || a[2][3] != 0.0f || a[3][3] != 1.0f) {
        for (i = 0; i < 4; i++) {
            dst[i][0] = a[i][0] * b[0][0] + a[i][1] * b[1][0] + a[i][2] * b[2][0] + a[i][3] * b[3][0];
            dst[i][1] = a[i][0] * b[0][1] + a[i][1] * b[1][1] + a[i][2] * b[2][1] + a[i][3] * b[3][1];
            dst[i][2] = a[i][0] * b[0][2] + a[i][1] * b[1][2] + a[i][2] * b[2][2] + a[i][3] * b[3][2];
            dst[i][3] = a[i][0] * b[0][3] + a[i][1] * b[1][3] + a[i][2] * b[2][3] + a[i][3] * b[3][3];
        }
    } else {
        for (i = 0; i < 3; i++) {
            dst[i][0] = a[i][0] * b[0][0] + a[i][1] * b[1][0] + a[i][2] * b[2][0];
            dst[i][1] = a[i][0] * b[0][1] + a[i][1] * b[1][1] + a[i][2] * b[2][1];
            dst[i][2] = a[i][0] * b[0][2] + a[i][1] * b[1][2] + a[i][2] * b[2][2];
            dst[i][3] = a[i][0] * b[0][3] + a[i][1] * b[1][3] + a[i][2] * b[2][3];
        }
        dst[3][0] = a[3][0] * b[0][0] + a[3][1] * b[1][0] + a[3][2] * b[2][0] + b[3][0];
        dst[3][1] = a[3][0] * b[0][1] + a[3][1] * b[1][1] + a[3][2] * b[2][1] + b[3][1];
        dst[3][2] = a[3][0] * b[0][2] + a[3][1] * b[1][2] + a[3][2] * b[2][2] + b[3][2];
        dst[3][3] = a[3][0] * b[0][3] + a[3][1] * b[1][3] + a[3][2] * b[2][3] + b[3][3];
    }
}

// Invert the 3x3 part of a matrix. Returns 0 if it has no inverse.
s16 Hu3DMtxInverse33(f32 src[4][4], f32 dst[4][4]) {
    f32 c00, c10, c20;
    f32 det;

    c00 = src[1][1] * src[2][2] - src[1][2] * src[2][1];
    c10 = src[1][2] * src[2][0] - src[1][0] * src[2][2];
    c20 = src[1][0] * src[2][1] - src[1][1] * src[2][0];
    det = c00 * src[0][0] + c10 * src[0][1] + c20 * src[0][2];
    if (det == 0.0f) {
        return 0;
    }
    det = 1.0f / det;
    dst[0][0] = c00 * det;
    dst[1][0] = c10 * det;
    dst[2][0] = c20 * det;
    dst[0][1] = (src[0][2] * src[2][1] - src[0][1] * src[2][2]) * det;
    dst[0][2] = (src[0][1] * src[1][2] - src[0][2] * src[1][1]) * det;
    dst[1][1] = (src[0][0] * src[2][2] - src[0][2] * src[2][0]) * det;
    dst[1][2] = (src[0][2] * src[1][0] - src[0][0] * src[1][2]) * det;
    dst[2][1] = (src[0][1] * src[2][0] - src[0][0] * src[2][1]) * det;
    dst[2][2] = (src[0][0] * src[1][1] - src[0][1] * src[1][0]) * det;
    dst[0][3] = dst[1][3] = dst[2][3] = dst[3][0] = dst[3][1] = dst[3][2] = 0.0f;
    dst[3][3] = 1.0f;
    return 1;
}

// Cancel a matrix's rotation and scale, leaving its translation. Gives the identity and returns 0 if that part has no inverse.
s32 Hu3DMtxRotCancel(f32 src[4][4], f32 dst[4][4]) {
    f32 mtx[4][4];
    s32 ret;

    if (Hu3DMtxInverse33(src, mtx)) {
        guMtxCatF(mtx, src, dst);
        ret = 1;
    } else {
        guMtxIdentF(dst);
        ret = 0;
    }
    return ret;
}

// Rotate a matrix about its Y axis.
void Hu3DMtxRotYApply(f32 m[4][4], f32 angle) {
    f32 tmp[3];
    f32 s;
    f32 c;
    s32 i;

    s = sindf(angle);
    c = cosdf(angle);
    for (i = 0; i < 3; i++) {
        tmp[i] = m[0][i];
    }
    for (i = 0; i < 3; i++) {
        m[0][i] = c * tmp[i] - s * m[2][i];
        m[2][i] = s * tmp[i] + c * m[2][i];
    }
}

// Rotate a matrix by three angles, in a different order from Hu3DMtxRotApply.
void Hu3DMtxRotApplyZXY(f32 mtx[4][4], f32 x, f32 y, f32 z) {
    f32 tmp[4][4];
    f32 sx, cx;
    f32 sy, cy;
    f32 sz, cz;
    f32 a, b, c;

    sincosdf(x, &sx, &cx);
    sincosdf(y, &sy, &cy);
    sincosdf(z, &sz, &cz);
    tmp[0][0] = mtx[0][0];
    tmp[0][1] = mtx[0][1];
    tmp[0][2] = mtx[0][2];
    tmp[0][3] = mtx[0][3];
    tmp[1][0] = mtx[1][0];
    tmp[1][1] = mtx[1][1];
    tmp[1][2] = mtx[1][2];
    tmp[1][3] = mtx[1][3];
    tmp[2][0] = mtx[2][0];
    tmp[2][1] = mtx[2][1];
    tmp[2][2] = mtx[2][2];
    tmp[2][3] = mtx[2][3];
    a = cx * sz;
    b = -cz * sy + cy * sx * sz;
    c = cy * cz + sx * sy * sz;
    mtx[0][0] = a * tmp[1][0] + b * tmp[2][0] + c * tmp[0][0];
    mtx[0][1] = a * tmp[1][1] + b * tmp[2][1] + c * tmp[0][1];
    mtx[0][2] = a * tmp[1][2] + b * tmp[2][2] + c * tmp[0][2];
    mtx[0][3] = a * tmp[1][3] + b * tmp[2][3] + c * tmp[0][3];
    a = cx * cz;
    b = cz * sx * sy - cy * sz;
    c = cy * cz * sx + sy * sz;
    mtx[1][0] = a * tmp[1][0] + b * tmp[0][0] + tmp[2][0] * c;
    mtx[1][1] = a * tmp[1][1] + b * tmp[0][1] + tmp[2][1] * c;
    mtx[1][2] = a * tmp[1][2] + b * tmp[0][2] + tmp[2][2] * c;
    mtx[1][3] = a * tmp[1][3] + b * tmp[0][3] + tmp[2][3] * c;
    a = cx * cy;
    b = cx * sy;
    mtx[2][0] = a * tmp[2][0] - tmp[1][0] * sx + b * tmp[0][0];
    mtx[2][1] = a * tmp[2][1] - tmp[1][1] * sx + b * tmp[0][1];
    mtx[2][2] = a * tmp[2][2] - tmp[1][2] * sx + b * tmp[0][2];
    mtx[2][3] = a * tmp[2][3] - tmp[1][3] * sx + b * tmp[0][3];
}

// Build a rotation matrix from three angles.
void Hu3DMtxRotMake(f32 mtx[4][4], f32 x, f32 y, f32 z) {
    f32 sx, cx;
    f32 sy, cy;
    f32 sz, cz;

    sincosdf(x, &sx, &cx);
    sincosdf(y, &sy, &cy);
    sincosdf(z, &sz, &cz);
    mtx[0][0] = cy * cz + sx * sy * sz;
    mtx[1][0] = -cx * sz;
    mtx[2][0] = cz * sy + cy * sx * sz;
    mtx[0][1] = cz * sx * sy + cy * sz;
    mtx[1][1] = cx * cz;
    mtx[2][1] = -cy * cz * sx + sy * sz;
    mtx[0][2] = -cx * sy;
    mtx[1][2] = sx;
    mtx[2][2] = cx * cy;
    mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
    mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
    mtx[3][3] = 1.0f;
}

// Smooth curve through values v at times t: value at time x, between t[1] and t[2].
f32 HuCurveInterp(const f32 *v, const f32 *t, f32 x) {
    f32 d[2];
    f32 tm;
    f32 dd;
    f32 m;
    f32 u;
    f32 a;
    f32 dt;
    f32 ym;
    f32 km;
    f32 s;
    f32 e;
    f32 y0;
    f32 y1;
    f32 k0;
    f32 k1;
    f32 dk;
    s32 i;
    s32 flag;
    if (v[0] == v[1] && v[0] == v[2] && v[0] == v[3]) {
        return v[0];
    }
    for (i = 1; i < 3; i++) {
        d[i - 1] = ((v[i] - v[i - 1]) / (t[i] - t[i - 1]) + (v[i + 1] - v[i]) / (t[i + 1] - t[i])) * 0.5f;
    }
    flag = 0;
    tm = (t[2] + t[1]) * 0.5f;
    dd = d[1] - d[0];
    if (dd != 0.0f) {
        m = (d[1] * t[2] - d[0] * t[1] - (v[2] - v[1])) / dd;
        if (t[1] <= m && m <= t[2]) {
            flag = 1;
        }
    }
    if (flag == 1) {
        u = tm - t[1];
        a = (v[2] - v[1]) / (t[2] - t[1]) - (d[1] - d[0]) / 2.0f;
        ym = (d[1] - d[0]) / ((t[2] - t[1]) * 2) * u * u + a * u + v[1];
        km = (d[1] - d[0]) / (t[2] - t[1]) * u + a;
    } else {
        u = tm - t[1];
        ym = (v[2] + v[1]) * (u / (t[2] - t[1]));
        km = (v[2] - v[1]) * 2 / (t[2] - t[1]) - (d[1] + d[0]) * (u / (t[2] - t[1]));
    }
    if (x < tm) {
        e = tm;
        s = t[1];
        y0 = v[1];
        y1 = ym;
        k0 = d[0];
        k1 = km;
    } else {
        s = tm;
        y0 = ym;
        k0 = km;
        e = t[2];
        y1 = v[2];
        k1 = d[1];
    }
    dk = k1 - k0;
    dt = e - s;
    return dk / (dt * 2) * (x - s) * (x - s) + ((y1 - y0) / dt - dk / 2.0f) * (x - s) + y0;
}
