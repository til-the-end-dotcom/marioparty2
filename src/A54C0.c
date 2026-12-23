#include "common.h"

extern f32 D_800CDE80_CEA80;

void func_800A4010_A4C10(f32 (*mf)[4], Mtx *m);
void func_800A4150_A4D50(f32 (*mf)[4]);
void func_800AD240_ADE40(f32 *x, f32 *y, f32 *z);

void func_800A48C0_A54C0(f32 mf[4][4], f32 a, f32 x, f32 y, f32 z) {
    f32 sine;
    f32 cosine;
    f32 ab, bc, ca, t;

    func_800AD240_ADE40(&x, &y, &z);
    a *= D_800CDE80_CEA80;
    sine = sinf(a);
    cosine = cosf(a);
    t = 1 - cosine;
    ab = x * y * t;
    bc = y * z * t;
    ca = z * x * t;

    func_800A4150_A4D50(mf);

    t = x * x;
    mf[0][0] = t + cosine * (1 - t);
    mf[2][1] = bc - x * sine;
    mf[1][2] = bc + x * sine;

    t = y * y;
    mf[1][1] = t + cosine * (1 - t);
    mf[2][0] = ca + y * sine;
    mf[0][2] = ca - y * sine;

    t = z * z;
    mf[2][2] = t + cosine * (1 - t);
    mf[1][0] = ab - z * sine;
    mf[0][1] = ab + z * sine;
}

void func_800A4A1C_A561C(Mtx *m, f32 a, f32 x, f32 y, f32 z) {
    f32 mf[4][4];

    func_800A48C0_A54C0(mf, a, x, y, z);
    func_800A4010_A4C10(mf, m);
}
