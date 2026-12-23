#include "common.h"

void func_800B1960_B2560(f32 mf[4][4], f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp);
void func_800B3040_B3C40(Mtx *mf, Mtx *m);

void func_800B1C00_B2800(Mtx *m, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    f32 mf[4][4];

    func_800B1960_B2560(mf, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp);
    func_800B3040_B3C40((Mtx *)mf, m);
}
