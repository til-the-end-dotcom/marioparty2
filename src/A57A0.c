#include "common.h"

extern f32 D_800CDE90_CEA90;

void func_800A4BA0_A57A0(float mf[4][4], float r, float p, float h) {
    float sinr;
    float sinp;
    float sinh;
    float cosr;
    float cosp;
    float cosh;

    r *= D_800CDE90_CEA90;
    p *= D_800CDE90_CEA90;
    h *= D_800CDE90_CEA90;
    sinr = sinf(r);
    cosr = cosf(r);
    sinp = sinf(p);
    cosp = cosf(p);
    sinh = sinf(h);
    cosh = cosf(h);
    func_800A4150_A4D50(mf);
    mf[0][0] = cosp * cosh;
    mf[0][1] = cosp * sinh;
    mf[0][2] = -sinp;
    mf[1][0] = sinr * sinp * cosh - cosr * sinh;
    mf[1][1] = sinr * sinp * sinh + cosr * cosh;
    mf[1][2] = sinr * cosp;
    mf[2][0] = cosr * sinp * cosh + sinr * sinh;
    mf[2][1] = cosr * sinp * sinh - sinr * cosh;
    mf[2][2] = cosr * cosp;
}

void func_800A4D28_A5928(Mtx *m, float r, float p, float h) {
    float mf[4][4];

    func_800A4BA0_A57A0(mf, r, p, h);
    func_800A4010_A4C10(mf, m);
}
