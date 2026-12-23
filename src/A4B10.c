#include "common.h"
#include "types.h"

void func_800A3D80_A4980(f32 m[4][4], f32 n[4][4], f32 r[4][4]);
inline void func_800A4290_A4E90(float mf[4][4], float l, float r, float b, float t, float n, float f, float scale);

void func_800A3F10_A4B10(Mtx *m, Mtx *n, Mtx *res) {
    f32 m1[4][4], m2[4][4], m3[4][4];

    func_800A40A8_A4CA8(m1, m);
    func_800A40A8_A4CA8(m2, n);
    func_800A3D80_A4980(m1, m2, m3);
    func_800A4010_A4C10(m3, res);
}

INCLUDE_ASM("asm/nonmatchings/A4B10", func_800A3F84_A4B84);

INCLUDE_ASM("asm/nonmatchings/A4B10", func_800A4010_A4C10);

INCLUDE_ASM("asm/nonmatchings/A4B10", func_800A40A8_A4CA8);

INCLUDE_ASM("asm/nonmatchings/A4B10", func_800A4150_A4D50);

INCLUDE_ASM("asm/nonmatchings/A4B10", func_800A41A0_A4DA0);

inline void func_800A4290_A4E90(float mf[4][4], float l, float r, float b, float t, float n, float f, float scale) {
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
