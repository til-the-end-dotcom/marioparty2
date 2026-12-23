#include "common.h"

void func_800A4150_A4D50(f32 mf[4][4]);
void func_800A4010_A4C10(f32 mf[4][4], Mtx *m);

// guScaleF

// guScale

void func_800A4EC0_A5AC0(f32 mf[4][4], f32 x, f32 y, f32 z) {
    func_800A4150_A4D50(mf);
    mf[0][0] = x;
    mf[1][1] = y;
    mf[2][2] = z;
    mf[3][3] = 1;
}

void func_800A4F20_A5B20(Mtx *m, f32 x, f32 y, f32 z) {
    f32 mf[4][4];

    func_800A4EC0_A5AC0(mf, x, y, z);
    func_800A4010_A4C10(mf, m);
}
