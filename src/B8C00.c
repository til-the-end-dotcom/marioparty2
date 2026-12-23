#include "libm.h"

void func_800B8000_B8C00(f64 angle, f64 *sine, f64 *cosine) {
    *sine = func_800B80D0_B8CD0(angle);
    *cosine = func_800B1820_B2420(1.0 - *sine * *sine) * D_800F6060_F6C60;
}
