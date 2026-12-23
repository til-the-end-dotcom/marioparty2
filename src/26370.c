#include "common.h"

void func_80025830_26430(f32 mf[4][4], f32 x, f32 y, f32 z);
s16 func_80025F00_26B00(f32 (*)[4], f32 (*)[4]);
void func_800A3D80_A4980(f32 (*)[4], s32, f32 (*)[4]);

void func_80025770_26370(Mtx *mtx, f32 x, f32 y, f32 z) {
    f32(*m)[4] = (f32(*)[4])mtx;

    m[3][0] = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    m[3][1] = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    m[3][2] = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
    m[3][3] = x * m[0][3] + y * m[1][3] + z * m[2][3] + m[3][3];
}

void func_80025830_26430(f32 mf[4][4], f32 x, f32 y, f32 z) {
    s32 i;

    for (i = 0; i < 3; i++) {
        mf[0][i] = x * mf[0][i];
        mf[1][i] = y * mf[1][i];
        mf[2][i] = z * mf[2][i];
    }
}

INCLUDE_ASM("asm/nonmatchings/26370", func_80025884_26484);

INCLUDE_ASM("asm/nonmatchings/26370", func_80025BA4_267A4);

INCLUDE_ASM("asm/nonmatchings/26370", func_80025F00_26B00);

s32 func_800260A4_26CA4(s32 arg0, f32 arg1[4][4]) {
    f32 mtx[4][4];
    s32 ret;

    if (func_80025F00_26B00(arg0, mtx)) {
        func_800A3D80_A4980(mtx, arg0, arg1);
        ret = 1;
    } else {
        func_800A4150_A4D50(arg1);
        ret = 0;
    }
    return ret;
}

void func_80026104_26D04(Mtx *mtx, f32 angle) {
    f32(*m)[4];
    f32 tmp[3];
    f32 s;
    f32 c;
    s32 i;

    s = func_800B83C0_B8FC0(angle);
    c = func_800B7890_B8490(angle);
    m = (f32(*)[4])mtx;
    for (i = 0; i < 3; i++) {
        tmp[i] = m[0][i];
    }
    for (i = 0; i < 3; i++) {
        m[0][i] = c * tmp[i] - s * m[2][i];
        m[2][i] = s * tmp[i] + c * m[2][i];
    }
}

INCLUDE_ASM("asm/nonmatchings/26370", func_800261CC_26DCC);

INCLUDE_ASM("asm/nonmatchings/26370", func_800264D8_270D8);

INCLUDE_ASM("asm/nonmatchings/26370", func_8002662C_2722C);
