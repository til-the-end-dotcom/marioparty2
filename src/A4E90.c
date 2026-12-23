#include "common.h"
#include "types.h"

void func_800A4290_A4E90(float mf[4][4], float l, float r, float b, float t, float n, float f, float scale);
void func_800A4010_A4C10(f32 mf[4][4], Mtx *m);
void func_800A4150_A4D50(f32 mf[4][4]);

void func_800A4290_A4E90(float mf[4][4], float l, float r, float b, float t, float n, float f, float scale) {
    int i, j;

    func_800A4150_A4D50(mf);

    mf[0][0] = 2 / (r - l);
    mf[1][1] = 2 / (t - b);
    mf[2][2] = -2 / (f - n);
    mf[3][0] = -(r + l) / (r - l);
    mf[3][1] = -(t + b) / (t - b);
    mf[3][2] = -(f + n) / (f - n);
    mf[3][3] = 1;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            mf[i][j] *= scale;
}

void func_800A43C0_A4FC0(Mtx *m, float l, float r, float b, float t, float n, float f, float scale) {
    float mf[4][4];

    // Inlined guOrthoF
    func_800A4290_A4E90(mf, l, r, b, t, n, f, scale);

    func_800A4010_A4C10(mf, m);
}
