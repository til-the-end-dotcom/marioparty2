#include "libm.h"

void func_800B8070_B8C70(f32 angle, f32 *sine, f32 *cosine) {
    *sine = func_800B83C0_B8FC0(angle);
    *cosine = func_800B1830_B2430(1.0f - *sine * *sine) * D_800F6070_F6C70;
}
