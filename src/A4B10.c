#include "common.h"
#include "types.h"

void func_800A3D80_A4980(f32 m[4][4], f32 n[4][4], f32 r[4][4]);
void func_800A4290_A4E90(float mf[4][4], float l, float r, float b, float t, float n, float f, float scale);

void func_800A3E5C_A4A5C(f32 mf[4][4], f32 x, f32 y, f32 z, f32 *ox, f32 *oy, f32 *oz);
void func_800A4010_A4C10(f32 mf[4][4], Mtx *m);
void func_800A40A8_A4CA8(f32 mf[4][4], Mtx *m);
void func_800A4150_A4D50(f32 mf[4][4]);

// guMtxXFML

// guMtxF2L

// guMtxL2F

// guMtxIdentF

// guMtxIdent

void func_800A3F10_A4B10(Mtx *m, Mtx *n, Mtx *res) {
    f32 m1[4][4], m2[4][4], m3[4][4];

    func_800A40A8_A4CA8(m1, m);
    func_800A40A8_A4CA8(m2, n);
    func_800A3D80_A4980(m1, m2, m3);
    func_800A4010_A4C10(m3, res);
}

void func_800A3F84_A4B84(Mtx *m, f32 x, f32 y, f32 z, f32 *ox, f32 *oy, f32 *oz) {
    f32 mf[4][4];

    func_800A40A8_A4CA8(mf, m);
    func_800A3E5C_A4A5C(mf, x, y, z, ox, oy, oz);
}

INCLUDE_ASM("asm/nonmatchings/A4B10", func_800A4010_A4C10);

void func_800A40A8_A4CA8(f32 mf[4][4], Mtx *m) {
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

INCLUDE_ASM("asm/nonmatchings/A4B10", func_800A4150_A4D50);

INCLUDE_ASM("asm/nonmatchings/A4B10", func_800A41A0_A4DA0);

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
