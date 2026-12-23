#include "common.h"
#include "types.h"

void func_800A3790_A4390(f32 mf[4][4], LookAt *l, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt,
                        f32 xUp, f32 yUp, f32 zUp);

INCLUDE_ASM("asm/nonmatchings/A4390", func_800A3790_A4390);

INCLUDE_RODATA("asm/nonmatchings/A4390", D_800D44E8_D50E8);

INCLUDE_RODATA("asm/nonmatchings/A4390", D_800D44EC_D50EC);

void func_800A3D08_A4908(Mtx *m, LookAt *l, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp,
                        f32 yUp, f32 zUp) {
    f32 mf[4][4];

    func_800A3790_A4390(mf, l, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp);
    func_800A4010_A4C10(mf, m);
}
