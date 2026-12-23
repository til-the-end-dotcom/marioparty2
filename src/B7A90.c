#include "libm.h"

void func_800B6E90_B7A90(s32 precision) {
    f64 tolerance = 1.0;
    s32 i;

    if (precision < 1) {
        precision = 1;
    }
    if (precision > 15) {
        precision = 15;
    }
    for (i = 0; i < precision; i++) {
        tolerance /= 10.0;
    }
    D_800F6050_F6C50 = tolerance;
}
