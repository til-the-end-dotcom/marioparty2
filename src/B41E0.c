#include "common.h"
#include "types.h"

extern f32 D_800CB0A4_CBCA4;

void func_800B6BA0_B77A0(s32, s32, s32 *);

s32 func_800B35E0_B41E0(Vec *a, Vec *b, f32 eps) {
    f32 d;

    d = a->x - b->x;
    if (-eps <= d) {
        if (d <= eps) {
            d = a->y - b->y;
            if (-eps <= d) {
                if (d <= eps) {
                    d = a->z - b->z;
                    if (-eps <= d) {
                        if (d <= eps) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 func_800B3680_B4280(Vec *a, Vec *b) {
    f32 d;

    d = a->x - b->x;
    if (-D_800CB0A4_CBCA4 <= d && d <= D_800CB0A4_CBCA4) {
        d = a->y - b->y;
        if (-D_800CB0A4_CBCA4 <= d && d <= D_800CB0A4_CBCA4) {
            d = a->z - b->z;
            if (-D_800CB0A4_CBCA4 <= d && d <= D_800CB0A4_CBCA4) {
                return 1;
            }
        }
    }
    return 0;
}

void func_800B3720_B4320(s32 arg0, s32 arg1) {
    s32 sp10[10];

    func_800B6BA0_B77A0(arg0, arg1, sp10);
}
